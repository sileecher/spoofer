#pragma once
#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>
#include <QDir>
#include <QStandardPaths>

// EAC Bypass Configuration System

// Profile types
enum class ProfileType {
    Stealth,
    Gaming,
    Enterprise,
    Custom
};

// HWID configuration
struct HwidConfig {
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
    bool stealthMode = false;
    bool enterpriseMode = false;
    QString profileName;
    QString profileType;
    QDateTime created;
    QDateTime modified;
};

// TPM configuration
struct TpmConfig {
    ULONG manufacturerId = 0x49544D50;  // Intel
    ULONG firmwareVersion = 0x00080000;
    ULONG specVersion = 0x01030000;
    ULONG interfaceType = 0x0004;  // MMIO
    ULONG interfaceVersion = 2;
    bool isEnabled = true;
    bool isActivated = true;
    bool isOwned = true;
    QString manufacturerString = "Intel";
    QString firmwareString = "8.0";
};

// Detection configuration
struct DetectionConfig {
    bool registryDetection = true;
    bool wmiDetection = true;
    bool tpmDetection = true;
    bool driverDetection = true;
    bool fileDetection = true;
    bool processDetection = true;
    bool serviceDetection = true;
    bool signatureDetection = true;
    ULONG detectionThreshold = 50;
    ULONG bypassDelayMs = 100;
};

// Main configuration
struct EacConfig {
    HwidConfig hwid;
    TpmConfig tpm;
    DetectionConfig detection;
    QString driverPath;
    QString logPath;
    bool autoStart = false;
    bool autoSpoof = false;
    bool autoBypass = false;
};

// Configuration manager class
class EacConfigManager
{
public:
    EacConfigManager();
    ~EacConfigManager();
    
    // Load configuration from file
    bool loadConfig(const QString &filePath);
    
    // Save configuration to file
    bool saveConfig(const QString &filePath);
    
    // Load default configuration
    void loadDefaultConfig();
    
    // Get current configuration
    EacConfig getConfig() const { return m_config; }
    
    // Set current configuration
    void setConfig(const EacConfig &config) { m_config = config; }
    
    // Create new profile
    bool createProfile(const QString &profileName, ProfileType type);
    
    // Load profile by type
    bool loadProfile(ProfileType type);
    
    // Save current config as profile
    bool saveProfile(const QString &profileName, ProfileType type);
    
    // Get available profiles
    QStringList getProfiles() const;
    
    // Get profile path
    QString getProfilePath(const QString &profileName) const;
    
    // Generate random HWID values
    static QString generateMachineGuid();
    static QString generateProductId();
    static QString generateComputerName();
    static QString generateSerialNumber(int length = 16);
    static QString generateMacAddress();
    static QString generateUuid();

private:
    // Load HWID config from JSON
    void loadHwidConfig(const QJsonObject &obj);
    
    // Load TPM config from JSON
    void loadTpmConfig(const QJsonObject &obj);
    
    // Load detection config from JSON
    void loadDetectionConfig(const QJsonObject &obj);
    
    // Save HWID config to JSON
    QJsonObject saveHwidConfig() const;
    
    // Save TPM config to JSON
    QJsonObject saveTpmConfig() const;
    
    // Save detection config to JSON
    QJsonObject saveDetectionConfig() const;
    
    // Current configuration
    EacConfig m_config;
    
    // Profile directory
    QString m_profileDir;
};

// Helper functions
namespace EacConfigHelper {
    
    // Generate random string
    QString generateRandomString(int length, bool uppercaseOnly = false);
    
    // Generate random GUID
    QString generateRandomGuid();
    
    // Generate random serial number
    QString generateRandomSerial(int length = 16);
    
    // Generate random MAC address
    QString generateRandomMac();
    
    // Generate random UUID
    QString generateRandomUuid();
    
    // Convert profile type to string
    QString profileTypeToString(ProfileType type);
    
    // Convert string to profile type
    ProfileType stringToProfileType(const QString &str);
    
    // Get default config for profile type
    EacConfig getDefaultConfig(ProfileType type);
    
} // namespace EacConfigHelper
