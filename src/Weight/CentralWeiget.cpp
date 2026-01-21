//
// Created by 30746 on 2026/1/11.
//

#include "CentralWeiget.h"
#include <QFileDialog>
#include <QMessageBox>

CentralWidget::CentralWidget(QWidget *parent)
        : QWidget(parent)
{
    initUI();
}

CentralWidget::~CentralWidget()
{
}

void CentralWidget::initUI()
{
    // 创建视频显示区域
    videoDisplay = new VideoOpenGLWidget(this);
    videoDisplay->setMinimumSize(800, 600);

    // 创建主布局
    mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(videoDisplay);

    setLayout(mainLayout);
    setWindowTitle("视频显示界面");
}