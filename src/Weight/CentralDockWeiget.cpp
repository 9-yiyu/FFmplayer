// CentralTabWeiget.cpp

#include <QVBoxLayout>
#include <QHBoxLayout>
#include "CentralDockWeiget.h"
#include "QFont"
#include "../FFmplayer/CameraDetectorAdapter.h"
#include "../Log/Log.h"
#include <QTimer>
#include <QSettings>

CentralTabWidget::CentralTabWidget(QWidget *parent) {
    QFont myfont;
    myfont.setPointSize(12);
    this->setFont(myfont);
    this->setIsFixedSize(true);
    this->setAppBarHeight(0);
    this->setMinimumWidth(350);

    // 初始化摄像头适配器
    m_cameraAdapter = new CameraDetectorAdapter(this);
    m_audioAdapter=new AudioDetectorAdpter(this);

    // 初始化组件
    initializeComponents();
    initUI();
    // 从适配器获取摄像头列表并填充到组合框
    populateCameraComboFromAdapter();
    // 从适配器获取音频设备列表并填充到组合框
    populateAudioComBoFromAdapter();
    // 加载音频配置
    loadAudioConfig();
    initConnections();
}

CentralTabWidget::~CentralTabWidget()
{
}

// 组件初始化函数
void CentralTabWidget::initializeComponents() {
    // 初始化所有组件
    cameraComboBox = new ElaComboBox();
    startCameraBtn = new ElaToggleButton();
    resolutionComboBox = new ElaComboBox();
    frameRateComboBox = new ElaComboBox();
    formatComboBox = new ElaComboBox();  // 初始化格式组合框
    startCameraBtn->setIsToggled(false);
    // 设置初始值
    startCameraBtn->setText("启动摄像头");

    // 分辨率选项
    resolutionComboBox->addItem("640x480", "640x480");
    resolutionComboBox->addItem("1280x720", "1280x720");
    resolutionComboBox->addItem("1920x1080", "1920x1080");

    // 帧率选项
    frameRateComboBox->addItem("15 FPS", 15);
    frameRateComboBox->addItem("30 FPS", 30);
    frameRateComboBox->addItem("60 FPS", 60);

    // 格式选项
    formatComboBox->addItem("默认格式", "default_format");

    // 初始化音频相关组件
    audioDeviceComboBox = new ElaComboBox();
    sampleRateComboBox = new ElaComboBox();
    bitDepthComboBox = new ElaComboBox();
    channelsComboBox = new ElaComboBox();
    currentAudioDeviceText = new ElaText();
    currentSampleRateText = new ElaText();
    currentBitDepthText = new ElaText();
    currentChannelsText = new ElaText();

    // 设置初始值
    currentAudioDeviceText->setText("当前音频设备: 未选择");
    currentAudioDeviceText->setTextPixelSize(12);
    currentSampleRateText->setText("采样率: 44100 Hz");
    currentSampleRateText->setTextPixelSize(12);
    currentBitDepthText->setText("位深度: 16 bit");
    currentBitDepthText->setTextPixelSize(12);
    currentChannelsText->setText("声道数: 2");
    currentChannelsText->setTextPixelSize(12);

    // 默认音频参数选项
    sampleRateComboBox->addItem("44100 Hz", 44100);
    sampleRateComboBox->addItem("48000 Hz", 48000);
    sampleRateComboBox->addItem("96000 Hz", 96000);
    bitDepthComboBox->addItem("8 bit", 8);
    bitDepthComboBox->addItem("16 bit", 16);
    bitDepthComboBox->addItem("24 bit", 24);
    bitDepthComboBox->addItem("32 bit", 32);
    channelsComboBox->addItem("1 (单声道)", 1);
    channelsComboBox->addItem("2 (立体声)", 2);
    channelsComboBox->addItem("4 (四声道)", 4);
    channelsComboBox->addItem("6 (5.1环绕声)", 6);
}

void CentralTabWidget::initUI()
{
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // 直接创建设备控制面板
    createDeviceControls();

    // 添加分割线
    ElaWidget *separator = new ElaWidget();
    separator->setFixedHeight(2);
    separator->setStyleSheet("background-color: #E0E0E0;");
    mainLayout->addWidget(separator);

    // 创建音频控制面板
    createAudioControls();
}

