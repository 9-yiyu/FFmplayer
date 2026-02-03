//
// Created by 30746 on 2026/2/2.
//

#ifndef FFMPLAYER_FFMPLAYERAUDIOPROCESSOR_H
#define FFMPLAYER_FFMPLAYERAUDIOPROCESSOR_H
#include <QObject>

class FFmplayerAudioProcessor:public QObject {
    Q_OBJECT
public:
    FFmplayerAudioProcessor(QObject *parent = nullptr);
    ~FFmplayerAudioProcessor();

};


#endif //FFMPLAYER_FFMPLAYERAUDIOPROCESSOR_H
