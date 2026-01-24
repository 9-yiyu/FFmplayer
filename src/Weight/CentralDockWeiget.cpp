// CentralTabWeiget.cpp

#include <QVBoxLayout>
#include <QHBoxLayout>
#include "CentralDockWeiget.h"
#include "QFont"
#include "../FFmplayer/CameraDetectorAdapter.h"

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
    startCameraBtn = new ElaPushButton();
    startMicrophoneBtn = new ElaPushButton();
    resolutionComboBox = new ElaComboBox();
    frameRateComboBox = new ElaComboBox();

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

void CentralTabWidget::onStartCameraClicked()
{
    QString cameraId = cameraComboBox->currentData().toString();
    QString resolution = resolutionComboBox->currentData().toString();
    int frameRate = frameRateComboBox->currentData().toInt();

    if (cameraId.isEmpty()) {
        // 显示错误消息
        currentCameraText->setText("错误: 请选择一个摄像头");
        return;
    }

    // 发射信号
    CameraConfig config;
    config.cameraId = cameraId;
    config.resolution = resolution;
    config.frameRate = frameRate;
    config.isActive = true;

    emit startCameraRequested(config);
}

void CentralTabWidget::onStartMicrophoneClicked()
{
    QString selectedMicrophone = microphoneComboBox->currentData().toString();
    emit startMicrophoneRequested(selectedMicrophone);
}

void CentralTabWidget::onCurrentCameraChanged(int index)
{
    if (index < 0) return;

    QString cameraName = cameraComboBox->itemText(index);
    QString cameraId = cameraComboBox->itemData(index).toString();
    currentCameraText->setText(QString("当前摄像头: %1").arg(cameraName));
}

void CentralTabWidget::onCurrentMicrophoneChanged(int index)
{
    // 处理麦克风选择变化
}

void CentralTabWidget::initConnections()
{
    connect(startCameraBtn, &ElaPushButton::clicked, this, &CentralTabWidget::onStartCameraClicked);
    connect(startMicrophoneBtn, &ElaPushButton::clicked, this, &CentralTabWidget::onStartMicrophoneClicked);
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
    }
}