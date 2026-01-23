#include "CameraDetector.h"
#include "../Log/Log.h"
#include <dshow.h>
#include <uuids.h>
#include <strmif.h>
CameraDetector::CameraDetector(QObject *parent) : QObject(parent) {
    avdevice_register_all();
}

CameraDetector::~CameraDetector() {
    m_detectedDevices.clear();
}

// Windows平台使用DirectShow检测摄像头
void CameraDetector::detectCamerasUsingDirectShow() {
    ICreateDevEnum *pDevEnum = NULL;
    IEnumMoniker *pEnum = NULL;

    // 初始化COM库
    HRESULT hr = CoInitialize(NULL);
    if (FAILED(hr)) {
        LOG_WARN("Failed to initialize COM library");
        return;
    }

    hr = CoCreateInstance(CLSID_SystemDeviceEnum, NULL, CLSCTX_INPROC_SERVER,
                          IID_ICreateDevEnum, (void**)&pDevEnum);
    if (FAILED(hr)) {
        CoUninitialize();
        return;
    }

    hr = pDevEnum->CreateClassEnumerator(CLSID_VideoInputDeviceCategory, &pEnum, 0);
    if (hr == S_OK) {
        IMoniker *pMoniker = NULL;
        ULONG cFetched;

        while (pEnum->Next(1, &pMoniker, &cFetched) == S_OK) {
            IPropertyBag *pPropBag = NULL;
            hr = pMoniker->BindToStorage(0, 0, IID_IPropertyBag, (void **)&pPropBag);
            if (SUCCEEDED(hr)) {
                VARIANT varName;
                VariantInit(&varName);

                // 获取设备名称
                hr = pPropBag->Read(L"FriendlyName", &varName, 0);
                QString deviceName = QString::fromWCharArray(varName.bstrVal);
                VariantClear(&varName);

                // 获取设备路径作为ID
                LPMALLOC pMalloc;
                hr = CoGetMalloc(1, &pMalloc);
                BSTR str;
                pMoniker->GetDisplayName(NULL, NULL, &str);
                QString deviceId = QString::fromWCharArray(str);

                // 释放资源
                pMalloc->Free(str);
                pMalloc->Release();

                // 创建设备信息对象
                CameraDeviceInfo deviceInfo;
                deviceInfo.deviceId = deviceId;
                deviceInfo.deviceName = deviceName;
                deviceInfo.deviceDescription = deviceName;

                m_detectedDevices.append(deviceInfo);

                pPropBag->Release();
            }
            pMoniker->Release();
        }
        pEnum->Release();
    }

    pDevEnum->Release();
    CoUninitialize();
}

// 获取摄像头设备列表
QList<CameraDeviceInfo> CameraDetector::getCameraDevices() {
    m_detectedDevices.clear();
    detectCamerasUsingDirectShow();

    emit cameraDetectionFinished(m_detectedDevices);
    return m_detectedDevices;
}