void CentralTabWidget::createDeviceControls() {
    // 摄像头选择行
    QHBoxLayout *cameraSelectLayout = new QHBoxLayout();
    cameraSelectLayout->setSpacing(10);
    ElaText *cameraText = new ElaText();
    cameraText->setText("摄像头:");
    cameraText->setTextPixelSize(12);
    cameraSelectLayout->addWidget(cameraText);
    cameraSelectLayout->addWidget(cameraComboBox, 2);
    cameraSelectLayout->addWidget(startCameraBtn, 1);
    mainLayout->addLayout(cameraSelectLayout);

    // 分辨率设置行
    QHBoxLayout *resolutionLayout = new QHBoxLayout();
    resolutionLayout->setSpacing(10);
    currentResolutionText = new ElaText();
    currentResolutionText->setText("分辨率:");
    currentResolutionText->setTextPixelSize(12);
    resolutionLayout->addWidget(currentResolutionText);
    resolutionLayout->addWidget(resolutionComboBox, 2);
    mainLayout->addLayout(resolutionLayout);

    // 帧率设置行
    QHBoxLayout *frameRateLayout = new QHBoxLayout();
    frameRateLayout->setSpacing(10);
    currentFrameRateText = new ElaText();
    currentFrameRateText->setText("帧率:  ");
    currentFrameRateText->setTextPixelSize(12);
    frameRateLayout->addWidget(currentFrameRateText);
    frameRateLayout->addWidget(frameRateComboBox, 2);
    mainLayout->addLayout(frameRateLayout);

    // 格式设置行
    QHBoxLayout *formatLayout = new QHBoxLayout();
    formatLayout->setSpacing(10);
    ElaText *formatText = new ElaText();
    formatText->setText("格式:");
    formatText->setTextPixelSize(12);
    formatLayout->addWidget(formatText);
    formatLayout->addWidget(formatComboBox, 2);
    mainLayout->addLayout(formatLayout);

    // 添加分割线
    mainLayout->addSpacing(10);

    // 状态显示区域
    currentCameraText = new ElaText("当前摄像头: 未选择");
    currentCameraText->setTextPixelSize(12);

    mainLayout->addWidget(currentCameraText);
}

void CentralTabWidget::createAudioControls() {
    // 添加标题
    ElaText *audioTitleText = new ElaText();
    audioTitleText->setText("音频设置");
    audioTitleText->setTextPixelSize(14);
    audioTitleText->setStyleSheet("font-weight: 600;");
    mainLayout->addWidget(audioTitleText);

    // 添加间距
    mainLayout->addSpacing(10);

    // 音频设备选择行
    QHBoxLayout *audioDeviceLayout = new QHBoxLayout();
    audioDeviceLayout->setSpacing(10);
    ElaText *audioDeviceText = new ElaText();
    audioDeviceText->setText("音频设备:");
    audioDeviceText->setTextPixelSize(12);
    audioDeviceLayout->addWidget(audioDeviceText);
    audioDeviceLayout->addWidget(audioDeviceComboBox, 2);
    mainLayout->addLayout(audioDeviceLayout);

    // 采样率设置行
    QHBoxLayout *sampleRateLayout = new QHBoxLayout();
    sampleRateLayout->setSpacing(10);
    ElaText *sampleRateText = new ElaText();
    sampleRateText->setText("采样率:");
    sampleRateText->setTextPixelSize(12);
    sampleRateLayout->addWidget(sampleRateText);
    sampleRateLayout->addWidget(sampleRateComboBox, 2);
    mainLayout->addLayout(sampleRateLayout);

    // 位深度设置行
    QHBoxLayout *bitDepthLayout = new QHBoxLayout();
    bitDepthLayout->setSpacing(10);
    ElaText *bitDepthText = new ElaText();
    bitDepthText->setText("位深度:");
    bitDepthText->setTextPixelSize(12);
    bitDepthLayout->addWidget(bitDepthText);
    bitDepthLayout->addWidget(bitDepthComboBox, 2);
    mainLayout->addLayout(bitDepthLayout);

    // 声道数设置行
    QHBoxLayout *channelsLayout = new QHBoxLayout();
    channelsLayout->setSpacing(10);
    ElaText *channelsText = new ElaText();
    channelsText->setText("声道数:");
    channelsText->setTextPixelSize(12);
    channelsLayout->addWidget(channelsText);
    channelsLayout->addWidget(channelsComboBox, 2);
    mainLayout->addLayout(channelsLayout);

    // 添加分割线
    mainLayout->addSpacing(10);

    // 音频状态显示区域
    mainLayout->addWidget(currentAudioDeviceText);

    // 添加弹簧使组件集中在上方
    mainLayout->addStretch();
}

