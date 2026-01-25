//
// Created by 30746 on 2026/1/23.
//

#ifndef FFMPLAYER_FFMPLAYERCAMERAPARAMMANAGER_H
#define FFMPLAYER_FFMPLAYERCAMERAPARAMMANAGER_H

//该类作为摄像头参数管理类
#include <QObject>
#include <QMap>
#include <QSettings>
#include <QString>
#include <QVariant>
#include <QSize>
#include "../Base/BaseStructures.h"


class FFmplayerCameraParamManager : public QObject
{
Q_OBJECT

public:
    explicit FFmplayerCameraParamManager(QObject *parent = nullptr);
    ~FFmplayerCameraParamManager();

    // 设置摄像头参数
    void setCameraParams(const QString& deviceId, const CameraParams& params);
    // 处理摄像头启动参数字符串
    CameraParams parseAndProcessCameraStartParams(const CameraConfig& logParams);
    // 将参数转换为FFmpeg可识别的格式
    QMap<QString, QVariant> convertParamsToFFmpegFormat(const CameraParams& params);
    // 从日志参数字符串中提取单个参数值
    static QString extractParamValue(const QString& logString, const QString& paramName);
    // 获取摄像头参数
    CameraParams getCameraParams(const QString& deviceId);
    // 获取默认参数
    CameraParams getDefaultParams(const QString& deviceId);
    // 检查参数是否有效
    bool validateParams(const CameraParams& params);
    // 保存参数到配置
    void saveParams(const QString& deviceId);
    // 从配置加载参数
    void loadParams(const QString& deviceId);
    // 保存所有参数到配置
    void saveAllParams();

    // 加载所有参数
    void loadAllParams();

    // 重置为默认参数
    void resetToDefault(const QString& deviceId);

    // 获取所有已配置的设备ID
    QStringList getKnownDevices() const;

    // 删除设备参数配置
    void removeDeviceParams(const QString& deviceId);

    // 为特定设备ID生成默认参数
    CameraParams generateDefaultParamsForDevice(const QString& deviceId);

signals:
    void paramsChanged(const QString& deviceId, const CameraParams& params);
    void paramsLoaded(const QString& deviceId, const CameraParams& params);
    void paramsSaved(const QString& deviceId);

private:
    QMap<QString, CameraParams> m_deviceParams;
    QSettings m_settings;
    QString m_settingsGroup;

    // 内部辅助方法
    void initializeDefaultParams();
    QString getSettingsKey(const QString& deviceId) const;
};

#endif //FFMPLAYER_FFMPLAYERCAMERAPARAMMANAGER_H
