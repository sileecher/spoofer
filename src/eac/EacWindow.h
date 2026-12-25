#pragma once
#include <QMainWindow>
#include <QTabWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>
#include <QProgressBar>
#include <QTextEdit>
#include <QTimer>

// EAC Bypass UI Window

class EacWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit EacWindow(QWidget *parent = nullptr);
    ~EacWindow();

    // Update status from driver
    void updateStatus();

    // Trigger HWID spoof
    void spoofHwid();

    // Trigger TPM spoof
    void spoofTpm();

    // Trigger detection bypass
    void bypassDetection();

    // Load profile
    void loadProfile(const QString &profilePath);

    // Save profile
    void saveProfile(const QString &profilePath);

    // Refresh all data
    void refreshAll();

private slots:
    // Timer tick for auto-refresh
    void onTimerTick();

    // Button handlers
    void onSpoofHwidClicked();
    void onRestoreHwidClicked();
    void onSpoofTpmClicked();
    void onRestoreTpmClicked();
    void onBypassDetectionClicked();
    void onLoadProfileClicked();
    void onSaveProfileClicked();
    void onRefreshClicked();

private:
    // UI setup
    void setupUi();

    // Status panel
    void setupStatusPanel();

    // HWID panel
    void setupHwidPanel();

    // TPM panel
    void setupTpmPanel();

    // Detection panel
    void setupDetectionPanel();

    // Profile panel
    void setupProfilePanel();

    // Log panel
    void setupLogPanel();

    // Update driver status
    void updateDriverStatus();

    // Update HWID display
    void updateHwidDisplay();

    // Update TPM display
    void updateTpmDisplay();

    // Update detection display
    void updateDetectionDisplay();

    // Log message
    void logMessage(const QString &message);

    // Driver handle
    void *m_driverHandle;

    // Timer for auto-refresh
    QTimer *m_refreshTimer;

    // Main tab widget
    QTabWidget *m_tabWidget;

    // Status panel widgets
    QWidget *m_statusPanel;
    QLabel *m_driverStatusLabel;
    QLabel *m_hwidStatusLabel;
    QLabel *m_tpmStatusLabel;
    QLabel *m_detectionStatusLabel;
    QProgressBar *m_progressBar;

    // HWID panel widgets
    QWidget *m_hwidPanel;
    QLineEdit *m_machineGuidEdit;
    QLineEdit *m_productIdEdit;
    QLineEdit *m_computerNameEdit;
    QLineEdit *m_boardSerialEdit;
    QLineEdit *m_biosSerialEdit;
    QLineEdit *m_uuidEdit;
    QLineEdit *m_cpuIdEdit;
    QLineEdit *m_diskSerialEdit;
    QLineEdit *m_volumeSerialEdit;
    QLineEdit *m_macAddressEdit;
    QCheckBox *m_stealthModeCheck;
    QCheckBox *m_enterpriseModeCheck;

    // TPM panel widgets
    QWidget *m_tpmPanel;
    QLineEdit *m_manufacturerIdEdit;
    QLineEdit *m_firmwareVersionEdit;
    QLineEdit *m_specVersionEdit;
    QLineEdit *m_interfaceTypeEdit;
    QLineEdit *m_interfaceVersionEdit;
    QCheckBox *m_tpmEnabledCheck;
    QCheckBox *m_tpmActivatedCheck;
    QCheckBox *m_tpmOwnedCheck;

    // Detection panel widgets
    QWidget *m_detectionPanel;
    QCheckBox *m_registryDetectionCheck;
    QCheckBox *m_wmiDetectionCheck;
    QCheckBox *m_tpmDetectionCheck;
    QCheckBox *m_driverDetectionCheck;
    QCheckBox *m_fileDetectionCheck;
    QCheckBox *m_processDetectionCheck;
    QCheckBox *m_serviceDetectionCheck;
    QCheckBox *m_signatureDetectionCheck;
    QLabel *m_detectionScoreLabel;

    // Profile panel widgets
    QWidget *m_profilePanel;
    QLineEdit *m_profilePathEdit;
    QLineEdit *m_profileNameEdit;
    QComboBox *m_profileTypeCombo;
    QPushButton *m_loadProfileButton;
    QPushButton *m_saveProfileButton;
    QPushButton *m_applyProfileButton;

    // Log panel widgets
    QWidget *m_logPanel;
    QTextEdit *m_logTextEdit;
    QPushButton *m_clearLogButton;
    QPushButton *m_saveLogButton;

    // Current status
    struct DriverStatus {
        bool hwidBypassActive;
        bool tpmBypassActive;
        bool driverLoaded;
        bool servicesRunning;
        ULONG detectionMethods;
        QString lastError;
        quint64 timestamp;
    } m_currentStatus;

    // Current HWID profile
    struct HwidProfile {
        QString machineGuid;
        QString productId;
        QString computerName;
        QString boardSerial;
        QString biosSerial;
        QString uuid;
        QString cpuId;
        QString diskSerial;
        QString volumeSerial;
        QString macAddress;
        bool stealthMode;
        bool enterpriseMode;
    } m_currentHwidProfile;

    // Current TPM profile
    struct TpmProfile {
        ULONG manufacturerId;
        ULONG firmwareVersion;
        ULONG specVersion;
        ULONG interfaceType;
        ULONG interfaceVersion;
        bool isEnabled;
        bool isActivated;
        bool isOwned;
        QString manufacturerString;
        QString firmwareString;
    } m_currentTpmProfile;

    // Current detection config
    struct DetectionConfig {
        bool registryDetection;
        bool wmiDetection;
        bool tpmDetection;
        bool driverDetection;
        bool fileDetection;
        bool processDetection;
        bool serviceDetection;
        bool signatureDetection;
        ULONG detectionThreshold;
        ULONG bypassDelayMs;
    } m_currentDetectionConfig;
};