void CentralTabWidget::onStartCameraClicked(bool checked)
{
    if (checked) {
        // 启动摄像头逻辑
        QString cameraId = cameraComboBox->currentData().toString();
        QString resolution = resolutionComboBox->currentData().toString();
        QString deviceName = cameraComboBox->currentText();
        int frameRate = frameRateComboBox->currentData().toInt();

        if (cameraId.isEmpty()) {
            // 显示错误消息
            currentCameraText->setText("错误: 请选择一个摄像头");
            currentCameraText->setStyleSheet("color: #E74C3C; font-weight: 500;");

            // 恢复按钮状态
            startCameraBtn->setIsToggled(false);

            // 延迟恢复默认样式
            QTimer::singleShot(1000, [this]() {
                currentCameraText->setText("当前摄像头: 未选择");
                currentCameraText->setStyleSheet("color: #666666;");
            });
            return;
        }

        // 发射信号
        CameraConfig config;
        config.deviceName = deviceName;
        config.cameraId = cameraId;
        config.resolution = resolution;
        config.frameRate = frameRate;
        config.isActive = true;

        emit startCameraRequested(config);

        // 更新状态管理
        m_cameraStarted = true;
        m_currentCameraId = cameraId;

        // 显示成功消息
        currentCameraText->setText("正在启动摄像头...");
        currentCameraText->setStyleSheet("color: #27AE60; font-weight: 500;");

        // 更新按钮文本
        startCameraBtn->setText("停止摄像头");
        startCameraBtn->setStyleSheet(R"(
            ElaToggleButton {
                background-color: #E74C3C;
                color: white;
                border-radius: 6px;
                padding: 0 16px;
            }
            ElaToggleButton:hover {
                background-color: #C0392B;
            }
            ElaToggleButton:pressed {
                background-color: #A93226;
            }
        )");

        // 延迟恢复默认样式
        QTimer::singleShot(1000, [this, deviceName]() {
            currentCameraText->setText(QString("当前摄像头: %1 (运行中)").arg(deviceName));
            currentCameraText->setStyleSheet("color: #27AE60; font-weight: 500;");
        });
    } else {
        // 停止摄像头逻辑
        if (m_cameraStarted) {
            // 停止摄像头
            emit stopCameraRequested(m_currentCameraId);

            // 更新状态管理
            m_cameraStarted = false;

            // 显示停止消息
            currentCameraText->setText("正在停止摄像头...");
            currentCameraText->setStyleSheet("color: #F39C12; font-weight: 500;");

            // 更新按钮文本
            startCameraBtn->setText("启动摄像头");
            startCameraBtn->setStyleSheet(R"(
                ElaToggleButton {
                    background-color: #4A90E2;
                    color: white;
                    border-radius: 6px;
                    padding: 0 16px;
                }
                ElaToggleButton:hover {
                    background-color: #357ABD;
                }
                ElaToggleButton:pressed {
                    background-color: #286090;
                }
            )");

            // 延迟恢复默认样式
            QTimer::singleShot(1000, [this]() {
                QString cameraName = cameraComboBox->currentText();
                currentCameraText->setText(QString("当前摄像头: %1 (已停止)").arg(cameraName));
                currentCameraText->setStyleSheet("color: #95A5A6; font-weight: 500;");
            });
        } else {
            // 如果实际上没有启动，重新设置按钮为选中状态
            startCameraBtn->setIsToggled(true);
        }
    }
}



