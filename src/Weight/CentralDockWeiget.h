//
// Created by 30746 on 2026/1/11.
//

#ifndef FFMPLAYER_CENTRALDOCKWEIGET_H
#define FFMPLAYER_CENTRALDOCKWEIGET_H

#include <QWidget>
#include <QTabWidget>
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
    void startAudioRequested(const QString& audioDeviceId, const AudioParameters& parameters);
    void stopAudioRequested(const QString& audioDeviceId);

private:
    void initUI();
    void initConnections();
    void createCombinedControls();
    void initializeComponents();

    void populateCameraComboBoxFromAdapter();
    void populateAudioComboBoxFromAdapter();
    void updateCameraParameters();
    void updateAudioParameters(const QString& deviceId);

    void updateCameraStatusText(const QString& text, const QString& color);
    void updateAudioStatusText(const QString& text, const QString& color);

private Q_SLOTS:
    void onStartCameraClicked(bool checked);
    void onStopCameraClicked(bool checked);
    void onCurrentCameraChanged(int index);
    void onStartAudioClicked(bool checked);
    void onStopAudioClicked(bool checked);
    void onCurrentAudioDeviceChanged(int index);
    void onStartRecordClicked(bool checked);

private:
    QVBoxLayout *mainLayout;

    CameraDetectorAdapter *m_cameraAdapter;
    AudioDetectorAdpter *m_audioAdapter;

    ElaToggleButton *startCameraBtn;
    ElaToggleButton *startAudioBtn;
    ElaToggleButton *startRecordBtn;

    ElaComboBox *cameraComboBox;
    ElaText *currentCameraText;
    ElaText *currentResolutionText;
    ElaText *currentFrameRateText;
    ElaComboBox *resolutionComboBox;
    ElaComboBox *frameRateComboBox;
    ElaComboBox *formatComboBox;

    ElaComboBox *audioDeviceComboBox;
    ElaComboBox *sampleRateComboBox;
    ElaComboBox *channelsComboBox;
    ElaComboBox *sampleFormatComboBox;
    ElaText *currentAudioDeviceText;

    bool m_cameraStarted{false};
    bool m_audioStarted{false};
    QString m_currentCameraId;
    QString m_currentAudioDeviceId;
};

#endif