//
// Created by 30746 on 2026/1/23.
//

#ifndef FFMPLAYER_FFMPLAYERCAMERAPROCESSOR_H
#define FFMPLAYER_FFMPLAYERCAMERAPROCESSOR_H
#include <QObject>
#include <QMutex>
#include "../Base/BaseStructures.h"
#include <QThread>
#include <qimage.h>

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
class FFmplayerCameraProcessor: public QThread {
    Q_OBJECT
    public:
        explicit FFmplayerCameraProcessor(QObject *parent = nullptr);
        ~FFmplayerCameraProcessor()override;
        void initialize();
        void initConnected();
        AVDictionary* configureFFmpegParameters(CameraParams params);
        
public:
        void setCameraParams(const CameraParams& params);
        CameraParams getCameraParams() const;
        bool validateParams(const CameraParams& params);
        bool openCamera();
        void startCapture();
        void stopCapture();
        bool closeCamera(const QString& cameraId);
        void closeAllCameras();
        
    signals:
        void frameReady(const QImage& image);
        void cameraOpened(bool success);
        void cameraClosed();
        
private:
        Q_SIGNAL void paramsStored();
        Q_SLOT void paramsLoaded();
        
        // 重写QThread的run函数
        void run() override;
        
private :
        CameraParams m_params;
        bool m_iniyalized;
        
        // FFmpeg resources
        AVFormatContext *m_formatContext;
        AVCodecContext *m_codecContext;
        const AVCodec *m_codec;
        int m_videoStreamIndex;
        SwsContext *m_swsContext;
        
        // Camera state
        bool m_isRunning;
        bool m_isOpened;
        
        // 保存最后一帧的图像数据
        QImage m_lastFrame;
        
        QMutex m_mutex;
};


#endif //FFMPLAYER_FFMPLAYERCAMERAPROCESSOR_H