void CentralTabWidget::onCurrentCameraChanged(int index)
{
    if (index < 0) return;
    QString cameraName = cameraComboBox->itemText(index);
    QString cameraId = cameraComboBox->itemData(index).toString();
    LOG_INFO("Selected camera: Name={}, ID={}", cameraName.toStdString(), cameraId.toStdString());
    
    // 检查摄像头是否正在运行
    if (m_cameraStarted) {
        // 如果正在运行，提示用户需要先停止
        currentCameraText->setText("错误: 请先停止当前运行的摄像头");
        currentCameraText->setStyleSheet("color: #E74C3C; font-weight: 500;");
        
        // 延迟恢复默认样式
        QTimer::singleShot(1000, [this]() {
            QString currentCameraName = cameraComboBox->currentText();
            currentCameraText->setText(QString("当前摄像头: %1 (运行中)").arg(currentCameraName));
            currentCameraText->setStyleSheet("color: #27AE60; font-weight: 500;");
        });
        return;
    }
    
    // 更新状态显示
    currentCameraText->setText(QString("当前摄像头: %1").arg(cameraName));
    currentCameraText->setStyleSheet("color: #4A90E2; font-weight: 500;");
    
    // 延迟恢复默认样式
    QTimer::singleShot(500, [this]() {
        currentCameraText->setStyleSheet("color: #666666;");
    });

   updateCameraParameters();
}



void CentralTabWidget::initConnections()
{
    connect(startCameraBtn, &ElaToggleButton::toggled,
            this, &CentralTabWidget::onStartCameraClicked);

    connect(cameraComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onCurrentCameraChanged);

    // 音频相关的信号和槽连接
    connect(audioDeviceComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onCurrentAudioDeviceChanged);

    connect(sampleRateComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onAudioParameterChanged);

    connect(bitDepthComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onAudioParameterChanged);

    connect(channelsComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onAudioParameterChanged);
}

void CentralTabWidget::populateCameraComboFromAdapter()
{
    if (m_cameraAdapter && cameraComboBox) {
        // 使用适配器的新功能填充摄像头组合框
        m_cameraAdapter->populateCameraComboBox(cameraComboBox);
        
        // 填充完成后，自动更新默认选中摄像头的参数
        if (cameraComboBox->count() > 0) {
            // 确保有选中项
            if (cameraComboBox->currentIndex() < 0) {
                cameraComboBox->setCurrentIndex(0);
            }
            // 手动更新参数
            updateCameraParameters();
            LOG_INFO("Auto-updated camera parameters for default selected camera");
        }
    }
}

