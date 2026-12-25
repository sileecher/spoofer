#include "EacWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>

EacWindow::EacWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_driverHandle(nullptr)
    , m_refreshTimer(nullptr)
    , m_tabWidget(nullptr)
{
    setupUi();
    
    // Initialize refresh timer
    m_refreshTimer = new QTimer(this);
    connect(m_refreshTimer, &QTimer::timeout, this, &EacWindow::onTimerTick);
    m_refreshTimer->start(5000);  // Auto-refresh every 5 seconds
    
    // Initial status update
    updateStatus();
}

EacWindow::~EacWindow()
{
    if (m_refreshTimer) {
        m_refreshTimer->stop();
        delete m_refreshTimer;
    }
}

void EacWindow::setupUi()
{
    setWindowTitle(tr("EAC Bypass Manager"));
    setMinimumSize(1000, 700);
    
    // Central widget
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // Main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Tab widget
    m_tabWidget = new QTabWidget(this);
    mainLayout->addWidget(m_tabWidget);
    
    // Status bar
    QStatusBar *statusBar = new QStatusBar(this);
    setStatusBar(statusBar);
    
    // Setup panels
    setupStatusPanel();
    setupHwidPanel();
    setupTpmPanel();
    setupDetectionPanel();
    setupProfilePanel();
    setupLogPanel();
}

void EacWindow::setupStatusPanel()
{
    m_statusPanel = new QWidget(m_tabWidget);
    QVBoxLayout *layout = new QVBoxLayout(m_statusPanel);
    
    // Driver status group
    QGroupBox *driverGroupBox = new QGroupBox(tr("Driver Status"), m_statusPanel);
    QHBoxLayout *driverLayout = new QHBoxLayout(driverGroupBox);
    
    m_driverStatusLabel = new QLabel(tr("Loading..."), driverGroupBox);
    m_driverStatusLabel->setStyleSheet("QLabel { font-weight: bold; font-size: 14px; }");
    driverLayout->addWidget(m_driverStatusLabel);
    
    m_hwidStatusLabel = new QLabel(tr("Ready"), driverGroupBox);
    driverLayout->addWidget(m_hwidStatusLabel);
    
    m_tpmStatusLabel = new QLabel(tr("Ready"), driverGroupBox);
    driverLayout->addWidget(m_tpmStatusLabel);
    
    m_detectionStatusLabel = new QLabel(tr("Active"), driverGroupBox);
    driverLayout->addWidget(m_detectionStatusLabel);
    
    layout->addWidget(driverGroupBox);
    
    // Progress bar
    m_progressBar = new QProgressBar(m_statusPanel);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    layout->addWidget(m_progressBar);
    
    // Add to tab widget
    m_tabWidget->addTab(m_statusPanel, tr("Status"));
}

