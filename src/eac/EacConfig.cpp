#include "EacConfig.h"
#include <QRandomGenerator>
#include <QSettings>
#include <QDateTime>

// Profile directory
const QString PROFILE_DIR = "profiles";

EacConfigManager::EacConfigManager()
{
    // Initialize profile directory
    m_profileDir = QDir::homePath() + "/" + PROFILE_DIR;
    QDir().mkpath(m_profileDir);
    
    // Load default configuration
    loadDefaultConfig();
}

EacConfigManager::~EacConfigManager()
{
}

bool EacConfigManager::loadConfig(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        return false;
    }
    
    QJsonObject rootObj = doc.object();
    
    // Load configurations
    loadHwidConfig(rootObj["hwid"].toObject());
    loadTpmConfig(rootObj["tpm"].toObject());
    loadDetectionConfig(rootObj["detection"].toObject());
    
    // Load global settings
    m_config.driverPath = rootObj["driverPath"].toString();
    m_config.logPath = rootObj["logPath"].toString();
    m_config.autoStart = rootObj["autoStart"].toBool(false);
    m_config.autoSpoof = rootObj["autoSpoof"].toBool(false);
    m_config.autoBypass = rootObj["autoBypass"].toBool(false);
    
    return true;
}

bool EacConfigManager::saveConfig(const QString &filePath)
{
    QJsonObject rootObj;
    
    // Save configurations
    rootObj["hwid"] = saveHwidConfig();
    rootObj["tpm"] = saveTpmConfig();
    rootObj["detection"] = saveDetectionConfig();
    
    // Save global settings
    rootObj["driverPath"] = m_config.driverPath;
    rootObj["logPath"] = m_config.logPath;
    rootObj["autoStart"] = m_config.autoStart;
    rootObj["autoSpoof"] = m_config.autoSpoof;
    rootObj["autoBypass"] = m_config.autoBypass;
    
    // Write to file
    QJsonDocument doc(rootObj);
    QFile file(filePath);
    
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    
    return true;
}

void EacConfigManager::loadDefaultConfig()
{
    // Default HWID configuration
    m_config.hwid.machineGuid = EacConfigHelper::generateRandomGuid();
    m_config.hwid.productId = EacConfigHelper::generateRandomString(26);
    m_config.hwid.computerName = "DESKTOP-" + EacConfigHelper::generateRandomString(8, true);
    m_config.hwid.boardSerial = EacConfigHelper::generateRandomSerial(12);
    m_config.hwid.biosSerial = EacConfigHelper::generateRandomSerial(14);
    m_config.hwid.uuid = EacConfigHelper::generateRandomUuid();
    m_config.hwid.cpuId = EacConfigHelper::generateRandomString(16, true);
    m_config.hwid.diskSerial = EacConfigHelper::generateRandomSerial(16);
    m_config.hwid.volumeSerial = EacConfigHelper::generateRandomSerial(8);
    m_config.hwid.macAddress = EacConfigHelper::generateRandomMac();
    m_config.hwid.stealthMode = true;
    m_config.hwid.enterpriseMode = false;
    m_config.hwid.profileName = "Default Profile";
    m_config.hwid.profileType = "Stealth";
    m_config.hwid.created = QDateTime::currentDateTime();
    m_config.hwid.modified = QDateTime::currentDateTime();
    
    // Default TPM configuration
    m_config.tpm.manufacturerId = 0x49544D50;  // Intel
    m_config.tpm.firmwareVersion = 0x00080000;
    m_config.tpm.specVersion = 0x01030000;
    m_config.tpm.interfaceType = 0x0004;  // MMIO
    m_config.tpm.interfaceVersion = 2;
    m_config.tpm.isEnabled = true;
    m_config.tpm.isActivated = true;
    m_config.tpm.isOwned = true;
    m_config.tpm.manufacturerString = "Intel";
    m_config.tpm.firmwareString = "8.0";
    
    // Default detection configuration
    m_config.detection.registryDetection = true;
    m_config.detection.wmiDetection = true;
    m_config.detection.tpmDetection = true;
    m_config.detection.driverDetection = true;
    m_config.detection.fileDetection = true;
    m_config.detection.processDetection = true;
    m_config.detection.serviceDetection = true;
    m_config.detection.signatureDetection = true;
    m_config.detection.detectionThreshold = 50;
    m_config.detection.bypassDelayMs = 100;
    
    // Default paths
    m_config.driverPath = "C:\\Windows\\System32\\drivers\\EacHooker.sys";
    m_config.logPath = QDir::homePath() + "/logs/eac_bypass.log";
    m_config.autoStart = true;
    m_config.autoSpoof = true;
    m_config.autoBypass = true;
}