int CameraDetector::getCameraParameters(const char* device_name) {
    HRESULT hr = CoInitialize(NULL);
    if (FAILED(hr)) {
        LOG_WARN("Failed to initialize COM library");
        return -1;
    }

    IBaseFilter *pCap = NULL;
    IAMStreamConfig *pSC = NULL;
    bool foundDevice = false;  // 添加此行：声明并初始化foundDevice变量

    // 枚举设备找到指定的摄像头
    ICreateDevEnum *pDevEnum = NULL;
    IEnumMoniker *pEnum = NULL;

    hr = CoCreateInstance(CLSID_SystemDeviceEnum, NULL, CLSCTX_INPROC_SERVER,
                          IID_ICreateDevEnum, (void**)&pDevEnum);
    if (SUCCEEDED(hr)) {
        hr = pDevEnum->CreateClassEnumerator(CLSID_VideoInputDeviceCategory, &pEnum, 0);
        if (hr == S_OK) {
            IMoniker *pMoniker = NULL;
            ULONG cFetched;

            while (pEnum->Next(1, &pMoniker, &cFetched) == S_OK && !foundDevice) {
                IPropertyBag *pPropBag = NULL;
                hr = pMoniker->BindToStorage(0, 0, IID_IPropertyBag, (void **)&pPropBag);

                if (SUCCEEDED(hr)) {
                    VARIANT varName;
                    VariantInit(&varName);

                    // 检查是否为我们要找的设备
                    hr = pPropBag->Read(L"FriendlyName", &varName, 0);
                    QString currentDeviceName = QString::fromWCharArray(varName.bstrVal);

                    if (currentDeviceName.contains(QString::fromLocal8Bit(device_name))) {
                        // 创建捕获过滤器并绑定设备
                        hr = pMoniker->BindToObject(0, 0, IID_IBaseFilter, (void**)&pCap);
                        if (SUCCEEDED(hr) && pCap) {
                            foundDevice = true;
                        }
                    }

                    VariantClear(&varName);
                    pPropBag->Release();
                }
                if (!foundDevice) {
                    pMoniker->Release();
                }
            }
            pEnum->Release();
        }

        if (pDevEnum) pDevEnum->Release();
    }

    if (!pCap || !foundDevice) {  // 现在此行不再报错
        LOG_WARN("Could not find or initialize the specified camera device: {}", device_name);
        CoUninitialize();
        return -1;
    }

    // 后续代码保持不变...
    // 获取捕捉图配置接口
    IGraphBuilder *pGraph = NULL;
    ICaptureGraphBuilder2 *pBuild = NULL;

    hr = CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER,
                          IID_IGraphBuilder, (void**)&pGraph);
    if (FAILED(hr)) {
        LOG_WARN("Failed to create filter graph");
        if (pCap) pCap->Release();  // 修正：添加空指针检查
        CoUninitialize();
        return -1;
    }

    hr = CoCreateInstance(CLSID_CaptureGraphBuilder2, NULL, CLSCTX_INPROC_SERVER,
                          IID_ICaptureGraphBuilder2, (void**)&pBuild);
    if (FAILED(hr)) {
        LOG_WARN("Failed to create capture graph builder");
        pGraph->Release();
        if (pCap) pCap->Release();  // 修正：添加空指针检查
        CoUninitialize();
        return -1;
    }

    hr = pBuild->SetFiltergraph(pGraph);
    if (SUCCEEDED(hr)) {
        hr = pGraph->AddFilter(pCap, L"Capture Filter");
        if (SUCCEEDED(hr)) {
            // 获取视频流配置接口
            hr = pBuild->FindInterface(&PIN_CATEGORY_CAPTURE, &MEDIATYPE_Video,
                                       pCap, IID_IAMStreamConfig, (void**)&pSC);

            if (SUCCEEDED(hr) && pSC) {
                int iCount = 0, iSize = 0;
                hr = pSC->GetNumberOfCapabilities(&iCount, &iSize);

                if (iSize == sizeof(VIDEO_STREAM_CONFIG_CAPS)) {
                    LOG_DEBUG("Found {} video capabilities for device: {}", iCount, device_name);

                    for (int i = 0; i < iCount; i++) {
                        BYTE *pSCC = new BYTE[iSize];
                        VIDEO_STREAM_CONFIG_CAPS *pVScc =
                                reinterpret_cast<VIDEO_STREAM_CONFIG_CAPS*>(pSCC);

                        AM_MEDIA_TYPE* pMediaType = NULL;
                        hr = pSC->GetStreamCaps(i, &pMediaType, (BYTE*)pVScc);

                        if (SUCCEEDED(hr) && pMediaType) {
                            // 检查格式类型并提取视频信息
                            if (pMediaType->formattype == FORMAT_VideoInfo &&
                                pMediaType->cbFormat >= sizeof(VIDEOINFOHEADER)) {

                                VIDEOINFOHEADER *pVih =
                                        reinterpret_cast<VIDEOINFOHEADER*>(pMediaType->pbFormat);

                                // 获取视频参数
                                BITMAPINFOHEADER *bmiHeader = &(pVih->bmiHeader);
                                int width = bmiHeader->biWidth;
                                int height = abs(bmiHeader->biHeight);  // 取绝对值，因为可能是负数

                                // 计算帧率（从AvgTimePerFrame获取）
                                double frameRate = 0.0;
                                if (pVih->AvgTimePerFrame != 0) {
                                    frameRate = 10000000.0 / pVih->AvgTimePerFrame;
                                }

                                LOG_DEBUG("Video stream capability {}: {}x{}, {:.2f} fps",
                                          i + 1, width, height, frameRate);

                                // 如果需要，还可以获取其他参数
                                LOG_DEBUG("  Min frame period: {}, Max frame period: {}",
                                          pVScc->MinFrameInterval, pVScc->MaxFrameInterval);
                                LOG_DEBUG("  Min output size: {}x{}, Max output size: {}x{}",
                                          pVScc->MinOutputSize.cx, pVScc->MinOutputSize.cy,
                                          pVScc->MaxOutputSize.cx, pVScc->MaxOutputSize.cy);
                            }
                        }

                        // 释放媒体类型
                        if (pMediaType) {
                            if (pMediaType->pbFormat) CoTaskMemFree(pMediaType->pbFormat);
                            if (pMediaType->pUnk) pMediaType->pUnk->Release();
                            CoTaskMemFree(pMediaType);
                        }

                        delete[] pSCC;
                    }
                } else {
                    LOG_WARN("Unexpected capability size: {}", iSize);
                }
            } else {
                LOG_WARN("Failed to get IAMStreamConfig interface or no video stream config available");
            }
        } else {
            LOG_WARN("Failed to add filter to graph");
        }
    } else {
        LOG_WARN("Failed to set filter graph");
    }

    // 清理资源
    if (pSC) pSC->Release();
    if (pBuild) pBuild->Release();
    if (pGraph) pGraph->Release();
    if (pCap) pCap->Release();

    CoUninitialize();

    return 0;
}