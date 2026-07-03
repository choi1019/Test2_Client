#pragma once

#include <QThread>
#include <QImage>
#include <atomic>
#include "ServerConfig.h"
#include "ConnectionState.h"

class StreamReceiver : public QThread {
    Q_OBJECT
public:
    explicit StreamReceiver(QObject* parent = nullptr);
    ~StreamReceiver() override;

    void setConfig(const ServerConfig& config);
    void stop();

signals:
    void frameReady(const QImage& frame);
    void statusChanged(ConnectionState state);
    void errorOccurred(const QString& message);
    void statsUpdated(double fps, int received, int dropped);

protected:
    void run() override;

private:
    ServerConfig m_config;
    std::atomic<bool> m_stop{false};
};
