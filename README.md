# nilix-bench

Comprehensive syscall & subsystem microbenchmark suite, Linux x86-64 comparison baselines, and syscall coverage tracker for **[Nilix OS](https://github.com/Zero-kernel/Nilix)**.

## What's Inside

- [`bench/nilix_syscall_bench.c`](bench/nilix_syscall_bench.c) — Single static musl C suite running **110 microbenchmarks across 8 subsystems** (`proc`, `time`, `vfs_meta`, `vfs_io`, `mm`, `ipc`, `signal`, `net`) identically on both Host Linux and Nilix.
- [`baselines/`](baselines/) — Machine-readable JSON baselines:
  - [`linux_host.json`](baselines/linux_host.json) — Native Host Linux reference
  - [`nilix_kvm_4vcpu.json`](baselines/nilix_kvm_4vcpu.json) — Nilix 4-vCPU KVM (`qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`)
  - [`nilix_kvm_4vcpu_hw.json`](baselines/nilix_kvm_4vcpu_hw.json) — Nilix 4-vCPU KVM + HW features (`+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`)
- [`catalog/syscalls.json`](catalog/syscalls.json) & [`docs/syscall-gap.md`](docs/syscall-gap.md) — Complete 386-entry Linux x86-64 syscall coverage matrix & prioritized missing-syscall roadmap (`P0`/`P1`/`P2`/`P3`).
- [`reports/latest_comparison.md`](reports/latest_comparison.md) — Full 110-benchmark side-by-side table & Top-15 optimization targets.

## Headline Snapshot (Nilix `0ada475` vs Host Linux `Linux 7.3.6-300.fc45.x86_64`)

- **Syscall coverage**: **194 / 386 (50.26%)** Linux x86-64 ABI + **24** Nilix native extensions
- **Benchmarks measured**: **108** on Nilix HW (`1` beat Host Linux, `5` at `>= 0.80x` parity)

| Canonical Benchmark | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---:|---:|---:|---:|
| `getpid_ns` | 110 ns | 1,691 ns | 710 ns | 0.15x |
| `ctx_switch_pipe_ns` | 2,857 ns | 4,563 ns | 2,126 ns | **1.34x** |
| `page_fault_anon_4k_ns` | 1,391 ns | 1,680 ns | 2,414 ns | 0.58x |
| `mmap_touch_munmap_ops_sec` | 257,433 ops/s | 127,346 ops/s | 183,430 ops/s | 0.71x |
| `open_read_close_ops_sec` | 672,357 ops/s | 110,355 ops/s | 212,192 ops/s | 0.32x |
| `epoll_pipe_rtt_ns` | 808 ns | 7,508 ns | 3,390 ns | 0.24x |
| `unix_stream_64k_mbps` | 44,402 Mbps | 34,712 Mbps | 32,367 Mbps | 0.73x |
| `tcp_loopback_64k_mbps` | 31,435 Mbps | 28,815 Mbps | 27,916 Mbps | 0.89x |

See the complete 110-benchmark report in [`reports/latest_comparison.md`](reports/latest_comparison.md) and the full syscall gap tracker in [`docs/syscall-gap.md`](docs/syscall-gap.md).

## Quickstart

```bash
# 1. Run Host Linux baseline
python3 scripts/run_bench.py --target host --out baselines/linux_host.json

# 2. Run Nilix dual-profile KVM baselines (from a Nilix build with esp-busybox)
python3 scripts/run_bench.py --target nilix \
  --nilix-repo /path/to/Nilix \
  --esp /path/to/Nilix/esp-busybox \
  --busybox /path/to/Nilix/target/conformance/build/busybox/busybox \
  --profile kvm_4vcpu_hw --out baselines/nilix_kvm_4vcpu_hw.json

# 3. Run a single subsystem suite while iterating on optimizations
python3 scripts/run_bench.py --target nilix --suite vfs_meta ...

# 4. Re-sync syscall catalog & regenerate markdown reports
python3 scripts/sync_syscall_catalog.py --nilix-repo /path/to/Nilix
python3 scripts/generate_report.py
```

## License

MIT — see [LICENSE](LICENSE).
