//
// Created by 30746 on 2026/2/2.
//

#include "FFmplayerAudioProcessor.h"


FFmplayerAudioProcessor::FFmplayerAudioProcessor(QObject *parent) : QThread(parent) {

}



FFmplayerAudioProcessor::~FFmplayerAudioProcessor() {

}

bool FFmplayerAudioProcessor::initialize(const QString &deviceName, int sampleRate, int bitDepth, int channels) {
    return false;
}

bool FFmplayerAudioProcessor::startAudio() {
    return false;
}

void FFmplayerAudioProcessor::stopAudio() {

}

void FFmplayerAudioProcessor::run() {
    QThread::run();
}


