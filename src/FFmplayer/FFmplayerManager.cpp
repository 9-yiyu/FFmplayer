//
// Created by 30746 on 2026/1/23.
//

#include "FFmplayerManager.h"
#include"FFmplayerCameraParamManager.h"
#include"FFmplayerCameraErrorHandler.h"
#include"FFmplayerCameraEventManager.h"
#include"FFmplayerCameraProcessor.h"
#include "../Log/Log.h"

FFmplayerManager::FFmplayerManager() {
    paramMgr = new FFmplayerCameraParamManager(this);
    processor = new FFmplayerCameraProcessor(this);

    
    initconnected();
}

FFmplayerManager::~FFmplayerManager() {
    delete processor;
    delete paramMgr;
    delete eventMgr;
    delete errorHandler;
}

bool FFmplayerManager::processCameraStartParams(const CameraConfig &logParams) {
    CameraParams params = paramMgr->parseAndProcessCameraStartParams(logParams);
    processor->setCameraParams(params);
    return true;
}

bool FFmplayerManager::startCameraWithParams(const QString &logParams) {

    CameraConfig config;
    
    return processCameraStartParams(config);
}

void FFmplayerManager::initconnected() {
    connect(processor, &FFmplayerCameraProcessor::frameReady,
            this, &FFmplayerManager::onframeReady);
    
    // 连接其他信号
    connect(processor, &FFmplayerCameraProcessor::cameraOpened,
            this, [this](bool success) {
                LOG_DEBUG("Camera opened: {}", success);
            });
    
    connect(processor, &FFmplayerCameraProcessor::cameraClosed,
            this, []() {
                LOG_DEBUG("Camera closed");
            });
}

void FFmplayerManager::onframeReady(const QImage &image) {
    Q_EMIT frameReady(image);
}

bool FFmplayerManager::stopCamera(const QString& cameraId) {
        processor->stopCapture();
        return processor->closeCamera(cameraId);
}
