// CentralTabWeiget.cpp

#include <QVBoxLayout>
#include "CentralDockWeiget.h"
#include "QFont"
#include "../Log/Log.h"
#include <QTimer>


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
    startAudioBtn = new ElaToggleButton();
    startRecordBtn= new ElaToggleButton();
    resolutionComboBox = new ElaComboBox();
    frameRateComboBox = new ElaComboBox();
    formatComboBox = new ElaComboBox();  // 初始化格式组合框
    startCameraBtn->setIsToggled(false);
    startAudioBtn->setIsToggled(false);
    // 设置初始值
    startCameraBtn->setText("启动摄像头");
    startAudioBtn->setText("启动音频");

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
    channelsComboBox = new ElaComboBox();
    sampleFormatComboBox = new ElaComboBox();
    currentAudioDeviceText = new ElaText(); // 添加这行代码
    currentAudioDeviceText->setText("当前音频设备: 未选择");
    currentAudioDeviceText->setTextPixelSize(12);
    
    // 初始化采样率选项
    sampleRateComboBox->addItem("44.1 kHz", 44100);
    sampleRateComboBox->addItem("48 kHz", 48000);
    sampleRateComboBox->addItem("96 kHz", 96000);
    
    // 初始化声道数选项
    channelsComboBox->addItem("1 (单声道)", 1);
    channelsComboBox->addItem("2 (立体声)", 2);
    
    // 初始化采样格式选项
    sampleFormatComboBox->addItem("8位", 8);
    sampleFormatComboBox->addItem("16位", 16);
    sampleFormatComboBox->addItem("24位", 24);
    sampleFormatComboBox->addItem("32位", 32);
    
    //初始化录制按钮
    startRecordBtn->setIsToggled(false);
    startRecordBtn->setText("开始录制");
    // 设置初始值
    currentAudioDeviceText->setText("当前音频设备: 未选择");
    currentAudioDeviceText->setTextPixelSize(12);



}

void CentralTabWidget::initUI()
{
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // 创建整合的控制面板
    createCombinedControls();

}

