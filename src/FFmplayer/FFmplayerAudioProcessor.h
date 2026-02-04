//
// Created by 30746 on 2026/2/2.
//

#ifndef FFMPLAYER_FFMPLAYERAUDIOPROCESSOR_H
#define FFMPLAYER_FFMPLAYERAUDIOPROCESSOR_H
#include <QObject>
#include "QThread"

class FFmplayerAudioProcessor:public QThread {
    Q_OBJECT
public:
    FFmplayerAudioProcessor(QObject *parent = nullptr);
    ~FFmplayerAudioProcessor();
    // 初始化音频设备
    bool initialize(const QString &deviceName, int sampleRate, int bitDepth, int channels);

    // 开始录制
    bool startAudio();

    // 停止录制
    void stopAudio();
private:
    void run() override;
};


#endif //FFMPLAYER_FFMPLAYERAUDIOPROCESSOR_H
