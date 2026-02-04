//
// Created by 30746 on 2026/1/23.
//

#ifndef FFMPLAYER_FFMPLAYERMANAGER_H
#define FFMPLAYER_FFMPLAYERMANAGER_H
#include <QObject>
#include"FFmplayerCameraParamManager.h"
#include "FFmplayerAudioProcessor.h"
#include"FFmplayerCameraProcessor.h"
#include"../Base/AudioBaseStructures.h"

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
    //启动麦克风
    void startAudio(const QString& deviceId, const AudioParameters& config);
    //停止麦克风
    void stopAudio();
private:
    FFmplayerCameraProcessor* processor ;
    FFmplayerCameraParamManager* paramMgr;
    FFmplayerAudioProcessor* audioProcessor;

};


#endif //FFMPLAYER_FFMPLAYERMANAGER_H
