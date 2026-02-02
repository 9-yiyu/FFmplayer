//
// Created by 30746 on 2026/1/30.
//
#include "AudioinputDetector.h"
#include <QDebug>
#ifdef Q_OS_WIN
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <functiondiscoverykeys_devpkey.h>
#include <propvarutil.h>
#endif
AudioinputDetector::AudioinputDetector(QObject *parent) : QObject(parent) {
    initialize();
}

AudioinputDetector::~AudioinputDetector() {
}

void AudioinputDetector::initialize() {
    // 清空设备列表
    m_audioInputDevices.clear();
    m_audioInputDeviceInfo.clear();

#ifdef Q_OS_WIN
    // 使用 Windows Core Audio API 获取音频输入设备
    HRESULT hr = CoInitialize(nullptr);
    if (FAILED(hr)) {
        qWarning() << "CoInitialize failed:" << hr;
        return;
    }

    IMMDeviceEnumerator *pEnumerator = nullptr;
    hr = CoCreateInstance(
        __uuidof(MMDeviceEnumerator),
        nullptr,
        CLSCTX_ALL,
        __uuidof(IMMDeviceEnumerator),
        (void**)&pEnumerator
    );

    if (SUCCEEDED(hr)) {
        IMMDeviceCollection *pDevices = nullptr;
        hr = pEnumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE, &pDevices);

        if (SUCCEEDED(hr)) {
            UINT count = 0;
            hr = pDevices->GetCount(&count);

            if (SUCCEEDED(hr)) {
                for (UINT i = 0; i < count; i++) {
                    IMMDevice *pDevice = nullptr;
                    hr = pDevices->Item(i, &pDevice);

                    if (SUCCEEDED(hr)) {
                        // 获取设备 ID
                        LPWSTR pwszID = nullptr;
                        hr = pDevice->GetId(&pwszID);

                        if (SUCCEEDED(hr)) {
                            // 获取设备属性
                            IPropertyStore *pProps = nullptr;
                            hr = pDevice->OpenPropertyStore(STGM_READ, &pProps);

                            if (SUCCEEDED(hr)) {
                                // 获取设备友好名称
                                PROPVARIANT varName;
                                PropVariantInit(&varName);
                                hr = pProps->GetValue(PKEY_Device_FriendlyName, &varName);

                                if (SUCCEEDED(hr)) {
                                    QString deviceName = QString::fromWCharArray(varName.pwszVal);
                                    QString deviceId = QString::fromWCharArray(pwszID);

                                    // 创建设备信息结构体
                                    AudioDeviceInfo audioDeviceInfo;
                                    audioDeviceInfo.deviceName = deviceName;
                                    audioDeviceInfo.deviceId = deviceId;
                                    audioDeviceInfo.devicePath = deviceId;


                                    IAudioClient *pAudioClient = nullptr;
                                    hr = pDevice->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, (void**)&pAudioClient);
                                    
                                    if (SUCCEEDED(hr)) {
                                        WAVEFORMATEX *pwfx = nullptr;
                                        hr = pAudioClient->GetMixFormat(&pwfx);
                                        
                                        if (SUCCEEDED(hr)) {
                                            // 添加真实的采样率
                                            audioDeviceInfo.sampleRates << pwfx->nSamplesPerSec;
                                            
                                            // 添加真实的位深度
                                            int bitDepth = pwfx->wBitsPerSample;
                                            audioDeviceInfo.bitDepths << bitDepth;
                                            
                                            // 添加真实的音频格式
                                            if (pwfx->wFormatTag == WAVE_FORMAT_PCM) {
                                                audioDeviceInfo.formats << "PCM";
                                            } else if (pwfx->wFormatTag == WAVE_FORMAT_IEEE_FLOAT) {
                                                audioDeviceInfo.formats << "Float";
                                            } else {
                                                audioDeviceInfo.formats << "PCM";
                                            }
                                            
                                            CoTaskMemFree(pwfx);
                                        }
                                        
                                        pAudioClient->Release();
                                    }
                                    
                                    // 如果没有获取到真实参数，添加一些基本参数
                                    if (audioDeviceInfo.sampleRates.isEmpty()) {
                                        audioDeviceInfo.sampleRates << 44100;
                                    }
                                    if (audioDeviceInfo.bitDepths.isEmpty()) {
                                        audioDeviceInfo.bitDepths << 16;
                                    }
                                    if (audioDeviceInfo.formats.isEmpty()) {
                                        audioDeviceInfo.formats << "PCM";
                                    }

                                    // 添加设备信息到列表
                                    m_audioInputDevices << deviceName;
                                    m_audioInputDeviceInfo << audioDeviceInfo;

                                    PropVariantClear(&varName);
                                }
                                pProps->Release();
                            }
                            CoTaskMemFree(pwszID);
                        }
                        pDevice->Release();
                    }
                }
            }
            pDevices->Release();
        }
        pEnumerator->Release();
    }

    CoUninitialize();
#else
    // 非 Windows 平台，使用默认实现
    // 添加一个默认设备
    AudioDeviceInfo defaultDevice;
    defaultDevice.deviceName = "Default Audio Device";
    defaultDevice.deviceId = "default";
    defaultDevice.devicePath = "default";
    defaultDevice.sampleRates << 44100 << 48000;
    defaultDevice.bitDepths << 16;
    defaultDevice.formats << "PCM";
    
    m_audioInputDevices << defaultDevice.deviceName;
    m_audioInputDeviceInfo << defaultDevice;
#endif
}

QStringList AudioinputDetector::getAudioInputDevices() {
    // 如果设备列表为空，重新初始化
    if (m_audioInputDevices.isEmpty()) {
        initialize();
    }

    return m_audioInputDevices;
}

QList<AudioDeviceInfo> AudioinputDetector::getAudioInputDeviceInfo() {
    // 如果设备信息列表为空，重新初始化
    if (m_audioInputDeviceInfo.isEmpty()) {
        initialize();
    }

    return m_audioInputDeviceInfo;
}

bool AudioinputDetector::isDeviceAvailable(const QString &deviceName) {
    // 如果设备列表为空，重新初始化
    if (m_audioInputDevices.isEmpty()) {
        initialize();
    }

    // 检查设备是否在列表中
    return m_audioInputDevices.contains(deviceName);
}