#include "CameraDetector.h"

CameraDetector::CameraDetector(QObject *parent) : QObject(parent) {

}
CameraDetector::~CameraDetector() {

}
int CameraDetector::getCameraDevices() {
    // 初始化设备
    avdevice_register_all();

    AVFormatContext *pFormatCtx = avformat_alloc_context();
    AVDictionary* options = NULL;
    av_dict_set(&options, "list", "true", 0);


    if (avformat_open_input(&pFormatCtx, "video=dummy", av_find_input_format("dshow"), &options) >= 0) {
        avformat_close_input(&pFormatCtx);
    }

    return 0;
}

// 获取特定摄像头的参数
int CameraDetector:: getCameraParameters(const char* device_name) {
    AVFormatContext *pFormatCtx = avformat_alloc_context();

    if (avformat_open_input(&pFormatCtx, device_name, NULL, NULL) == 0) {
        if (avformat_find_stream_info(pFormatCtx, NULL) >= 0) {
            for (unsigned int i = 0; i < pFormatCtx->nb_streams; i++) {
                AVStream *stream = pFormatCtx->streams[i];
                if (stream->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
                    // 获取视频参数
                    int width = stream->codecpar->width;
                    int height = stream->codecpar->height;
                    AVRational avg_frame_rate = stream->avg_frame_rate;

                    printf("分辨率: %dx%d\n", width, height);
                    printf("帧率: %d/%d\n", avg_frame_rate.num, avg_frame_rate.den);
                }
            }
        }
        avformat_close_input(&pFormatCtx);
    }

    return 0;
}