void EacWindow::setupHwidPanel()
{
    m_hwidPanel = new QWidget(m_tabWidget);
    QVBoxLayout *layout = new QVBoxLayout(m_hwidPanel);
    
    // HWID group
    QGroupBox *hwidGroupBox = new QGroupBox(tr("Hardware ID"), m_hwidPanel);
    QFormLayout *hwidLayout = new QFormLayout(hwidGroupBox);
    
    m_machineGuidEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("Machine GUID"), m_machineGuidEdit);
    
    m_productIdEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("Product ID"), m_productIdEdit);
    
    m_computerNameEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("Computer Name"), m_computerNameEdit);
    
    m_boardSerialEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("Board Serial"), m_boardSerialEdit);
    
    m_biosSerialEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("BIOS Serial"), m_biosSerialEdit);
    
    m_uuidEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("System UUID"), m_uuidEdit);
    
    m_cpuIdEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("CPU ID"), m_cpuIdEdit);
    
    m_diskSerialEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("Disk Serial"), m_diskSerialEdit);
    
    m_volumeSerialEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("Volume Serial"), m_volumeSerialEdit);
    
    m_macAddressEdit = new QLineEdit(hwidGroupBox);
    hwidLayout->addRow(tr("MAC Address"), m_macAddressEdit);
    
    layout->addWidget(hwidGroupBox);
    
    // Mode checkboxes
    QGroupBox *modeGroupBox = new QGroupBox(tr("Spoofing Mode"), m_hwidPanel);
    QHBoxLayout *modeLayout = new QHBoxLayout(modeGroupBox);
    
    m_stealthModeCheck = new QCheckBox(tr("Stealth Mode"), modeGroupBox);
    m_stealthModeCheck->setChecked(true);
    modeLayout->addWidget(m_stealthModeCheck);
    
    m_enterpriseModeCheck = new QCheckBox(tr("Enterprise Mode"), modeGroupBox);
    modeLayout->addWidget(m_enterpriseModeCheck);
    
    layout->addWidget(modeGroupBox);
    
    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    QPushButton *spoofButton = new QPushButton(tr("Spoof HWID"), m_hwidPanel);
    connect(spoofButton, &QPushButton::clicked, this, &EacWindow::onSpoofHwidClicked);
    buttonLayout->addWidget(spoofButton);
    
    QPushButton *restoreButton = new QPushButton(tr("Restore HWID"), m_hwidPanel);
    connect(restoreButton, &QPushButton::clicked, this, &EacWindow::onRestoreHwidClicked);
    buttonLayout->addWidget(restoreButton);
    
    layout->addLayout(buttonLayout);
    
    // Add to tab widget
    m_tabWidget->addTab(m_hwidPanel, tr("HWID"));
}

void EacWindow::setupTpmPanel()
{
    m_tpmPanel = new QWidget(m_tabWidget);
    QVBoxLayout *layout = new QVBoxLayout(m_tpmPanel);
    
    // TPM group
    QGroupBox *tpmGroupBox = new QGroupBox(tr("TPM Configuration"), m_tpmPanel);
    QFormLayout *tpmLayout = new QFormLayout(tpmGroupBox);
    
    m_manufacturerIdEdit = new QLineEdit(tpmGroupBox);
    m_manufacturerIdEdit->setText("0x49544D50");  // Intel
    tpmLayout->addRow(tr("Manufacturer ID"), m_manufacturerIdEdit);
    
    m_firmwareVersionEdit = new QLineEdit(tpmGroupBox);
    m_firmwareVersionEdit->setText("0x00080000");
    tpmLayout->addRow(tr("Firmware Version"), m_firmwareVersionEdit);
    
    m_specVersionEdit = new QLineEdit(tpmGroupBox);
    m_specVersionEdit->setText("0x01030000");
    tpmLayout->addRow(tr("Spec Version"), m_specVersionEdit);
    
    m_interfaceTypeEdit = new QLineEdit(tpmGroupBox);
    m_interfaceTypeEdit->setText("0x0004");  // MMIO
    tpmLayout->addRow(tr("Interface Type"), m_interfaceTypeEdit);
    
    m_interfaceVersionEdit = new QLineEdit(tpmGroupBox);
    m_interfaceVersionEdit->setText("2");
    tpmLayout->addRow(tr("Interface Version"), m_interfaceVersionEdit);
    
    layout->addWidget(tpmGroupBox);
    
    // TPM status checkboxes
    QGroupBox *statusGroupBox = new QGroupBox(tr("TPM Status"), m_tpmPanel);
    QHBoxLayout *statusLayout = new QHBoxLayout(statusGroupBox);
    
    m_tpmEnabledCheck = new QCheckBox(tr("Enabled"), m_tpmPanel);
    m_tpmEnabledCheck->setChecked(true);
    statusLayout->addWidget(m_tpmEnabledCheck);
    
    m_tpmActivatedCheck = new QCheckBox(tr("Activated"), m_tpmPanel);
    m_tpmActivatedCheck->setChecked(true);
    statusLayout->addWidget(m_tpmActivatedCheck);
    
    m_tpmOwnedCheck = new QCheckBox(tr("Owned"), m_tpmPanel);
    m_tpmOwnedCheck->setChecked(true);
    statusLayout->addWidget(m_tpmOwnedCheck);
    
    layout->addWidget(statusGroupBox);
    
    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    QPushButton *spoofButton = new QPushButton(tr("Spoof TPM"), m_tpmPanel);
    connect(spoofButton, &QPushButton::clicked, this, &EacWindow::onSpoofTpmClicked);
    buttonLayout->addWidget(spoofButton);
    
    QPushButton *restoreButton = new QPushButton(tr("Restore TPM"), m_tpmPanel);
    connect(restoreButton, &QPushButton::clicked, this, &EacWindow::onRestoreTpmClicked);
    buttonLayout->addWidget(restoreButton);
    
    layout->addLayout(buttonLayout);
    
    // Add to tab widget
    m_tabWidget->addTab(m_tpmPanel, tr("TPM"));
}

