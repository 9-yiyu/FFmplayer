//
// Created by 30746 on 2026/2/1.
//

#ifndef FFMPLAYER_FFMPEGRECORD_H
#define FFMPLAYER_FFMPEGRECORD_H
#include <QObject>
extern "C" {
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
#include "libswscale/swscale.h"
#include "libavdevice/avdevice.h"
#include "libavutil/avutil.h"
#include "libavutil/imgutils.h"
#include "libavutil/opt.h"
#include "libswresample/swresample.h"
}

class FFmpegRecord :public QObject{
    Q_OBJECT
    public:
        explicit FFmpegRecord(QObject *parent = nullptr);
        ~FFmpegRecord();
public:
    void init();
   void stratRecord();
   void stopRecord();
   void pauseRecord();
   void resumeRecord();

};


#endif //FFMPLAYER_FFMPEGRECORD_H