void CentralTabWidget::updateCameraParameters()
{
    if (!m_cameraAdapter || !cameraComboBox) {
        LOG_WARNING("Camera adapter or camera combo box is null");
        return;
    }

    // 获取当前选中的摄像头名称和ID
    QString cameraName = cameraComboBox->currentText();  // 获取显示名称
    QString cameraId = cameraComboBox->currentData().toString();  // 获取存储的ID

    LOG_INFO("Updating parameters for camera: Name={}, ID={}",
             cameraName.toStdString(), cameraId.toStdString());

    if (cameraId.isEmpty()) {
        LOG_WARNING("Camera ID is empty, cannot update parameters");
        return;
    }

    // 更新分辨率选项
    if (resolutionComboBox) {
        try {
            resolutionComboBox->clear();
            LOG_DEBUG("Getting supported resolutions for camera: {}", cameraId.toStdString());

            auto resolutions = m_cameraAdapter->getSupportedResolutions(cameraId);

            LOG_DEBUG("Found {} supported resolutions", resolutions.size());

            if (resolutions.isEmpty()) {
                LOG_WARNING("No supported resolutions found, using defaults");
                resolutionComboBox->addItem("640x480", "640x480");
                resolutionComboBox->addItem("1280x720", "1280x720");
                resolutionComboBox->addItem("1920x1080", "1920x1080");
            } else {
                for (const auto& resolution : resolutions) {
                    QString resolutionStr = QString("%1x%2").arg(resolution.first).arg(resolution.second);
                    LOG_DEBUG("Adding resolution: {}", resolutionStr.toStdString());
                    resolutionComboBox->addItem(resolutionStr, resolutionStr);
                }
            }
        } catch (...) {
            LOG_ERROR("Error occurred while updating resolution options");
            // 出错时使用默认选项
            resolutionComboBox->clear();
            resolutionComboBox->addItem("640x480", "640x480");
            resolutionComboBox->addItem("1280x720", "1280x720");
            resolutionComboBox->addItem("1920x1080", "1920x1080");
        }
    }

    // 更新帧率选项
    if (frameRateComboBox) {
        try {
            frameRateComboBox->clear();
            LOG_DEBUG("Getting supported frame rates for camera: {}", cameraId.toStdString());

            auto frameRates = m_cameraAdapter->getSupportedFrameRates(cameraId);

            LOG_DEBUG("Found {} supported frame rates", frameRates.size());

            if (frameRates.isEmpty()) {
                LOG_WARNING("No supported frame rates found, using defaults");
                frameRateComboBox->addItem("15 FPS", 15);
                frameRateComboBox->addItem("30 FPS", 30);
                frameRateComboBox->addItem("60 FPS", 60);
            } else {
                for (int frameRate : frameRates) {
                    QString frameRateStr = QString("%1 FPS").arg(frameRate);
                    LOG_DEBUG("Adding frame rate: {}", frameRateStr.toStdString());
                    frameRateComboBox->addItem(frameRateStr, frameRate);
                }
            }
        } catch (...) {
            LOG_ERROR("Error occurred while updating frame rate options");
            // 出错时使用默认选项
            frameRateComboBox->clear();
            frameRateComboBox->addItem("15 FPS", 15);
            frameRateComboBox->addItem("30 FPS", 30);
            frameRateComboBox->addItem("60 FPS", 60);
        }
    }

    // 更新格式选项
    if (formatComboBox) {
        try {
            formatComboBox->clear();
            LOG_DEBUG("Getting supported formats for camera: {}", cameraId.toStdString());

            auto formats = m_cameraAdapter->getSupportedFormats(cameraId);

            LOG_DEBUG("Found {} supported formats", formats.size());

            if (formats.isEmpty()) {
                LOG_WARNING("No supported formats found, using defaults");
                formatComboBox->addItem("YUV", "YUV");
                formatComboBox->addItem("RGB", "RGB");
                formatComboBox->addItem("MJPG", "MJPG");
                formatComboBox->addItem("NV12", "NV12");
            } else {
                for (const QString& format : formats) {
                    LOG_DEBUG("Adding format: {}", format.toStdString());
                    formatComboBox->addItem(format, format);
                }
            }
        } catch (...) {
            LOG_ERROR("Error occurred while updating format options");
            // 出错时使用默认选项
            formatComboBox->clear();
            formatComboBox->addItem("YUV", "YUV");
            formatComboBox->addItem("RGB", "RGB");
            formatComboBox->addItem("MJPG", "MJPG");
            formatComboBox->addItem("NV12", "NV12");
        }
    }

    LOG_INFO("Successfully updated camera parameters for: {}", cameraName.toStdString());
}

void CentralTabWidget::onCameraSelectionChanged() {

}

void CentralTabWidget::onCurrentAudioDeviceChanged(int index) {
    if (index < 0) return;
    QString deviceName = audioDeviceComboBox->itemText(index);
    QString deviceId = audioDeviceComboBox->itemData(index).toString();
    LOG_INFO("Selected audio device: Name={}, ID={}", deviceName.toStdString(), deviceId.toStdString());
    
    if (deviceId.isEmpty()) {
        currentAudioDeviceText->setText("错误: 请选择一个有效的音频设备");
        currentAudioDeviceText->setStyleSheet("color: #E74C3C; font-weight: 500;");
        
        // 延迟恢复默认样式
        QTimer::singleShot(1000, [this]() {
            currentAudioDeviceText->setText("当前音频设备: 未选择");
            currentAudioDeviceText->setStyleSheet("color: #666666;");
        });
        return;
    }
    
    // 更新状态显示
    currentAudioDeviceText->setText(QString("当前音频设备: %1").arg(deviceName));
    currentAudioDeviceText->setStyleSheet("color: #4A90E2; font-weight: 500;");
    
    // 延迟恢复默认样式
    QTimer::singleShot(500, [this]() {
        currentAudioDeviceText->setStyleSheet("color: #666666;");
    });

    // 更新音频参数
    updateAudioParameters();

    // 发射音频设备选择信号
    emit audioDeviceSelected(deviceId);
    LOG_INFO("Emitted audio device selected signal with ID: {}", deviceId.toStdString());

    // 保存音频配置
    saveAudioConfig();
}