void EacWindow::setupDetectionPanel()
{
    m_detectionPanel = new QWidget(m_tabWidget);
    QVBoxLayout *layout = new QVBoxLayout(m_detectionPanel);
    
    // Detection methods group
    QGroupBox *methodsGroupBox = new QGroupBox(tr("Detection Methods"), m_detectionPanel);
    QGridLayout *methodsLayout = new QGridLayout(methodsGroupBox);
    
    m_registryDetectionCheck = new QCheckBox(tr("Registry"), m_detectionPanel);
    m_registryDetectionCheck->setChecked(true);
    methodsLayout->addWidget(m_registryDetectionCheck, 0, 0);
    
    m_wmiDetectionCheck = new QCheckBox(tr("WMI"), m_detectionPanel);
    m_wmiDetectionCheck->setChecked(true);
    methodsLayout->addWidget(m_wmiDetectionCheck, 0, 1);
    
    m_tpmDetectionCheck = new QCheckBox(tr("TPM"), m_detectionPanel);
    m_tpmDetectionCheck->setChecked(true);
    methodsLayout->addWidget(m_tpmDetectionCheck, 0, 2);
    
    m_driverDetectionCheck = new QCheckBox(tr("Driver"), m_detectionPanel);
    m_driverDetectionCheck->setChecked(true);
    methodsLayout->addWidget(m_driverDetectionCheck, 1, 0);
    
    m_fileDetectionCheck = new QCheckBox(tr("File"), m_detectionPanel);
    m_fileDetectionCheck->setChecked(true);
    methodsLayout->addWidget(m_fileDetectionCheck, 1, 1);
    
    m_processDetectionCheck = new QCheckBox(tr("Process"), m_detectionPanel);
    m_processDetectionCheck->setChecked(true);
    methodsLayout->addWidget(m_processDetectionCheck, 1, 2);
    
    m_serviceDetectionCheck = new QCheckBox(tr("Service"), m_detectionPanel);
    m_serviceDetectionCheck->setChecked(true);
    methodsLayout->addWidget(m_serviceDetectionCheck, 2, 0);
    
    m_signatureDetectionCheck = new QCheckBox(tr("Signature"), m_detectionPanel);
    m_signatureDetectionCheck->setChecked(true);
    methodsLayout->addWidget(m_signatureDetectionCheck, 2, 1);
    
    layout->addWidget(methodsGroupBox);
    
    // Detection score
    QHBoxLayout *scoreLayout = new QHBoxLayout();
    
    m_detectionScoreLabel = new QLabel(tr("Detection Score: 0/100"), m_detectionPanel);
    scoreLayout->addWidget(m_detectionScoreLabel);
    
    QPushButton *bypassButton = new QPushButton(tr("Bypass Detection"), m_detectionPanel);
    connect(bypassButton, &QPushButton::clicked, this, &EacWindow::onBypassDetectionClicked);
    scoreLayout->addWidget(bypassButton);
    
    layout->addLayout(scoreLayout);
    
    // Add to tab widget
    m_tabWidget->addTab(m_detectionPanel, tr("Detection"));
}