void EacConfigManager::loadHwidConfig(const QJsonObject &obj)
{
    m_config.hwid.machineGuid = obj["machineGuid"].toString(EacConfigHelper::generateRandomGuid());
    m_config.hwid.productId = obj["productId"].toString(EacConfigHelper::generateRandomString(26));
    m_config.hwid.computerName = obj["computerName"].toString("DESKTOP-" + EacConfigHelper::generateRandomString(8, true));
    m_config.hwid.boardSerial = obj["boardSerial"].toString(EacConfigHelper::generateRandomSerial(12));
    m_config.hwid.biosSerial = obj["biosSerial"].toString(EacConfigHelper::generateRandomSerial(14));
    m_config.hwid.uuid = obj["uuid"].toString(EacConfigHelper::generateRandomUuid());
    m_config.hwid.cpuId = obj["cpuId"].toString(EacConfigHelper::generateRandomString(16, true));
    m_config.hwid.diskSerial = obj["diskSerial"].toString(EacConfigHelper::generateRandomSerial(16));
    m_config.hwid.volumeSerial = obj["volumeSerial"].toString(EacConfigHelper::generateRandomSerial(8));
    m_config.hwid.macAddress = obj["macAddress"].toString(EacConfigHelper::generateRandomMac());
    m_config.hwid.stealthMode = obj["stealthMode"].toBool(true);
    m_config.hwid.enterpriseMode = obj["enterpriseMode"].toBool(false);
    m_config.hwid.profileName = obj["profileName"].toString("Default Profile");
    m_config.hwid.profileType = obj["profileType"].toString("Stealth");
    m_config.hwid.created = QDateTime::fromString(obj["created"].toString(), Qt::ISODate);
    m_config.hwid.modified = QDateTime::fromString(obj["modified"].toString(), Qt::ISODate);
}

void EacConfigManager::loadTpmConfig(const QJsonObject &obj)
{
    m_config.tpm.manufacturerId = obj["manufacturerId"].toVariant().toUInt();
    m_config.tpm.firmwareVersion = obj["firmwareVersion"].toVariant().toUInt();
    m_config.tpm.specVersion = obj["specVersion"].toVariant().toUInt();
    m_config.tpm.interfaceType = obj["interfaceType"].toVariant().toUInt();
    m_config.tpm.interfaceVersion = obj["interfaceVersion"].toUInt();
    m_config.tpm.isEnabled = obj["isEnabled"].toBool(true);
    m_config.tpm.isActivated = obj["isActivated"].toBool(true);
    m_config.tpm.isOwned = obj["isOwned"].toBool(true);
    m_config.tpm.manufacturerString = obj["manufacturerString"].toString("Intel");
    m_config.tpm.firmwareString = obj["firmwareString"].toString("8.0");
}

void EacConfigManager::loadDetectionConfig(const QJsonObject &obj)
{
    m_config.detection.registryDetection = obj["registryDetection"].toBool(true);
    m_config.detection.wmiDetection = obj["wmiDetection"].toBool(true);
    m_config.detection.tpmDetection = obj["tpmDetection"].toBool(true);
    m_config.detection.driverDetection = obj["driverDetection"].toBool(true);
    m_config.detection.fileDetection = obj["fileDetection"].toBool(true);
    m_config.detection.processDetection = obj["processDetection"].toBool(true);
    m_config.detection.serviceDetection = obj["serviceDetection"].toBool(true);
    m_config.detection.signatureDetection = obj["signatureDetection"].toBool(true);
    m_config.detection.detectionThreshold = obj["detectionThreshold"].toUInt(50);
    m_config.detection.bypassDelayMs = obj["bypassDelayMs"].toUInt(100);
}

