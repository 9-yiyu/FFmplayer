//
// Created by 30746 on 2026/1/23.
//

#include "FFmplayerCameraProcessor.h"
#include "../Log/Log.h"
#include <QApplication>
#include <QMutexLocker>
#include <QThread>

FFmplayerCameraProcessor::FFmplayerCameraProcessor(QObject *parent) : QThread(parent) {
    m_iniyalized = false;
    m_formatContext = nullptr;
    m_codecContext = nullptr;
    m_codec = nullptr;
    m_videoStreamIndex = -1;
    m_swsContext = nullptr;
    m_isRunning = false;
    m_isOpened = false;
    
    initialize();
    initConnected();
}

FFmplayerCameraProcessor::~FFmplayerCameraProcessor() {
    stopCapture();
    closeAllCameras();
}

void FFmplayerCameraProcessor::closeAllCameras() {
    QMutexLocker locker(&m_mutex);
    
    if (!m_isOpened) {
        LOG_DEBUG("No cameras to close");
        return;
    }
    
    try {
        // 释放解码器
        if (m_codecContext) {
            avcodec_free_context(&m_codecContext);
            m_codecContext = nullptr;
        }
        
        // 释放格式上下文
        if (m_formatContext) {
            avformat_close_input(&m_formatContext);
            m_formatContext = nullptr;
        }
        
        // 释放sws上下文
        if (m_swsContext) {
            sws_freeContext(m_swsContext);
            m_swsContext = nullptr;
        }
        
        m_videoStreamIndex = -1;
        m_codec = nullptr;
        m_isOpened = false;
        
        LOG_DEBUG("All cameras closed successfully");
        // 发送一帧空的图像数据，确保最后的界面是没有图像数据的
        Q_EMIT frameReady(QImage());
        Q_EMIT cameraClosed();
    } catch (const std::exception& e) {
        LOG_ERROR("Error closing all cameras: {}", e.what());
    } catch (...) {
        LOG_ERROR("Unknown error closing all cameras");
    }
}

void FFmplayerCameraProcessor::initialize() {
    avdevice_register_all();
    avformat_network_init();
    m_iniyalized = true;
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
    
    if(!m_iniyalized) {
        initialize();
    }
    
    // 先停止捕获并关闭摄像头，然后重新打开
    stopCapture();
    closeCamera(params.deviceId);
    
    if(openCamera()) {
        startCapture();
    }
}

bool FFmplayerCameraProcessor::openCamera() {
    QMutexLocker locker(&m_mutex);
    
    if (m_isOpened) {
        LOG_WARNING("Camera is already opened");
        return true;
    }
    
    CameraParams params = getCameraParams();
    AVDictionary* options = configureFFmpegParameters(params);
    const AVInputFormat *inputFormat = av_find_input_format("dshow");
    
    if (!inputFormat) {
        LOG_ERROR("Failed to find input format 'dshow'");
        av_dict_free(&options);
        Q_EMIT cameraOpened(false);
        return false;
    }
    std::string deviceId;
    if (!params.deviceName.isEmpty()) {
        // 如果提供了设备名称，使用标准格式
        deviceId = "video=" + params.deviceName.toStdString();
    } else if (!params.deviceId.isEmpty()) {
        // 如果只有设备ID，则直接使用
        deviceId = params.deviceId.toStdString();
    } else {
        LOG_ERROR("No device name or ID provided");
        av_dict_free(&options);
        Q_EMIT cameraOpened(false);
        return false;
    }

    // 打开摄像头设备
    int result = avformat_open_input(&m_formatContext, deviceId.c_str(), inputFormat, &options);
    if (result != 0) {
        LOG_ERROR("Failed to open camera device: {} (result: {})", deviceId, result);
        char errbuf[AV_ERROR_MAX_STRING_SIZE];
        av_strerror(result, errbuf, AV_ERROR_MAX_STRING_SIZE);
        LOG_ERROR("Error details: {}", errbuf);
        av_dict_free(&options);
        Q_EMIT cameraOpened(false);
        return false;
    }
    
    av_dict_free(&options);
    
    // 获取流信息
    if (avformat_find_stream_info(m_formatContext, nullptr) < 0) {
        LOG_ERROR("Failed to get stream information");
        avformat_close_input(&m_formatContext);
        m_formatContext = nullptr;
        Q_EMIT cameraOpened(false);
        return false;
    }
    
    // 查找视频流
    m_videoStreamIndex = -1;
    for (unsigned int i = 0; i < m_formatContext->nb_streams; i++) {
        if (m_formatContext->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            m_videoStreamIndex = i;
            break;
        }
    }
    
    if (m_videoStreamIndex == -1) {
        LOG_ERROR("Failed to find video stream");
        avformat_close_input(&m_formatContext);
        m_formatContext = nullptr;
        Q_EMIT cameraOpened(false);
        return false;
    }
    
    // 获取解码器
    AVCodecParameters *codecParams = m_formatContext->streams[m_videoStreamIndex]->codecpar;
    m_codec = avcodec_find_decoder(codecParams->codec_id);
    
    if (!m_codec) {
        LOG_ERROR("Failed to find decoder");
        avformat_close_input(&m_formatContext);
        m_formatContext = nullptr;
        Q_EMIT cameraOpened(false);
        return false;
    }
    
    // 创建解码器上下文
    m_codecContext = avcodec_alloc_context3(m_codec);
    if (!m_codecContext) {
        LOG_ERROR("Failed to allocate codec context");
        avformat_close_input(&m_formatContext);
        m_formatContext = nullptr;
        Q_EMIT cameraOpened(false);
        return false;
    }
    
    // 复制解码器参数
    if (avcodec_parameters_to_context(m_codecContext, codecParams) < 0) {
        LOG_ERROR("Failed to copy codec parameters");
        avcodec_free_context(&m_codecContext);
        avformat_close_input(&m_formatContext);
        m_formatContext = nullptr;
        Q_EMIT cameraOpened(false);
        return false;
    }
    
    // 打开解码器
    if (avcodec_open2(m_codecContext, m_codec, nullptr) < 0) {
        LOG_ERROR("Failed to open codec");
        avcodec_free_context(&m_codecContext);
        avformat_close_input(&m_formatContext);
        m_formatContext = nullptr;
        Q_EMIT cameraOpened(false);
        return false;
    }
    
    m_isOpened = true;
    LOG_DEBUG("Camera opened successfully: {}", params.deviceId.toStdString());
    Q_EMIT cameraOpened(true);
    return true;
}

