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
#include "../Base/AudioBaseStructures.h"
#include "../FFmplayer/CameraDetectorAdapter.h"
#include "../FFmplayer/AudioDetectorAdpter.h"

class CentralTabWidget : public ElaWidget
{
Q_OBJECT

public:
    explicit CentralTabWidget(QWidget *parent = nullptr);
    ~CentralTabWidget() override;

Q_SIGNALS:
    void startCameraRequested(const CameraConfig& config);
    void stopCameraRequested(const QString& cameraId);
    void audioDeviceSelected(const QString& deviceId);
    void audioParametersUpdated(const AudioParameters& params);

private:
    void initUI();
    void initConnections();
    void createDeviceControls();
    void createAudioControls();
    void initializeComponents();
    void populateCameraComboFromAdapter();
    void populateAudioComBoFromAdapter();
    void updateCameraParameters();
    void updateAudioParameters();
    void loadAudioConfig();
    void saveAudioConfig();

private Q_SLOTS:
    void onStartCameraClicked(bool checked);
    void onCurrentCameraChanged(int index);
    void onCameraSelectionChanged();
    void onCurrentAudioDeviceChanged(int index);
    void onAudioParameterChanged();

private:
    QVBoxLayout *mainLayout;
    CameraDetectorAdapter *m_cameraAdapter;  // 摄像头适配器成员变量
    AudioDetectorAdpter *m_audioAdapter;
    // 设备控制组件
    ElaToggleButton *startCameraBtn;
    ElaComboBox *cameraComboBox;
    ElaText *currentCameraText;
    ElaText *currentResolutionText;
    ElaText *currentFrameRateText;
    ElaComboBox *resolutionComboBox;
    ElaComboBox *frameRateComboBox;
    ElaComboBox *formatComboBox;
    
    // 音频控制组件
    ElaComboBox *audioDeviceComboBox;
    ElaText *currentAudioDeviceText;
    ElaText *currentSampleRateText;
    ElaText *currentBitDepthText;
    ElaText *currentChannelsText;
    ElaComboBox *sampleRateComboBox;
    ElaComboBox *bitDepthComboBox;
    ElaComboBox *channelsComboBox;
    
    // 设备状态管理
    bool m_cameraStarted{false};
    QString m_currentCameraId;
    QString m_currentAudioDeviceId;


};
#endif //FFMPLAYER_CENTRALDOCKWEIGET_H