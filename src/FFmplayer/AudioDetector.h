//
// Created by 30746 on 2026/1/28.
//

#ifndef FFMPLAYER_AUDIODETECTOR_H
#define FFMPLAYER_AUDIODETECTOR_H

#include <dshow.h>
#include <QObject>
#include <QStringList>
#include <QMap>
#include <QList>
#include "../Base/AudioBaseStructures.h"
// 音频设备信息结构体


class AudioDetector {
public:
    AudioDetector();
    ~AudioDetector();

    // 枚举系统中所有可用音频设备并获取其名称列表
    QStringList detectAudioInputDevices();
    QStringList detectAudioOutputDevices();
    
    // 获取设备的友好名称和设备路径映射
    QMap<QString, QString> getAudioInputDeviceMap();
    QMap<QString, QString> getAudioOutputDeviceMap();
    
    // 获取设备详细信息
    AudioDeviceInfo getAudioDeviceInfo(const QString& devicePath);
    
    // 获取所有音频设备的详细信息
    QList<AudioDeviceInfo> getAllAudioInputDeviceInfo();
    QList<AudioDeviceInfo> getAllAudioOutputDeviceInfo();
    
private:
    // 设备映射，键为设备友好名称，值为设备路径
    QMap<QString, QString> m_audioInputDeviceMap;
    QMap<QString, QString> m_audioOutputDeviceMap;
    
    // 初始化COM库
    bool initializeCOM();
    
    // 清理COM资源
    void cleanUpCOM();
    
    // 通用设备枚举方法
    QMap<QString, QString> enumerateDevices(const GUID& category);
    
    // 获取设备详细参数
    AudioDeviceInfo queryDeviceInfo(const QString& devicePath);
    
    // COM初始化标志
    bool m_comInitialized;
};


#endif //FFMPLAYER_AUDIODETECTOR_H
