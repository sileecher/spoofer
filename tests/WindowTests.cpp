#include "Window.h"
#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QElapsedTimer>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QThread>
#include <QToolButton>
#include <iostream>
#include <stdexcept>

namespace {
void expect(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

template<class T> T* control(QWidget& window, const char* id) {
    auto* item = window.findChild<T*>(id);
    expect(item != nullptr, id);
    return item;
}

inventory::Report example() {
    inventory::Report r;
    r.windows = {L"ea3dea84-8297-423f-a8d7-b1b40f402861", L"00000-10000-20000-AA000",
                 L"STUDYO-PC", L"STUDYO-PC"};
    auto& h = r.hardware;
    h.board = L"MB-DEMO-159824";
    h.bios = L"BIOS-542D-6321";
    h.uuid = L"00112233-4455-6677-8899-AABBCCDDEEFF";
    h.cpu = L"0000000000012345";
    h.disk = L"NVME-DEMO-920455";
    h.volumes = {{L"C:", L"78EF13A2"}, {L"D:", L"1234ABCD"}};
    h.adapters = {{L"wireless", L"02:00:00:00:00:11", L"Wireless", L"Wi-Fi"},
                  {L"wired", L"02:00:00:00:00:22", L"Ethernet", L""}};
    r.tpm = {L"Algılandı", L"2.0", L"INTC", L"7.85.4555.0", L"Evet", L"Evet", L"Evet", {}, false};
    return r;
}

void capture(QWidget& window, const QString& path) {
    if (path.isEmpty()) return;
    QApplication::processEvents();
    expect(window.grab().save(path), "Cannot save test preview");
}
}

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    QApplication::setStyle("Fusion");
    try {
        ui::Window window;
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.resize(1120, 710);
        window.show();
        auto text = [&](const char* key) {
            auto* field = control<QLineEdit>(window, key);
            expect(field->isReadOnly(), key);
            return field->text();
        };
        auto* adapter = control<QComboBox>(window, "adapter");
        auto* drive = control<QComboBox>(window, "drive");
        auto* copy = control<QToolButton>(window, "machineCopy");
        auto* privacy = control<QPushButton>(window, "privacy");
        window.display({});
        expect(!drive->isEnabled() && !adapter->isEnabled(), "missing devices");
        expect(text("mac") == "—" && text("volume") == "—", "missing fields");
        auto r = example();
        window.display(r);
        app.processEvents();
        expect(!window.styleSheet().isEmpty(), "stylesheet resource");
        expect(window.findChildren<QLineEdit*>().size() == 16, "field count");
        expect(text("computer") == "STUDYO-PC", "computer");
        expect(text("product") == "00000-10000-20000-AA000", "product");
        expect(text("machine") == QString::fromStdWString(r.windows.machineGuid), "machine");
        expect(text("board") == "MB-DEMO-159824", "board");
        expect(text("bios") == "BIOS-542D-6321", "bios");
        expect(text("uuid") == QString::fromStdWString(r.hardware.uuid), "uuid");
        expect(text("cpu") == "0000000000012345", "cpu");
        expect(text("disk") == "NVME-DEMO-920455", "disk");
        expect(text("mac") == "02:00:00:00:00:11" && text("volume") == "78EF13A2", "selection");
        expect(control<QLabel>(window, "tpmState")->text() == "Algılandı", "TPM state");
        expect(text("tpmVersion") == "2.0" && text("manufacturer") == "INTC", "TPM");
        expect(text("firmware") == "7.85.4555.0" && text("enabled") == "Evet", "TPM properties");
        expect(text("activated") == "Evet" && text("owned") == "Evet", "TPM flags");
        if (argc > 1) capture(window, QString::fromLocal8Bit(argv[1]));

        // Panoya yalnızca ekran dışı test platformunda örnek bir değer yazılır.
        if (QApplication::platformName() == "offscreen") {
            copy->click();
            expect(app.clipboard()->text() == text("machine"), "copy");
        }
        adapter->setCurrentIndex(1);
        drive->setCurrentIndex(1);
        expect(text("volume") == "1234ABCD" && text("mac") == "02:00:00:00:00:22", "change");
        privacy->click();
        expect(!copy->isVisible() && !text("machine").contains("ea3dea84"), "mask");
        expect(text("mac").contains("•") && text("tpmVersion") == "2.0", "masked fields");
        expect(control<QLineEdit>(window, "mac")->toolTip().isEmpty(), "masked tooltip");
        std::swap(r.hardware.adapters[0], r.hardware.adapters[1]);
        r.tpm.warning = L"TPM ayrıntılarına erişim reddedildi.";
        r.tpm.cachedVendor = true;
        r.tpm.enabled.clear();
        r.tpm.activated.clear();
        r.tpm.owned.clear();
        window.display(r);
        expect(drive->currentText() == "D:" && adapter->currentIndex() == 0, "retained selections");
        expect(adapter->currentText() == "Ağ kartı 1" && text("volume").contains("•"), "mask after refresh");
        expect(control<QLabel>(window, "footer")->text().contains("önbellekten"), "cached message");
        privacy->click();
        expect(adapter->currentText() == "Ethernet" && text("volume") == "1234ABCD", "unmask");
        if (argc > 2) capture(window, QString::fromLocal8Bit(argv[2]));
        window.resize(560, 620);
        app.processEvents();
        const int tpmTop = control<QLabel>(window, "tpmState")->mapTo(&window, QPoint()).y();
        const int diskTop = control<QLineEdit>(window, "disk")->mapTo(&window, QPoint()).y();
        expect(tpmTop > diskTop, "stacked layout");
        if (argc > 3) capture(window, QString::fromLocal8Bit(argv[3]));
        auto* refresh = control<QPushButton>(window, "refresh");
        refresh->click();
        expect(!refresh->isEnabled(), "refresh started");
        QElapsedTimer timer;
        timer.start();
        while (!refresh->isEnabled() && timer.elapsed() < 25000) {
            app.processEvents(QEventLoop::AllEvents, 50);
            QThread::msleep(20);
        }
        expect(refresh->isEnabled() && text("computer") != "—" &&
               !control<QLabel>(window, "footer")->text().contains("Yeniden deneyin"), "background read");
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}
