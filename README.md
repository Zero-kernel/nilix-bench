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

## Headline Snapshot (Nilix `22914146` vs Host Linux `Linux 7.3.6-300.fc45.x86_64`)

- **Syscall coverage**: **386 / 386 (100.0%)** Linux x86-64 ABI + **24** Nilix native extensions
- **Benchmarks measured**: **373** (386/386 syscalls, 0 skipped) — Raw Geomean: `kvm_4vcpu_host` **1.07x**, `kvm_4vcpu_hw` 0.65x, `kvm_4vcpu` 0.35x
- **Adjusted Geomean (365 comparable metrics, excl. 8 semantic/env-divergent)**: `kvm_4vcpu_host` **1.02x**, `kvm_4vcpu_hw` 0.61x, `kvm_4vcpu` 0.33x
- **Parity (`kvm_4vcpu_host`)**: **214 / 373** beat Host Linux (`>= 1.00x`), **255 / 373** at `>= 0.90x`, **299 / 373** at `>= 0.80x`

| Canonical Benchmark | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---:|---:|---:|---:|---:|
| `getpid_ns` | 105 ns | 490 ns | 332 ns | 89 ns | **1.18x** |
| `ctx_switch_pipe_ns` | 2,652 ns | 1,318 ns | 852 ns | 650 ns | **4.08x** |
| `page_fault_anon_4k_ns` | 1,302 ns | 2,130 ns | 1,521 ns | 1,258 ns | **1.03x** |
| `mmap_touch_munmap_ops_sec` | 264,589 ops/s | 170,148 ops/s | 197,416 ops/s | 232,004 ops/s | 0.88x |
| `open_read_close_ops_sec` | 795,460 ops/s | 233,156 ops/s | 371,962 ops/s | 365,147 ops/s | 0.46x |
| `epoll_pipe_rtt_ns` | 754 ns | 2,375 ns | 1,140 ns | 700 ns | **1.08x** |
| `unix_stream_64k_mbps` | 41,143 Mbps | 53,268 Mbps | 56,231 Mbps | 49,670 Mbps | **1.21x** |
| `tcp_loopback_64k_mbps` | 28,922 Mbps | 40,325 Mbps | 43,007 Mbps | 38,191 Mbps | **1.32x** |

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
