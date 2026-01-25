//
// Created by 30746 on 2026/1/23.
//

#include "FFmplayerManager.h"

FFmplayerManager::FFmplayerManager() {

}

FFmplayerManager::~FFmplayerManager() {

}

bool FFmplayerManager::processCameraStartParams(const CameraConfig &logParams) {
    CameraParams params= paramMgr->parseAndProcessCameraStartParams(logParams);
    processor->setCameraParams(params);
    return true;
}
