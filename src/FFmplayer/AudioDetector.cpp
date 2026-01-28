//
// Created by 30746 on 2026/1/28.
//

#include "AudioDetector.h"
#include <QDebug>
#include <strmif.h>



AudioDetector::AudioDetector() : m_comInitialized(false) {
    // 初始化COM库
    m_comInitialized = initializeCOM();
}

AudioDetector::~AudioDetector() {
    // 清理COM资源
    if (m_comInitialized) {
        cleanUpCOM();
    }
}

bool AudioDetector::initializeCOM() {
    // 初始化COM库
    HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (FAILED(hr)) {
        qDebug() << "Failed to initialize COM library";
        return false;
    }
    return true;
}

void AudioDetector::cleanUpCOM() {
    // 清理COM资源
    CoUninitialize();
}

QMap<QString, QString> AudioDetector::enumerateDevices(const GUID& category) {
    QMap<QString, QString> deviceMap;
    
    if (!m_comInitialized) {
        qDebug() << "COM library not initialized";
        return deviceMap;
    }
    
    ICreateDevEnum *pCreateDevEnum = NULL;
    IEnumMoniker *pEnumMoniker = NULL;
    IMoniker *pMoniker = NULL;
    
    // 创建系统设备枚举器
    HRESULT hr = CoCreateInstance(CLSID_SystemDeviceEnum, NULL, CLSCTX_INPROC_SERVER, IID_ICreateDevEnum, (void**)&pCreateDevEnum);
    if (FAILED(hr)) {
        qDebug() << "Failed to create system device enumerator";
        return deviceMap;
    }
    
    // 创建指定类别的枚举器
    hr = pCreateDevEnum->CreateClassEnumerator(category, &pEnumMoniker, 0);
    if (FAILED(hr)) {
        qDebug() << "Failed to create class enumerator";
        pCreateDevEnum->Release();
        return deviceMap;
    }
    
    // 枚举所有设备
    while (pEnumMoniker->Next(1, &pMoniker, NULL) == S_OK) {
        IPropertyBag *pPropBag = NULL;
        VARIANT varName;
        VARIANT varPath;
        
        // 获取设备属性
        hr = pMoniker->BindToStorage(0, 0, IID_IPropertyBag, (void**)&pPropBag);
        if (SUCCEEDED(hr)) {
            // 初始化变量
            VariantInit(&varName);
            VariantInit(&varPath);
            
            // 获取设备友好名称
            hr = pPropBag->Read(L"FriendlyName", &varName, 0);
            if (SUCCEEDED(hr) && varName.vt == VT_BSTR) {
                QString friendlyName = QString::fromWCharArray(varName.bstrVal);
                
                // 获取设备路径
                hr = pPropBag->Read(L"DevicePath", &varPath, 0);
                if (SUCCEEDED(hr) && varPath.vt == VT_BSTR) {
                    QString devicePath = QString::fromWCharArray(varPath.bstrVal);
                    deviceMap[friendlyName] = devicePath;
                }
            }
            
            // 清理变量
            VariantClear(&varName);
            VariantClear(&varPath);
            pPropBag->Release();
        }
        
        pMoniker->Release();
    }
    
    // 清理资源
    pEnumMoniker->Release();
    pCreateDevEnum->Release();
    
    return deviceMap;
}

QStringList AudioDetector::detectAudioInputDevices() {
    m_audioInputDeviceMap = enumerateDevices(CLSID_AudioInputDeviceCategory);
    return m_audioInputDeviceMap.keys();
}

QStringList AudioDetector::detectAudioOutputDevices() {
    m_audioOutputDeviceMap = enumerateDevices(CLSID_AudioInputDeviceCategory);
    return m_audioOutputDeviceMap.keys();
}

QMap<QString, QString> AudioDetector::getAudioInputDeviceMap() {
    return m_audioInputDeviceMap;
}

QMap<QString, QString> AudioDetector::getAudioOutputDeviceMap() {
    return m_audioOutputDeviceMap;
}

AudioDeviceInfo AudioDetector::queryDeviceInfo(const QString& devicePath) {
    AudioDeviceInfo info;
    info.devicePath = devicePath;
    
    // 这里可以添加获取设备详细信息的代码
    // 例如，打开设备并查询其支持的格式、采样率和位深度
    // 由于DirectShow查询音频设备详细参数比较复杂，这里只做简单实现
    
    // 从设备路径中提取设备ID
    // 实际实现中，可能需要使用更复杂的方法来获取设备ID
    info.deviceId = devicePath;
    
    // 模拟一些常见的音频设备参数
    info.sampleRates << 8000 << 11025 << 16000 << 22050 << 44100 << 48000 << 96000;
    info.bitDepths << 8 << 16 << 24 << 32;
    info.formats << "PCM" << "Float";
    
    return info;
}

AudioDeviceInfo AudioDetector::getAudioDeviceInfo(const QString& devicePath) {
    AudioDeviceInfo info = queryDeviceInfo(devicePath);
    
    // 查找设备友好名称
    for (auto it = m_audioInputDeviceMap.constBegin(); it != m_audioInputDeviceMap.constEnd(); ++it) {
        if (it.value() == devicePath) {
            info.deviceName = it.key();
            break;
        }
    }
    
    if (info.deviceName.isEmpty()) {
        for (auto it = m_audioOutputDeviceMap.constBegin(); it != m_audioOutputDeviceMap.constEnd(); ++it) {
            if (it.value() == devicePath) {
                info.deviceName = it.key();
                break;
            }
        }
    }
    
    return info;
}

QList<AudioDeviceInfo> AudioDetector::getAllAudioInputDeviceInfo() {
    QList<AudioDeviceInfo> deviceInfoList;
    
    for (auto it = m_audioInputDeviceMap.constBegin(); it != m_audioInputDeviceMap.constEnd(); ++it) {
        AudioDeviceInfo info = getAudioDeviceInfo(it.value());
        deviceInfoList.append(info);
    }
    
    return deviceInfoList;
}

QList<AudioDeviceInfo> AudioDetector::getAllAudioOutputDeviceInfo() {
    QList<AudioDeviceInfo> deviceInfoList;
    
    for (auto it = m_audioOutputDeviceMap.constBegin(); it != m_audioOutputDeviceMap.constEnd(); ++it) {
        AudioDeviceInfo info = getAudioDeviceInfo(it.value());
        deviceInfoList.append(info);
    }
    
    return deviceInfoList;
}
