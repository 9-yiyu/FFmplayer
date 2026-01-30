//
// Created by 30746 on 2026/1/28.
//

#ifndef FFMPLAYER_AUDIOBASESTRUCTURES_H
#define FFMPLAYER_AUDIOBASESTRUCTURES_H
#include <QString>
#include <QList>

// 音频采样格式枚举
enum class AudioSampleFormat {
    UNKNOWN = -1,  // 未知格式
    S8 = 0,        // 有符号8位
    U8,            // 无符号8位
    S16,           // 有符号16位
    U16,           // 无符号16位
    S32,           // 有符号32位
    U32,           // 无符号32位
    FLOAT,         // 单精度浮点
    DOUBLE         // 双精度浮点
};

// 音频参数结构体
struct AudioParameters {
    int sampleRate = 44100;          // 采样率
    int channels = 2;                // 声道数
    AudioSampleFormat sampleFormat = AudioSampleFormat::S16;  // 采样格式
};

// 音频设备信息结构体
struct AudioDeviceInfo {
    QString deviceName;      // 设备友好名称
    QString devicePath;      // 设备路径
    QString deviceId;        // 设备ID
    QList<int> sampleRates;  // 支持的采样率
    QList<int> bitDepths;    // 支持的位深度
    QList<QString> formats;  // 支持的音频格式
};

#endif //FFMPLAYER_AUDIOBASESTRUCTURES_H
