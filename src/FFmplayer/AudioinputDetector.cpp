//
// Created by 30746 on 2026/1/30.
//
#include "AudioinputDetector.h"
#include <QDebug>
#include <QAudioDevice>

AudioinputDetector::AudioinputDetector(QObject *parent) : QObject(parent) {
    initialize();
}

AudioinputDetector::~AudioinputDetector() {
}

void AudioinputDetector::initialize() {
    // 清空设备列表
    m_audioInputDevices.clear();
    m_audioInputDeviceInfo.clear();

    // 获取音频输入设备列表
    QList<QAudioDevice> availableDevices = QMediaDevices::audioInputs();

    // 遍历设备列表
    for (const QAudioDevice &device : availableDevices) {
        // 添加设备名称到列表
        m_audioInputDevices << device.description();

        // 创建设备信息结构体
        AudioDeviceInfo audioDeviceInfo;
        audioDeviceInfo.deviceName = device.description();
        audioDeviceInfo.deviceId = device.id(); // 使用设备ID
        audioDeviceInfo.devicePath = device.id(); // 使用设备ID作为设备路径

        // 获取设备支持的采样率
        QAudioFormat defaultFormat = device.preferredFormat();
        audioDeviceInfo.sampleRates << defaultFormat.sampleRate();

        audioDeviceInfo.bitDepths << defaultFormat.bytesPerSample() * 8;


        // 获取设备支持的音频格式
        audioDeviceInfo.formats << "PCM";

        // 添加设备信息到列表
        m_audioInputDeviceInfo << audioDeviceInfo;
    }
}

QStringList AudioinputDetector::getAudioInputDevices() {
    // 如果设备列表为空，重新初始化
    if (m_audioInputDevices.isEmpty()) {
        initialize();
    }

    return m_audioInputDevices;
}

QList<AudioDeviceInfo> AudioinputDetector::getAudioInputDeviceInfo() {
    // 如果设备信息列表为空，重新初始化
    if (m_audioInputDeviceInfo.isEmpty()) {
        initialize();
    }

    return m_audioInputDeviceInfo;
}

bool AudioinputDetector::isDeviceAvailable(const QString &deviceName) {
    // 如果设备列表为空，重新初始化
    if (m_audioInputDevices.isEmpty()) {
        initialize();
    }

    // 检查设备是否在列表中
    return m_audioInputDevices.contains(deviceName);
}