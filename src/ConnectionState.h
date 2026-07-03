#pragma once

#include <QString>

enum class ConnectionState {
    Disconnected,
    Connecting,
    Connected,
    Error,
    Reconnecting
};

inline QString connectionStateToString(ConnectionState state) {
    switch (state) {
    case ConnectionState::Disconnected:
        return "Disconnected";
    case ConnectionState::Connecting:
        return "Connecting";
    case ConnectionState::Connected:
        return "Connected";
    case ConnectionState::Error:
        return "Error";
    case ConnectionState::Reconnecting:
        return "Reconnecting";
    }
    return "Unknown";
}

inline bool isTransitionAllowed(ConnectionState from, ConnectionState to) {
    switch (from) {
    case ConnectionState::Disconnected:
        return to == ConnectionState::Connecting;
    case ConnectionState::Connecting:
        return to == ConnectionState::Connected
            || to == ConnectionState::Error
            || to == ConnectionState::Disconnected;
    case ConnectionState::Connected:
        return to == ConnectionState::Disconnected
            || to == ConnectionState::Error
            || to == ConnectionState::Reconnecting;
    case ConnectionState::Error:
        return to == ConnectionState::Disconnected
            || to == ConnectionState::Reconnecting;
    case ConnectionState::Reconnecting:
        return to == ConnectionState::Connecting
            || to == ConnectionState::Disconnected
            || to == ConnectionState::Error;
    }
    return false;
}
