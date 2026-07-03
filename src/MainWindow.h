#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include "ConnectionState.h"
#include "ServerConfig.h"
#include "StreamReceiver.h"
#include "VideoWidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onConnectClicked();
    void onDisconnectClicked();
    void onStatusChanged(ConnectionState state);
    void onErrorOccurred(const QString& message);
    void onStatsUpdated(double fps, int received, int dropped);

private:
    void setupUi();
    void loadSettings();
    void saveSettings();
    void applyConnectionState(ConnectionState state);

    QWidget* m_centralWidget{nullptr};
    QLineEdit* m_urlEdit{nullptr};
    QPushButton* m_connectBtn{nullptr};
    QPushButton* m_disconnectBtn{nullptr};
    QLabel* m_statusLabel{nullptr};
    QLabel* m_statsLabel{nullptr};
    VideoWidget* m_videoWidget{nullptr};

    StreamReceiver* m_receiver{nullptr};
    ConnectionState m_state{ConnectionState::Disconnected};

    static constexpr const char* kConfigFile = "streaming_client.json";
};
