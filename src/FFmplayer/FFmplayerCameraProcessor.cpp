//
// Created by 30746 on 2026/1/23.
//

#include "FFmplayerCameraProcessor.h"
#include "../Log/Log.h"

FFmplayerCameraProcessor::FFmplayerCameraProcessor(QObject *parent) : QObject(parent) {
    m_iniyalized=false;
    initialize();
    initConnected();
}

FFmplayerCameraProcessor::~FFmplayerCameraProcessor() {

}

void FFmplayerCameraProcessor::initialize() {
    avdevice_register_all();
    avformat_network_init();
    m_iniyalized=true;
}
void FFmplayerCameraProcessor::initConnected() {
    connect(this, &FFmplayerCameraProcessor::paramsStored, this, &FFmplayerCameraProcessor::paramsLoaded);
}

void FFmplayerCameraProcessor::setCameraParams(const CameraParams &Params) {
    if (validateParams(Params)) {
        m_params = Params;
        LOG_DEBUG("参数储存成功");
       Q_EMIT paramsStored();
    } else {
        LOG_ERROR("参数储存失败");

    }
}

CameraParams FFmplayerCameraProcessor::getCameraParams() const {
    return m_params;
}

bool FFmplayerCameraProcessor::validateParams(const CameraParams &params) {
    // 验证分辨率
    if (params.resolution.width() <= 0 || params.resolution.height() <= 0) {
        LOG_ERROR("Invalid resolution: {}x{}", params.resolution.width(), params.resolution.height());
        return false;
    }

    // 验证帧率
    if (params.frameRate <= 0) {
        LOG_ERROR("Invalid frame rate: {}", params.frameRate);
        return false;
    }

    // 验证比特率
    if (params.bitRate <= 0) {
        LOG_ERROR("Invalid bit rate: {}", params.bitRate);
        return false;
    }

    // 验证质量范围
    if (params.quality < 0 || params.quality > 100) {
        LOG_ERROR("Invalid quality value: {}", params.quality);
        return false;
    }

    // 验证缓冲区大小
    if (params.bufferSize <= 0) {
        LOG_ERROR("Invalid buffer size: {}", params.bufferSize);
        return false;
    }

    // 验证像素格式是否支持
    QStringList supportedFormats = {"yuv420p", "nv12", "rgb24", "bgr24"};
    if (!supportedFormats.contains(params.pixelFormat)) {
        LOG_ERROR("Unsupported pixel format: {}", params.pixelFormat.toStdString());
        return false;
    }

    LOG_DEBUG("All parameters validated successfully");
    return true;
}

void FFmplayerCameraProcessor::paramsLoaded() {
    CameraParams params = getCameraParams();
    LOG_DEBUG("Parsing camera params - Device: {}, Resolution: {}x{}, Frame Rate: {}, Pixel Format: {}",
              params.deviceId.toStdString(),
              params.resolution.width(),
              params.resolution.height(),
              params.frameRate,
              params.pixelFormat.toStdString());
    if(!m_iniyalized)
    {
        initialize();
    }
    AVDictionary* options =  congigureFFmpegOaraneters(params);
    const AVInputFormat *inputFormat = av_find_input_format("dshow");



}

AVDictionary* FFmplayerCameraProcessor::congigureFFmpegOaraneters(CameraParams params) {
    AVDictionary* options = nullptr;

    // 设置视频分辨率
    char resolution[32];
    snprintf(resolution, sizeof(resolution), "%dx%d", params.resolution.width(), params.resolution.height());
    av_dict_set(&options, "video_size", resolution, 0);

    // 设置帧率
    char framerate[16];
    snprintf(framerate, sizeof(framerate), "%d", params.frameRate);
    av_dict_set(&options, "framerate", framerate, 0);

    // 设置像素格式
    av_dict_set(&options, "pixel_format", params.pixelFormat.toUtf8().constData(), 0);

    // 设置输入格式（如果需要）
    av_dict_set(&options, "input_format", params.pixelFormat.toUtf8().constData(), 0);

    LOG_DEBUG("FFmpeg parameters configured - Resolution: {}, Frame rate: {}, Pixel format: {}",
              resolution, framerate, params.pixelFormat.toStdString());

    return options;
}