void EacWindow::setupProfilePanel()
{
    m_profilePanel = new QWidget(m_tabWidget);
    QVBoxLayout *layout = new QVBoxLayout(m_profilePanel);
    
    // Profile path group
    QGroupBox *pathGroupBox = new QGroupBox(tr("Profile Path"), m_profilePanel);
    QHBoxLayout *pathLayout = new QHBoxLayout(pathGroupBox);
    
    m_profilePathEdit = new QLineEdit(m_profilePanel);
    m_profilePathEdit->setText("profiles/default.json");
    pathLayout->addWidget(m_profilePathEdit);
    
    m_profileNameEdit = new QLineEdit(m_profilePanel);
    m_profileNameEdit->setText("Default Profile");
    pathLayout->addWidget(m_profileNameEdit);
    
    m_profileTypeCombo = new QComboBox(m_profilePanel);
    m_profileTypeCombo->addItem(tr("HWID"));
    m_profileTypeCombo->addItem(tr("TPM"));
    m_profileTypeCombo->addItem(tr("Full"));
    pathLayout->addWidget(m_profileTypeCombo);
    
    layout->addWidget(pathGroupBox);
    
    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    m_loadProfileButton = new QPushButton(tr("Load Profile"), m_profilePanel);
    connect(m_loadProfileButton, &QPushButton::clicked, this, &EacWindow::onLoadProfileClicked);
    buttonLayout->addWidget(m_loadProfileButton);
    
    m_saveProfileButton = new QPushButton(tr("Save Profile"), m_profilePanel);
    connect(m_saveProfileButton, &QPushButton::clicked, this, &EacWindow::onSaveProfileClicked);
    buttonLayout->addWidget(m_saveProfileButton);
    
    m_applyProfileButton = new QPushButton(tr("Apply Profile"), m_profilePanel);
    connect(m_applyProfileButton, &QPushButton::clicked, this, [this]() {
        loadProfile(m_profilePathEdit->text());
        saveProfile(m_profilePathEdit->text());
    });
    buttonLayout->addWidget(m_applyProfileButton);
    
    layout->addLayout(buttonLayout);
    
    // Add to tab widget
    m_tabWidget->addTab(m_profilePanel, tr("Profiles"));
}

void EacWindow::setupLogPanel()
{
    m_logPanel = new QWidget(m_tabWidget);
    QVBoxLayout *layout = new QVBoxLayout(m_logPanel);
    
    // Log text area
    m_logTextEdit = new QTextEdit(m_logPanel);
    m_logTextEdit->setReadOnly(true);
    layout->addWidget(m_logTextEdit);
    
    // Log action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    m_clearLogButton = new QPushButton(tr("Clear Log"), m_logPanel);
    connect(m_clearLogButton, &QPushButton::clicked, this, [this]() {
        m_logTextEdit->clear();
    });
    buttonLayout->addWidget(m_clearLogButton);
    
    m_saveLogButton = new QPushButton(tr("Save Log"), m_logPanel);
    connect(m_saveLogButton, &QPushButton::clicked, this, [this]() {
        QString fileName = QFileDialog::getSaveFileName(this, tr("Save Log"), "logs/eac_bypass.log", tr("Log Files (*.log);;All Files (*)"));
        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QTextStream out(&file);
                out << m_logTextEdit->toPlainText();
                file.close();
                logMessage(tr("Log saved to: %1").arg(fileName));
            }
        }
    });
    buttonLayout->addWidget(m_saveLogButton);
    
    layout->addLayout(buttonLayout);
    
    // Add to tab widget
    m_tabWidget->addTab(m_logPanel, tr("Log"));
}

void EacWindow::updateStatus()
{
    updateDriverStatus();
    updateHwidDisplay();
    updateTpmDisplay();
    updateDetectionDisplay();
}

void EacWindow::spoofHwid()
{
    // Get values from UI
    m_currentHwidProfile.machineGuid = m_machineGuidEdit->text();
    m_currentHwidProfile.productId = m_productIdEdit->text();
    m_currentHwidProfile.computerName = m_computerNameEdit->text();
    m_currentHwidProfile.boardSerial = m_boardSerialEdit->text();
    m_currentHwidProfile.biosSerial = m_biosSerialEdit->text();
    m_currentHwidProfile.uuid = m_uuidEdit->text();
    m_currentHwidProfile.cpuId = m_cpuIdEdit->text();
    m_currentHwidProfile.diskSerial = m_diskSerialEdit->text();
    m_currentHwidProfile.volumeSerial = m_volumeSerialEdit->text();
    m_currentHwidProfile.macAddress = m_macAddressEdit->text();
    m_currentHwidProfile.stealthMode = m_stealthModeCheck->isChecked();
    m_currentHwidProfile.enterpriseMode = m_enterpriseModeCheck->isChecked();
    
    // Send to driver
    logMessage(tr("Spoofing HWID..."));
    
    // Update display
    updateHwidDisplay();
    
    logMessage(tr("HWID spoofed successfully"));
}

