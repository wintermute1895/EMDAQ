# EMDAQ Protocol & Boundary Specification (v1 Draft)

This document defines the V1 technical boundary of **EMDAQ**: what enters the core, how payloads and async tasks move through bounded resources, and what stays outside the core.

## 1. Layering & Decoupling Boundary

- **Upper Layer (Private Product / Application, e.g., AERA)**:
  - Owns domain concepts, product state machine, UI/UX (buttons, LEDs, audio prompts), prompts, and business data models.
  - Submits generic typed `emdaq_task_request_t` jobs and consumes `emdaq_task_event_t` / `emdaq_task_result_t`.
- **EMDAQ Core (`include/emdaq/`, `src/core/`)**:
  - Domain-agnostic, portable C11 library.
  - Owns payload envelope metadata, bounded spool policy, retry/dedup rules, and async task lifecycle state machine.
- **Platform Ports (`ports/esp_idf/`, `ports/posix/`)**:
  - Implement hardware/OS primitives: clock, PSRAM/heap allocator with hard caps, optional flash storage (LittleFS/SD), HTTP/TLS transport, and logging.

## 2. Multimodal Capture Envelope

Every captured observation is wrapped in a self-describing envelope before spooling or upload:

| Field | Type | Description |
| :--- | :--- | :--- |
| `envelope_id` | `char[37]` (UUIDv4 / ULID) | Globally unique idempotency key for deduplication |
| `device_id` | `char[32]` | Stable hardware node identifier |
| `captured_at_ms` | `uint64_t` | Monotonic or wall-clock capture timestamp (ms) |
| `modality` | `enum` | `IMAGE_JPEG`, `AUDIO_PCM`, `SENSOR_JSON`, `BUNDLE` |
| `task_type` | `char[32]` | Opaque routing hint (e.g., `vision.extract`, `obs.ingest`) |
| `payload_len` | `uint32_t` | Exact byte length of attached binary payload |
| `payload_crc32` | `uint32_t` | Integrity checksum verified on spool read & ingest |

## 3. Bounded Spool & Offline Policy

- **Hard Memory Cap**: All in-flight buffers are bounded by a compile-time/init-time byte budget (e.g., 512 KB–2 MB PSRAM on ESP32-S3). Allocation beyond budget fails fast with `EMDAQ_ERR_NO_MEM` rather than crashing.
- **Optional Flash Spool**: When offline (or when `EMDAQ_POLICY_SPOOL_OFFLINE` is set), envelopes are persisted to a fixed-quota flash ring (LittleFS/SD) with FIFO eviction when full.
- **Crash-Safe Commit**: A spooled record is marked removable only after the gateway returns an explicit idempotent `ACK` for `envelope_id`.

## 4. Async Task Lifecycle State Machine

```text
IDLE
  -> CAPTURED
  -> SPOOLED        (optional, when offline or queued)
  -> UPLOADING      (idempotent multipart/binary HTTP POST)
  -> RUNNING        (accepted by gateway; waiting for inference/task result)
  -> SUCCEEDED      (structured JSON/CBOR result returned within timeout)
  |  FAILED         (terminal error or retries exhausted)
  |  CANCELLED      (cancelled by caller; stale responses ignored)
  |  TIMED_OUT      (exceeded per-task deadline)
```

## 5. Executor Seam (Cloud First, Hybrid Ready)

V1 implements a single concrete executor: **HTTP Cloud/LAN Gateway** (uploading the envelope to a thin backend service that proxies to VLM/LLM APIs such as GLM).

The internal `Executor` boundary keeps local/hybrid execution possible in future versions (e.g., local blur/motion gate or LAN small VLM) without changing upper-layer callers, while **V1 makes no claim of on-device model inference**.

## 6. Reference Wire Contract (Device <-> Gateway)

- `POST /v1/tasks` (`multipart/form-data` or length-prefixed binary + JSON header)
  - Header: `X-EMDAQ-Idempotency-Key: <envelope_id>`
  - Returns `200 OK` (sync fast path) or `202 Accepted` (`{"task_id": "...", "status": "running"}`).
- `GET /v1/tasks/{task_id}` (or SSE stream in later revision)
  - Returns compact JSON: `{"task_id": "...", "status": "succeeded|failed|running", "result": {...}, "error": null}`.
- `POST /v1/tasks/{task_id}/cancel`
  - Best-effort remote cancellation; device immediately transitions local state to `CANCELLED` and drops any late response.
