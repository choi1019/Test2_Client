#include "StreamReceiver.h"

#include <QDebug>
#include <QElapsedTimer>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

StreamReceiver::StreamReceiver(QObject* parent)
    : QThread(parent) {}

StreamReceiver::~StreamReceiver() {
    stop();
    wait();
}

void StreamReceiver::setConfig(const ServerConfig& config) {
    m_config = config;
}

void StreamReceiver::stop() {
    m_stop.store(true);
}

void StreamReceiver::run() {
    m_stop.store(false);
    emit statusChanged(ConnectionState::Connecting);

    const std::string streamUrl = m_config.url().toStdString();
    cv::VideoCapture cap;

    cap.open(streamUrl, cv::CAP_FFMPEG);
    if (!cap.isOpened()) {
        qWarning() << "StreamReceiver: failed to open stream:" << m_config.url();
        emit errorOccurred(QString("Failed to connect to %1").arg(m_config.url()));
        emit statusChanged(ConnectionState::Error);
        return;
    }

    emit statusChanged(ConnectionState::Connected);

    int receivedFrames = 0;
    int droppedFrames = 0;
    QElapsedTimer fpsTimer;
    fpsTimer.start();
    int framesSinceLastReport = 0;
    double currentFps = 0.0;

    cv::Mat frame;
    while (!m_stop.load()) {
        if (!cap.read(frame)) {
            qWarning() << "StreamReceiver: failed to read frame, stream may have ended.";
            emit errorOccurred("Frame read failed. Stream may have ended.");
            emit statusChanged(ConnectionState::Error);
            break;
        }

        if (frame.empty()) {
            ++droppedFrames;
            continue;
        }

        ++receivedFrames;
        ++framesSinceLastReport;

        cv::Mat rgb;
        cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);

        QImage image(rgb.data, rgb.cols, rgb.rows,
                     static_cast<int>(rgb.step),
                     QImage::Format_RGB888);

        emit frameReady(image.copy());

        qint64 elapsed = fpsTimer.elapsed();
        if (elapsed >= 1000) {
            currentFps = static_cast<double>(framesSinceLastReport) * 1000.0 / static_cast<double>(elapsed);
            emit statsUpdated(currentFps, receivedFrames, droppedFrames);
            framesSinceLastReport = 0;
            fpsTimer.restart();
        }
    }

    cap.release();
    emit statsUpdated(0.0, receivedFrames, droppedFrames);
    emit statusChanged(ConnectionState::Disconnected);
}
