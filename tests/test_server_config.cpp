#include <gtest/gtest.h>
#include "ServerConfig.h"

TEST(ServerConfigTest, DefaultConfigIsValid) {
    ServerConfig cfg = ServerConfig::defaultConfig();
    EXPECT_EQ(cfg.protocol, "http");
    EXPECT_EQ(cfg.host, "localhost");
    EXPECT_EQ(cfg.port, 5000);
    EXPECT_EQ(cfg.path, "/video_feed");
    EXPECT_TRUE(cfg.isValid());
}

TEST(ServerConfigTest, DefaultConfigUrl) {
    ServerConfig cfg = ServerConfig::defaultConfig();
    EXPECT_EQ(cfg.url(), "http://localhost:5000/video_feed");
}

TEST(ServerConfigTest, ParseHttpUrl) {
    bool ok = false;
    ServerConfig cfg = ServerConfig::fromUrl("http://192.168.1.10:5000/video_feed", &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(cfg.protocol, "http");
    EXPECT_EQ(cfg.host, "192.168.1.10");
    EXPECT_EQ(cfg.port, 5000);
    EXPECT_EQ(cfg.path, "/video_feed");
}

TEST(ServerConfigTest, ParseRtspUrl) {
    bool ok = false;
    ServerConfig cfg = ServerConfig::fromUrl("rtsp://camera.local:554/stream", &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(cfg.protocol, "rtsp");
    EXPECT_EQ(cfg.host, "camera.local");
    EXPECT_EQ(cfg.port, 554);
}

TEST(ServerConfigTest, ParseUrlWithoutExplicitPort_Http) {
    bool ok = false;
    ServerConfig cfg = ServerConfig::fromUrl("http://example.com/feed", &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(cfg.port, 80);
}

TEST(ServerConfigTest, ParseUrlWithoutExplicitPort_Rtsp) {
    bool ok = false;
    ServerConfig cfg = ServerConfig::fromUrl("rtsp://example.com/stream", &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(cfg.port, 554);
}

TEST(ServerConfigTest, InvalidEmptyUrl) {
    bool ok = true;
    ServerConfig::fromUrl("", &ok);
    EXPECT_FALSE(ok);
}

TEST(ServerConfigTest, InvalidScheme) {
    bool ok = true;
    ServerConfig::fromUrl("ftp://example.com/stream", &ok);
    EXPECT_FALSE(ok);
}

TEST(ServerConfigTest, InvalidNoHost) {
    bool ok = true;
    ServerConfig::fromUrl("http:///video_feed", &ok);
    EXPECT_FALSE(ok);
}

TEST(ServerConfigTest, InvalidPortRange) {
    ServerConfig cfg;
    cfg.protocol = "http";
    cfg.host = "localhost";
    cfg.port = 0;
    cfg.path = "/video_feed";
    EXPECT_FALSE(cfg.isValid());

    cfg.port = 70000;
    EXPECT_FALSE(cfg.isValid());
}

TEST(ServerConfigTest, RoundTripUrl) {
    const QString original = "http://localhost:5000/video_feed";
    bool ok = false;
    ServerConfig cfg = ServerConfig::fromUrl(original, &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(cfg.url(), original);
}

TEST(ServerConfigTest, SaveAndLoad) {
    ServerConfig cfg = ServerConfig::defaultConfig();
    cfg.host = "testhost";
    cfg.port = 8080;
    cfg.path = "/stream";

    const QString filePath = "/tmp/test_server_config.json";
    EXPECT_TRUE(cfg.save(filePath));

    bool loadOk = false;
    ServerConfig loaded = ServerConfig::load(filePath, &loadOk);
    EXPECT_TRUE(loadOk);
    EXPECT_EQ(loaded.host, "testhost");
    EXPECT_EQ(loaded.port, 8080);
    EXPECT_EQ(loaded.path, "/stream");
}

TEST(ServerConfigTest, LoadMissingFileReturnsDefault) {
    bool ok = false;
    ServerConfig cfg = ServerConfig::load("/tmp/nonexistent_config_xyz.json", &ok);
    EXPECT_FALSE(ok);
    EXPECT_EQ(cfg.host, ServerConfig::defaultConfig().host);
}
