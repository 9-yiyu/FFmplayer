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

};


#endif //FFMPLAYER_FFMPLAYERMANAGER_H
