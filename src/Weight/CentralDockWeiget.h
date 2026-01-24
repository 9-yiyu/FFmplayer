//
// Created by 30746 on 2026/1/11.
//

#ifndef FFMPLAYER_CENTRALDOCKWEIGET_H
#define FFMPLAYER_CENTRALDOCKWEIGET_H
#include <QWidget>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <QVBoxLayout>
#include "ElaTabWidget.h"
#include "ElaPushButton.h"
#include "ElaSlider.h"
#include "ElaLCDNumber.h"
#include "ElaIconButton.h"
#include "ElaProgressBar.h"
#include "ElaComboBox.h"
#include "ElaText.h"
#include "ElaWidget.h"
#include "../Base/BaseStructures.h"

class CentralTabWidget : public ElaWidget
{
Q_OBJECT

public:
    explicit CentralTabWidget(QWidget *parent = nullptr);
    ~CentralTabWidget() override;

private slots:
    void onStartCameraClicked();
    void onStartMicrophoneClicked();
    void onCurrentCameraChanged(int index);
    void onCurrentMicrophoneChanged(int index);
private:
    void initUI();
    void initConnections();
    void createDeviceControls();
    void initializeComponents();
signals:
    void startCameraRequested(const CameraConfig& config);
    void startMicrophoneRequested(const QString& microphoneId);

private:
    QVBoxLayout *mainLayout;
    // 设备控制组件
    ElaPushButton *startCameraBtn;
    ElaPushButton *startMicrophoneBtn;
    ElaComboBox *cameraComboBox;
    ElaComboBox *microphoneComboBox;
    ElaText *currentCameraText;
    ElaText *currentMicrophoneText;
    ElaText *currentFrameRateText;
    ElaText *currentResolutionText;
    ElaComboBox *resolutionComboBox;
    ElaComboBox *frameRateComboBox;


};
#endif //FFMPLAYER_CENTRALDOCKWEIGET_H