void FFmplayerCameraProcessor::startCapture() {
    QMutexLocker locker(&m_mutex);
    
    if (m_isRunning) {
        LOG_WARNING("Capture is already running");
        return;
    }
    
    if (!m_isOpened) {
        if (!openCamera()) {
            LOG_ERROR("Failed to start capture: camera not opened");
            return;
        }
    }
    
    m_isRunning = true;
    
    // 启动线程，run函数将在新线程中执行
    start();
    
    LOG_DEBUG("Capture started");
}

void FFmplayerCameraProcessor::stopCapture() {
    QMutexLocker locker(&m_mutex);
    
    if (!m_isRunning) {
        LOG_WARNING("Capture is not running");
        return;
    }
    
    m_isRunning = false;
    
    // 等待线程结束
    wait();
    
    LOG_DEBUG("Capture stopped");
}

bool FFmplayerCameraProcessor::closeCamera(const QString& cameraId) {
    QMutexLocker locker(&m_mutex);
    
    if (!m_isOpened) {
        LOG_WARNING("Camera is not opened");
        return true; // 已经关闭，视为成功
    }
    
    // 验证设备ID是否匹配
    CameraParams params = getCameraParams();
    if (!cameraId.isEmpty() && params.deviceId != cameraId && params.deviceName != cameraId) {
        LOG_WARNING("Camera ID mismatch: requested to close '{}', but currently opened is '{}'", 
                    cameraId.toStdString(), params.deviceId.toStdString());
        return false;
    }
    
    try {
        // 释放解码器
        if (m_codecContext) {
            avcodec_free_context(&m_codecContext);
            m_codecContext = nullptr;
        }
        
        // 释放格式上下文
        if (m_formatContext) {
            avformat_close_input(&m_formatContext);
            m_formatContext = nullptr;
        }
        
        // 释放sws上下文
        if (m_swsContext) {
            sws_freeContext(m_swsContext);
            m_swsContext = nullptr;
        }
        
        m_videoStreamIndex = -1;
        m_codec = nullptr;
        m_isOpened = false;
        
        LOG_DEBUG("Camera closed successfully: {}", cameraId.isEmpty() ? "(no ID specified)" : cameraId.toStdString());
        // 发送一帧空的图像数据，确保最后的界面是没有图像数据的
        Q_EMIT frameReady(QImage());
        Q_EMIT cameraClosed();
        return true;
    } catch (const std::exception& e) {
        LOG_ERROR("Error closing camera: {}", e.what());
        return false;
    } catch (...) {
        LOG_ERROR("Unknown error closing camera");
        return false;
    }
}