QJsonObject EacConfigManager::saveHwidConfig() const
{
    QJsonObject obj;
    obj["machineGuid"] = m_config.hwid.machineGuid;
    obj["productId"] = m_config.hwid.productId;
    obj["computerName"] = m_config.hwid.computerName;
    obj["boardSerial"] = m_config.hwid.boardSerial;
    obj["biosSerial"] = m_config.hwid.biosSerial;
    obj["uuid"] = m_config.hwid.uuid;
    obj["cpuId"] = m_config.hwid.cpuId;
    obj["diskSerial"] = m_config.hwid.diskSerial;
    obj["volumeSerial"] = m_config.hwid.volumeSerial;
    obj["macAddress"] = m_config.hwid.macAddress;
    obj["stealthMode"] = m_config.hwid.stealthMode;
    obj["enterpriseMode"] = m_config.hwid.enterpriseMode;
    obj["profileName"] = m_config.hwid.profileName;
    obj["profileType"] = m_config.hwid.profileType;
    obj["created"] = m_config.hwid.created.toString(Qt::ISODate);
    obj["modified"] = m_config.hwid.modified.toString(Qt::ISODate);
    return obj;
}

QJsonObject EacConfigManager::saveTpmConfig() const
{
    QJsonObject obj;
    obj["manufacturerId"] = m_config.tpm.manufacturerId;
    obj["firmwareVersion"] = m_config.tpm.firmwareVersion;
    obj["specVersion"] = m_config.tpm.specVersion;
    obj["interfaceType"] = m_config.tpm.interfaceType;
    obj["interfaceVersion"] = m_config.tpm.interfaceVersion;
    obj["isEnabled"] = m_config.tpm.isEnabled;
    obj["isActivated"] = m_config.tpm.isActivated;
    obj["isOwned"] = m_config.tpm.isOwned;
    obj["manufacturerString"] = m_config.tpm.manufacturerString;
    obj["firmwareString"] = m_config.tpm.firmwareString;
    return obj;
}

QJsonObject EacConfigManager::saveDetectionConfig() const
{
    QJsonObject obj;
    obj["registryDetection"] = m_config.detection.registryDetection;
    obj["wmiDetection"] = m_config.detection.wmiDetection;
    obj["tpmDetection"] = m_config.detection.tpmDetection;
    obj["driverDetection"] = m_config.detection.driverDetection;
    obj["fileDetection"] = m_config.detection.fileDetection;
    obj["processDetection"] = m_config.detection.processDetection;
    obj["serviceDetection"] = m_config.detection.serviceDetection;
    obj["signatureDetection"] = m_config.detection.signatureDetection;
    obj["detectionThreshold"] = m_config.detection.detectionThreshold;
    obj["bypassDelayMs"] = m_config.detection.bypassDelayMs;
    return obj;
}

bool EacConfigManager::createProfile(const QString &profileName, ProfileType type)
{
    QString filePath = getProfilePath(profileName);
    
    // Load default config for type
    loadProfile(type);
    
    // Update profile name and type
    m_config.hwid.profileName = profileName;
    m_config.hwid.profileType = EacConfigHelper::profileTypeToString(type);
    m_config.hwid.modified = QDateTime::currentDateTime();
    
    // Save profile
    return saveConfig(filePath);
}

bool EacConfigManager::loadProfile(ProfileType type)
{
    // Get default config for type
    EacConfig config = EacConfigHelper::getDefaultConfig(type);
    m_config = config;
    return true;
}

