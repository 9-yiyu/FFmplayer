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
#include <QComboBox>
#include "../Base/BaseStructures.h"
// 适配后的摄像头信息结构


class CameraDetectorAdapter : public QObject
{
Q_OBJECT

public:
    explicit CameraDetectorAdapter(QObject *parent = nullptr);
    ~CameraDetectorAdapter();
    // 获取指定摄像头支持的分辨率列表
    QList<QPair<int, int>> getSupportedResolutions(const QString& cameraId);

    // 获取指定摄像头支持的帧率范围
    QList<int> getSupportedFrameRates(const QString& cameraId);

    // 获取摄像头列表（适配后格式）
    QList<AdaptedCameraInfo> getAvailableCameras();

    // 获取指定摄像头的详细信息
    AdaptedCameraInfo getCameraInfo(const QString& cameraNameOrId);

    // 检查摄像头是否存在
    bool isCameraAvailable(const QString& cameraNameOrId);

    // 设置摄像头参数获取回调
    void setOnCameraParametersReceived(
            std::function<void(const QString&, int, int, double)> callback);

    // 新增函数：获取摄像头名称列表
    QStringList getCameraNames();

    // 新增函数：将摄像头名称添加到指定的QComboBox
    void populateCameraComboBox(QComboBox *comboBox);

    // 新增函数：获取摄像头支持的格式列表
    QStringList getSupportedFormats(const QString& cameraId);

private:
    CameraDetector *m_detector;
    std::function<void(const QString&, int, int, double)> m_onParametersReceived;
};


#endif //FFMPLAYER_CAMERADETECTORADAPTER_H