#!/usr/bin/env python3
"""Generate comparison report & README from recorded Host Linux & Nilix baselines."""
from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
from pathlib import Path
from typing import Any

SUITE_ORDER = ["proc", "time", "vfs_meta", "vfs_io", "mm", "ipc", "signal", "net"]
SUITE_TITLES = {
    "proc": "Process, Identity, Credentials & Scheduling (`proc`)",
    "time": "Clocks, Sleep & CSPRNG (`time`)",
    "vfs_meta": "VFS Path Lookup, Metadata & FD Table (`vfs_meta`)",
    "vfs_io": "VFS Data I/O & Memfd (`vfs_io`)",
    "mm": "Virtual Memory & Page Faults (`mm`)",
    "ipc": "Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)",
    "signal": "Signal Mask, Action & Full Delivery RTT (`signal`)",
    "net": "Networking — AF_UNIX, TCP & UDP Loopback (`net`)",
}


def perf_ratio(nilix_val: int, host_val: int, direction: str) -> float:
    """Return ratio where >= 1.00x means Nilix matches or beats Host Linux."""
    if nilix_val <= 0 or host_val <= 0:
        return 0.0
    if direction == "lower":
        return host_val / nilix_val
    return nilix_val / host_val


def fmt_val(v: int | None, unit: str) -> str:
    if v is None:
        return "—"
    return f"{v:,} {unit}"


def fmt_ratio(r: float | None) -> str:
    if r is None or r <= 0:
        return "—"
    if r >= 1.0:
        return f"**{r:.2f}x**"
    return f"{r:.2f}x"


