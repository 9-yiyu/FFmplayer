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

extern "C" {
#include <libswscale/swscale.h>
#include <libavformat/avformat.h>
#include <libavdevice/avdevice.h>
}
// 摄像头设备信息结构
struct CameraDeviceInfo {
    QString deviceId;              // 设备ID
    QString deviceName;            // 设备名称
    QString deviceDescription;     // 设备描述
};

// 摄像头支持的分辨率
struct CameraResolution {
    int width;                     // 宽度
    int height;                    // 高度
};

// 摄像头支持的数据格式
struct CameraFormat {
    QString format;                // 格式名称，如"MJPEG", "YUY2"等
    QList<CameraResolution> supportedResolutions;  // 该格式支持的分辨率
};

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

signals:
    void cameraDetectionFinished(const QList<CameraDeviceInfo>& devices);

private:
    QList<CameraDeviceInfo> m_detectedDevices;
    void detectCamerasUsingDirectShow();  // Windows专用的摄像头检测方法
};

#endif // FFMPLAYER_CAMERADETECTOR_H