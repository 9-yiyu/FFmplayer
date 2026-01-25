//
// Created by 30746 on 2026/1/24.
//

#ifndef FFMPLAYER_BASESTRUCTURES_H
#define FFMPLAYER_BASESTRUCTURES_H


#include <QString>
#include <QSize>
#include <QList>
#include <QPair>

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

// 适配后的摄像头信息结构
struct AdaptedCameraInfo {
    QString id;                    // 摄像头唯一标识
    QString name;                  // 摄像头名称
    QString description;           // 摄像头描述
    QList<QPair<int, int>> supportedResolutions;  // 支持的分辨率列表 (width, height)
    double maxFrameRate;          // 最大帧率
};

// 摄像头参数结构体
struct CameraParams {
    QString deviceId;              // 设备ID
    QString deviceName;            // 设备名称
    QSize resolution;              // 分辨率
    int frameRate;                 // 帧率
    QString pixelFormat;           // 像素格式
    int bitRate;                   // 比特率
    int quality;                   // 质量
    bool hardwareAcceleration;     // 硬件加速
    int bufferSize;                // 缓冲区大小
    bool autoAdjust;               // 自动调整参数

    CameraParams() :
            frameRate(30),
            bitRate(2000000),
            quality(80),
            hardwareAcceleration(true),
            bufferSize(10),
            autoAdjust(true) {}
};

// 摄像头配置结构体 - 用于传递启动参数
struct CameraConfig {

    QString cameraId;
    QString resolution;
    int frameRate;
    QString pixelFormat;
    QString deviceName;
    bool isActive;

    CameraConfig() : frameRate(30), pixelFormat("yuv420p") {}
};

#endif //FFMPLAYER_BASESTRUCTURES_H