void CentralTabWidget::createCombinedControls() {
    // 视频设置标题
    ElaText *videoTitleText = new ElaText();
    videoTitleText->setText("视频设置");
    videoTitleText->setTextPixelSize(14);
    videoTitleText->setStyleSheet("font-weight: 600;");
    mainLayout->addWidget(videoTitleText);

    mainLayout->addSpacing(10);

    // 摄像头选择行
    QHBoxLayout *cameraSelectLayout = new QHBoxLayout();
    cameraSelectLayout->setSpacing(10);
    ElaText *cameraText = new ElaText();
    cameraText->setText("摄像头:");
    cameraText->setTextPixelSize(12);
    cameraText->setStyleSheet("font-family: 'Microsoft YaHei';");
    cameraSelectLayout->addWidget(cameraText);
    cameraSelectLayout->addWidget(cameraComboBox, 2);
    mainLayout->addLayout(cameraSelectLayout);

    QHBoxLayout *resolutionLayout = new QHBoxLayout();
    resolutionLayout->setSpacing(10);
    currentResolutionText = new ElaText();
    currentResolutionText->setText("分辨率:");
    currentResolutionText->setTextPixelSize(12);
    currentResolutionText->setStyleSheet("font-family: 'Microsoft YaHei';");
    resolutionLayout->addWidget(currentResolutionText);
    resolutionLayout->addWidget(resolutionComboBox, 2);
    mainLayout->addLayout(resolutionLayout);

    QHBoxLayout *frameRateLayout = new QHBoxLayout();
    frameRateLayout->setSpacing(10);
    currentFrameRateText = new ElaText();
    currentFrameRateText->setText("帧率:  ");
    currentFrameRateText->setTextPixelSize(12);
    currentFrameRateText->setStyleSheet("font-family: 'Microsoft YaHei';");
    frameRateLayout->addWidget(currentFrameRateText);
    frameRateLayout->addWidget(frameRateComboBox, 2);
    mainLayout->addLayout(frameRateLayout);

    QHBoxLayout *formatLayout = new QHBoxLayout();
    formatLayout->setSpacing(10);
    ElaText *formatText = new ElaText();
    formatText->setText("格式:");
    formatText->setTextPixelSize(12);
    formatText->setStyleSheet("font-family: 'Microsoft YaHei';");
    formatLayout->addWidget(formatText);
    formatLayout->addWidget(formatComboBox, 2);
    mainLayout->addLayout(formatLayout);

    mainLayout->addSpacing(10);

    currentCameraText = new ElaText("当前摄像头: 未选择");
    currentCameraText->setTextPixelSize(12);
    currentCameraText->setStyleSheet("font-family: 'Microsoft YaHei';");
    mainLayout->addWidget(currentCameraText);

    // 添加分割线
    ElaWidget *separator = new ElaWidget();
    separator->setFixedHeight(2);
    separator->setStyleSheet("background-color: #E0E0E0;");
    mainLayout->addWidget(separator);

    // 音频设置

    ElaText *audioTitleText = new ElaText();
    audioTitleText->setText("音频设置");
    audioTitleText->setTextPixelSize(14);
    audioTitleText->setStyleSheet("font-weight: 600; font-family: 'Microsoft YaHei';");
    mainLayout->addWidget(audioTitleText);

    mainLayout->addSpacing(10);

    QHBoxLayout *audioDeviceLayout = new QHBoxLayout();
    audioDeviceLayout->setSpacing(10);
    ElaText *audioDeviceText = new ElaText();
    audioDeviceText->setText("音频设备: ");
    audioDeviceText->setTextPixelSize(12);
    audioDeviceText->setStyleSheet("font-family: 'Microsoft YaHei';");
    audioDeviceLayout->addWidget(audioDeviceText);
    audioDeviceLayout->addWidget(audioDeviceComboBox, 2);
    mainLayout->addLayout(audioDeviceLayout);

    // 采样率选择行
    QHBoxLayout *sampleRateLayout = new QHBoxLayout();
    sampleRateLayout->setSpacing(10);
    ElaText *sampleRateText = new ElaText();
    sampleRateText->setText("采样率: ");
    sampleRateText->setTextPixelSize(12);
    sampleRateText->setStyleSheet("font-family: 'Microsoft YaHei';");
    sampleRateLayout->addWidget(sampleRateText);
    sampleRateLayout->addWidget(sampleRateComboBox, 2);
    mainLayout->addLayout(sampleRateLayout);

    // 声道数选择行
    QHBoxLayout *channelsLayout = new QHBoxLayout();
    channelsLayout->setSpacing(10);
    ElaText *channelsText = new ElaText();
    channelsText->setText("声道数: ");
    channelsText->setTextPixelSize(12);
    channelsText->setStyleSheet("font-family: 'Microsoft YaHei';");
    channelsLayout->addWidget(channelsText);
    channelsLayout->addWidget(channelsComboBox, 2);
    mainLayout->addLayout(channelsLayout);

    // 采样格式选择行
    QHBoxLayout *sampleFormatLayout = new QHBoxLayout();
    sampleFormatLayout->setSpacing(10);
    ElaText *sampleFormatText = new ElaText();
    sampleFormatText->setText("位深度: ");
    sampleFormatText->setTextPixelSize(12);
    sampleFormatText->setStyleSheet("font-family: 'Microsoft YaHei';");
    sampleFormatLayout->addWidget(sampleFormatText);
    sampleFormatLayout->addWidget(sampleFormatComboBox, 2);
    mainLayout->addLayout(sampleFormatLayout);

    mainLayout->addSpacing(10);

    currentAudioDeviceText->setStyleSheet("font-family: 'Microsoft YaHei';");
    mainLayout->addWidget(currentAudioDeviceText);

    mainLayout->addSpacing(15);

    // 视频和音频开关按钮行
    QHBoxLayout *deviceButtonLayout = new QHBoxLayout();
    deviceButtonLayout->setSpacing(10);
    startCameraBtn->setStyleSheet("font-family: 'Microsoft YaHei';");
    startAudioBtn->setStyleSheet("font-family: 'Microsoft YaHei';");
    deviceButtonLayout->addWidget(startCameraBtn, 1);
    deviceButtonLayout->addWidget(startAudioBtn, 1);
    mainLayout->addLayout(deviceButtonLayout);

    // 录制按钮行
    QHBoxLayout *recordButtonLayout = new QHBoxLayout();
    recordButtonLayout->setSpacing(10);
    startRecordBtn->setStyleSheet("font-family: 'Microsoft YaHei';");
    recordButtonLayout->addWidget(startRecordBtn, 1);
    mainLayout->addLayout(recordButtonLayout);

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
    
    // 先更新摄像头参数，确保获取到新摄像头的支持参数
    updateCameraParameters();
    
    // 检查摄像头是否正在运行
    if (m_cameraStarted) {
        // 如果正在运行，自动切换摄像头
        currentCameraText->setText("正在切换摄像头...");
        currentCameraText->setStyleSheet("color: #F39C12; font-weight: 500;");
        
        // 停止当前摄像头
        emit stopCameraRequested(m_currentCameraId);
        
        // 启动新摄像头（使用更新后的参数）
        QString resolution = resolutionComboBox->currentData().toString();
        int frameRate = frameRateComboBox->currentData().toInt();
        
        CameraConfig config;
        config.deviceName = cameraName;
        config.cameraId = cameraId;
        config.resolution = resolution;
        config.frameRate = frameRate;
        config.isActive = true;
        
        emit startCameraRequested(config);
        
        // 更新状态管理
        m_currentCameraId = cameraId;
        
        // 延迟恢复默认样式
        QTimer::singleShot(1000, [this, cameraName]() {
            currentCameraText->setText(QString("当前摄像头: %1 (运行中)").arg(cameraName));
            currentCameraText->setStyleSheet("color: #27AE60; font-weight: 500;");
        });
    } else {
        // 更新状态显示
        currentCameraText->setText(QString("当前摄像头: %1").arg(cameraName));
        currentCameraText->setStyleSheet("color: #4A90E2; font-weight: 500;");
        
        // 延迟恢复默认样式
        QTimer::singleShot(500, [this]() {
            currentCameraText->setStyleSheet("color: #666666;");
        });
    }
}



