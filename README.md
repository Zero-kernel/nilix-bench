# nilix-bench

Comprehensive syscall & subsystem microbenchmark suite, Linux x86-64 comparison baselines, and syscall coverage tracker for **[Nilix OS](https://github.com/Zero-kernel/Nilix)**.

## What's Inside

- [`bench/nilix_syscall_bench.c`](bench/nilix_syscall_bench.c) — Single static musl C suite running **373 microbenchmarks across 18 suites covering all 386 / 386 Linux x86-64 syscalls** identically on both Host Linux and Nilix.
- [`baselines/`](baselines/) — Machine-readable JSON baselines:
  - [`linux_host.json`](baselines/linux_host.json) — Native Host Linux reference
  - [`nilix_kvm_4vcpu.json`](baselines/nilix_kvm_4vcpu.json) — Nilix 4-vCPU KVM (`qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`)
  - [`nilix_kvm_4vcpu_hw.json`](baselines/nilix_kvm_4vcpu_hw.json) — Nilix 4-vCPU KVM + HW features (`+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`)
  - [`nilix_kvm_4vcpu_host.json`](baselines/nilix_kvm_4vcpu_host.json) — Nilix 4-vCPU KVM (`-cpu host`)
- [`catalog/syscalls.json`](catalog/syscalls.json) & [`docs/syscall-gap.md`](docs/syscall-gap.md) — Complete 386-entry Linux x86-64 syscall coverage matrix.
- [`reports/all_386_syscalls.md`](reports/all_386_syscalls.md) — **All 386 Linux x86-64 syscalls side-by-side** (sorted by syscall number `0..472`).
- [`reports/latest_comparison.md`](reports/latest_comparison.md) — Full 373-benchmark 18-suite report & optimization target rankings.

## Headline Snapshot (Nilix `unknown` vs Host Linux `Linux 7.3.6-300.fc45.x86_64`)

- **Syscall coverage**: **386 / 386 (100.0%)** Linux x86-64 ABI + **24** Nilix native extensions
- **Benchmarks measured**: **373** (386/386 syscalls, 0 skipped) — Raw Geomean: `kvm_4vcpu_host` **1.01x**, `kvm_4vcpu_hw` 0.70x, `kvm_4vcpu` 0.39x
- **Adjusted Geomean (365 comparable metrics, excl. 8 semantic/env-divergent)**: `kvm_4vcpu_host` 0.96x, `kvm_4vcpu_hw` 0.67x, `kvm_4vcpu` 0.37x
- **Parity (`kvm_4vcpu_host`)**: **185 / 373** beat Host Linux (`>= 1.00x`), **217 / 373** at `>= 0.90x`, **267 / 373** at `>= 0.80x`

| Canonical Benchmark | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---:|---:|---:|---:|---:|
| `getpid_ns` | 178 ns | 876 ns | 432 ns | 144 ns | **1.24x** |
| `ctx_switch_pipe_ns` | 4,881 ns | 1,788 ns | 1,161 ns | 805 ns | **6.06x** |
| `page_fault_anon_4k_ns` | 1,921 ns | 2,355 ns | 1,743 ns | 1,885 ns | **1.02x** |
| `mmap_touch_munmap_ops_sec` | 172,666 ops/s | 167,456 ops/s | 185,318 ops/s | 206,418 ops/s | **1.20x** |
| `open_read_close_ops_sec` | 510,387 ops/s | 278,570 ops/s | 527,563 ops/s | 739,619 ops/s | **1.45x** |
| `epoll_pipe_rtt_ns` | 1,163 ns | 3,222 ns | 1,551 ns | 1,068 ns | **1.09x** |
| `unix_stream_64k_mbps` | 37,396 Mbps | 34,503 Mbps | 32,973 Mbps | 29,090 Mbps | 0.78x |
| `tcp_loopback_64k_mbps` | 27,389 Mbps | 27,076 Mbps | 23,921 Mbps | 23,985 Mbps | 0.88x |

See the complete 386-syscall comparison in [`reports/all_386_syscalls.md`](reports/all_386_syscalls.md), the full 373-benchmark report in [`reports/latest_comparison.md`](reports/latest_comparison.md), and the syscall catalog in [`docs/syscall-gap.md`](docs/syscall-gap.md).

## Quickstart

```bash
# 1. Run Host Linux baseline
python3 scripts/run_bench.py --target host --out baselines/linux_host.json

# 2. Run Nilix KVM baselines (from a Nilix build with esp-busybox)
python3 scripts/run_bench.py --target nilix \
  --nilix-repo /path/to/Nilix \
  --esp /path/to/Nilix/esp-busybox \
  --busybox /path/to/Nilix/target/conformance/build/busybox/busybox \
  --profile kvm_4vcpu_host --out baselines/nilix_kvm_4vcpu_host.json

# 3. Run a single subsystem suite while iterating on optimizations
python3 scripts/run_bench.py --target nilix --suite vfs_meta ...

# 4. Re-sync syscall catalog & regenerate markdown reports
python3 scripts/sync_syscall_catalog.py --nilix-repo /path/to/Nilix
python3 scripts/generate_report.py
```

## License

MIT — see [LICENSE](LICENSE).
