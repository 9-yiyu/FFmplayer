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
#include "ElaToggleButton.h"
#include "ElaText.h"
#include "ElaWidget.h"
#include "../Base/BaseStructures.h"
#include "../FFmplayer/CameraDetectorAdapter.h"
#include "../FFmplayer/AudioDetetorAdpter.h"

class CentralTabWidget : public ElaWidget
{
Q_OBJECT

public:
    explicit CentralTabWidget(QWidget *parent = nullptr);
    ~CentralTabWidget() override;

Q_SIGNALS:
    void startCameraRequested(const CameraConfig& config);
    void stopCameraRequested(const QString& cameraId);
    void startMicrophoneRequested(const QString& microphoneId);
    void stopMicrophoneRequested(const QString& microphoneId);

private:
    void initUI();
    void initConnections();
    void createDeviceControls();
    void initializeComponents();
    void populateCameraComboFromAdapter();
    void populateAudioDeviceComboFromAdapter();
    void updateCameraParameters();

private Q_SLOTS:
    void onStartCameraClicked(bool checked);
    void onStartMicrophoneClicked(bool checked);
    void onCurrentCameraChanged(int index);
    void onCurrentMicrophoneChanged(int index);
    void onCameraSelectionChanged();
    void onCurrentAudioOutputChanged(int index);  // 新增：音频输出设备选择变化
    void onVolumeChanged(int value);  // 新增：音量调节变化

private:
    QVBoxLayout *mainLayout;
    CameraDetectorAdapter *m_cameraAdapter;  // 新增：摄像头适配器成员变量
    AudioDetetorAdpter *m_audioAdapter;  // 新增：音频设备适配器成员变量
    // 设备控制组件
    ElaToggleButton *startCameraBtn;
    ElaToggleButton *startMicrophoneBtn;
    ElaComboBox *cameraComboBox;
    ElaComboBox *microphoneComboBox;
    ElaComboBox *audioOutputComboBox;  // 新增：音频输出设备选择
    ElaSlider *volumeSlider;  // 新增：音量调节滑块
    ElaText *currentCameraText;
    ElaText *currentMicrophoneText;
    ElaText *currentAudioOutputText;  // 新增：当前音频输出设备状态
    ElaText *currentVolumeText;  // 新增：当前音量状态
    ElaText *currentResolutionText;
    ElaText *currentFrameRateText;
    ElaComboBox *resolutionComboBox;
    ElaComboBox *frameRateComboBox;
    ElaComboBox *formatComboBox;
    
    // 设备状态管理
    bool m_cameraStarted{false};
    bool m_microphoneStarted{false};
    QString m_currentCameraId;
    QString m_currentMicrophoneId;
    QString m_currentAudioOutputId;  // 新增：当前音频输出设备ID
    int m_currentVolume{50};  // 新增：当前音量值


};
#endif //FFMPLAYER_CENTRALDOCKWEIGET_H