// CentralTabWeiget.cpp

#include <QVBoxLayout>
#include <QHBoxLayout>
#include "CentralDockWeiget.h"
#include "QFont"
#include "../FFmplayer/CameraDetectorAdapter.h"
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

    // 初始化组件
    initializeComponents();
    initUI();
    // 从适配器获取摄像头列表并填充到组合框

    populateCameraComboFromAdapter();
    initConnections();
}

CentralTabWidget::~CentralTabWidget()
{
}

// 组件初始化函数
void CentralTabWidget::initializeComponents() {
    // 初始化所有组件
    cameraComboBox = new ElaComboBox();
    microphoneComboBox = new ElaComboBox();
    startCameraBtn = new ElaToggleButton();
    startMicrophoneBtn = new ElaToggleButton();
    resolutionComboBox = new ElaComboBox();
    frameRateComboBox = new ElaComboBox();
    formatComboBox = new ElaComboBox();  // 初始化格式组合框
    startCameraBtn->setIsToggled(false);
    startMicrophoneBtn->setIsToggled(false);
    // 设置初始值
    startCameraBtn->setText("启动摄像头");
    startMicrophoneBtn->setText("启动麦克风");

    // 麦克风选项
    microphoneComboBox->addItem("默认麦克风", "default_mic");
    microphoneComboBox->addItem("USB麦克风", "usb_mic");
    microphoneComboBox->addItem("蓝牙麦克风", "bluetooth_mic");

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
}

void CentralTabWidget::initUI()
{
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // 直接创建设备控制面板
    createDeviceControls();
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

    // 麦克风控制区域
    // 麦克风选择行
    QHBoxLayout *micSelectLayout = new QHBoxLayout();
    micSelectLayout->setSpacing(10);
    ElaText *micText = new ElaText();
    micText->setText("麦克风:");
    micText->setTextPixelSize(12);
    micSelectLayout->addWidget(micText);
    micSelectLayout->addWidget(microphoneComboBox, 2);
    micSelectLayout->addWidget(startMicrophoneBtn, 1);
    mainLayout->addLayout(micSelectLayout);

    // 添加分割线
    mainLayout->addSpacing(10);

    // 状态显示区域
    currentCameraText = new ElaText("当前摄像头: 未选择");
    currentMicrophoneText = new ElaText("当前麦克风: 未选择");
    currentCameraText->setTextPixelSize(12);
    currentMicrophoneText->setTextPixelSize(12);

    mainLayout->addWidget(currentCameraText);
    mainLayout->addWidget(currentMicrophoneText);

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

void CentralTabWidget::onStartMicrophoneClicked(bool checked)
{
    if (checked) {
        // 启动麦克风逻辑
        QString selectedMicrophone = microphoneComboBox->currentData().toString();
        QString microphoneName = microphoneComboBox->currentText();

        if (selectedMicrophone.isEmpty()) {
            // 显示错误消息
            currentMicrophoneText->setText("错误: 请选择一个麦克风");
            currentMicrophoneText->setStyleSheet("color: #E74C3C; font-weight: 500;");

            // 恢复按钮状态
            startMicrophoneBtn->setIsToggled(false);

            // 延迟恢复默认样式
            QTimer::singleShot(1000, [this]() {
                currentMicrophoneText->setText("当前麦克风: 未选择");
                currentMicrophoneText->setStyleSheet("color: #666666;");
            });
            return;
        }

        emit startMicrophoneRequested(selectedMicrophone);

        // 更新状态管理
        m_microphoneStarted = true;
        m_currentMicrophoneId = selectedMicrophone;

        // 显示成功消息
        currentMicrophoneText->setText("正在启动麦克风...");
        currentMicrophoneText->setStyleSheet("color: #27AE60; font-weight: 500;");

        // 更新按钮文本
        startMicrophoneBtn->setText("停止麦克风");
        startMicrophoneBtn->setStyleSheet(R"(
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
        QTimer::singleShot(1000, [this, microphoneName]() {
            currentMicrophoneText->setText(QString("当前麦克风: %1 (运行中)").arg(microphoneName));
            currentMicrophoneText->setStyleSheet("color: #27AE60; font-weight: 500;");
        });
    } else {
        // 停止麦克风逻辑
        if (m_microphoneStarted) {
            // 停止麦克风
            emit stopMicrophoneRequested(m_currentMicrophoneId);

            // 更新状态管理
            m_microphoneStarted = false;

            // 显示停止消息
            currentMicrophoneText->setText("正在停止麦克风...");
            currentMicrophoneText->setStyleSheet("color: #F39C12; font-weight: 500;");

            // 更新按钮文本
            startMicrophoneBtn->setText("启动麦克风");
            startMicrophoneBtn->setStyleSheet(R"(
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
                QString microphoneName = microphoneComboBox->currentText();
                currentMicrophoneText->setText(QString("当前麦克风: %1 (已停止)").arg(microphoneName));
                currentMicrophoneText->setStyleSheet("color: #95A5A6; font-weight: 500;");
            });
        } else {
            // 如果实际上没有启动，重新设置按钮为选中状态
            startMicrophoneBtn->setIsToggled(true);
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

void CentralTabWidget::onCurrentMicrophoneChanged(int index)
{
    if (index < 0) return;
    QString microphoneName = microphoneComboBox->itemText(index);
    
    // 检查麦克风是否正在运行
    if (m_microphoneStarted) {
        // 如果正在运行，提示用户需要先停止
        currentMicrophoneText->setText("错误: 请先停止当前运行的麦克风");
        currentMicrophoneText->setStyleSheet("color: #E74C3C; font-weight: 500;");
        
        // 延迟恢复默认样式
        QTimer::singleShot(1000, [this]() {
            QString currentMicrophoneName = microphoneComboBox->currentText();
            currentMicrophoneText->setText(QString("当前麦克风: %1 (运行中)").arg(currentMicrophoneName));
            currentMicrophoneText->setStyleSheet("color: #27AE60; font-weight: 500;");
        });
        return;
    }
    
    // 更新状态显示
    currentMicrophoneText->setText(QString("当前麦克风: %1").arg(microphoneName));
    currentMicrophoneText->setStyleSheet("color: #4A90E2; font-weight: 500;");
    
    // 延迟恢复默认样式
    QTimer::singleShot(500, [this]() {
        currentMicrophoneText->setStyleSheet("color: #666666;");
    });
}

void CentralTabWidget::initConnections()
{
    connect(startCameraBtn, &ElaToggleButton::toggled,
            this, &CentralTabWidget::onStartCameraClicked);
    connect(startMicrophoneBtn, &ElaToggleButton::toggled,
            this, &CentralTabWidget::onStartMicrophoneClicked);

    connect(cameraComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onCurrentCameraChanged);
    connect(microphoneComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onCurrentMicrophoneChanged);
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
