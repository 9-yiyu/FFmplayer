//
// Created by 30746 on 2026/1/21.
//

#ifndef FFMPLAYER_CAMERADETECTOR_H
#define FFMPLAYER_CAMERADETECTOR_H

#include <QObject>
#include <QList>
#include <QString>
#include <QPair>
#include <dshow.h>
#include <qmap.h>
#include "../Base/BaseStructures.h"
extern "C" {
#include <libswscale/swscale.h>
#include <libavformat/avformat.h>
#include <libavdevice/avdevice.h>
}

class CameraDetector : public QObject
{
Q_OBJECT

public:
    explicit CameraDetector(QObject *parent = nullptr);
    ~CameraDetector();

    // 获取摄像头设备列表
    QList<CameraDeviceInfo> getCameraDevices();
    int getCameraParameters(const char* device_name);
    // 获取已检测到的设备列表
    const QList<CameraDeviceInfo>& getDetectedDevices() const { return m_detectedDevices; }

    // 新增函数：获取摄像头支持的帧率范围
    QList<double> getSupportedFrameRates(const QString& deviceId);

    // 新增函数：获取摄像头支持的分辨率列表
    QList<QSize> getSupportedResolutions(const QString& deviceId);

    // 新增函数：获取摄像头支持的像素格式列表
    QList<QString> getSupportedFormats(const QString& deviceId);

signals:
    void cameraDetectionFinished(const QList<CameraDeviceInfo>& devices);

private:
    QList<CameraDeviceInfo> m_detectedDevices;
    void detectCamerasUsingDirectShow();  // Windows专用的摄像头检测方法
};

#endif // FFMPLAYER_CAMERADETECTOR_H