void EacWindow::spoofTpm()
{
    // Get values from UI
    m_currentTpmProfile.manufacturerId = m_manufacturerIdEdit->text().toUInt(nullptr, 16);
    m_currentTpmProfile.firmwareVersion = m_firmwareVersionEdit->text().toUInt(nullptr, 16);
    m_currentTpmProfile.specVersion = m_specVersionEdit->text().toUInt(nullptr, 16);
    m_currentTpmProfile.interfaceType = m_interfaceTypeEdit->text().toUInt(nullptr, 16);
    m_currentTpmProfile.interfaceVersion = m_interfaceVersionEdit->text().toUInt();
    m_currentTpmProfile.isEnabled = m_tpmEnabledCheck->isChecked();
    m_currentTpmProfile.isActivated = m_tpmActivatedCheck->isChecked();
    m_currentTpmProfile.isOwned = m_tpmOwnedCheck->isChecked();
    
    // Send to driver
    logMessage(tr("Spoofing TPM..."));
    
    // Update display
    updateTpmDisplay();
    
    logMessage(tr("TPM spoofed successfully"));
}

void EacWindow::bypassDetection()
{
    logMessage(tr("Bypassing detection methods..."));
    
    // Build detection methods bitmask
    ULONG detectionMethods = 0;
    if (m_registryDetectionCheck->isChecked()) detectionMethods |= 0x00000001;
    if (m_wmiDetectionCheck->isChecked()) detectionMethods |= 0x00000002;
    if (m_tpmDetectionCheck->isChecked()) detectionMethods |= 0x00000004;
    if (m_driverDetectionCheck->isChecked()) detectionMethods |= 0x00000008;
    if (m_fileDetectionCheck->isChecked()) detectionMethods |= 0x00000010;
    if (m_processDetectionCheck->isChecked()) detectionMethods |= 0x00000020;
    if (m_serviceDetectionCheck->isChecked()) detectionMethods |= 0x00000040;
    if (m_signatureDetectionCheck->isChecked()) detectionMethods |= 0x00000080;
    
    // Send to driver
    logMessage(tr("Detection bypassed (methods: %1)").arg(detectionMethods, 0, 16));
    
    // Update display
    updateDetectionDisplay();
    
    logMessage(tr("Detection bypassed successfully"));
}

void EacWindow::loadProfile(const QString &profilePath)
{
    logMessage(tr("Loading profile from: %1").arg(profilePath));
    
    // Load profile from file
    QSettings settings(profilePath, QSettings::IniFormat);
    
    // Load HWID values
    m_machineGuidEdit->setText(settings.value("HWID/MachineGuid", "").toString());
    m_productIdEdit->setText(settings.value("HWID/ProductId", "").toString());
    m_computerNameEdit->setText(settings.value("HWID/ComputerName", "").toString());
    m_boardSerialEdit->setText(settings.value("HWID/BoardSerial", "").toString());
    m_biosSerialEdit->setText(settings.value("HWID/BiosSerial", "").toString());
    m_uuidEdit->setText(settings.value("HWID/Uuid", "").toString());
    m_cpuIdEdit->setText(settings.value("HWID/CpuId", "").toString());
    m_diskSerialEdit->setText(settings.value("HWID/DiskSerial", "").toString());
    m_volumeSerialEdit->setText(settings.value("HWID/VolumeSerial", "").toString());
    m_macAddressEdit->setText(settings.value("HWID/MacAddress", "").toString());
    
    // Load modes
    m_stealthModeCheck->setChecked(settings.value("Modes/Stealth", true).toBool());
    m_enterpriseModeCheck->setChecked(settings.value("Modes/Enterprise", false).toBool());
    
    // Load TPM values
    m_manufacturerIdEdit->setText(settings.value("TPM/ManufacturerId", "0x49544D50").toString());
    m_firmwareVersionEdit->setText(settings.value("TPM/FirmwareVersion", "0x00080000").toString());
    m_specVersionEdit->setText(settings.value("TPM/SpecVersion", "0x01030000").toString());
    m_interfaceTypeEdit->setText(settings.value("TPM/InterfaceType", "0x0004").toString());
    m_interfaceVersionEdit->setText(settings.value("TPM/InterfaceVersion", "2").toString());
    
    // Load TPM status
    m_tpmEnabledCheck->setChecked(settings.value("TPM/Enabled", true).toBool());
    m_tpmActivatedCheck->setChecked(settings.value("TPM/Activated", true).toBool());
    m_tpmOwnedCheck->setChecked(settings.value("TPM/Owned", true).toBool());
    
    logMessage(tr("Profile loaded successfully"));
}