void CentralTabWidget::onAudioParameterChanged() {
    // 获取当前音频参数
    int sampleRate = sampleRateComboBox->currentData().toInt();
    int bitDepth = bitDepthComboBox->currentData().toInt();
    int channels = channelsComboBox->currentData().toInt();

    // 更新音频参数的显示
    currentSampleRateText->setText(QString("采样率: %1 Hz").arg(sampleRate));
    currentBitDepthText->setText(QString("位深度: %1 bit").arg(bitDepth));
    currentChannelsText->setText(QString("声道数: %1").arg(channels));

    // 发射音频参数更新信号
    AudioParameters params;
    params.sampleRate = sampleRate;
    params.channels = channels;
    // 根据位深度设置采样格式
    if (bitDepth == 8) {
        params.sampleFormat = AudioSampleFormat::S8;
    } else if (bitDepth == 16) {
        params.sampleFormat = AudioSampleFormat::S16;
    } else if (bitDepth == 24) {
        params.sampleFormat = AudioSampleFormat::S32;
    } else if (bitDepth == 32) {
        params.sampleFormat = AudioSampleFormat::FLOAT;
    }

    emit audioParametersUpdated(params);
    LOG_INFO("Emitted audio parameters updated signal with sampleRate={}, channels={}, bitDepth={}",
             sampleRate, channels, bitDepth);

    // 保存音频配置
    saveAudioConfig();
}

void CentralTabWidget::loadAudioConfig() {
    try {
        QSettings settings("FFmplayer", "AudioConfig");
        
        // 加载音频设备ID
        QString savedDeviceId = settings.value("deviceId", "").toString();
        if (!savedDeviceId.isEmpty()) {
            // 尝试在组合框中找到对应的设备
            for (int i = 0; i < audioDeviceComboBox->count(); ++i) {
                if (audioDeviceComboBox->itemData(i).toString() == savedDeviceId) {
                    audioDeviceComboBox->setCurrentIndex(i);
                    LOG_INFO("Loaded saved audio device: {}", savedDeviceId.toStdString());
                    break;
                }
            }
        }
        
        // 加载音频参数
        int savedSampleRate = settings.value("sampleRate", 44100).toInt();
        int savedBitDepth = settings.value("bitDepth", 16).toInt();
        int savedChannels = settings.value("channels", 2).toInt();
        
        // 尝试在组合框中找到对应的参数
        for (int i = 0; i < sampleRateComboBox->count(); ++i) {
            if (sampleRateComboBox->itemData(i).toInt() == savedSampleRate) {
                sampleRateComboBox->setCurrentIndex(i);
                break;
            }
        }
        
        for (int i = 0; i < bitDepthComboBox->count(); ++i) {
            if (bitDepthComboBox->itemData(i).toInt() == savedBitDepth) {
                bitDepthComboBox->setCurrentIndex(i);
                break;
            }
        }
        
        for (int i = 0; i < channelsComboBox->count(); ++i) {
            if (channelsComboBox->itemData(i).toInt() == savedChannels) {
                channelsComboBox->setCurrentIndex(i);
                break;
            }
        }
        
        LOG_INFO("Loaded audio config: sampleRate={}, bitDepth={}, channels={}",
                 savedSampleRate, savedBitDepth, savedChannels);
    } catch (...) {
        LOG_ERROR("Error occurred while loading audio config");
    }
}

void CentralTabWidget::saveAudioConfig() {
    try {
        QSettings settings("FFmplayer", "AudioConfig");
        
        // 保存音频设备ID
        QString deviceId = audioDeviceComboBox->currentData().toString();
        settings.setValue("deviceId", deviceId);
        
        // 保存音频参数
        int sampleRate = sampleRateComboBox->currentData().toInt();
        int bitDepth = bitDepthComboBox->currentData().toInt();
        int channels = channelsComboBox->currentData().toInt();
        
        settings.setValue("sampleRate", sampleRate);
        settings.setValue("bitDepth", bitDepth);
        settings.setValue("channels", channels);
        
        LOG_INFO("Saved audio config: deviceId={}, sampleRate={}, bitDepth={}, channels={}",
                 deviceId.toStdString(), sampleRate, bitDepth, channels);
    } catch (...) {
        LOG_ERROR("Error occurred while saving audio config");
    }
}

