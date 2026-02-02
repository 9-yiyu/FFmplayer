//
// Created by 30746 on 2026/1/30.
//

#ifndef FFMPLAYER_AUDIOINPUTDETECTOR_H
#define FFMPLAYER_AUDIOINPUTDETECTOR_H
#include <QObject>
#include <QStringList>
#include "../Base/AudioBaseStructures.h"
#include <windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "uuid.lib")


class AudioinputDetector:public QObject {
public:
    explicit AudioinputDetector(QObject *parent = nullptr);
    ~AudioinputDetector();

    // 获取音频输入设备列表
    QStringList getAudioInputDevices();

    // 获取设备详细信息
    QList<AudioDeviceInfo> getAudioInputDeviceInfo();

    // 检查设备是否可用
    bool isDeviceAvailable(const QString &deviceName);

private:
    // 初始化音频设备检测
    void initialize();

    // 音频设备列表
    QStringList m_audioInputDevices;
    QList<AudioDeviceInfo> m_audioInputDeviceInfo;
};
#endif //FFMPLAYER_AUDIOINPUTDETECTOR_H
