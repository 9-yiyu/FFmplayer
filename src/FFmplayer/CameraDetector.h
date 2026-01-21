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
    int getCameraDevices();
    int getCameraParameters(const char* device_name);
};

#endif // FFMPLAYER_CAMERADETECTOR_H