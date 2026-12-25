#include "Window.h"
#include "Icons.h"

#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QFile>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QResizeEvent>
#include <QScreen>
#include <QScrollArea>
#include <QShortcut>
#include <QSignalBlocker>
#include <QStyle>
#include <QStyledItemDelegate>
#include <QTime>
#include <QTimer>
#include <QToolButton>
#include <QtConcurrent/QtConcurrentRun>

namespace ui {
namespace {
const QColor accent("#6ce2c8");
const QColor muted("#8da5be");

QLabel* label(const QString& name, const QString& text = {}) {
    auto* item = new QLabel(text);
    item->setObjectName(name);
    item->setTextFormat(Qt::PlainText);
    return item;
}

QLabel* glyph(Symbol symbol, const QColor& color, int size) {
    auto* item = new QLabel;
    item->setPixmap(icon(symbol, color, size).pixmap(QSize(size, size)));
    item->setAlignment(Qt::AlignCenter);
    return item;
}

class Selector final : public QComboBox {
public:
    Selector() {
        setItemDelegate(new QStyledItemDelegate(this));
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
        setMinimumContentsLength(1);
        setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        setFixedHeight(33);
        setCursor(Qt::PointingHandCursor);
    }
protected:
    void paintEvent(QPaintEvent* event) override {
        QComboBox::paintEvent(event);
        QPainter painter(this);
        static const auto arrow = icon(Symbol::Down, muted, 16);
        arrow.paint(&painter, width() - 24, (height() - 16) / 2, 16, 16);
    }
};

QGridLayout* addCard(QVBoxLayout* column, const QString& title, Symbol symbol,
                     const QColor& color, int stretch, QLabel* badge = nullptr) {
    auto* frame = new QFrame;
    frame->setObjectName("card");
    auto* stack = new QVBoxLayout(frame);
    stack->setContentsMargins(19, 15, 17, 12);
    stack->setSpacing(9);
    auto* bar = new QWidget;
    bar->setFixedHeight(28);
    auto* heading = new QHBoxLayout(bar);
    heading->setContentsMargins(0, 0, 0, 0);
    heading->setSpacing(9);
    heading->addWidget(glyph(symbol, color, 21));
    heading->addWidget(label("cardTitle", title));
    heading->addStretch();
    if (badge) heading->addWidget(badge);
    stack->addWidget(bar);
    auto* divider = new QFrame;
    divider->setObjectName("divider");
    divider->setFixedHeight(1);
    stack->addWidget(divider);
    auto* grid = new QGridLayout;
    grid->setHorizontalSpacing(6);
    grid->setVerticalSpacing(4);
    grid->setColumnMinimumWidth(0, 126);
    grid->setColumnStretch(1, 1);
    grid->setColumnMinimumWidth(2, 27);
    stack->addLayout(grid, 1);
    column->addWidget(frame, stretch);
    return grid;
}
}

Window::Window() {
    setObjectName("window");
    setWindowTitle("Donanım bilgileri");
    setWindowIcon(icon(Symbol::Chip, accent, 40));
    QFile theme(":/Theme.qss");
    if (theme.open(QIODevice::ReadOnly)) setStyleSheet(QString::fromUtf8(theme.readAll()));

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 21, 24, 16);
    root->setSpacing(16);
    auto* header = new QHBoxLayout;
    header->setSpacing(10);
    auto* mark = glyph(Symbol::Chip, accent, 30);
    mark->setObjectName("mark");
    mark->setFixedSize(50, 50);
    header->addWidget(mark);
    auto* title = new QVBoxLayout;
    title->setSpacing(1);
    title->addWidget(label("title", "Donanım bilgileri"));
    timestamp_ = label("time", "Yerel bilgisayar");
    title->addWidget(timestamp_);
    header->addLayout(title, 1);
    privacy_ = new QPushButton(icon(Symbol::Hidden, muted), "Gizle");
    privacy_->setCheckable(true);
    privacy_->setObjectName("privacy");
    privacy_->setToolTip("Kişisel kimlikleri gizle veya göster");
    refresh_ = new QPushButton(icon(Symbol::Refresh, QColor("#0b2927")), "Yenile");
    refresh_->setObjectName("refresh");
    refresh_->setToolTip("Bilgileri yeniden oku (F5)");
    for (auto* button : {privacy_, refresh_}) {
        button->setCursor(Qt::PointingHandCursor);
        button->setIconSize(QSize(18, 18));
        header->addWidget(button);
    }
    root->addLayout(header);

    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto* surface = new QWidget;
    surface->setObjectName("surface");
    columns_ = new QBoxLayout(QBoxLayout::LeftToRight, surface);
    columns_->setContentsMargins(0, 0, 0, 0);
    columns_->setSpacing(16);
    auto* left = new QVBoxLayout;
    auto* right = new QVBoxLayout;
    left->setSpacing(16);
    right->setSpacing(16);
    columns_->addLayout(left, 55);
    columns_->addLayout(right, 45);
    scroll->setWidget(surface);
    root->addWidget(scroll, 1);

