# Host Tests & Fault Injection

Planned V1 host test coverage:
- Bounded buffer enforcement (`EMDAQ_ERR_NO_MEM` / `EMDAQ_ERR_SPOOL_FULL` under quota limits).
- Offline spool persistence, FIFO eviction, and exact-once ACK commit.
- Mid-flight cancellation ignoring late responses.
- Per-task timeout and idempotent retry deduplication.
