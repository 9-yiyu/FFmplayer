// CentralTabWeiget.cpp

#include <QVBoxLayout>
#include <QHBoxLayout>
#include "CentralDockWeiget.h"
#include "QFont"

CentralTabWidget::CentralTabWidget(QWidget *parent) {

    QFont myfont;
    myfont.setPointSize(12);
    this->setFont(myfont);
    this->setIsFixedSize(true);
    this->setAppBarHeight(0);
    this->setMaximumWidth(400);

    initUI();
    initConnections();
}

CentralTabWidget::~CentralTabWidget()
{
}

void CentralTabWidget::initUI()
{

    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // 直接创建设备控制面板
    createDeviceControls();
}

void CentralTabWidget::createDeviceControls()
{
    // 摄像头控制行
    QHBoxLayout *cameraLayout = new QHBoxLayout();
    ElaText *cameraText = new ElaText();
    cameraText->setText("摄像头:");
    cameraText->setTextPixelSize(10);
    cameraLayout->addWidget(cameraText);

    cameraComboBox = new ElaComboBox();
    cameraComboBox->addItem("默认摄像头", "default_camera");
    cameraComboBox->addItem("USB摄像头", "usb_camera");
    cameraComboBox->addItem("网络摄像头", "network_camera");
    cameraLayout->addWidget(cameraComboBox);

    startCameraBtn = new ElaPushButton();
    startCameraBtn->setText("启动摄像头");
    cameraLayout->addWidget(startCameraBtn);
    mainLayout->addLayout(cameraLayout);

    // 麦克风控制行
    QHBoxLayout *microphoneLayout = new QHBoxLayout();
    ElaText *microphoneText = new ElaText();
    microphoneText->setText("麦克风:");
    microphoneText->setTextPixelSize(10);
    microphoneLayout->addWidget(microphoneText);

    microphoneComboBox = new ElaComboBox();
    microphoneComboBox->addItem("默认麦克风", "default_mic");
    microphoneComboBox->addItem("USB麦克风", "usb_mic");
    microphoneComboBox->addItem("蓝牙麦克风", "bluetooth_mic");
    microphoneLayout->addWidget(microphoneComboBox);

    startMicrophoneBtn = new ElaPushButton();
    startMicrophoneBtn->setText("启动麦克风");
    microphoneLayout->addWidget(startMicrophoneBtn);

    mainLayout->addLayout(microphoneLayout);

    // 当前设备状态显示
    currentCameraText = new ElaText("当前摄像头: 未选择");
    currentMicrophoneText = new ElaText("当前麦克风: 未选择");
    currentCameraText->setTextPixelSize(10);
    currentMicrophoneText->setTextPixelSize(10);

    mainLayout->addWidget(currentCameraText);
    mainLayout->addWidget(currentMicrophoneText);

    // 添加弹簧使组件集中在上方
    mainLayout->addStretch();
}

void CentralTabWidget::onStartCameraClicked()
{
    QString selectedCamera = cameraComboBox->currentData().toString();
    emit startCameraRequested(selectedCamera);
}

void CentralTabWidget::onStartMicrophoneClicked()
{
    QString selectedMicrophone = microphoneComboBox->currentData().toString();
    emit startMicrophoneRequested(selectedMicrophone);
}

void CentralTabWidget::onCurrentCameraChanged(int index)
{
    QString cameraName = cameraComboBox->itemText(index);
    currentCameraText->setText(QString("当前摄像头: %1").arg(cameraName));
    QString cameraId = cameraComboBox->itemData(index).toString();
    emit cameraChanged(cameraId);
}

void CentralTabWidget::onCurrentMicrophoneChanged(int index)
{
    QString microphoneName = microphoneComboBox->itemText(index);
    currentMicrophoneText->setText(QString("当前麦克风: %1").arg(microphoneName));
    QString microphoneId = microphoneComboBox->itemData(index).toString();
    emit microphoneChanged(microphoneId);
}

void CentralTabWidget::initConnections()
{
    // 连接设备控制信号
    connect(startCameraBtn, &ElaPushButton::clicked, this, &CentralTabWidget::onStartCameraClicked);
    connect(startMicrophoneBtn, &ElaPushButton::clicked, this, &CentralTabWidget::onStartMicrophoneClicked);
    connect(cameraComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onCurrentCameraChanged);
    connect(microphoneComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CentralTabWidget::onCurrentMicrophoneChanged);
}
