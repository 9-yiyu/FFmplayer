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
        LOG_WARNING("Invalid resolution: {}x{}", params.resolution.width(), params.resolution.height());
        return false;
    }

    if (params.frameRate <= 0 || params.frameRate > 120) {
        LOG_WARNING("Invalid frame rate: {}", params.frameRate);
        return false;
    }

    if (params.bitRate <= 0) {
        LOG_WARNING("Invalid bit rate: {}", params.bitRate);
        return false;
    }

    if (params.quality < 0 || params.quality > 100) {
        LOG_WARNING("Invalid quality: {}", params.quality);
        return false;
    }

    return true;
}

void FFmplayerCameraParamManager::saveParams(const QString& deviceId)
{
    if (!m_deviceParams.contains(deviceId)) {
        LOG_WARNING("No parameters to save for device: {}", deviceId.toStdString());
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
        LOG_WARNING("Loaded invalid parameters for device: {}, using defaults", deviceId.toStdString());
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



CameraParams FFmplayerCameraParamManager::parseAndProcessCameraStartParams(const CameraConfig &logParams) {
    // 创建 CameraParams 对象
    CameraParams params;

    // 从 CameraConfig 复制基本参数
    params.deviceId = logParams.cameraId;
    params.deviceName = logParams.deviceName.isEmpty() ? logParams.cameraId : logParams.deviceName;
    params.frameRate = logParams.frameRate;
    params.pixelFormat = logParams.pixelFormat;

    // 解析分辨率字符串 (例如 "640x480")
    if (!logParams.resolution.isEmpty()) {
        QStringList resParts = logParams.resolution.split('x');
        if (resParts.size() == 2) {
            params.resolution = QSize(resParts[0].toInt(), resParts[1].toInt());
        } else {
            // 如果分辨率格式不正确，使用默认值
            params.resolution = QSize(640, 480);
            LOG_WARNING("Invalid resolution format: {}, using default 640x480", logParams.resolution.toStdString());
        }
    } else {
        params.resolution = QSize(640, 480);
    }

    // 设置其他默认参数
    params.bitRate = 2000000;
    params.quality = 80;
    params.hardwareAcceleration = true;
    params.bufferSize = 10;
    params.autoAdjust = true;

    // 验证参数
    if (validateParams(params) && logParams.isActive) {
        // 存储参数
        setCameraParams(logParams.cameraId, params);
        LOG_DEBUG("Valid parameters stored for device: {}", logParams.cameraId.toStdString());
    } else if (!logParams.isActive) {
        LOG_WARNING("Camera is not active, using generated defaults for device: {}", logParams.cameraId.toStdString());
        params = generateDefaultParamsForDevice(logParams.cameraId);
    } else {
        LOG_WARNING("Invalid parameters detected, using generated defaults for device: {}", logParams.cameraId.toStdString());
        params = generateDefaultParamsForDevice(logParams.cameraId);
    }

    return params;
}

QMap<QString, QVariant> FFmplayerCameraParamManager::convertParamsToFFmpegFormat(const CameraParams &params) {
    QMap<QString, QVariant> ffmpegParams;

    // 输入设备参数
    ffmpegParams.insert("video_size", QString("%1x%2").arg(params.resolution.width()).arg(params.resolution.height()));
    ffmpegParams.insert("framerate", params.frameRate);
    ffmpegParams.insert("pixel_format", params.pixelFormat);
    ffmpegParams.insert("input_format", params.pixelFormat);  // 直接使用像素格式作为输入格式

    // 编码参数
    ffmpegParams.insert("bit_rate", params.bitRate);
    ffmpegParams.insert("qscale", params.quality / 10);  // 质量映射到量化参数
    ffmpegParams.insert("preset", "medium");  // 编码预设

    // 硬件加速参数
    if (params.hardwareAcceleration) {
        ffmpegParams.insert("hwaccel", "auto");
    }

    // 其他参数
    ffmpegParams.insert("buffer_size", params.bufferSize * 1024);  // 转换为字节单位

    LOG_DEBUG("Converted parameters to FFmpeg format for device: {}", params.deviceId.toStdString());

    return ffmpegParams;
}

QString FFmplayerCameraParamManager::extractParamValue(const QString &logString, const QString &paramName) {
    // 查找参数名的位置
    int startIndex = logString.indexOf(paramName);
    if (startIndex == -1) {
        return QString();  // 未找到参数名
    }

    // 移动到参数名后面的位置
    startIndex += paramName.length();

    // 查找下一个逗号或字符串结尾的位置
    int endIndex = logString.indexOf(',', startIndex);
    if (endIndex == -1) {
        endIndex = logString.length();  // 如果没找到逗号，说明是最后一个参数
    }

    // 提取参数值并去除首尾空白字符
    QString value = logString.mid(startIndex, endIndex - startIndex).trimmed();

    // 如果参数值以引号开始和结束，去掉引号
    if (value.startsWith('"') && value.endsWith('"')) {
        value = value.mid(1, value.length() - 2);
    }

    return value;
}