void CentralTabWidget::initConnections()
{
    connect(startCameraBtn, &ElaToggleButton::toggled,
            this, &CentralTabWidget::onStartCameraClicked);
    connect(startAudioBtn, &ElaToggleButton::toggled,
            this, &CentralTabWidget::onStartAudioClicked);

    connect(cameraComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onCurrentCameraChanged);

    // 音频相关的信号和槽连接
    connect(audioDeviceComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onCurrentAudioDeviceChanged);
    connect(startRecordBtn, &ElaToggleButton::toggled,
            this, &CentralTabWidget::onStartRecordClicked);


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
    QString deviceId = audioDeviceComboBox->currentData().toString();
    LOG_INFO("Selected audio device: Name={}, ID={}", deviceName.toStdString(), deviceId.toStdString());

    if (deviceId.isEmpty()) {
        currentAudioDeviceText->setText("错误: 请选择一个有效的音频设备");
        currentAudioDeviceText->setStyleSheet("color: #E74C3C; font-weight: 500;");
        QTimer::singleShot(1000, [this]() {
            currentAudioDeviceText->setText("当前音频设备: 未选择");
            currentAudioDeviceText->setStyleSheet("font-family: 'Microsoft YaHei';");
        });
        return;
    }

    // 更新状态显示
    currentAudioDeviceText->setText(QString("当前音频设备: %1").arg(deviceName));
    currentAudioDeviceText->setStyleSheet("color: #4A90E2; font-weight: 500;");
    QTimer::singleShot(500, [this]() {
        currentAudioDeviceText->setStyleSheet("font-family: 'Microsoft YaHei';");
    });

    // 更新音频设备ID
    m_currentAudioDeviceId = deviceId;

    // 更新音频参数组合框，使用真实的设备参数
    QList<AudioDeviceInfo> audioDevicesInfo = m_audioAdapter->getAudioInputDeviceInfo();
    for (const AudioDeviceInfo& deviceInfo : audioDevicesInfo) {
        if (deviceInfo.deviceId == deviceId) {
            // 更新采样率组合框
            sampleRateComboBox->clear();
            for (int sampleRate : deviceInfo.sampleRates) {
                QString sampleRateStr = QString("%1 Hz").arg(sampleRate);
                sampleRateComboBox->addItem(sampleRateStr, sampleRate);
            }

            // 更新位深度组合框
            sampleFormatComboBox->clear();
            for (int bitDepth : deviceInfo.bitDepths) {
                QString bitDepthStr = QString("%1位").arg(bitDepth);
                sampleFormatComboBox->addItem(bitDepthStr, bitDepth);
            }
            break;
        }
    }

    LOG_INFO("Emitted audio device selected signal with ID: {}", deviceId.toStdString());
}
void CentralTabWidget::populateAudioComBoFromAdapter() {
    if (m_audioAdapter && audioDeviceComboBox) {
        try {
            // 清空现有选项
            audioDeviceComboBox->clear();

            // 获取音频输入设备详细信息
            QList<AudioDeviceInfo> audioDevicesInfo = m_audioAdapter->getAudioInputDeviceInfo();

            if (audioDevicesInfo.isEmpty()) {
                LOG_WARNING("No audio input devices found");
                audioDeviceComboBox->addItem("无可用音频设备", "");
                currentAudioDeviceText->setText("当前音频设备: 无可用设备");
                currentAudioDeviceText->setStyleSheet("color: #95A5A6; font-weight: 500;");
            } else {
                LOG_INFO("Found {} audio input devices", audioDevicesInfo.size());

                // 添加设备到组合框
                for (const AudioDeviceInfo& deviceInfo : audioDevicesInfo) {
                    QString deviceName = deviceInfo.deviceName;
                    QString deviceId = deviceInfo.deviceId;
                    audioDeviceComboBox->addItem(deviceName, deviceId);
                    LOG_DEBUG("Added audio device: Name={}, ID={}", deviceName.toStdString(), deviceId.toStdString());
                }

                // 确保有选中项
                if (audioDeviceComboBox->count() > 0) {
                    if (audioDeviceComboBox->currentIndex() < 0) {
                        audioDeviceComboBox->setCurrentIndex(0);
                    }

                    // 更新音频参数组合框，使用真实的设备参数
                    if (!audioDevicesInfo.isEmpty()) {
                        const AudioDeviceInfo& firstDeviceInfo = audioDevicesInfo[0];

                        // 更新采样率组合框
                        sampleRateComboBox->clear();
                        for (int sampleRate : firstDeviceInfo.sampleRates) {
                            QString sampleRateStr = QString("%1 Hz").arg(sampleRate);
                            sampleRateComboBox->addItem(sampleRateStr, sampleRate);
                        }

                        // 更新位深度组合框
                        sampleFormatComboBox->clear();
                        for (int bitDepth : firstDeviceInfo.bitDepths) {
                            QString bitDepthStr = QString("%1位").arg(bitDepth);
                            sampleFormatComboBox->addItem(bitDepthStr, bitDepth);
                        }
                    }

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

void CentralTabWidget::onStartAudioClicked(bool checked) {
    if (checked) {
        // 启动音频逻辑
        QString audioDeviceId = audioDeviceComboBox->currentData().toString();
        QString deviceName = audioDeviceComboBox->currentText();

        if (audioDeviceId.isEmpty()) {
            // 显示错误消息
            currentAudioDeviceText->setText("错误: 请选择一个音频设备");
            currentAudioDeviceText->setStyleSheet("color: #E74C3C; font-weight: 500;");

            // 恢复按钮状态
            startAudioBtn->setIsToggled(false);

            // 延迟恢复默认样式
            QTimer::singleShot(1000, [this]() {
                currentAudioDeviceText->setText("当前音频设备: 未选择");
                currentAudioDeviceText->setStyleSheet("font-family: 'Microsoft YaHei';");
            });
            return;
        }

        // 获取音频参数
        int sampleRate = sampleRateComboBox->currentData().toInt();
        int channels = channelsComboBox->currentData().toInt();
        int bitDepth = sampleFormatComboBox->currentData().toInt();

        // 创建音频参数结构体
        AudioParameters params;
        params.sampleRate = sampleRate;
        params.channels = channels;
        
        // 根据位深度设置采样格式
        switch (bitDepth) {
        case 8:
            params.sampleFormat = AudioSampleFormat::S8;
            break;
        case 16:
            params.sampleFormat = AudioSampleFormat::S16;
            break;
        case 24:
            params.sampleFormat = AudioSampleFormat::S32;
            break;
        case 32:
            params.sampleFormat = AudioSampleFormat::FLOAT;
            break;
        default:
            params.sampleFormat = AudioSampleFormat::S16;
            break;
        }

        // 发射信号
        emit startAudioRequested(audioDeviceId, params);

        // 更新状态管理
        m_audioStarted = true;
        m_currentAudioDeviceId = audioDeviceId;

        // 显示成功消息
        currentAudioDeviceText->setText("正在启动音频...");
        currentAudioDeviceText->setStyleSheet("color: #27AE60; font-weight: 500;");

        // 更新按钮文本
        startAudioBtn->setText("停止音频");
        startAudioBtn->setStyleSheet(R"(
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
            currentAudioDeviceText->setText(QString("当前音频设备: %1 (运行中)").arg(deviceName));
            currentAudioDeviceText->setStyleSheet("color: #27AE60; font-weight: 500;");
        });
    } else {
        // 停止音频逻辑
        if (m_audioStarted) {
            // 停止音频
            emit stopAudioRequested(m_currentAudioDeviceId);

            // 更新状态管理
            m_audioStarted = false;

            // 显示停止消息
            currentAudioDeviceText->setText("正在停止音频...");
            currentAudioDeviceText->setStyleSheet("color: #F39C12; font-weight: 500;");

            // 更新按钮文本
            startAudioBtn->setText("启动音频");
            startAudioBtn->setStyleSheet(R"(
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
                QString deviceName = audioDeviceComboBox->currentText();
                currentAudioDeviceText->setText(QString("当前音频设备: %1 (已停止)").arg(deviceName));
                currentAudioDeviceText->setStyleSheet("color: #95A5A6; font-weight: 500;");
            });
        } else {
            // 如果实际上没有启动，重新设置按钮为选中状态
            startAudioBtn->setIsToggled(true);
        }
    }
}

void CentralTabWidget::onStartRecordClicked(bool checked) {
    if(checked)
    {

    }
}





