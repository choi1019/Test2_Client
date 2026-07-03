#include "VideoWidget.h"

#include <QPainter>
#include <QPaintEvent>

VideoWidget::VideoWidget(QWidget* parent)
    : QWidget(parent) {
    setMinimumSize(320, 240);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setStyleSheet("background-color: black;");
}

void VideoWidget::setFrame(const QImage& frame) {
    m_frame = frame;
    update();
}

void VideoWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    if (m_frame.isNull()) {
        painter.fillRect(rect(), Qt::black);
        painter.setPen(Qt::gray);
        painter.drawText(rect(), Qt::AlignCenter, "No signal");
        return;
    }

    QRect target = rect();
    QSizeF scaled = m_frame.size().scaled(target.size(), Qt::KeepAspectRatio);
    QRect drawRect(
        (target.width() - static_cast<int>(scaled.width())) / 2,
        (target.height() - static_cast<int>(scaled.height())) / 2,
        static_cast<int>(scaled.width()),
        static_cast<int>(scaled.height())
    );

    painter.fillRect(rect(), Qt::black);
    painter.drawImage(drawRect, m_frame);
}
