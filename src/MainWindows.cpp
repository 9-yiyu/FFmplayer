//
// Created by 30746 on 2025/11/25.
//

#include "MainWindows.h"
#include "ElaMenuBar.h"
#include "QVBoxLayout"
#include "Log/Log.h"
#include "Weight/CentralDockWeiget.h"
mainwindows::mainwindows(QWidget *parent) : ElaWindow(parent) {
    myFFmplayerManager=new FFmplayerManager();
    initUI();
    initConnections();
}

mainwindows::~mainwindows() {
    LOG_INFO("Destroying mainwindows instance");
}

void mainwindows::initUI() {
    LOG_INFO("Initializing mainwindows");
    this->setUserInfoCardVisible(false);
    this->setIsCentralStackedWidgetTransparent(false);
    LOG_INFO("mainwindows initialization completed");
    this->setWindowButtonFlags(
            ElaAppBarType::MinimizeButtonHint | ElaAppBarType::MaximizeButtonHint | ElaAppBarType::CloseButtonHint |
            ElaAppBarType::ThemeChangeButtonHint);
    this->setWindowIcon(QIcon(":/image/icon/LUXIA.jpg"));
    this->setWindowTitle("FFMPlayer曼波版");
    resize(1200, 740);
    initCentralWidget();
    initTitleBarMenu();
    initLeftMenu();
    myCentralDockWidget = new ElaDockWidget("设备控制", this);
    myCentralTabWidget=new CentralTabWidget(myCentralDockWidget);
    myCentralDockWidget->setWidget(myCentralTabWidget);
    addDockWidget(myCentralDockWidget, Qt::RightDockWidgetArea, "设备控制");

    LOG_INFO("initUISuccess");

}

void mainwindows::initTitleBarMenu() {
    ElaMenuBar* menuBar = new ElaMenuBar(this);
    QWidget* customWidget = new QWidget(this);
    QVBoxLayout* customLayout = new QVBoxLayout(customWidget);
    customLayout->setContentsMargins(0, 0, 0, 0);
    customLayout->addWidget(menuBar);
    customLayout->addStretch();
    this->setCustomWidget(ElaAppBarType::LeftArea, customWidget);
    this->setCustomWidgetMaximumWidth(200);
    iconMenu = menuBar->addMenu(ElaIconType::Aperture, "菜单");
    LOG_INFO("initTitleBarMenuSuccess");
}

void mainwindows::initLeftMenu() {
    LOG_DEBUG("Initializing left menu system");
}

void mainwindows::initCentralWidget() {
    QWidget* containerWidget = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(containerWidget);
    layout->setContentsMargins(10, 10, 10, 10); // 设置四周10px边距

    videoDisplay = new VideoOpenGLWidget(this);
    videoDisplay->setMinimumSize(800, 600);

    layout->addWidget(videoDisplay);
    containerWidget->setLayout(layout);

    // 设置圆角样式
    containerWidget->setStyleSheet(
            "QWidget {"
            "    border-radius: 15px;"        // 设置圆角半径
            "    border: 1px solid #444444;"  // 可选：添加边框
            "}"
    );

    addPageNode("FFmpeg主界面", containerWidget, ElaIconType::House);
    LOG_INFO("initCentralWidgetSuccess");
}

bool mainwindows::addDockWidget(ElaDockWidget* dockWidget,
                                Qt::DockWidgetArea area,
                                const QString& menuTitle,
                                const QString& menuIcon) {
    LOG_DEBUG("Adding dock widget with title: {}", menuTitle.toStdString());

    if (!dockWidget) {
        LOG_ERROR("dockWidget is null");
        return false;
    }

    // 添加 dock widget 到主窗口
    ElaWindow::addDockWidget(area, dockWidget);
    dockWidgets.append(dockWidget);

    // 创建菜单项（如果提供了菜单标题）
    if (!menuTitle.isEmpty() && iconMenu) {
        QAction* action = iconMenu->addAction(menuTitle);
        connect(action, &QAction::triggered, this, &mainwindows::onShowCentralDockWidget);
    }

    return true;
}

void mainwindows::onShowCentralDockWidget() {
    if(myCentralDockWidget) {
        if (myCentralDockWidget->isVisible()) {
            myCentralDockWidget->hide();
            LOG_INFO("Hiding central dock widget");
        } else {
            myCentralDockWidget->show();
            LOG_INFO("Showing central dock widget");
        };
    }else
    {
        LOG_ERROR("myCentralDockWidget is null");
        return;
    }
}

void mainwindows::initConnections() {
    connect(myCentralTabWidget, &CentralTabWidget::startCameraRequested,
            this, &mainwindows::onstartCameraRequested);
    connect(myFFmplayerManager, &FFmplayerManager::frameReady,
            this, &mainwindows::onFrameReady);
    connect(myCentralTabWidget, &CentralTabWidget::stopCameraRequested,
            this, &mainwindows::onstopCameraRequested);
    connect(myCentralTabWidget,&CentralTabWidget::startAudioRequested,
            this,&mainwindows::onstartAudioRequested);
}

void mainwindows::onstartCameraRequested(const CameraConfig& config) {
    //这里应该调用ffmpeg的接口来打开相机
    LOG_INFO("Starting camera - DeviceName：{},Device ID: {}, Resolution: {}, Frame Rate: {}, Pixel Format: {}",
             config.deviceName.toStdString(),
             config.cameraId.toStdString(),
             config.resolution.toStdString(),
             config.frameRate,
             config.pixelFormat.toStdString());
    myFFmplayerManager->processCameraStartParams(config);

}

void mainwindows::onFrameReady(const QImage &image) {
    if (videoDisplay) {
        // 确保在主线程中更新视频帧
        QMetaObject::invokeMethod(videoDisplay, "updateFrame", Qt::QueuedConnection, Q_ARG(QImage, image));
    }
}

void mainwindows::onstopCameraRequested(const QString& cameraId ){
    myFFmplayerManager->stopCamera(cameraId);
}

void mainwindows::onstartAudioRequested(const QString& audioDeviceId, const AudioParameters& parameters) {
    myFFmplayerManager->startAudio(audioDeviceId, parameters);
}
