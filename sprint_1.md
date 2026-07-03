# Sprint 1: Video Streaming Client MVP

## Sprint goal

서버 스트림 수신 클라이언트의 MVP를 구현한다. 연결 설정부터 수신 루프, 화면 표시, 연결 해제까지 이어지는 전체 흐름을 Qt Widgets + OpenCV VideoCapture 기반으로 구현한다.

## Sprint period

- Start: 2026-07-03
- Type: Daily sprint
- Source backlog: `product_backlogs.md`

## Selected product backlog items

| Backlog ID | Title | Priority | Sprint Decision |
| --- | --- | --- | --- |
| PB-001 | 프로젝트 기반 | P0 | Done |
| PB-002 | 실행 환경 | P0 | Done |
| PB-003 | 연결 설정 | P0 | Done |
| PB-004 | 스트림 연결 | P0 | Done |
| PB-005 | 스트림 수신 | P0 | Done |
| PB-006 | 영상 디코딩 | P0 | Done |
| PB-007 | 화면 표시 | P0 | Done |
| PB-008 | 연결 해제 | P0 | Done |
| PB-009 | 애플리케이션 종료 | P0 | Done |
| PB-010 | 상태 표시 | P1 | Done |
| PB-011 | 오류 메시지 | P1 | Done |
| PB-014 | 프레임 버퍼링 | P1 | Done |
| PB-015 | 성능 지표 | P1 | Done |
| PB-017 | 설정 저장 | P1 | Done |
| PB-019 | 단위 테스트 | P1 | Done |

## Implementation summary

### Architecture decisions

- **Protocol**: HTTP MJPEG via OpenCV VideoCapture (compatible with choi1019/StreamingServer)
- **UI**: Qt Widgets (`QMainWindow`, `QWidget`)
- **Threading**: `StreamReceiver` extends `QThread`; UI updates via Qt signals/slots with `Qt::QueuedConnection`
- **Frame buffer**: `FrameBuffer` – bounded ring buffer (default capacity 5), drops oldest frame on overflow

### Files created

| File | Role |
| --- | --- |
| `CMakeLists.txt` | Build config; targets `streaming_client`, `test_client` |
| `CMakePresets.json` | Build presets for Ninja/g++ |
| `.vscode/` | VSCode Run/Debug/Tasks configuration |
| `src/ServerConfig.h/.cpp` | URL model: parse, validate, load/save JSON |
| `src/ConnectionState.h` | State enum + transition guard |
| `src/StreamReceiver.h/.cpp` | QThread receiver; emits `frameReady`, `statusChanged`, `statsUpdated` |
| `src/FrameBuffer.h/.cpp` | Thread-safe bounded frame ring buffer |
| `src/VideoWidget.h/.cpp` | Aspect-ratio-preserving frame display |
| `src/MainWindow.h/.cpp` | Full UI: URL entry, Connect/Disconnect, status, stats |
| `src/main.cpp` | Application entry point |
| `tests/test_server_config.cpp` | URL parse + save/load tests |
| `tests/test_connection_state.cpp` | State enum + transition tests |
| `tests/test_frame_buffer.cpp` | Buffer overflow, FIFO, clear tests |

## Build and test

```bash
# Build client
cmake --preset default
cmake --build --preset streaming_client

# Run unit tests
cmake --build --preset test_client
ctest --preset default

# Run the application
./build/streaming_client
```

## Definition of Done

- [x] CMake 빌드가 성공한다.
- [x] streaming_client 타겟이 존재한다.
- [x] Run/Debug 실행 구성이 .vscode에 존재한다.
- [x] 연결 성공 시 상태가 Connected로 표시된다.
- [x] 연결 실패 시 오류 메시지가 표시된다.
- [x] 수신 루프가 별도 스레드에서 동작한다.
- [x] 프레임이 화면에 표시되고 창 크기 변경 시 비율이 유지된다.
- [x] Disconnect 버튼으로 연결이 종료된다.
- [x] 종료 시 스레드와 네트워크가 정리된다.
- [x] 단위 테스트가 존재한다.
