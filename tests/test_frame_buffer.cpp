#include <gtest/gtest.h>
#include "FrameBuffer.h"

static QImage makeTestFrame(int width, int height) {
    return QImage(width, height, QImage::Format_RGB888);
}

TEST(FrameBufferTest, EmptyBufferReturnsNothing) {
    FrameBuffer buf(3);
    QImage frame;
    EXPECT_FALSE(buf.pop(frame));
    EXPECT_EQ(buf.size(), 0);
}

TEST(FrameBufferTest, PushAndPopSingleFrame) {
    FrameBuffer buf(3);
    QImage input = makeTestFrame(640, 480);
    buf.push(input);
    EXPECT_EQ(buf.size(), 1);

    QImage output;
    EXPECT_TRUE(buf.pop(output));
    EXPECT_FALSE(output.isNull());
    EXPECT_EQ(buf.size(), 0);
}

TEST(FrameBufferTest, PushMultipleFramesFifoOrder) {
    FrameBuffer buf(3);
    buf.push(makeTestFrame(100, 100));
    buf.push(makeTestFrame(200, 200));
    buf.push(makeTestFrame(300, 300));

    QImage f1, f2, f3;
    EXPECT_TRUE(buf.pop(f1));
    EXPECT_TRUE(buf.pop(f2));
    EXPECT_TRUE(buf.pop(f3));
    EXPECT_EQ(f1.width(), 100);
    EXPECT_EQ(f2.width(), 200);
    EXPECT_EQ(f3.width(), 300);
}

TEST(FrameBufferTest, OverflowDropsOldestFrame) {
    FrameBuffer buf(2);
    buf.push(makeTestFrame(100, 100));
    buf.push(makeTestFrame(200, 200));
    EXPECT_EQ(buf.droppedCount(), 0);

    buf.push(makeTestFrame(300, 300));
    EXPECT_EQ(buf.droppedCount(), 1);
    EXPECT_EQ(buf.size(), 2);

    QImage f1, f2;
    buf.pop(f1);
    buf.pop(f2);
    EXPECT_EQ(f1.width(), 200);
    EXPECT_EQ(f2.width(), 300);
}

TEST(FrameBufferTest, DroppedCountAccumulates) {
    FrameBuffer buf(1);
    buf.push(makeTestFrame(10, 10));
    buf.push(makeTestFrame(20, 20));
    buf.push(makeTestFrame(30, 30));
    EXPECT_EQ(buf.droppedCount(), 2);
}

TEST(FrameBufferTest, ClearEmptiesBuffer) {
    FrameBuffer buf(5);
    buf.push(makeTestFrame(10, 10));
    buf.push(makeTestFrame(20, 20));
    buf.clear();
    EXPECT_EQ(buf.size(), 0);

    QImage f;
    EXPECT_FALSE(buf.pop(f));
}

TEST(FrameBufferTest, MaxSizeOneAlwaysKeepsLatest) {
    FrameBuffer buf(1);
    buf.push(makeTestFrame(100, 100));
    buf.push(makeTestFrame(200, 200));

    QImage f;
    EXPECT_TRUE(buf.pop(f));
    EXPECT_EQ(f.width(), 200);
}
