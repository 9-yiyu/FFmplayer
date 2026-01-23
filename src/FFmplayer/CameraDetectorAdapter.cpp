//
// Created by 30746 on 2026/1/23.
//

#include "CameraDetectorAdapter.h"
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

QList<AdaptedCameraInfo> CameraDetectorAdapter::getAvailableCameras()
{
    QList<AdaptedCameraInfo> adaptedList;
    auto originalList = m_detector->getCameraDevices();

    for (const auto& originalInfo : originalList) {
        AdaptedCameraInfo adaptedInfo;
        adaptedInfo.id = originalInfo.deviceId;
        adaptedInfo.name = originalInfo.deviceName;
        adaptedInfo.description = originalInfo.deviceDescription;
        adaptedInfo.maxFrameRate = 0.0; // 初始值，后续可通过参数获取更新

        // 获取该摄像头的分辨率信息
        m_detector->getCameraParameters(originalInfo.deviceName.toLocal8Bit().data());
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

            // 获取摄像头参数
            m_detector->getCameraParameters(camera.deviceName.toLocal8Bit().data());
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