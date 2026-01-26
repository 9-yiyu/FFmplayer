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
        LOG_WARNING("Failed to initialize COM library");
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
        LOG_WARNING("Failed to initialize COM library");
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
        LOG_WARNING("Could not find or initialize the specified camera device: {}", device_name);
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
        LOG_WARNING("Failed to create filter graph");
        if (pCap) pCap->Release();  // 修正：添加空指针检查
        CoUninitialize();
        return -1;
    }

    hr = CoCreateInstance(CLSID_CaptureGraphBuilder2, NULL, CLSCTX_INPROC_SERVER,
                          IID_ICaptureGraphBuilder2, (void**)&pBuild);
    if (FAILED(hr)) {
        LOG_WARNING("Failed to create capture graph builder");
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
                    LOG_WARNING("Unexpected capability size: {}", iSize);
                }
            } else {
                LOG_WARNING("Failed to get IAMStreamConfig interface or no video stream config available");
            }
        } else {
            LOG_WARNING("Failed to add filter to graph");
        }
    } else {
        LOG_WARNING("Failed to set filter graph");
    }

    // 清理资源
    if (pSC) pSC->Release();
    if (pBuild) pBuild->Release();
    if (pGraph) pGraph->Release();
    if (pCap) pCap->Release();

    CoUninitialize();

    return 0;
}
QList<double> CameraDetector::getSupportedFrameRates(const QString& deviceId)
{
    QList<double> frameRates;

    HRESULT hr = CoInitialize(NULL);
    if (FAILED(hr)) {
        LOG_WARNING("Failed to initialize COM library in getSupportedFrameRates");
        return frameRates;
    }

    IBaseFilter *pCap = NULL;
    IAMStreamConfig *pSC = NULL;
    bool foundDevice = false;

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

                    hr = pPropBag->Read(L"FriendlyName", &varName, 0);
                    QString currentDeviceName = QString::fromWCharArray(varName.bstrVal);

                    BSTR displayName;
                    pMoniker->GetDisplayName(NULL, NULL, &displayName);
                    QString currentDeviceId = QString::fromWCharArray(displayName);
                    CoTaskMemFree(displayName);

                    if (currentDeviceId == deviceId || currentDeviceName.contains(deviceId)) {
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
        pDevEnum->Release();
    }

    if (!pCap || !foundDevice) {
        LOG_WARNING("Could not find or initialize the specified camera device: {}", deviceId.toStdString());
        CoUninitialize();
        return frameRates;
    }

    // 获取捕捉图配置接口
    IGraphBuilder *pGraph = NULL;
    ICaptureGraphBuilder2 *pBuild = NULL;

    // 创建过滤器图
    hr = CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER,
                          IID_IGraphBuilder, (void**)&pGraph);
    if (FAILED(hr) || !pGraph) {
        LOG_WARNING("Failed to create filter graph");
        pCap->Release();
        CoUninitialize();
        return frameRates;
    }

    // 创建捕获图构建器
    hr = CoCreateInstance(CLSID_CaptureGraphBuilder2, NULL, CLSCTX_INPROC_SERVER,
                          IID_ICaptureGraphBuilder2, (void**)&pBuild);
    if (FAILED(hr) || !pBuild) {
        LOG_WARNING("Failed to create capture graph builder");
        pGraph->Release();
        pCap->Release();
        CoUninitialize();
        return frameRates;
    }

    // 设置过滤器图
    hr = pBuild->SetFiltergraph(pGraph);
    if (FAILED(hr)) {
        LOG_WARNING("Failed to set filter graph, HR: 0x{:x}", static_cast<unsigned int>(hr));
        pBuild->Release();
        pGraph->Release();
        pCap->Release();
        CoUninitialize();
        return frameRates;
    }

    // 添加捕获过滤器到图中
    hr = pGraph->AddFilter(pCap, L"Capture Filter");
    if (FAILED(hr)) {
        LOG_WARNING("Failed to add filter to graph, HR: 0x{:x}", static_cast<unsigned int>(hr));
        pBuild->Release();
        pGraph->Release();
        pCap->Release();
        CoUninitialize();
        return frameRates;
    }

    // 获取视频流配置接口
    hr = pBuild->FindInterface(&PIN_CATEGORY_CAPTURE, &MEDIATYPE_Video,
                               pCap, IID_IAMStreamConfig, (void**)&pSC);

    if (SUCCEEDED(hr) && pSC) {
        int iCount = 0, iSize = 0;
        hr = pSC->GetNumberOfCapabilities(&iCount, &iSize);

        if (SUCCEEDED(hr) && iSize == sizeof(VIDEO_STREAM_CONFIG_CAPS)) {
            for (int i = 0; i < iCount; i++) {
                BYTE *pSCC = new BYTE[iSize];
                VIDEO_STREAM_CONFIG_CAPS *pVScc =
                        reinterpret_cast<VIDEO_STREAM_CONFIG_CAPS*>(pSCC);

                AM_MEDIA_TYPE* pMediaType = NULL;
                hr = pSC->GetStreamCaps(i, &pMediaType, (BYTE*)pVScc);

                if (SUCCEEDED(hr) && pMediaType) {
                    if (pMediaType->formattype == FORMAT_VideoInfo &&
                        pMediaType->cbFormat >= sizeof(VIDEOINFOHEADER)) {

                        VIDEOINFOHEADER *pVih =
                                reinterpret_cast<VIDEOINFOHEADER*>(pMediaType->pbFormat);

                        double frameRate = 0.0;
                        if (pVih->AvgTimePerFrame != 0) {
                            frameRate = 10000000.0 / pVih->AvgTimePerFrame;

                            // 检查是否已经添加过这个帧率
                            bool alreadyAdded = false;
                            for (double existingRate : frameRates) {
                                if (qAbs(existingRate - frameRate) < 0.1) {
                                    alreadyAdded = true;
                                    break;
                                }
                            }
                            if (!alreadyAdded) {
                                frameRates.append(frameRate);
                            }
                        }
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

            std::sort(frameRates.begin(), frameRates.end(), std::greater<double>());
        } else {
            LOG_WARNING("Failed to get capabilities or unexpected capability size: {}", iSize);
        }

        pSC->Release();
    } else {
        LOG_WARNING("Failed to get IAMStreamConfig interface or no video stream config available, HR: 0x{:x}", static_cast<unsigned int>(hr));
    }

    // 按照依赖关系的反向顺序释放COM对象
    pBuild->Release();
    pGraph->Release();
    pCap->Release();

    CoUninitialize();

    return frameRates;
}

// 获取摄像头支持的分辨率列表

QList<QSize> CameraDetector::getSupportedResolutions(const QString& deviceId)
{
    QList<QSize> resolutions;

    // 验证输入参数
    if (deviceId.isEmpty()) {
        LOG_WARNING("Device ID is empty in getSupportedResolutions");
        return resolutions;
    }

    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (FAILED(hr)) {
        LOG_WARNING("Failed to initialize COM library in getSupportedResolutions");
        return resolutions;
    }

    IBaseFilter *pCap = NULL;
    IAMStreamConfig *pSC = NULL;
    bool foundDevice = false;

    // 枚举设备找到指定的摄像头
    ICreateDevEnum *pDevEnum = NULL;
    IEnumMoniker *pEnum = NULL;

    hr = CoCreateInstance(CLSID_SystemDeviceEnum, NULL, CLSCTX_INPROC_SERVER,
                          IID_ICreateDevEnum, (void**)&pDevEnum);
    if (FAILED(hr)) {
        LOG_WARNING("Failed to create device enumerator, HR: 0x{:x}", static_cast<unsigned int>(hr));
        CoUninitialize();
        return resolutions;
    }

    hr = pDevEnum->CreateClassEnumerator(CLSID_VideoInputDeviceCategory, &pEnum, 0);
    if (hr == S_OK && pEnum) {
        IMoniker *pMoniker = NULL;
        ULONG cFetched;

        while (pEnum->Next(1, &pMoniker, &cFetched) == S_OK && !foundDevice) {
            IPropertyBag *pPropBag = NULL;
            hr = pMoniker->BindToStorage(0, 0, IID_IPropertyBag, (void **)&pPropBag);

            if (SUCCEEDED(hr) && pPropBag) {
                VARIANT varName;
                VariantInit(&varName);

                hr = pPropBag->Read(L"FriendlyName", &varName, 0);
                QString currentDeviceName = QString::fromWCharArray(varName.bstrVal);

                BSTR displayName = NULL;
                hr = pMoniker->GetDisplayName(NULL, NULL, &displayName);
                if (SUCCEEDED(hr) && displayName) {
                    QString currentDeviceId = QString::fromWCharArray(displayName);
                    CoTaskMemFree(displayName);

                    if (currentDeviceId == deviceId || currentDeviceName.contains(deviceId)) {
                        hr = pMoniker->BindToObject(0, 0, IID_IBaseFilter, (void**)&pCap);
                        if (SUCCEEDED(hr) && pCap) {
                            foundDevice = true;
                        }
                    }
                }

                VariantClear(&varName);
                pPropBag->Release();
            }
            if (pMoniker && !foundDevice) {
                pMoniker->Release();
            }
        }
        pEnum->Release();
    }

    pDevEnum->Release();

    if (!pCap || !foundDevice) {
        LOG_WARNING("Could not find or initialize the specified camera device: {}", deviceId.toStdString());
        CoUninitialize();
        return resolutions;
    }

    // 获取捕捉图配置接口
    IGraphBuilder *pGraph = NULL;
    ICaptureGraphBuilder2 *pBuild = NULL;

    // 创建过滤器图
    hr = CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER,
                          IID_IGraphBuilder, (void**)&pGraph);
    if (FAILED(hr) || !pGraph) {
        LOG_WARNING("Failed to create filter graph, HR: 0x{:x}", static_cast<unsigned int>(hr));
        pCap->Release();
        CoUninitialize();
        return resolutions;
    }

    // 添加捕获过滤器到图中
    hr = pGraph->AddFilter(pCap, L"Capture Filter");
    if (FAILED(hr)) {
        LOG_WARNING("Failed to add filter to graph, HR: 0x{:x}", static_cast<unsigned int>(hr));
        pGraph->Release();
        pCap->Release();
        CoUninitialize();
        return resolutions;
    }

    // 创建捕获图构建器
    hr = CoCreateInstance(CLSID_CaptureGraphBuilder2, NULL, CLSCTX_INPROC_SERVER,
                          IID_ICaptureGraphBuilder2, (void**)&pBuild);
    if (FAILED(hr) || !pBuild) {
        LOG_WARNING("Failed to create capture graph builder, HR: 0x{:x}", static_cast<unsigned int>(hr));
        pGraph->Release();
        pCap->Release();
        CoUninitialize();
        return resolutions;
    }

    // 设置过滤器图
    hr = pBuild->SetFiltergraph(pGraph);
    if (FAILED(hr)) {
        LOG_WARNING("Failed to set filter graph, HR: 0x{:x}", static_cast<unsigned int>(hr));
        pBuild->Release();
        pGraph->Release();
        pCap->Release();
        CoUninitialize();
        return resolutions;
    }

    // 获取视频流配置接口
    hr = pBuild->FindInterface(&PIN_CATEGORY_CAPTURE, &MEDIATYPE_Video,
                               pCap, IID_IAMStreamConfig, (void**)&pSC);

    if (SUCCEEDED(hr) && pSC) {
        int iCount = 0, iSize = 0;
        hr = pSC->GetNumberOfCapabilities(&iCount, &iSize);

        if (SUCCEEDED(hr) && iSize == sizeof(VIDEO_STREAM_CONFIG_CAPS)) {
            for (int i = 0; i < iCount; i++) {
                BYTE *pSCC = new(std::nothrow) BYTE[iSize];  // 使用nothrow版本避免抛出异常
                if (!pSCC) {
                    LOG_ERROR("Failed to allocate memory for stream config caps");
                    continue;
                }

                VIDEO_STREAM_CONFIG_CAPS *pVScc =
                        reinterpret_cast<VIDEO_STREAM_CONFIG_CAPS*>(pSCC);

                AM_MEDIA_TYPE* pMediaType = NULL;
                hr = pSC->GetStreamCaps(i, &pMediaType, (BYTE*)pVScc);

                if (SUCCEEDED(hr) && pMediaType) {
                    if (pMediaType->formattype == FORMAT_VideoInfo &&
                        pMediaType->cbFormat >= sizeof(VIDEOINFOHEADER)) {

                        VIDEOINFOHEADER *pVih =
                                reinterpret_cast<VIDEOINFOHEADER*>(pMediaType->pbFormat);

                        // 获取视频参数
                        BITMAPINFOHEADER *bmiHeader = &(pVih->bmiHeader);
                        int width = bmiHeader->biWidth;
                        int height = abs(bmiHeader->biHeight);  // 取绝对值，因为可能是负数

                        // 验证分辨率参数的有效性
                        if (width > 0 && height > 0 && width <= 8192 && height <= 8192) {
                            QSize resolution(width, height);

                            // 检查是否已经添加过这个分辨率
                            bool alreadyAdded = false;
                            for (const QSize& existingRes : resolutions) {
                                if (existingRes == resolution) {
                                    alreadyAdded = true;
                                    break;
                                }
                            }
                            if (!alreadyAdded) {
                                resolutions.append(resolution);
                            }
                        }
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

            // 按面积大小排序分辨率（从大到小）
            std::sort(resolutions.begin(), resolutions.end(), [](const QSize& a, const QSize& b) {
                return a.width() * a.height() > b.width() * b.height();
            });
        } else {
            LOG_WARNING("Failed to get capabilities or unexpected capability size: {}, HR: 0x{:x}",
                     iSize, static_cast<unsigned int>(hr));
        }

        pSC->Release();
    } else {
        LOG_WARNING("Failed to get IAMStreamConfig interface or no video stream config available, HR: 0x{:x}",
                 static_cast<unsigned int>(hr));
    }

    // 按照依赖关系的反向顺序释放COM对象
    pBuild->Release();
    pGraph->Release();
    pCap->Release();

    CoUninitialize();

    return resolutions;
}

// 获取摄像头支持的像素格式列表
QList<QString> CameraDetector::getSupportedFormats(const QString& deviceId)
{
    QList<QString> formats;

    HRESULT hr = CoInitialize(NULL);
    if (FAILED(hr)) {
        LOG_WARNING("Failed to initialize COM library in getSupportedFormats");
        return formats;
    }

    IBaseFilter *pCap = NULL;
    IAMStreamConfig *pSC = NULL;
    bool foundDevice = false;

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

                    hr = pPropBag->Read(L"FriendlyName", &varName, 0);
                    QString currentDeviceName = QString::fromWCharArray(varName.bstrVal);

                    BSTR displayName;
                    pMoniker->GetDisplayName(NULL, NULL, &displayName);
                    QString currentDeviceId = QString::fromWCharArray(displayName);
                    CoTaskMemFree(displayName);

                    if (currentDeviceId == deviceId || currentDeviceName.contains(deviceId)) {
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
        pDevEnum->Release();
    }

    if (!pCap || !foundDevice) {
        LOG_WARNING("Could not find or initialize the specified camera device: {}", deviceId.toStdString());
        CoUninitialize();
        return formats;
    }

    // 获取捕捉图配置接口
    IGraphBuilder *pGraph = NULL;
    ICaptureGraphBuilder2 *pBuild = NULL;

    // 创建过滤器图
    hr = CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_INPROC_SERVER,
                          IID_IGraphBuilder, (void**)&pGraph);
    if (FAILED(hr) || !pGraph) {
        LOG_WARNING("Failed to create filter graph");
        pCap->Release();
        CoUninitialize();
        return formats;
    }

    // 添加捕获过滤器到图中
    hr = pGraph->AddFilter(pCap, L"Capture Filter");
    if (FAILED(hr)) {
        LOG_WARNING("Failed to add filter to graph");
        pGraph->Release();
        pCap->Release();
        CoUninitialize();
        return formats;
    }

    // 创建捕获图构建器
    hr = CoCreateInstance(CLSID_CaptureGraphBuilder2, NULL, CLSCTX_INPROC_SERVER,
                          IID_ICaptureGraphBuilder2, (void**)&pBuild);
    if (FAILED(hr) || !pBuild) {
        LOG_WARNING("Failed to create capture graph builder");
        pGraph->Release();
        pCap->Release();
        CoUninitialize();
        return formats;
    }

    // 设置过滤器图
    hr = pBuild->SetFiltergraph(pGraph);
    if (FAILED(hr)) {
        LOG_WARNING("Failed to set filter graph");
        pBuild->Release();
        pGraph->Release();
        pCap->Release();
        CoUninitialize();
        return formats;
    }

    // 获取视频流配置接口
    hr = pBuild->FindInterface(&PIN_CATEGORY_CAPTURE, &MEDIATYPE_Video,
                               pCap, IID_IAMStreamConfig, (void**)&pSC);

    if (SUCCEEDED(hr) && pSC) {
        int iCount = 0, iSize = 0;
        hr = pSC->GetNumberOfCapabilities(&iCount, &iSize);

        if (SUCCEEDED(hr) && iSize == sizeof(VIDEO_STREAM_CONFIG_CAPS)) {
            for (int i = 0; i < iCount; i++) {
                BYTE *pSCC = new BYTE[iSize];
                VIDEO_STREAM_CONFIG_CAPS *pVScc =
                        reinterpret_cast<VIDEO_STREAM_CONFIG_CAPS*>(pSCC);

                AM_MEDIA_TYPE* pMediaType = NULL;
                hr = pSC->GetStreamCaps(i, &pMediaType, (BYTE*)pVScc);

                if (SUCCEEDED(hr) && pMediaType) {
                    GUID formatType = pMediaType->formattype;
                    QString formatStr;

                    if (formatType == FORMAT_VideoInfo || formatType == FORMAT_VideoInfo2) {
                        VIDEOINFOHEADER *pVih =
                                reinterpret_cast<VIDEOINFOHEADER*>(pMediaType->pbFormat);
                        DWORD biCompression = pVih->bmiHeader.biCompression;

                        switch (biCompression) {
                            case BI_RGB:
                                formatStr = "RGB";
                                break;
                            case BI_RLE8:
                                formatStr = "RLE8";
                                break;
                            case BI_RLE4:
                                formatStr = "RLE4";
                                break;
                            case BI_BITFIELDS:
                                formatStr = "BITFIELDS";
                                break;
                            case MAKEFOURCC('Y','U','Y','2'):
                                formatStr = "YUY2";
                                break;
                            case MAKEFOURCC('M','J','P','G'):
                                formatStr = "MJPG";
                                break;
                            case MAKEFOURCC('Y','V','1','2'):
                                formatStr = "YV12";
                                break;
                            case MAKEFOURCC('N','V','1','2'):
                                formatStr = "NV12";
                                break;
                            default:
                                formatStr = QString("0x%1").arg(biCompression, 8, 16, QLatin1Char('0'));
                                break;
                        }
                    } else {
                        formatStr = "UNKNOWN";
                    }

                    // 检查是否已经添加过这个格式
                    bool alreadyAdded = false;
                    for (const QString& existingFormat : formats) {
                        if (existingFormat == formatStr) {
                            alreadyAdded = true;
                            break;
                        }
                    }
                    if (!alreadyAdded) {
                        formats.append(formatStr);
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
            LOG_WARNING("Failed to get capabilities or unexpected capability size: {}", iSize);
        }

        pSC->Release();
    } else {
        LOG_WARNING("Failed to get IAMStreamConfig interface or no video stream config available");
    }

    // 按照依赖关系的反向顺序释放COM对象
    pBuild->Release();
    pGraph->Release();
    pCap->Release();

    CoUninitialize();

    return formats;
}
