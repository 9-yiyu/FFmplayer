//
// Created by 30746 on 2026/1/23.
//

#include "CameraDetectorAdapter.h"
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
    QList<QPair<int, int>> result;
    auto resolutions = m_detector->getSupportedResolutions(cameraId);

    for (const auto& resolution : resolutions) {
        result.append(qMakePair(resolution.width(), resolution.height()));
    }

    return result;
}

QList<int> CameraDetectorAdapter::getSupportedFrameRates(const QString& cameraId, const QSize& resolution)
{
    Q_UNUSED(resolution) // 暂时未使用分辨率参数，因为底层API只接受deviceId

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



void CameraDetectorAdapter::populateCameraComboBox(QComboBox *comboBox)
{
    if (!comboBox) {
        LOG_WARN("CameraDetectorAdapter::populateCameraComboBox - comboBox is null");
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