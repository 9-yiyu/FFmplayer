//
// Created by 30746 on 2026/1/23.
//

#include "FFmplayerCameraParamManager.h"
#include "../Log/Log.h"
#include <QRegularExpression>
#include <QDateTime>

FFmplayerCameraParamManager::FFmplayerCameraParamManager(QObject *parent)
        : QObject(parent)
        , m_settings("FFmplayer", "CameraSettings")
        , m_settingsGroup("CameraParams")
{
    initializeDefaultParams();
}

FFmplayerCameraParamManager::~FFmplayerCameraParamManager()
{
    saveAllParams();
}

void FFmplayerCameraParamManager::initializeDefaultParams()
{
    // 初始化时可以设置一些通用的默认参数
    LOG_DEBUG("Initializing camera parameter manager");
}

void FFmplayerCameraParamManager::setCameraParams(const QString& deviceId, const CameraParams& params)
{
    m_deviceParams[deviceId] = params;
    emit paramsChanged(deviceId, params);
    LOG_DEBUG("Camera parameters set for device: {}", deviceId.toStdString());
}

CameraParams FFmplayerCameraParamManager::getCameraParams(const QString& deviceId)
{
    if (m_deviceParams.contains(deviceId)) {
        return m_deviceParams[deviceId];
    }

    // 如果没有找到，则生成默认参数
    CameraParams defaultParams = generateDefaultParamsForDevice(deviceId);
    m_deviceParams[deviceId] = defaultParams;
    return defaultParams;
}

CameraParams FFmplayerCameraParamManager::getDefaultParams(const QString& deviceId)
{
    return generateDefaultParamsForDevice(deviceId);
}

CameraParams FFmplayerCameraParamManager::generateDefaultParamsForDevice(const QString& deviceId)
{
    CameraParams params;
    params.deviceId = deviceId;
    params.deviceName = deviceId;  // 从设备ID中提取友好名称
    params.resolution = QSize(1280, 720);  // 默认1280x720
    params.frameRate = 30;
    params.pixelFormat = "yuv420p";
    params.bitRate = 2000000;
    params.quality = 80;
    params.hardwareAcceleration = true;
    params.bufferSize = 10;
    params.autoAdjust = true;

    // 根据设备ID特征调整默认参数
    if (deviceId.contains("USB")) {
        params.resolution = QSize(1920, 1080);  // USB摄像头通常支持更高分辨率
        params.frameRate = 30;
    } else if (deviceId.contains("webcam")) {
        params.resolution = QSize(640, 480);
        params.frameRate = 15;
    }

    // 从设备ID中解析VID/PID来调整参数
    QRegularExpression vidRegex("vid_([0-9a-fA-F]+)");
    QRegularExpression pidRegex("pid_([0-9a-fA-F]+)");
    QRegularExpressionMatch vidMatch = vidRegex.match(deviceId);
    QRegularExpressionMatch pidMatch = pidRegex.match(deviceId);

    if (vidMatch.hasMatch() && pidMatch.hasMatch()) {
        QString vid = vidMatch.captured(1);
        QString pid = pidMatch.captured(1);
        // 根据厂商ID和产品ID调整默认参数
        LOG_DEBUG("Device VID: {}, PID: {}", vid.toStdString(), pid.toStdString());
    }

    return params;
}

bool FFmplayerCameraParamManager::validateParams(const CameraParams& params)
{
    // 验证参数的有效性
    if (params.resolution.width() <= 0 || params.resolution.height() <= 0) {
        LOG_WARN("Invalid resolution: {}x{}", params.resolution.width(), params.resolution.height());
        return false;
    }

    if (params.frameRate <= 0 || params.frameRate > 120) {
        LOG_WARN("Invalid frame rate: {}", params.frameRate);
        return false;
    }

    if (params.bitRate <= 0) {
        LOG_WARN("Invalid bit rate: {}", params.bitRate);
        return false;
    }

    if (params.quality < 0 || params.quality > 100) {
        LOG_WARN("Invalid quality: {}", params.quality);
        return false;
    }

    return true;
}