bool EacConfigManager::saveProfile(const QString &profileName, ProfileType type)
{
    QString filePath = getProfilePath(profileName);
    
    // Update profile info
    m_config.hwid.profileName = profileName;
    m_config.hwid.profileType = EacConfigHelper::profileTypeToString(type);
    m_config.hwid.modified = QDateTime::currentDateTime();
    
    // Save config
    return saveConfig(filePath);
}

QStringList EacConfigManager::getProfiles() const
{
    QStringList profiles;
    QDir dir(m_profileDir);
    dir.setNameFilters(QStringList() << "*.json");
    dir.setSorting(QDir::Name);
    
    for (const QFileInfo &info : dir.entryInfoList()) {
        profiles.append(info.baseName());
    }
    
    return profiles;
}

QString EacConfigManager::getProfilePath(const QString &profileName) const
{
    return m_profileDir + "/" + profileName + ".json";
}

// Helper functions

QString EacConfigHelper::generateRandomString(int length, bool uppercaseOnly)
{
    QString chars = uppercaseOnly
        ? "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        : "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    
    QString result;
    for (int i = 0; i < length; ++i) {
        int index = QRandomGenerator::global()->bounded(chars.length());
        result.append(chars[index]);
    }
    return result;
}

QString EacConfigHelper::generateRandomGuid()
{
    QString guid = "{";
    for (int i = 0; i < 8; ++i) guid.append(QChar::fromLatin1("0123456789ABCDEF"[QRandomGenerator::global()->bounded(16)]));
    guid.append("-");
    for (int i = 0; i < 4; ++i) guid.append(QChar::fromLatin1("0123456789ABCDEF"[QRandomGenerator::global()->bounded(16)]));
    guid.append("-4");
    for (int i = 0; i < 3; ++i) guid.append(QChar::fromLatin1("0123456789ABCDEF"[QRandomGenerator::global()->bounded(16)]));
    guid.append("-");
    guid.append(QChar::fromLatin1("89AB")[QRandomGenerator::global()->bounded(2)]);
    for (int i = 0; i < 3; ++i) guid.append(QChar::fromLatin1("0123456789ABCDEF"[QRandomGenerator::global()->bounded(16)]));
    guid.append("-");
    for (int i = 0; i < 12; ++i) guid.append(QChar::fromLatin1("0123456789ABCDEF"[QRandomGenerator::global()->bounded(16)]));
    guid.append("}");
    return guid;
}

QString EacConfigHelper::generateRandomSerial(int length)
{
    QString result;
    for (int i = 0; i < length; ++i) {
        result.append(QChar::fromLatin1("0123456789ABCDEF"[QRandomGenerator::global()->bounded(16)]));
    }
    return result;
}

QString EacConfigHelper::generateRandomMac()
{
    QString mac;
    for (int i = 0; i < 6; ++i) {
        if (i > 0) mac.append(":");
        int val = QRandomGenerator::global()->bounded(256);
        mac.append(QString::number(val, 16).toUpper().rightJustified(2, '0'));
    }
    return mac;
}

QString EacConfigHelper::generateRandomUuid()
{
    return generateRandomGuid();
}

QString EacConfigHelper::profileTypeToString(ProfileType type)
{
    switch (type) {
    case ProfileType::Stealth: return "Stealth";
    case ProfileType::Gaming: return "Gaming";
    case ProfileType::Enterprise: return "Enterprise";
    case ProfileType::Custom: return "Custom";
    default: return "Unknown";
    }
}

ProfileType EacConfigHelper::stringToProfileType(const QString &str)
{
    if (str == "Stealth") return ProfileType::Stealth;
    if (str == "Gaming") return ProfileType::Gaming;
    if (str == "Enterprise") return ProfileType::Enterprise;
    if (str == "Custom") return ProfileType::Custom;
    return ProfileType::Custom;
}