void CentralTabWidget::populateAudioComBoFromAdapter() {
    if (m_audioAdapter && audioDeviceComboBox) {
        try {
            // 清空现有选项
            audioDeviceComboBox->clear();
            
            // 获取音频输入设备列表
            QStringList audioDevices = m_audioAdapter->getAudioInputDevices();
            
            if (audioDevices.isEmpty()) {
                LOG_WARNING("No audio input devices found");
                audioDeviceComboBox->addItem("无可用音频设备", "");
                currentAudioDeviceText->setText("当前音频设备: 无可用设备");
                currentAudioDeviceText->setStyleSheet("color: #95A5A6; font-weight: 500;");
            } else {
                LOG_INFO("Found {} audio input devices", audioDevices.size());
                
                // 添加设备到组合框
                for (int i = 0; i < audioDevices.size(); ++i) {
                    QString deviceName = audioDevices[i];
                    // 由于AudioDetectorAdpter目前只提供了设备名称列表，我们暂时使用设备名称作为ID
                    // 后续可以根据实际情况修改，使用设备ID
                    audioDeviceComboBox->addItem(deviceName, deviceName);
                    LOG_DEBUG("Added audio device: {}", deviceName.toStdString());
                }
                
                // 确保有选中项
                if (audioDeviceComboBox->count() > 0) {
                    if (audioDeviceComboBox->currentIndex() < 0) {
                        audioDeviceComboBox->setCurrentIndex(0);
                    }
                    // 手动更新参数
                    updateAudioParameters();
                    LOG_INFO("Auto-updated audio parameters for default selected device");
                }
            }
        } catch (...) {
            LOG_ERROR("Error occurred while populating audio device combo box");
            audioDeviceComboBox->addItem("获取设备列表失败", "");
            currentAudioDeviceText->setText("当前音频设备: 获取失败");
            currentAudioDeviceText->setStyleSheet("color: #E74C3C; font-weight: 500;");
        }
    }
}

void CentralTabWidget::updateAudioParameters() {
    if (!m_audioAdapter || !audioDeviceComboBox) {
        LOG_WARNING("Audio adapter or audio device combo box is null");
        return;
    }

    // 获取当前选中的音频设备名称和ID
    QString deviceName = audioDeviceComboBox->currentText();
    QString deviceId = audioDeviceComboBox->currentData().toString();

    LOG_INFO("Updating parameters for audio device: Name={}, ID={}",
             deviceName.toStdString(), deviceId.toStdString());

    if (deviceId.isEmpty()) {
        LOG_WARNING("Audio device ID is empty, cannot update parameters");
        return;
    }

    // 更新状态显示
    currentAudioDeviceText->setText(QString("当前音频设备: %1").arg(deviceName));
    currentAudioDeviceText->setStyleSheet("color: #4A90E2; font-weight: 500;");
    
    // 延迟恢复默认样式
    QTimer::singleShot(500, [this]() {
        currentAudioDeviceText->setStyleSheet("color: #666666;");
    });

    // 更新音频参数的显示
    int sampleRate = sampleRateComboBox->currentData().toInt();
    int bitDepth = bitDepthComboBox->currentData().toInt();
    int channels = channelsComboBox->currentData().toInt();

    currentSampleRateText->setText(QString("采样率: %1 Hz").arg(sampleRate));
    currentBitDepthText->setText(QString("位深度: %1 bit").arg(bitDepth));
    currentChannelsText->setText(QString("声道数: %1").arg(channels));

    // 发射音频参数更新信号
    AudioParameters params;
    params.sampleRate = sampleRate;
    params.channels = channels;
    // 根据位深度设置采样格式
    if (bitDepth == 8) {
        params.sampleFormat = AudioSampleFormat::S8;
    } else if (bitDepth == 16) {
        params.sampleFormat = AudioSampleFormat::S16;
    } else if (bitDepth == 24) {
        params.sampleFormat = AudioSampleFormat::S32;
    } else if (bitDepth == 32) {
        params.sampleFormat = AudioSampleFormat::FLOAT;
    }

    emit audioParametersUpdated(params);
    LOG_INFO("Emitted audio parameters updated signal with sampleRate={}, channels={}, bitDepth={}",
             sampleRate, channels, bitDepth);
}






