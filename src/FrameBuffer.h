#pragma once

#include <QImage>
#include <QMutex>
#include <queue>

class FrameBuffer {
public:
    explicit FrameBuffer(int maxSize = 5);

    void push(const QImage& frame);
    bool pop(QImage& frame);
    int size() const;
    int droppedCount() const;
    void clear();

private:
    int m_maxSize;
    std::queue<QImage> m_queue;
    mutable QMutex m_mutex;
    int m_dropped{0};
};
