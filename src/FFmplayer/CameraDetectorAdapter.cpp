//
// Created by 30746 on 2026/1/23.
//

#include "CameraDetectorAdapter.h"
#include <QComboBox>
#include "../Log/Log.h"

CameraDetectorAdapter::CameraDetectorAdapter(QObject *parent)
        : QObject(parent), m_detector(new CameraDetector(this))
{
}

CameraDetectorAdapter::~CameraDetectorAdapter()
{
    if (m_detector) {
        delete m_detector;
    }
}

QList<QPair<int, int>> CameraDetectorAdapter::getSupportedResolutions(const QString &cameraId)
{
    LOG_DEBUG("Getting supported resolutions for camera ID: {}", cameraId.toStdString());

    if (!m_detector) {
        LOG_ERROR("Camera detector is null");
        return QList<QPair<int, int>>();
    }

    if (cameraId.isEmpty()) {
        LOG_WARNING("Camera ID is empty");
        return QList<QPair<int, int>>();
    }

    QList<QPair<int, int>> result;

    try {
        auto resolutions = m_detector->getSupportedResolutions(cameraId);
        LOG_DEBUG("Found {} resolutions for camera ID: {}", resolutions.size(), cameraId.toStdString());

        for (const auto& resolution : resolutions) {
            int width = resolution.width();
            int height = resolution.height();

            // 验证分辨率参数的有效性
            if (width > 0 && height > 0 && width <= 8192 && height <= 8192) {
                LOG_DEBUG("Adding resolution: {}x{}", width, height);
                result.append(qMakePair(width, height));
            } else {
                LOG_WARNING("Invalid resolution: {}x{}, skipping", width, height);
            }
        }
    } catch (const std::exception& e) {
        LOG_ERROR("Exception in getSupportedResolutions: {}", e.what());
    } catch (...) {
        LOG_ERROR("Unknown exception in getSupportedResolutions");
    }

    LOG_DEBUG("Returning {} resolutions for camera ID: {}", result.size(), cameraId.toStdString());
    return result;
}


QList<int> CameraDetectorAdapter::getSupportedFrameRates(const QString& cameraId)
{

    QList<int> result;
    auto frameRates = m_detector->getSupportedFrameRates(cameraId);

    for (double rate : frameRates) {
        result.append(static_cast<int>(rate));
    }

    return result;
}

QList<AdaptedCameraInfo> CameraDetectorAdapter::getAvailableCameras()
{
    QList<AdaptedCameraInfo> adaptedList;
    auto originalList = m_detector->getCameraDevices();

    for (const auto& originalInfo : originalList) {
        AdaptedCameraInfo adaptedInfo;
        adaptedInfo.id = originalInfo.deviceId;
        adaptedInfo.name = originalInfo.deviceName;
        adaptedInfo.description = originalInfo.deviceDescription;

        // 获取该摄像头的最大帧率
        auto frameRates = m_detector->getSupportedFrameRates(originalInfo.deviceId);
        if (!frameRates.isEmpty()) {
            double maxRate = *std::max_element(frameRates.begin(), frameRates.end());
            adaptedInfo.maxFrameRate = maxRate;
        } else {
            adaptedInfo.maxFrameRate = 0.0;
        }

        adaptedList.append(adaptedInfo);
    }

    return adaptedList;
}

AdaptedCameraInfo CameraDetectorAdapter::getCameraInfo(const QString& cameraNameOrId)
{
    AdaptedCameraInfo result;
    auto cameras = m_detector->getCameraDevices();

    // 查找匹配的摄像头
    for (const auto& camera : cameras) {
        if (camera.deviceName == cameraNameOrId || camera.deviceId == cameraNameOrId) {
            result.id = camera.deviceId;
            result.name = camera.deviceName;
            result.description = camera.deviceDescription;

            // 获取该摄像头的最大帧率
            auto frameRates = m_detector->getSupportedFrameRates(camera.deviceId);
            if (!frameRates.isEmpty()) {
                double maxRate = *std::max_element(frameRates.begin(), frameRates.end());
                result.maxFrameRate = maxRate;
            } else {
                result.maxFrameRate = 0.0;
            }

            break;
        }
    }

    return result;
}

bool CameraDetectorAdapter::isCameraAvailable(const QString& cameraNameOrId)
{
    auto cameras = m_detector->getCameraDevices();
    for (const auto& camera : cameras) {
        if (camera.deviceName.contains(cameraNameOrId) ||
            camera.deviceId.contains(cameraNameOrId)) {
            return true;
        }
    }
    return false;
}

void CameraDetectorAdapter::setOnCameraParametersReceived(
        std::function<void(const QString&, int, int, double)> callback)
{
    m_onParametersReceived = callback;
}

// 新增函数实现
QStringList CameraDetectorAdapter::getCameraNames()
{
    QStringList names;
    auto cameras = getAvailableCameras();
    
    for (const auto& camera : cameras) {
        names.append(camera.name);
    }
    
    return names;
}

void CameraDetectorAdapter::populateCameraComboBox(QComboBox *comboBox)
{
    if (!comboBox) {
        LOG_WARNING("CameraDetectorAdapter::populateCameraComboBox - comboBox is null");
        return;
    }
    
    // 清空现有的项
    comboBox->clear();
    
    // 获取摄像头列表并添加到组合框
    auto cameras = getAvailableCameras();
    
    if (cameras.isEmpty()) {
        comboBox->addItem("无可用摄像头", "");
    } else {
        for (const auto& camera : cameras) {
            // 添加摄像头名称作为显示文本，摄像头ID作为用户数据
            comboBox->addItem(camera.name, camera.id);
        }
    }
}


QStringList CameraDetectorAdapter::getSupportedFormats(const QString &cameraId)
{
    QStringList formats;
    // 使用底层detector获取格式信息
    formats = m_detector->getSupportedFormats(cameraId);
    
    return formats;
}