//
// Created by 30746 on 2026/1/11.
//

#ifndef FFMPLAYER_CENTRALWEIGET_H
#define FFMPLAYER_CENTRALWEIGET_H
#include <QWidget>
#include <QWidget>
#include <QVBoxLayout>
#include "VideoOpenGLWidget.h"

class CentralWidget : public QWidget
{
Q_OBJECT

public:
    explicit CentralWidget(QWidget *parent = nullptr);
    ~CentralWidget();

private:
    void initUI();           // 初始化界面

private:
    VideoOpenGLWidget *videoDisplay;    // 视频显示区域
    QVBoxLayout *mainLayout; // 主布局
};

#endif //FFMPLAYER_CENTRALWEIGET_H