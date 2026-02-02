//
// Created by 30746 on 2026/1/30.
//

#ifndef FFMPLAYER_AUDIODETECTORADPTER_H
#define FFMPLAYER_AUDIODETECTORADPTER_H
#include "AudioinputDetector.h"
#include <QObject>
#include <QList>
#include <QStringList>
class AudioDetectorAdpter:public QObject {
Q_OBJECT


public:
    explicit AudioDetectorAdpter(QObject *parent = nullptr);
    ~AudioDetectorAdpter();

    // 获取音频输入设备列表
    QStringList getAudioInputDevices();
    
    // 获取音频设备详细信息
    QList<AudioDeviceInfo> getAudioInputDeviceInfo();

private:
    AudioinputDetector* m_detector; // 持有 AudioinputDetector 实例
};



#endif //FFMPLAYER_AUDIODETECTORADPTER_H