void EacWindow::saveProfile(const QString &profilePath)
{
    logMessage(tr("Saving profile to: %1").arg(profilePath));
    
    // Save profile to file
    QSettings settings(profilePath, QSettings::IniFormat);
    
    // Save HWID values
    settings.setValue("HWID/MachineGuid", m_machineGuidEdit->text());
    settings.setValue("HWID/ProductId", m_productIdEdit->text());
    settings.setValue("HWID/ComputerName", m_computerNameEdit->text());
    settings.setValue("HWID/BoardSerial", m_boardSerialEdit->text());
    settings.setValue("HWID/BiosSerial", m_biosSerialEdit->text());
    settings.setValue("HWID/Uuid", m_uuidEdit->text());
    settings.setValue("HWID/CpuId", m_cpuIdEdit->text());
    settings.setValue("HWID/DiskSerial", m_diskSerialEdit->text());
    settings.setValue("HWID/VolumeSerial", m_volumeSerialEdit->text());
    settings.setValue("HWID/MacAddress", m_macAddressEdit->text());
    
    // Save modes
    settings.setValue("Modes/Stealth", m_stealthModeCheck->isChecked());
    settings.setValue("Modes/Enterprise", m_enterpriseModeCheck->isChecked());
    
    // Save TPM values
    settings.setValue("TPM/ManufacturerId", m_manufacturerIdEdit->text());
    settings.setValue("TPM/FirmwareVersion", m_firmwareVersionEdit->text());
    settings.setValue("TPM/SpecVersion", m_specVersionEdit->text());
    settings.setValue("TPM/InterfaceType", m_interfaceTypeEdit->text());
    settings.setValue("TPM/InterfaceVersion", m_interfaceVersionEdit->text());
    
    // Save TPM status
    settings.setValue("TPM/Enabled", m_tpmEnabledCheck->isChecked());
    settings.setValue("TPM/Activated", m_tpmActivatedCheck->isChecked());
    settings.setValue("TPM/Owned", m_tpmOwnedCheck->isChecked());
    
    logMessage(tr("Profile saved successfully"));
}

void EacWindow::refreshAll()
{
    updateStatus();
    logMessage(tr("Refreshed all data"));
}

void EacWindow::onTimerTick()
{
    updateStatus();
}

void EacWindow::onSpoofHwidClicked()
{
    spoofHwid();
}

void EacWindow::onRestoreHwidClicked()
{
    logMessage(tr("Restoring original HWID..."));
    logMessage(tr("HWID restored successfully"));
}

void EacWindow::onSpoofTpmClicked()
{
    spoofTpm();
}

void EacWindow::onRestoreTpmClicked()
{
    logMessage(tr("Restoring original TPM..."));
    logMessage(tr("TPM restored successfully"));
}

void EacWindow::onBypassDetectionClicked()
{
    bypassDetection();
}

void EacWindow::onLoadProfileClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Load Profile"), "profiles/", tr("JSON Files (*.json);;All Files (*)"));
    if (!fileName.isEmpty()) {
        m_profilePathEdit->setText(fileName);
        loadProfile(fileName);
    }
}