void FFmplayerCameraParamManager::saveParams(const QString& deviceId)
{
    if (!m_deviceParams.contains(deviceId)) {
        LOG_WARN("No parameters to save for device: {}", deviceId.toStdString());
        return;
    }

    m_settings.beginGroup(m_settingsGroup);
    m_settings.beginGroup(deviceId);

    const CameraParams& params = m_deviceParams[deviceId];
    m_settings.setValue("resolution_width", params.resolution.width());
    m_settings.setValue("resolution_height", params.resolution.height());
    m_settings.setValue("frame_rate", params.frameRate);
    m_settings.setValue("pixel_format", params.pixelFormat);
    m_settings.setValue("bit_rate", params.bitRate);
    m_settings.setValue("quality", params.quality);
    m_settings.setValue("hardware_acceleration", params.hardwareAcceleration);
    m_settings.setValue("buffer_size", params.bufferSize);
    m_settings.setValue("auto_adjust", params.autoAdjust);

    m_settings.endGroup(); // deviceId
    m_settings.endGroup(); // m_settingsGroup

    emit paramsSaved(deviceId);
    LOG_INFO("Parameters saved for device: {}", deviceId.toStdString());
}

void FFmplayerCameraParamManager::loadParams(const QString& deviceId)
{
    m_settings.beginGroup(m_settingsGroup);
    m_settings.beginGroup(deviceId);

    CameraParams params;
    params.deviceId = deviceId;
    params.deviceName = deviceId;
    params.resolution = QSize(
            m_settings.value("resolution_width", 1280).toInt(),
            m_settings.value("resolution_height", 720).toInt()
    );
    params.frameRate = m_settings.value("frame_rate", 30).toInt();
    params.pixelFormat = m_settings.value("pixel_format", "yuv420p").toString();
    params.bitRate = m_settings.value("bit_rate", 2000000).toInt();
    params.quality = m_settings.value("quality", 80).toInt();
    params.hardwareAcceleration = m_settings.value("hardware_acceleration", true).toBool();
    params.bufferSize = m_settings.value("buffer_size", 10).toInt();
    params.autoAdjust = m_settings.value("auto_adjust", true).toBool();

    m_settings.endGroup(); // deviceId
    m_settings.endGroup(); // m_settingsGroup

    // 验证加载的参数
    if (validateParams(params)) {
        m_deviceParams[deviceId] = params;
        emit paramsLoaded(deviceId, params);
        LOG_INFO("Parameters loaded for device: {}", deviceId.toStdString());
    } else {
        LOG_WARN("Loaded invalid parameters for device: {}, using defaults", deviceId.toStdString());
        params = generateDefaultParamsForDevice(deviceId);
        m_deviceParams[deviceId] = params;
        emit paramsLoaded(deviceId, params);
    }
}

void FFmplayerCameraParamManager::saveAllParams()
{
    for (const QString& deviceId : m_deviceParams.keys()) {
        saveParams(deviceId);
    }
    LOG_DEBUG("All camera parameters saved");
}

void FFmplayerCameraParamManager::loadAllParams()
{
    m_settings.beginGroup(m_settingsGroup);
    QStringList deviceIds = m_settings.childGroups();
    m_settings.endGroup();

    for (const QString& deviceId : deviceIds) {
        loadParams(deviceId);
    }
    LOG_DEBUG("All camera parameters loaded, {} devices configured", deviceIds.size());
}

void FFmplayerCameraParamManager::resetToDefault(const QString& deviceId)
{
    CameraParams defaultParams = generateDefaultParamsForDevice(deviceId);
    m_deviceParams[deviceId] = defaultParams;
    emit paramsChanged(deviceId, defaultParams);
    LOG_INFO("Parameters reset to default for device: {}", deviceId.toStdString());
}

QStringList FFmplayerCameraParamManager::getKnownDevices() const
{
    return m_deviceParams.keys();
}

void FFmplayerCameraParamManager::removeDeviceParams(const QString& deviceId)
{
    if (m_deviceParams.remove(deviceId) > 0) {
        // 从设置中也删除
        m_settings.beginGroup(m_settingsGroup);
        m_settings.remove(deviceId);
        m_settings.endGroup();
        LOG_INFO("Parameters removed for device: {}", deviceId.toStdString());
    }
}

QString FFmplayerCameraParamManager::getSettingsKey(const QString& deviceId) const
{
    return m_settingsGroup + "/" + deviceId;
}