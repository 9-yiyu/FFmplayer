//
// Created by 30746 on 2025/11/25.
//

#ifndef FFMPLAYER_MAINWINDOWS_H
#define FFMPLAYER_MAINWINDOWS_H
#include "ElaWindow.h"
#include "ElaMenu.h"
#include "ElaText.h"
#include "ElaTabWidget.h"
#include "Weight/VideoOpenGLWidget.h"
#include "Weight/CentralDockWeiget.h"
#include "ElaDockWidget.h"
#include "Base/BaseStructures.h"
#include "FFmplayer/FFmplayerManager.h"
#include "Base/AudioBaseStructures.h"
class mainwindows : public ElaWindow
{
public:
    explicit mainwindows(QWidget *parent = nullptr);
    ~mainwindows() override;
    //初始化主要UI布局
    void initUI();
    //初始化标题栏菜单系统
    void initTitleBarMenu();
    //初始化界面左侧菜单栏系统
    void initLeftMenu();
    //初始化界面中间显示区域
    void initCentralWidget();
    //添加停靠窗口
    bool addDockWidget(ElaDockWidget* dockWidget, Qt::DockWidgetArea area = Qt::RightDockWidgetArea, const QString& menuTitle=QString(),
                       const QString& menuIcon=QString());
    //初始化信号连接
    void initConnections();

    Q_SLOT void onShowCentralDockWidget();
    Q_SLOT void onstartCameraRequested(const CameraConfig& config);
    Q_SLOT void onstartAudioRequested(const QString& audioDeviceId, const AudioParameters& parameters);
    Q_SLOT void onFrameReady(const QImage& image);
    Q_SLOT void onstopCameraRequested(const QString& cameraId);

private:
    //视频显示区域
    VideoOpenGLWidget *videoDisplay{nullptr};
    QList<ElaDockWidget*> dockWidgets;
    ElaDockWidget* myCentralDockWidget{nullptr};  // 停靠控件
    CentralTabWidget *myCentralTabWidget{nullptr}; //控制设置停靠组件
    ElaMenu* iconMenu{nullptr};//菜单组件
    QAction* ShowCentralDockWidgetAction{nullptr}; //控制显示行为
    FFmplayerManager *myFFmplayerManager{nullptr};
};



#endif //FFMPLAYER_MAINWINDOWS_H
