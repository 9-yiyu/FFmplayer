//
// Created by 30746 on 2026/1/23.
//

#include "FFmplayerManager.h"
#include"FFmplayerCameraParamManager.h"
#include"FFmplayerCameraProcessor.h"
#include "../Log/Log.h"

FFmplayerManager::FFmplayerManager() {
    paramMgr = new FFmplayerCameraParamManager(this);
    processor = new FFmplayerCameraProcessor(this);
    audioProcessor=new FFmplayerAudioProcessor(this);
    
    initconnected();
}

FFmplayerManager::~FFmplayerManager() {
    delete processor;
    delete paramMgr;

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

void FFmplayerManager::startAudio(const QString &deviceId, const AudioParameters &config) {
    int sampleRate = config.sampleRate;
    int bitDepth = config.sampleFormat == AudioSampleFormat::S16 ? 16 : 8;
    int channels = config.channels;
    LOG_DEBUG("Audio Parameters - Sample Rate: {}, Bit Depth: {}, Channels: {}", sampleRate, bitDepth, channels);
    if( audioProcessor->initialize(deviceId, sampleRate, bitDepth, channels))
    {
        audioProcessor->startAudio();
    }else
    {
        LOG_ERROR("Failed to initialize audio device");
    }

}

void FFmplayerManager::stopAudio() {

}