    auto* windows = addCard(left, "Windows", Symbol::Windows, QColor("#82b8ff"), 4);
    addField(windows, "computer", "Bilgisayar adı");
    addField(windows, "machine", "MachineGuid");
    addField(windows, "product", "ProductId");

    auto* hardware = addCard(left, "Donanım", Symbol::Board, QColor("#b39bf7"), 6);
    addField(hardware, "board", "Anakart seri no.");
    addField(hardware, "bios", "BIOS seri no.");
    addField(hardware, "uuid", "SMBIOS UUID");
    addField(hardware, "cpu", "İşlemci kimliği");
    addField(hardware, "disk", "Fiziksel disk seri no.");

    auto* devices = addCard(right, "Depolama ve ağ", Symbol::Drive, QColor("#89c9fa"), 4);
    drives_ = addSelector(devices, "drive", "Sürücü");
    addField(devices, "volume", "Birim seri no.");
    adapters_ = addSelector(devices, "adapter", "Ağ kartı");
    addField(devices, "mac", "MAC adresi");

    tpmState_ = label("tpmState", "—");
    tpmState_->setFixedHeight(24);
    auto* tpm = addCard(right, "TPM", Symbol::Shield, accent, 6, tpmState_);
    addField(tpm, "tpmVersion", "TPM sürümü", false);
    addField(tpm, "manufacturer", "Üretici kodu", false);
    addField(tpm, "firmware", "Üretici sürümü", false);
    addField(tpm, "enabled", "Kullanıma açık", false);
    addField(tpm, "activated", "Aktive edilmiş", false);
    addField(tpm, "owned", "Sahiplik alınmış", false);

    auto* footer = new QHBoxLayout;
    footer->setSpacing(7);
    footer->addWidget(glyph(Symbol::Info, muted, 16));
    message_ = label("footer");
    message_->setWordWrap(true);
    footer->addWidget(message_, 1);
    footer->addWidget(glyph(Symbol::Lock, muted, 16));
    footer->addWidget(label("readonly", "Salt okunur"));
    root->addLayout(footer);

    connect(refresh_, &QPushButton::clicked, this, &Window::refresh);
    connect(new QShortcut(QKeySequence::Refresh, this), &QShortcut::activated, this, &Window::refresh);
    connect(privacy_, &QPushButton::toggled, this, &Window::mask);
    connect(drives_, &QComboBox::currentIndexChanged, this, &Window::showSelections);
    connect(adapters_, &QComboBox::currentIndexChanged, this, &Window::showSelections);
    connect(&watcher_, &QFutureWatcher<inventory::Report>::finished, this, [this] {
        try {
            display(watcher_.result());
        } catch (...) {
            message_->setText("Bilgiler okunamadı. Yeniden deneyin.");
        }
        refresh_->setEnabled(true);
        refresh_->setText("Yenile");
    });
    setMinimumSize(510, 400);
    const auto available = screen()->availableGeometry().size();
    resize(qMin(1120, available.width() - 48), qMin(710, available.height() - 80));
}

void Window::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    const bool narrow = event->size().width() < 985;
    columns_->setDirection(narrow ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
    columns_->setStretch(0, narrow ? 0 : 55);
    columns_->setStretch(1, narrow ? 0 : 45);
}

void Window::addField(QGridLayout* grid, const QString& key, const QString& title, bool sensitive) {
    const auto row = grid->count() ? grid->rowCount() : 0;
    auto* value = new QLineEdit;
    value->setReadOnly(true);
    value->setObjectName(key);
    value->setAccessibleName(title);
    value->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    value->setMinimumHeight(30);
    auto* copy = new QToolButton;
    copy->setObjectName(key + "Copy");
    copy->setFixedSize(27, 27);
    copy->setToolTip(title + " bilgisini kopyala");
    copy->setAccessibleName(copy->toolTip());
    copy->setCursor(Qt::PointingHandCursor);
    copy->setIconSize(QSize(16, 16));
    copy->setIcon(icon(Symbol::Copy, muted));
    connect(copy, &QToolButton::clicked, this, [this, key, copy] {
        const auto& field = fields_[key];
        if ((field.sensitive && privacy_->isChecked()) || field.value.isEmpty()) return;
        QApplication::clipboard()->setText(field.value);
        copy->setIcon(icon(Symbol::Check, accent));
        QTimer::singleShot(1100, copy, [copy] { copy->setIcon(icon(Symbol::Copy, muted)); });
    });
    auto* caption = label("label", title);
    caption->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    grid->addWidget(caption, row, 0);
    grid->addWidget(value, row, 1);
    grid->addWidget(copy, row, 2);
    grid->setRowStretch(row, 1);
    fields_.insert(key, {value, copy, {}, sensitive});
    render(fields_[key]);
}

