# ESP-IDF Platform Port (ESP32-S3)

Target reference board for V1 validation: **Seeed XIAO ESP32-S3 Sense** (ESP32-S3, PSRAM, OV2640 camera, Wi-Fi).

Planned adapter responsibilities:
- Camera frame acquisition into bounded PSRAM buffers (`esp_camera`).
- LittleFS/SD offline spool backend implementing `emdaq_spool_port_t`.
- `esp_http_client` reliable upload/poll/cancel backend implementing `emdaq_transport_port_t`.
- FreeRTOS task/timer glue and monotonic clock.