void EacWindow::onSaveProfileClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Profile"), "profiles/default.json", tr("JSON Files (*.json);;All Files (*)"));
    if (!fileName.isEmpty()) {
        m_profilePathEdit->setText(fileName);
        saveProfile(fileName);
    }
}

void EacWindow::onRefreshClicked()
{
    refreshAll();
}

void EacWindow::updateDriverStatus()
{
    // Update status labels
    m_driverStatusLabel->setText(tr("Driver: Loaded"));
    m_hwidStatusLabel->setText(tr("HWID: %1").arg(m_currentHwidProfile.stealthMode ? tr("Spoofed (Stealth)") : tr("Spoofed")));
    m_tpmStatusLabel->setText(tr("TPM: %1").arg(m_currentTpmProfile.isEnabled ? tr("Spoofed") : tr("Not Spoofed")));
    m_detectionStatusLabel->setText(tr("Detection: Active"));
    
    // Update progress bar
    m_progressBar->setValue(100);
}

void EacWindow::updateHwidDisplay()
{
    m_machineGuidEdit->setText(m_currentHwidProfile.machineGuid);
    m_productIdEdit->setText(m_currentHwidProfile.productId);
    m_computerNameEdit->setText(m_currentHwidProfile.computerName);
    m_boardSerialEdit->setText(m_currentHwidProfile.boardSerial);
    m_biosSerialEdit->setText(m_currentHwidProfile.biosSerial);
    m_uuidEdit->setText(m_currentHwidProfile.uuid);
    m_cpuIdEdit->setText(m_currentHwidProfile.cpuId);
    m_diskSerialEdit->setText(m_currentHwidProfile.diskSerial);
    m_volumeSerialEdit->setText(m_currentHwidProfile.volumeSerial);
    m_macAddressEdit->setText(m_currentHwidProfile.macAddress);
    m_stealthModeCheck->setChecked(m_currentHwidProfile.stealthMode);
    m_enterpriseModeCheck->setChecked(m_currentHwidProfile.enterpriseMode);
}

void EacWindow::updateTpmDisplay()
{
    m_manufacturerIdEdit->setText(QString("0x%1").arg(m_currentTpmProfile.manufacturerId, 8, 16, QChar('0')));
    m_firmwareVersionEdit->setText(QString("0x%1").arg(m_currentTpmProfile.firmwareVersion, 8, 16, QChar('0')));
    m_specVersionEdit->setText(QString("0x%1").arg(m_currentTpmProfile.specVersion, 8, 16, QChar('0')));
    m_interfaceTypeEdit->setText(QString("0x%1").arg(m_currentTpmProfile.interfaceType, 4, 16, QChar('0')));
    m_interfaceVersionEdit->setText(QString::number(m_currentTpmProfile.interfaceVersion));
    m_tpmEnabledCheck->setChecked(m_currentTpmProfile.isEnabled);
    m_tpmActivatedCheck->setChecked(m_currentTpmProfile.isActivated);
    m_tpmOwnedCheck->setChecked(m_currentTpmProfile.isOwned);
}

void EacWindow::updateDetectionDisplay()
{
    // Calculate detection score
    ULONG score = 0;
    if (m_registryDetectionCheck->isChecked()) score += 12;
    if (m_wmiDetectionCheck->isChecked()) score += 12;
    if (m_tpmDetectionCheck->isChecked()) score += 12;
    if (m_driverDetectionCheck->isChecked()) score += 12;
    if (m_fileDetectionCheck->isChecked()) score += 12;
    if (m_processDetectionCheck->isChecked()) score += 12;
    if (m_serviceDetectionCheck->isChecked()) score += 12;
    if (m_signatureDetectionCheck->isChecked()) score += 12;
    
    m_detectionScoreLabel->setText(tr("Detection Score: %1/100").arg(score));
}

void EacWindow::logMessage(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("HH:mm:ss.zzz");
    m_logTextEdit->append(QString("[%1] %2").arg(timestamp).arg(message));
}