QComboBox* Window::addSelector(QGridLayout* grid, const QString& name, const QString& caption) {
    const auto row = grid->count() ? grid->rowCount() : 0;
    auto* combo = new Selector;
    combo->setObjectName(name);
    combo->setAccessibleName(caption);
    combo->setEnabled(false);
    combo->setPlaceholderText("—");
    auto* title = label("label", caption);
    title->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    grid->addWidget(title, row, 0);
    grid->addWidget(combo, row, 1, 1, 2);
    grid->setRowStretch(row, 1);
    return combo;
}

void Window::render(Field& field) {
    const bool hidden = privacy_->isChecked() && field.sensitive;
    field.editor->setText(field.value.isEmpty() ? QString("—") :
                          hidden ? QString("••••••••••") : field.value);
    field.editor->setCursorPosition(0);
    field.editor->setToolTip(hidden ? QString{} : field.value);
    field.copy->setVisible(!hidden && !field.value.isEmpty());
}

void Window::setValue(const QString& key, const std::wstring& text) {
    auto& field = fields_[key];
    field.value = QString::fromStdWString(text);
    render(field);
}

void Window::mask(bool hide) {
    privacy_->setText(hide ? "Göster" : "Gizle");
    privacy_->setIcon(icon(hide ? Symbol::Eye : Symbol::Hidden, muted));
    for (auto& field : fields_) render(field);
    for (int i = 0; i < adapters_->count(); ++i) {
        const auto& adapter = report_.hardware.adapters.at(i);
        const auto name = QString::fromStdWString(adapter.label());
        adapters_->setItemText(i, hide || name.isEmpty() ? QString("Ağ kartı %1").arg(i + 1) : name);
    }
}

void Window::showSelections() {
    const auto& hw = report_.hardware;
    const int v = drives_->currentIndex();
    const int a = adapters_->currentIndex();
    setValue("volume", v < 0 ? L"" : hw.volumes.at(v).serial);
    setValue("mac", a < 0 ? L"" : hw.adapters.at(a).mac);
}

void Window::display(inventory::Report report) {
    const auto previousVolume = drives_->currentText().toStdWString();
    const int oldIndex = adapters_->currentIndex();
    const auto previousAdapter = oldIndex < 0 ? std::wstring{} : report_.hardware.adapters.at(oldIndex).guid;
    report_ = std::move(report);
    const auto& hw = report_.hardware;
    const auto& tpm = report_.tpm;
    const QSignalBlocker blockDrive(drives_), blockAdapter(adapters_);
    drives_->clear();
    adapters_->clear();
    for (const auto& volume : hw.volumes) drives_->addItem(QString::fromStdWString(volume.drive));
    for (const auto& adapter : hw.adapters) adapters_->addItem(QString::fromStdWString(adapter.label()));
    drives_->setEnabled(!hw.volumes.empty());
    adapters_->setEnabled(!hw.adapters.empty());
    if (!hw.volumes.empty()) drives_->setCurrentIndex(static_cast<int>(report_.volumeIndex(previousVolume)));
    if (!hw.adapters.empty()) adapters_->setCurrentIndex(static_cast<int>(report_.adapterIndex(previousAdapter)));
    showSelections();

    setValue("computer", report_.computerLabel());
    setValue("machine", report_.windows.machineGuid);
    setValue("product", report_.windows.productId);
    setValue("board", hw.board);
    setValue("bios", hw.bios);
    setValue("uuid", hw.uuid);
    setValue("cpu", hw.cpu);
    setValue("disk", hw.disk);
    setValue("tpmVersion", tpm.version);
    setValue("manufacturer", tpm.manufacturer);
    setValue("firmware", tpm.firmware);
    setValue("enabled", tpm.enabled);
    setValue("activated", tpm.activated);
    setValue("owned", tpm.owned);
    tpmState_->setText(tpm.status.empty() ? QString("—") : QString::fromStdWString(tpm.status));
    tpmState_->setProperty("detected", tpm.status == L"Algılandı");
    tpmState_->style()->unpolish(tpmState_);
    tpmState_->style()->polish(tpmState_);
    mask(privacy_->isChecked());
    timestamp_->setText("Son okuma  ·  " + QTime::currentTime().toString("HH:mm:ss"));
    message_->setText(QString::fromStdWString(report_.statusLine()));
}

void Window::refresh() {
    if (!refresh_->isEnabled()) return;
    refresh_->setEnabled(false);
    refresh_->setText("Okunuyor…");
    message_->setText("Windows ve donanım bilgileri okunuyor…");
    watcher_.setFuture(QtConcurrent::run(&inventory::readReport));
}
}
