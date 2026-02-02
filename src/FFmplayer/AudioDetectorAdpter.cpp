//
// Created by 30746 on 2026/1/30.
//


#include "AudioDetectorAdpter.h"

AudioDetectorAdpter::AudioDetectorAdpter(QObject *parent)
        : QObject(parent), m_detector(new AudioinputDetector(this)) {
    // 构造函数中初始化 AudioinputDetector 实例
}

AudioDetectorAdpter::~AudioDetectorAdpter() {
    // 析构函数中释放资源（由于父对象管理，无需手动 delete）
}

QStringList AudioDetectorAdpter::getAudioInputDevices() {
    // 调用 AudioinputDetector 的方法并返回结果
    return m_detector->getAudioInputDevices();
}

QList<AudioDeviceInfo> AudioDetectorAdpter::getAudioInputDeviceInfo() {
    // 调用 AudioinputDetector 的方法并返回结果
    return m_detector->getAudioInputDeviceInfo();
}