// 实现run函数，重写QThread的run方法
void FFmplayerCameraProcessor::run() {
    AVPacket packet;
    AVFrame *frame = av_frame_alloc();
    AVFrame *rgbFrame = av_frame_alloc();
    
    if (!frame || !rgbFrame) {
        LOG_ERROR("Failed to allocate frames");
        av_frame_free(&frame);
        av_frame_free(&rgbFrame);
        return;
    }
    
    // 计算RGB帧的缓冲区大小
    int width = m_codecContext->width;
    int height = m_codecContext->height;
    int numBytes = av_image_get_buffer_size(AV_PIX_FMT_RGB24, width, height, 1);
    uint8_t *buffer = (uint8_t *)av_malloc(numBytes * sizeof(uint8_t));
    
    if (!buffer) {
        LOG_ERROR("Failed to allocate buffer");
        av_frame_free(&frame);
        av_frame_free(&rgbFrame);
        return;
    }
    
    // 设置RGB帧的缓冲区
    av_image_fill_arrays(rgbFrame->data, rgbFrame->linesize, buffer, AV_PIX_FMT_RGB24, width, height, 1);
    
    while (m_isRunning) {
        if (av_read_frame(m_formatContext, &packet) >= 0) {
            if (packet.stream_index == m_videoStreamIndex) {
                // 解码视频帧
                if (avcodec_send_packet(m_codecContext, &packet) == 0) {
                    while (avcodec_receive_frame(m_codecContext, frame) == 0) {
                        // 初始化sws上下文
                        if (!m_swsContext) {
                            m_swsContext = sws_getContext(
                                frame->width, frame->height, (AVPixelFormat)frame->format,
                                width, height, AV_PIX_FMT_RGB24,
                                SWS_BILINEAR, nullptr, nullptr, nullptr
                            );
                        }
                        
                        if (m_swsContext) {
                            // 转换像素格式
                            sws_scale(
                                m_swsContext,
                                (uint8_t const *const *)frame->data,
                                frame->linesize,
                                0,
                                frame->height,
                                rgbFrame->data,
                                rgbFrame->linesize
                            );
                            
                            // 创建QImage并保存为最后一帧
                            QImage image(rgbFrame->data[0], width, height, rgbFrame->linesize[0], QImage::Format_RGB888);
                            m_lastFrame = image.copy();
                            
                            // 发送信号，传递视频帧
                            Q_EMIT frameReady(m_lastFrame);
                        }
                    }
                }
            }
            
            av_packet_unref(&packet);
        }
    }
    


        Q_EMIT frameReady(QImage());

    
    // 释放资源
    av_free(buffer);
    av_frame_free(&rgbFrame);
    av_frame_free(&frame);
}

AVDictionary* FFmplayerCameraProcessor::configureFFmpegParameters(CameraParams params) {
    AVDictionary* options = nullptr;

    // 对于 dshow 输入格式，我们需要小心设置参数
    LOG_DEBUG("Configuring FFmpeg parameters");

    // 设置分辨率参数
    if (params.resolution.isValid()) {
        char resolution[32];
        snprintf(resolution, sizeof(resolution), "%dx%d", params.resolution.width(), params.resolution.height());
        int ret = av_dict_set(&options, "video_size", resolution, 0);
        if (ret < 0) {
            LOG_ERROR("set video size failed: {}", ret);
            av_dict_free(&options);
            return nullptr;
        }
        LOG_DEBUG("Set video_size: {}", resolution);
    }

    // 使用 av_dict_set_int 设置帧率
    if (params.frameRate > 0) {
        int ret = av_dict_set_int(&options, "framerate", params.frameRate, 0);
        if (ret < 0) {
            LOG_ERROR("set frameRate failed: {}", ret);
            av_dict_free(&options);
            return nullptr;
        }
        LOG_INFO("Set video frameRate: {}", params.frameRate);
    }

    // 设置输入格式
    if (!params.pixelFormat.isEmpty()) {
        const char* format = params.pixelFormat.toUtf8().constData();
        int ret = av_dict_set(&options, "input_format", format, 0);
        if (ret < 0) {
            LOG_ERROR("set video format failed: {}", ret);
            av_dict_free(&options);
            return nullptr;
        }
        LOG_INFO("Set video format: {}", format);
    }

    return options;
}