def main() -> int:
    repo = Path(__file__).resolve().parent.parent
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", type=Path, default=repo / "baselines/linux_host.json")
    ap.add_argument("--nilix-std", type=Path, default=repo / "baselines/nilix_kvm_4vcpu.json")
    ap.add_argument("--nilix-hw", type=Path, default=repo / "baselines/nilix_kvm_4vcpu_hw.json")
    ap.add_argument("--catalog", type=Path, default=repo / "catalog/syscalls.json")
    args = ap.parse_args()

    host = json.loads(args.host.read_text(encoding="utf-8"))
    n_std = json.loads(args.nilix_std.read_text(encoding="utf-8"))
    n_hw = json.loads(args.nilix_hw.read_text(encoding="utf-8"))
    catalog = json.loads(args.catalog.read_text(encoding="utf-8"))

    hm = host["metrics"]
    sm = n_std["metrics"]
    hwm = n_hw["metrics"]

    all_names = list(hm.keys())
    for k in hwm:
        if k not in hm:
            all_names.append(k)

    # Compute ratios for ranking
    rows: list[dict[str, Any]] = []
    for name in all_names:
        meta = hm.get(name) or hwm.get(name) or sm.get(name)
        hv = hm[name]["value"] if name in hm else None
        sv = sm[name]["value"] if name in sm else None
        hwv = hwm[name]["value"] if name in hwm else None
        r_hw = perf_ratio(hwv, hv, meta["direction"]) if (hwv and hv) else None
        r_std = perf_ratio(sv, hv, meta["direction"]) if (sv and hv) else None
        rows.append({
            "suite": meta["suite"],
            "name": name,
            "unit": meta["unit"],
            "direction": meta["direction"],
            "syscalls": ",".join(meta["syscalls"]),
            "host": hv,
            "std": sv,
            "hw": hwv,
            "ratio_std": r_std,
            "ratio_hw": r_hw,
        })

    measured_hw = [r for r in rows if r["ratio_hw"] is not None]
    beats_or_parity = [r for r in measured_hw if r["ratio_hw"] >= 0.80]
    beating_host = [r for r in measured_hw if r["ratio_hw"] >= 1.00]
    worst_gaps = sorted(measured_hw, key=lambda r: r["ratio_hw"])[:15]
    best_wins = sorted(measured_hw, key=lambda r: r["ratio_hw"], reverse=True)[:10]

    now = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
    nilix_sha = n_hw["environment"].get("nilix_commit", "unknown")

    # 1. Write reports/latest_comparison.md
    rep: list[str] = [
        "# Nilix vs Host Linux — Comprehensive Syscall Benchmark Report",
        "",
        f"- **Generated at**: `{now}`",
        f"- **Nilix commit**: `{nilix_sha}`",
        f"- **Host Linux**: `{host['environment'].get('os')}` on `{host['environment'].get('host_cpu')}`",
        f"- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, {n_std['environment'].get('cpu_model')}`",
        f"- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, {n_hw['environment'].get('cpu_model')}`",
        f"- **Metrics measured**: Host=`{len(hm)}`, Nilix HW=`{len(hwm)}` (skipped=`{len(n_hw.get('skipped', []))}`), Nilix Std=`{len(sm)}` (skipped=`{len(n_std.get('skipped', []))}`)",
        "",
        "> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).",
        "",
        "## Executive Highlights",
        "",
        f"- **Beating Host Linux (`>= 1.00x`)**: **{len(beating_host)} / {len(measured_hw)}** benchmarks",
        f"- **Near Parity or Faster (`>= 0.80x`)**: **{len(beats_or_parity)} / {len(measured_hw)}** benchmarks",
        f"- **Linux x86-64 Syscall Coverage**: **{catalog['summary']['nilix_linux_implemented']} / {catalog['summary']['linux_x86_64_total']} ({catalog['summary']['nilix_linux_coverage_pct']}%)** + **{catalog['summary']['nilix_native_extensions']}** Nilix native syscalls",
        "",
        "### Top 10 Nilix Wins vs Host Linux (`kvm_4vcpu_hw`)",
        "",
        "| Suite | Benchmark | Nilix HW | Host Linux | Ratio (HW vs Host) |",
        "|---|---|---:|---:|---:|",
    ]
    for r in best_wins:
        rep.append(
            f"| `{r['suite']}` | `{r['name']}` | {fmt_val(r['hw'], r['unit'])} | "
            f"{fmt_val(r['host'], r['unit'])} | {fmt_ratio(r['ratio_hw'])} |"
        )

    rep += [
        "",
        "### Top 15 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_hw`)",
        "",
        "| Suite | Benchmark | Syscalls | Nilix HW | Host Linux | Ratio |",
        "|---|---|---|---:|---:|---:|",
    ]
    for r in worst_gaps:
        rep.append(
            f"| `{r['suite']}` | `{r['name']}` | `{r['syscalls']}` | {fmt_val(r['hw'], r['unit'])} | "
            f"{fmt_val(r['host'], r['unit'])} | {fmt_ratio(r['ratio_hw'])} |"
        )

    rep += ["", "## Full Suite Breakdown", ""]
    for suite in SUITE_ORDER:
        srows = [r for r in rows if r["suite"] == suite]
        if not srows:
            continue
        rep.append(f"### {SUITE_TITLES.get(suite, suite)}")
        rep.append("")
        rep.append("| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |")
        rep.append("|---|---|---:|---:|---:|---:|")
        for r in srows:
            rep.append(
                f"| `{r['name']}` | `{r['syscalls']}` | {fmt_val(r['host'], r['unit'])} | "
                f"{fmt_val(r['std'], r['unit'])} | {fmt_val(r['hw'], r['unit'])} | {fmt_ratio(r['ratio_hw'])} |"
            )
        rep.append("")

    if n_hw.get("skipped"):
        rep += ["## Skipped Benchmarks on Nilix (`kvm_4vcpu_hw`)", ""]
        for s in n_hw["skipped"]:
            rep.append(f"- `{s['suite']}/{s['name']}` (errno={s['errno']})")
        rep.append("")

    (repo / "reports/latest_comparison.md").write_text("\n".join(rep), encoding="utf-8")

    # 2. Write README.md
    canonical_8 = [
        "getpid_ns",
        "ctx_switch_pipe_ns",
        "page_fault_anon_4k_ns",
        "mmap_touch_munmap_ops_sec",
        "open_read_close_ops_sec",
        "epoll_pipe_rtt_ns",
        "unix_stream_64k_mbps",
        "tcp_loopback_64k_mbps",
    ]
    row_by_name = {r["name"]: r for r in rows}

    readme: list[str] = [
        "# nilix-bench",
        "",
        "Comprehensive syscall & subsystem microbenchmark suite, Linux x86-64 comparison baselines, and syscall coverage tracker for **[Nilix OS](https://github.com/Zero-kernel/Nilix)**.",
        "",
        "## What's Inside",
        "",
        "- [`bench/nilix_syscall_bench.c`](bench/nilix_syscall_bench.c) — Single static musl C suite running **110 microbenchmarks across 8 subsystems** (`proc`, `time`, `vfs_meta`, `vfs_io`, `mm`, `ipc`, `signal`, `net`) identically on both Host Linux and Nilix.",
        "- [`baselines/`](baselines/) — Machine-readable JSON baselines:",
        "  - [`linux_host.json`](baselines/linux_host.json) — Native Host Linux reference",
        "  - [`nilix_kvm_4vcpu.json`](baselines/nilix_kvm_4vcpu.json) — Nilix 4-vCPU KVM (`qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`)",
        "  - [`nilix_kvm_4vcpu_hw.json`](baselines/nilix_kvm_4vcpu_hw.json) — Nilix 4-vCPU KVM + HW features (`+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`)",
        "- [`catalog/syscalls.json`](catalog/syscalls.json) & [`docs/syscall-gap.md`](docs/syscall-gap.md) — Complete 386-entry Linux x86-64 syscall coverage matrix & prioritized missing-syscall roadmap (`P0`/`P1`/`P2`/`P3`).",
        "- [`reports/latest_comparison.md`](reports/latest_comparison.md) — Full 110-benchmark side-by-side table & Top-15 optimization targets.",
        "",
        f"## Headline Snapshot (Nilix `{nilix_sha}` vs Host Linux `{host['environment'].get('os')}`)",
        "",
        f"- **Syscall coverage**: **{catalog['summary']['nilix_linux_implemented']} / {catalog['summary']['linux_x86_64_total']} ({catalog['summary']['nilix_linux_coverage_pct']}%)** Linux x86-64 ABI + **{catalog['summary']['nilix_native_extensions']}** Nilix native extensions",
        f"- **Benchmarks measured**: **{len(hwm)}** on Nilix HW (`{len(beating_host)}` beat Host Linux, `{len(beats_or_parity)}` at `>= 0.80x` parity)",
        "",
        "| Canonical Benchmark | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |",
        "|---|---:|---:|---:|---:|",
    ]
    for name in canonical_8:
        if name in row_by_name:
            r = row_by_name[name]
            readme.append(
                f"| `{r['name']}` | {fmt_val(r['host'], r['unit'])} | {fmt_val(r['std'], r['unit'])} | "
                f"{fmt_val(r['hw'], r['unit'])} | {fmt_ratio(r['ratio_hw'])} |"
            )

    readme += [
        "",
        "See the complete 110-benchmark report in [`reports/latest_comparison.md`](reports/latest_comparison.md) and the full syscall gap tracker in [`docs/syscall-gap.md`](docs/syscall-gap.md).",
        "",
        "## Quickstart",
        "",
        "```bash",
        "# 1. Run Host Linux baseline",
        "python3 scripts/run_bench.py --target host --out baselines/linux_host.json",
        "",
        "# 2. Run Nilix dual-profile KVM baselines (from a Nilix build with esp-busybox)",
        "python3 scripts/run_bench.py --target nilix \\",
        "  --nilix-repo /path/to/Nilix \\",
        "  --esp /path/to/Nilix/esp-busybox \\",
        "  --busybox /path/to/Nilix/target/conformance/build/busybox/busybox \\",
        "  --profile kvm_4vcpu_hw --out baselines/nilix_kvm_4vcpu_hw.json",
        "",
        "# 3. Run a single subsystem suite while iterating on optimizations",
        "python3 scripts/run_bench.py --target nilix --suite vfs_meta ...",
        "",
        "# 4. Re-sync syscall catalog & regenerate markdown reports",
        "python3 scripts/sync_syscall_catalog.py --nilix-repo /path/to/Nilix",
        "python3 scripts/generate_report.py",
        "```",
        "",
        "## License",
        "",
        "MIT — see [LICENSE](LICENSE).",
        "",
    ]
    (repo / "README.md").write_text("\n".join(readme), encoding="utf-8")
    print(
        f"Generated reports/latest_comparison.md & README.md "
        f"(HW beats host: {len(beating_host)}/{len(measured_hw)}, >=0.80x: {len(beats_or_parity)}/{len(measured_hw)})"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
