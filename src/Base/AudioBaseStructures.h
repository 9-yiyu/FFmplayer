//
// Created by 30746 on 2026/1/28.
//

#ifndef FFMPLAYER_AUDIOBASESTRUCTURES_H
#define FFMPLAYER_AUDIOBASESTRUCTURES_H
#include <QString>
#include <QList>
struct AudioDeviceInfo {
    QString deviceName;      // 设备友好名称
    QString devicePath;      // 设备路径
    QString deviceId;        // 设备ID
    QList<int> sampleRates;  // 支持的采样率
    QList<int> bitDepths;    // 支持的位深度
    QList<QString> formats;  // 支持的音频格式
};


#endif //FFMPLAYER_AUDIOBASESTRUCTURES_H
