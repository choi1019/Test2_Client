#include "MainWindow.h"

#include <QApplication>
#include <QCloseEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QDebug>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setupUi();
    loadSettings();
    applyConnectionState(m_state);
}

MainWindow::~MainWindow() {
    if (m_receiver && m_receiver->isRunning()) {
        m_receiver->stop();
        m_receiver->wait(3000);
    }
}

void MainWindow::setupUi() {
    setWindowTitle("Video Streaming Client");
    resize(800, 620);

    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);

    auto* mainLayout = new QVBoxLayout(m_centralWidget);
    mainLayout->setContentsMargins(8, 8, 8, 8);
    mainLayout->setSpacing(6);

    // --- Connection bar ---
    auto* connLayout = new QHBoxLayout();
    connLayout->addWidget(new QLabel("Server URL:", this));

    m_urlEdit = new QLineEdit(this);
    m_urlEdit->setPlaceholderText("http://localhost:5000/video_feed");
    connLayout->addWidget(m_urlEdit, 1);

    m_connectBtn = new QPushButton("Connect", this);
    connLayout->addWidget(m_connectBtn);

    m_disconnectBtn = new QPushButton("Disconnect", this);
    connLayout->addWidget(m_disconnectBtn);

    mainLayout->addLayout(connLayout);

    // --- Status bar ---
    m_statusLabel = new QLabel("Status: Disconnected", this);
    m_statsLabel = new QLabel("", this);
    auto* statusLayout = new QHBoxLayout();
    statusLayout->addWidget(m_statusLabel);
    statusLayout->addStretch();
    statusLayout->addWidget(m_statsLabel);
    mainLayout->addLayout(statusLayout);

    // --- Video display ---
    m_videoWidget = new VideoWidget(this);
    mainLayout->addWidget(m_videoWidget, 1);

    // --- Signals ---
    connect(m_connectBtn, &QPushButton::clicked, this, &MainWindow::onConnectClicked);
    connect(m_disconnectBtn, &QPushButton::clicked, this, &MainWindow::onDisconnectClicked);
}

void MainWindow::loadSettings() {
    bool ok = false;
    ServerConfig cfg = ServerConfig::load(kConfigFile, &ok);
    if (!ok) {
        cfg = ServerConfig::defaultConfig();
    }
    m_urlEdit->setText(cfg.url());
}

void MainWindow::saveSettings() {
    bool parseOk = false;
    ServerConfig cfg = ServerConfig::fromUrl(m_urlEdit->text().trimmed(), &parseOk);
    if (parseOk) {
        cfg.save(kConfigFile);
    }
}

void MainWindow::onConnectClicked() {
    const QString rawUrl = m_urlEdit->text().trimmed();
    bool ok = false;
    ServerConfig cfg = ServerConfig::fromUrl(rawUrl, &ok);
    if (!ok || !cfg.isValid()) {
        QMessageBox::warning(this, "Invalid URL",
                             "Please enter a valid URL (e.g. http://localhost:5000/video_feed).");
        return;
    }

    saveSettings();

    if (!m_receiver) {
        m_receiver = new StreamReceiver(this);
        connect(m_receiver, &StreamReceiver::frameReady,
                m_videoWidget, &VideoWidget::setFrame,
                Qt::QueuedConnection);
        connect(m_receiver, &StreamReceiver::statusChanged,
                this, &MainWindow::onStatusChanged,
                Qt::QueuedConnection);
        connect(m_receiver, &StreamReceiver::errorOccurred,
                this, &MainWindow::onErrorOccurred,
                Qt::QueuedConnection);
        connect(m_receiver, &StreamReceiver::statsUpdated,
                this, &MainWindow::onStatsUpdated,
                Qt::QueuedConnection);
    }

    if (m_receiver->isRunning()) {
        return;
    }

    m_receiver->setConfig(cfg);
    m_receiver->start();
}

void MainWindow::onDisconnectClicked() {
    if (m_receiver && m_receiver->isRunning()) {
        m_receiver->stop();
    }
}

void MainWindow::onStatusChanged(ConnectionState state) {
    m_state = state;
    applyConnectionState(state);
}

void MainWindow::onErrorOccurred(const QString& message) {
    qWarning() << "Stream error:" << message;
    statusBar()->showMessage("Error: " + message, 5000);
}

void MainWindow::onStatsUpdated(double fps, int received, int dropped) {
    if (fps > 0.0) {
        m_statsLabel->setText(
            QString("FPS: %1  Received: %2  Dropped: %3")
                .arg(fps, 0, 'f', 1)
                .arg(received)
                .arg(dropped));
    } else {
        m_statsLabel->setText(
            QString("Received: %1  Dropped: %2").arg(received).arg(dropped));
    }
}

void MainWindow::applyConnectionState(ConnectionState state) {
    m_statusLabel->setText("Status: " + connectionStateToString(state));

    switch (state) {
    case ConnectionState::Disconnected:
        m_connectBtn->setEnabled(true);
        m_disconnectBtn->setEnabled(false);
        m_urlEdit->setEnabled(true);
        break;
    case ConnectionState::Connecting:
        m_connectBtn->setEnabled(false);
        m_disconnectBtn->setEnabled(true);
        m_urlEdit->setEnabled(false);
        break;
    case ConnectionState::Connected:
        m_connectBtn->setEnabled(false);
        m_disconnectBtn->setEnabled(true);
        m_urlEdit->setEnabled(false);
        break;
    case ConnectionState::Error:
        m_connectBtn->setEnabled(true);
        m_disconnectBtn->setEnabled(false);
        m_urlEdit->setEnabled(true);
        break;
    case ConnectionState::Reconnecting:
        m_connectBtn->setEnabled(false);
        m_disconnectBtn->setEnabled(true);
        m_urlEdit->setEnabled(false);
        break;
    }
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (m_receiver && m_receiver->isRunning()) {
        m_receiver->stop();
        m_receiver->wait(3000);
    }
    saveSettings();
    event->accept();
}
