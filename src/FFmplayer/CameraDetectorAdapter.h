//
// Created by 30746 on 2026/1/23.
//

#ifndef FFMPLAYER_CAMERADETECTORADAPTER_H
#define FFMPLAYER_CAMERADETECTORADAPTER_H

#include "CameraDetector.h"
#include <QObject>
#include <QList>
#include <QString>
#include <functional>

// 适配后的摄像头信息结构
struct AdaptedCameraInfo {
    QString id;                    // 摄像头唯一标识
    QString name;                  // 摄像头名称
    QString description;           // 摄像头描述
    QList<QPair<int, int>> supportedResolutions;  // 支持的分辨率列表 (width, height)
    double maxFrameRate;          // 最大帧率
};

class CameraDetectorAdapter : public QObject
{
Q_OBJECT

public:
    explicit CameraDetectorAdapter(QObject *parent = nullptr);
    ~CameraDetectorAdapter();

    // 获取摄像头列表（适配后格式）
    QList<AdaptedCameraInfo> getAvailableCameras();

    // 获取指定摄像头的详细信息
    AdaptedCameraInfo getCameraInfo(const QString& cameraNameOrId);

    // 检查摄像头是否存在
    bool isCameraAvailable(const QString& cameraNameOrId);

    // 设置摄像头参数获取回调
    void setOnCameraParametersReceived(
            std::function<void(const QString&, int, int, double)> callback);

private:
    CameraDetector *m_detector;
    std::function<void(const QString&, int, int, double)> m_onParametersReceived;
};


#endif //FFMPLAYER_CAMERADETECTORADAPTER_H
