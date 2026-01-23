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
#include "../FFmplayer/CameraDetectorAdapter.h"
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
    void onCameraDetectionCompleted();
private:
    void initUI();
    void initConnections();
    void createDeviceControls();
    void initializeComponents();
    void initCameraDetection();
    void populateCameraCombo();
signals:
    void startCameraRequested(const QString& cameraId);
    void startMicrophoneRequested(const QString& microphoneId);
    void cameraChanged(const QString& cameraId);
    void microphoneChanged(const QString& microphoneId);

private:
    QVBoxLayout *mainLayout;
    CameraDetectorAdapter *m_cameraAdapter;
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
