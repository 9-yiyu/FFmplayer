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
class FFmplayerManager:QObject {
    Q_OBJECT
public:
    FFmplayerManager();
    ~FFmplayerManager();

    // 处理摄像头启动参数
    bool processCameraStartParams(const CameraConfig& logParams);

// 启动摄像头
    bool startCameraWithParams(const QString& logParams);
private:

    // 创建处理器实例
    FFmplayerCameraProcessor* processor = new FFmplayerCameraProcessor();

// 创建参数管理器
    FFmplayerCameraParamManager* paramMgr = new FFmplayerCameraParamManager();

// 创建事件管理器
    FFmplayerCameraEventManager* eventMgr = new FFmplayerCameraEventManager();

// 创建错误处理器
    FFmplayerCameraErrorHandler* errorHandler = new FFmplayerCameraErrorHandler();

};


#endif //FFMPLAYER_FFMPLAYERMANAGER_H
