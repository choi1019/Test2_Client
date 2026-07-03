# Test2_Client – Video Streaming Client

A desktop video streaming client written in C++ using Qt6 and OpenCV.  
It connects to an HTTP MJPEG or RTSP streaming server, receives frames in a background thread, and displays them in a resizable Qt window.

## Dependencies

| Library | Version | Purpose |
|---------|---------|---------|
| Qt6 (Core, Gui, Widgets) | ≥ 6.2 | UI and threading |
| OpenCV (core, videoio, imgproc) | ≥ 4.5 | Frame capture and decoding |
| GTest | ≥ 1.11 | Unit testing |
| Ninja | any | Build tool |
| GDB | any | Debugging |

On Ubuntu/Debian:
```bash
sudo apt install -y \
    cmake ninja-build g++ \
    qt6-base-dev \
    libopencv-dev \
    libgtest-dev
```

## Build

```bash
# Configure (generates build/ directory)
cmake --preset default

# Build the streaming client
cmake --build --preset streaming_client

# Build and run unit tests
cmake --build --preset test_client
ctest --preset default
```

## Run

```bash
./build/streaming_client
```

Enter the server URL in the **Server URL** field (default: `http://localhost:5000/video_feed`) and click **Connect**.

## Compatible Server

This client is designed to work with [choi1019/StreamingServer](https://github.com/choi1019/StreamingServer), a Python/Flask HTTP MJPEG server.

```bash
# Start the server
python src/__init__.py
```

## Architecture

```
main.cpp
  └── MainWindow (QMainWindow)
        ├── VideoWidget     – displays the latest decoded frame
        └── StreamReceiver  – QThread reading frames via OpenCV VideoCapture
              └── ServerConfig – URL parsing and config file load/save
```

### Key classes

| Class | File | Role |
|-------|------|------|
| `ServerConfig` | `src/ServerConfig.h` | URL model with parse / load / save |
| `ConnectionState` | `src/ConnectionState.h` | State enum with transition guard |
| `StreamReceiver` | `src/StreamReceiver.h` | Background thread, emits `frameReady` |
| `FrameBuffer` | `src/FrameBuffer.h` | Thread-safe bounded ring buffer |
| `VideoWidget` | `src/VideoWidget.h` | Aspect-ratio-preserving frame display |
| `MainWindow` | `src/MainWindow.h` | Full UI: URL entry, connect, stats |

## VSCode

Open the workspace folder in VSCode. CMake Tools will auto-configure.  
Use the **Run streaming_client** / **Debug streaming_client** launch configurations.

## Related documents

- [product_backlogs.md](product_backlogs.md) – full product backlog
- [sprint_1.md](sprint_1.md) – Sprint 1 scope and tasks