#include <gtest/gtest.h>
#include "ConnectionState.h"

TEST(ConnectionStateTest, ToStringDisconnected) {
    EXPECT_EQ(connectionStateToString(ConnectionState::Disconnected), "Disconnected");
}

TEST(ConnectionStateTest, ToStringConnecting) {
    EXPECT_EQ(connectionStateToString(ConnectionState::Connecting), "Connecting");
}

TEST(ConnectionStateTest, ToStringConnected) {
    EXPECT_EQ(connectionStateToString(ConnectionState::Connected), "Connected");
}

TEST(ConnectionStateTest, ToStringError) {
    EXPECT_EQ(connectionStateToString(ConnectionState::Error), "Error");
}

TEST(ConnectionStateTest, ToStringReconnecting) {
    EXPECT_EQ(connectionStateToString(ConnectionState::Reconnecting), "Reconnecting");
}

TEST(ConnectionStateTest, AllowedTransition_DisconnectedToConnecting) {
    EXPECT_TRUE(isTransitionAllowed(ConnectionState::Disconnected, ConnectionState::Connecting));
}

TEST(ConnectionStateTest, ForbiddenTransition_DisconnectedToConnected) {
    EXPECT_FALSE(isTransitionAllowed(ConnectionState::Disconnected, ConnectionState::Connected));
}

TEST(ConnectionStateTest, AllowedTransition_ConnectingToConnected) {
    EXPECT_TRUE(isTransitionAllowed(ConnectionState::Connecting, ConnectionState::Connected));
}

TEST(ConnectionStateTest, AllowedTransition_ConnectingToError) {
    EXPECT_TRUE(isTransitionAllowed(ConnectionState::Connecting, ConnectionState::Error));
}

TEST(ConnectionStateTest, AllowedTransition_ConnectedToError) {
    EXPECT_TRUE(isTransitionAllowed(ConnectionState::Connected, ConnectionState::Error));
}

TEST(ConnectionStateTest, AllowedTransition_ConnectedToDisconnected) {
    EXPECT_TRUE(isTransitionAllowed(ConnectionState::Connected, ConnectionState::Disconnected));
}

TEST(ConnectionStateTest, AllowedTransition_ConnectedToReconnecting) {
    EXPECT_TRUE(isTransitionAllowed(ConnectionState::Connected, ConnectionState::Reconnecting));
}

TEST(ConnectionStateTest, AllowedTransition_ErrorToDisconnected) {
    EXPECT_TRUE(isTransitionAllowed(ConnectionState::Error, ConnectionState::Disconnected));
}

TEST(ConnectionStateTest, AllowedTransition_ErrorToReconnecting) {
    EXPECT_TRUE(isTransitionAllowed(ConnectionState::Error, ConnectionState::Reconnecting));
}

TEST(ConnectionStateTest, ForbiddenTransition_ErrorToConnected) {
    EXPECT_FALSE(isTransitionAllowed(ConnectionState::Error, ConnectionState::Connected));
}

TEST(ConnectionStateTest, AllowedTransition_ReconnectingToConnecting) {
    EXPECT_TRUE(isTransitionAllowed(ConnectionState::Reconnecting, ConnectionState::Connecting));
}

TEST(ConnectionStateTest, ForbiddenTransition_DisconnectedToError) {
    EXPECT_FALSE(isTransitionAllowed(ConnectionState::Disconnected, ConnectionState::Error));
}
