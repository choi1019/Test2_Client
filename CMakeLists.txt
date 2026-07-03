cmake_minimum_required(VERSION 3.16)
project(Test2_Client LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

include(CTest)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
find_package(OpenCV REQUIRED COMPONENTS core videoio imgproc)

set(CLIENT_SOURCES
    src/main.cpp
    src/ServerConfig.cpp
    src/StreamReceiver.cpp
    src/FrameBuffer.cpp
    src/VideoWidget.cpp
    src/MainWindow.cpp
)

add_executable(streaming_client ${CLIENT_SOURCES})

target_link_libraries(streaming_client
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    ${OpenCV_LIBS}
)

target_include_directories(streaming_client
    PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    src
)

if(BUILD_TESTING)
    find_package(GTest REQUIRED)

    set(TEST_SOURCES
        tests/test_server_config.cpp
        tests/test_connection_state.cpp
        tests/test_frame_buffer.cpp
        src/ServerConfig.cpp
        src/FrameBuffer.cpp
    )

    add_executable(test_client ${TEST_SOURCES})

    target_link_libraries(test_client
        PRIVATE
        Qt6::Core
        Qt6::Gui
        ${OpenCV_LIBS}
        GTest::gtest_main
    )

    target_include_directories(test_client
        PRIVATE
        ${OpenCV_INCLUDE_DIRS}
        src
    )

    include(GoogleTest)
    gtest_discover_tests(test_client)
endif()
