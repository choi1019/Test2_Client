#pragma once

#include <QString>

struct ServerConfig {
    QString protocol;
    QString host;
    int port{5000};
    QString path;

    QString url() const;

    static ServerConfig fromUrl(const QString& url, bool* ok = nullptr);
    static ServerConfig defaultConfig();

    bool save(const QString& filePath) const;
    static ServerConfig load(const QString& filePath, bool* ok = nullptr);

    bool isValid() const;
};
