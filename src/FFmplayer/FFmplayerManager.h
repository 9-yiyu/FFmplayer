//
// Created by 30746 on 2026/1/23.
//

#ifndef FFMPLAYER_FFMPLAYERMANAGER_H
#define FFMPLAYER_FFMPLAYERMANAGER_H
#include <QObject>
#include"FFmplayerCameraParamManager.h"
#include"FFmplayerCameraErrorHandler.h"
#include"FFmplayerCameraEventManager.h"
#include"FFmplayerCameraProcessor.h"

class FFmplayerManager: public QObject {
    Q_OBJECT
public:
    FFmplayerManager();
    ~FFmplayerManager();
    void initconnected();

    // 处理摄像头启动参数
    bool processCameraStartParams(const CameraConfig& logParams);
    Q_SLOT void onframeReady(const QImage& image);
    Q_SIGNAL void frameReady(const QImage& image);

    // 启动摄像头
    bool startCameraWithParams(const QString& logParams);
    // 关闭摄像头
    bool stopCamera(const QString& cameraId);
private:

    // 创建处理器实例
    FFmplayerCameraProcessor* processor ;

// 创建参数管理器
    FFmplayerCameraParamManager* paramMgr;

// 创建事件管理器
    FFmplayerCameraEventManager* eventMgr;

// 创建错误处理器
    FFmplayerCameraErrorHandler* errorHandler ;

};


#endif //FFMPLAYER_FFMPLAYERMANAGER_H
