#include "ServerConfig.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QUrl>

QString ServerConfig::url() const {
    QString result = protocol + "://" + host;
    if (port > 0) {
        result += ":" + QString::number(port);
    }
    if (!path.isEmpty()) {
        if (!path.startsWith('/')) {
            result += '/';
        }
        result += path;
    }
    return result;
}

ServerConfig ServerConfig::fromUrl(const QString& rawUrl, bool* ok) {
    if (ok) {
        *ok = false;
    }

    QUrl parsed(rawUrl);
    if (!parsed.isValid() || parsed.host().isEmpty()) {
        return {};
    }

    const QString scheme = parsed.scheme().toLower();
    if (scheme != "http" && scheme != "https" && scheme != "rtsp") {
        return {};
    }

    ServerConfig cfg;
    cfg.protocol = scheme;
    cfg.host = parsed.host();
    cfg.port = parsed.port(-1);
    if (cfg.port < 0) {
        cfg.port = (scheme == "rtsp") ? 554 : 80;
    }
    cfg.path = parsed.path();
    if (!parsed.query().isEmpty()) {
        cfg.path += "?" + parsed.query();
    }

    if (ok) {
        *ok = true;
    }
    return cfg;
}

ServerConfig ServerConfig::defaultConfig() {
    ServerConfig cfg;
    cfg.protocol = "http";
    cfg.host = "localhost";
    cfg.port = 5000;
    cfg.path = "/video_feed";
    return cfg;
}

bool ServerConfig::isValid() const {
    if (protocol.isEmpty() || host.isEmpty()) {
        return false;
    }
    if (protocol != "http" && protocol != "https" && protocol != "rtsp") {
        return false;
    }
    if (port <= 0 || port > 65535) {
        return false;
    }
    return true;
}

bool ServerConfig::save(const QString& filePath) const {
    QJsonObject obj;
    obj["protocol"] = protocol;
    obj["host"] = host;
    obj["port"] = port;
    obj["path"] = path;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    file.write(QJsonDocument(obj).toJson());
    return true;
}

ServerConfig ServerConfig::load(const QString& filePath, bool* ok) {
    if (ok) {
        *ok = false;
    }

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return defaultConfig();
    }

    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        return defaultConfig();
    }

    QJsonObject obj = doc.object();
    ServerConfig cfg;
    cfg.protocol = obj.value("protocol").toString("http");
    cfg.host = obj.value("host").toString("localhost");
    cfg.port = obj.value("port").toInt(5000);
    cfg.path = obj.value("path").toString("/video_feed");

    if (!cfg.isValid()) {
        return defaultConfig();
    }

    if (ok) {
        *ok = true;
    }
    return cfg;
}
