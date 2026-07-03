#include "FrameBuffer.h"

#include <QMutexLocker>

FrameBuffer::FrameBuffer(int maxSize)
    : m_maxSize(maxSize > 0 ? maxSize : 1) {}

void FrameBuffer::push(const QImage& frame) {
    QMutexLocker locker(&m_mutex);
    if (static_cast<int>(m_queue.size()) >= m_maxSize) {
        m_queue.pop();
        ++m_dropped;
    }
    m_queue.push(frame);
}

bool FrameBuffer::pop(QImage& frame) {
    QMutexLocker locker(&m_mutex);
    if (m_queue.empty()) {
        return false;
    }
    frame = std::move(m_queue.front());
    m_queue.pop();
    return true;
}

int FrameBuffer::size() const {
    QMutexLocker locker(&m_mutex);
    return static_cast<int>(m_queue.size());
}

int FrameBuffer::droppedCount() const {
    QMutexLocker locker(&m_mutex);
    return m_dropped;
}

void FrameBuffer::clear() {
    QMutexLocker locker(&m_mutex);
    while (!m_queue.empty()) {
        m_queue.pop();
    }
}
