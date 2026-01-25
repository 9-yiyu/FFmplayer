//
// Created by 30746 on 2026/1/23.
//

#ifndef FFMPLAYER_FFMPLAYERCAMERAPROCESSOR_H
#define FFMPLAYER_FFMPLAYERCAMERAPROCESSOR_H
#include <QObject>
#include "../Base/BaseStructures.h"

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
//该类为摄像头的核心管理类
class FFmplayerCameraProcessor: public QObject {
    Q_OBJECT
    public:
        explicit FFmplayerCameraProcessor(QObject *parent = nullptr);
        ~FFmplayerCameraProcessor()override;
        void initialize();
        void initConnected();
    AVDictionary* congigureFFmpegOaraneters(CameraParams params);
public:
        void setCameraParams(const CameraParams& params);
        CameraParams getCameraParams() const;
        bool validateParams(const CameraParams& params);

private:
    Q_SIGNAL void paramsStored();
    Q_SLOT void paramsLoaded();

private :
    CameraParams m_params;
    bool m_iniyalized;
};


#endif //FFMPLAYER_FFMPLAYERCAMERAPROCESSOR_H