EacConfig EacConfigHelper::getDefaultConfig(ProfileType type)
{
    EacConfig config;
    
    // Generate random base values
    QString baseGuid = generateRandomGuid();
    QString baseSerial = generateRandomSerial(16);
    
    switch (type) {
    case ProfileType::Stealth:
        config.hwid.stealthMode = true;
        config.hwid.enterpriseMode = false;
        config.hwid.profileName = "Stealth Profile";
        config.hwid.profileType = "Stealth";
        config.hwid.machineGuid = baseGuid;
        config.hwid.computerName = "DESKTOP-STEALTH-" + generateRandomString(4, true);
        config.hwid.boardSerial = "BST-" + baseSerial.left(8);
        config.hwid.biosSerial = "BSN-" + baseSerial.right(8);
        config.detection.registryDetection = true;
        config.detection.wmiDetection = true;
        config.detection.tpmDetection = true;
        config.detection.driverDetection = true;
        config.detection.fileDetection = true;
        config.detection.processDetection = true;
        config.detection.serviceDetection = true;
        config.detection.signatureDetection = true;
        break;
        
    case ProfileType::Gaming:
        config.hwid.stealthMode = false;
        config.hwid.enterpriseMode = false;
        config.hwid.profileName = "Gaming Profile";
        config.hwid.profileType = "Gaming";
        config.hwid.machineGuid = baseGuid;
        config.hwid.computerName = "GAME-PC-" + generateRandomString(6, true);
        config.hwid.boardSerial = "GBS-" + baseSerial;
        config.hwid.biosSerial = "GBI-" + baseSerial;
        config.detection.registryDetection = true;
        config.detection.wmiDetection = true;
        config.detection.tpmDetection = true;
        config.detection.driverDetection = true;
        config.detection.fileDetection = false;
        config.detection.processDetection = true;
        config.detection.serviceDetection = true;
        config.detection.signatureDetection = false;
        break;
        
    case ProfileType::Enterprise:
        config.hwid.stealthMode = false;
        config.hwid.enterpriseMode = true;
        config.hwid.profileName = "Enterprise Profile";
        config.hwid.profileType = "Enterprise";
        config.hwid.machineGuid = baseGuid;
        config.hwid.computerName = "ENT-PC-" + QString::number(QRandomGenerator::global()->bounded(1000));
        config.hwid.boardSerial = "ENT-BS-" + baseSerial;
        config.hwid.biosSerial = "ENT-BI-" + baseSerial;
        config.detection.registryDetection = true;
        config.detection.wmiDetection = true;
        config.detection.tpmDetection = true;
        config.detection.driverDetection = true;
        config.detection.fileDetection = true;
        config.detection.processDetection = true;
        config.detection.serviceDetection = true;
        config.detection.signatureDetection = true;
        break;
        
    case ProfileType::Custom:
        config.hwid.stealthMode = true;
        config.hwid.enterpriseMode = true;
        config.hwid.profileName = "Custom Profile";
        config.hwid.profileType = "Custom";
        config.hwid.machineGuid = baseGuid;
        config.hwid.computerName = "CUSTOM-PC-" + generateRandomString(6, true);
        config.hwid.boardSerial = "CST-BS-" + baseSerial;
        config.hwid.biosSerial = "CST-BI-" + baseSerial;
        config.detection.registryDetection = true;
        config.detection.wmiDetection = true;
        config.detection.tpmDetection = true;
        config.detection.driverDetection = true;
        config.detection.fileDetection = true;
        config.detection.processDetection = true;
        config.detection.serviceDetection = true;
        config.detection.signatureDetection = true;
        break;
    }
    
    // Set default TPM config
    config.tpm.manufacturerId = 0x49544D50;  // Intel
    config.tpm.firmwareVersion = 0x00080000;
    config.tpm.specVersion = 0x01030000;
    config.tpm.interfaceType = 0x0004;
    config.tpm.interfaceVersion = 2;
    config.tpm.isEnabled = true;
    config.tpm.isActivated = true;
    config.tpm.isOwned = true;
    config.tpm.manufacturerString = "Intel";
    config.tpm.firmwareString = "8.0";
    
    // Set default detection config
    config.detection.detectionThreshold = 50;
    config.detection.bypassDelayMs = 100;
    
    return config;
}
