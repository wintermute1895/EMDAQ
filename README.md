# EMDAQ — Edge Multimodal Data Acquisition

**EMDAQ** is a lightweight, C/C++ **bounded-memory multimodal data acquisition, offline spooling, and async offload core** for resource-constrained edge devices (such as ESP32-S3 camera/sensor nodes and custom wearables).

It bridges the gap between scalar IoT telemetry (MQTT/ESPHome) and heavy robotics/streaming stacks (ROS 2/WebRTC) by providing a deterministic, domain-agnostic kernel for:
- **Multimodal Capture Encapsulation**: Packaging camera frames (JPEG), short audio clips, and sensor snapshots with timestamps, device capability manifests, and idempotency keys.
- **Bounded Buffering & Offline Spooling**: Operating strictly within fixed PSRAM/RAM budgets with optional flash persistence (e.g., LittleFS/SD), FIFO eviction, and crash-safe recovery on reconnect.
- **Reliable Uplink & Async Task Lifecycle**: Submitting payloads to high-latency cloud or LAN inference/agent backends (2–20s latency) with ACK, retry, deduplication, timeout, cancellation, and structured result callbacks.
- **Portable Core + Realistic Platform Ports**: Portable state machines and wire contracts tested deterministically on macOS/Linux hosts, paired with thin platform adapters for ESP-IDF (drivers, DMA, Wi-Fi, flash, power).

## Target Use Cases

- **Physical AI & Personal Assistant Hardware**: Camera/sensor-equipped MCU devices submitting multimodal observations to cloud VLMs/LLMs and receiving compact structured actions or summaries.
- **Embodied AI Field & Egocentric Data Collection**: Low-cost, portable MCU capture nodes collecting timestamped multimodal episodes over unreliable Wi-Fi without OOM or silent frame loss.

## V1 Minimal Scope

Included in V1:
- Core C types, wire contract, and portable task lifecycle state machine (`include/emdaq/`, `src/core/`).
- Bounded memory/flash spool interface and reliable HTTP upload/dedup semantics (`docs/protocol-v1.md`).
- ESP-IDF port boundary targeting **Seeed XIAO ESP32-S3 Sense** (`ports/esp_idf/`).
- POSIX host port & fault-injection test harness for macOS/Linux (`ports/posix/`, `tests/`).
- Minimal reference gateway contract for proxying tasks to cloud VLM/LLM APIs (`examples/gateway_ref/`).

Explicitly **out of scope** for V1:
- Domain/product logic (e.g., healthcare, medication, smart-home UI/UX state machines).
- Continuous full-duplex audio/video streaming (use WebRTC/LiveKit instead).
- On-device model inference implementations (reserved via the `Executor` seam; V1 uses cloud/LAN offload only).
- Multi-node orchestration, motor/actuator control, or training data pipelines.

## Repository Layout

```text
EMDAQ/
├── CMakeLists.txt           # Host build & test entrypoint (macOS/Linux)
├── idf_component.yml        # ESP-IDF component manifest
├── docs/
│   └── protocol-v1.md       # V1 envelope, spooling, and async task protocol
├── include/emdaq/           # Public C API headers
├── src/core/                # Portable core implementation (no hardware deps)
├── ports/
│   ├── esp_idf/             # ESP32-S3 / FreeRTOS / LittleFS / HTTP adapter
│   └── posix/               # macOS/Linux host & fault-injection adapter
├── examples/
│   └── gateway_ref/         # Thin reference cloud-inference gateway contract
└── tests/                   # Host deterministic unit & fault-injection tests
```

## Quick Build (Host)

```bash
cmake -S . -B build
cmake --build build
```

## License

Apache-2.0
