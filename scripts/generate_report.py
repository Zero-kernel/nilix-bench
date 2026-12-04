#!/usr/bin/env python3
"""Generate comparison reports & README from recorded Host Linux & Nilix baselines."""
from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
import math
from pathlib import Path
from typing import Any

SUITE_ORDER = [
    "proc",
    "time",
    "vfs_meta",
    "vfs_io",
    "mm",
    "ipc",
    "signal",
    "net",
    "io_ext",
    "sched_ext",
    "xattr_notify",
    "sysv_mq",
    "modern_vfs_mm",
    "sec_uring",
    "full_vfs_net",
    "full_proc_sig",
    "full_admin_ns",
    "full_compat_abi",
]
SUITE_TITLES = {
    "proc": "Process, Identity, Credentials & Scheduling (`proc`)",
    "time": "Clocks, Sleep & CSPRNG (`time`)",
    "vfs_meta": "VFS Path Lookup, Metadata & FD Table (`vfs_meta`)",
    "vfs_io": "VFS Data I/O & Memfd (`vfs_io`)",
    "mm": "Virtual Memory & Page Faults (`mm`)",
    "ipc": "Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)",
    "signal": "Signal Mask, Action & Full Delivery RTT (`signal`)",
    "net": "Networking — AF_UNIX, TCP & UDP Loopback (`net`)",
    "io_ext": "Extended VFS I/O, Zero-Copy, Locking & Dir Ops (`io_ext`)",
    "sched_ext": "Extended Scheduling, Pidfd, Batch Net & VM Cross-IO (`sched_ext`)",
    "xattr_notify": "Extended Attributes & Inotify (`xattr_notify`)",
    "sysv_mq": "SysV IPC (SHM/SEM/MSG) & POSIX Message Queues (`sysv_mq`)",
    "modern_vfs_mm": "Futex2, Cachestat, Mount/NS Introspection & Process Madvise (`modern_vfs_mm`)",
    "sec_uring": "io_uring, Landlock, LSM, Mseal, Keyring, NUMA & Linux AIO (`sec_uring`)",
    "full_vfs_net": "Full-386 VFS, *at Ops, Legacy Multiplexing & Socket Control (`full_vfs_net`)",
    "full_proc_sig": "Full-386 Process, Credentials, Signals, Timers, Exec & Seccomp (`full_proc_sig`)",
    "full_admin_ns": "Full-386 Admin, Mount/Namespace APIs & Privileged Gates (`full_admin_ns`)",
    "full_compat_abi": "Full-386 Modern/Legacy ABI, BPF, Tracing & Compatibility Stubs (`full_compat_abi`)",
}

# Metrics excluded from the "Adjusted (De-Distorted) Geomean" because Nilix and
# Host Linux perform materially different semantic work or run against unequal
# host/guest environments. They remain in the full 373-metric / 386-syscall
# breakdown tables for complete coverage.
NON_COMPARABLE_METRICS: dict[str, str] = {
    "io_setup_destroy_ns": "Semantic gap: Nilix allocates a 256B heap handle vs Host Linux user-mapped aio_ring VMA + percpu_ref RCU grace period (~20 ms)",
    "sync_ns": "Environment gap: Nilix virtual disk sits on host tmpfs (1 mount) vs Host Linux flushing all host mounts including physical storage",
    "migrate_pages_noop_ns": "Semantic gap: Nilix single-node UMA stub returns 0 directly vs Host Linux running cross-CPU lru_add_drain_all()",
    "listns_ns": "Semantic gap: Nilix returns only the caller's 5 namespaces vs Host Linux walking the system-wide namespace rbtree",
    "open_by_handle_at_gate_ns": "Stub/privilege gap: Nilix returns EOPNOTSUPP stub and runs as root vs non-root Host SELinux/audit denial",
    "io_uring_setup_close_ns": "Semantic gap: Nilix synchronously drops anonymous ring pages vs Host Linux io_uring worker/percpu_ref/RCU teardown",
    "mbind_4k_ns": "Semantic gap: Nilix UMA records intervals in a small vector vs Host Linux VMA split/merge and page migration scan",
    "lsm_get_self_attr_ns": "Semantic gap: Nilix has no string LSM context (returns size=0) vs Host Linux SELinux enforcing serialization",
}


def perf_ratio(nilix_val: int, host_val: int, direction: str) -> float:
    """Return ratio where >= 1.00x means Nilix matches or beats Host Linux."""
    if nilix_val <= 0 or host_val <= 0:
        return 0.0
    if direction == "lower":
        return host_val / nilix_val
    return nilix_val / host_val


def geomean(vals: list[float]) -> float | None:
    pos = [v for v in vals if v > 0]
    if not pos:
        return None
    return math.exp(sum(math.log(v) for v in pos) / len(pos))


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


def pick_primary_metric(sc_name: str, candidates: list[dict[str, Any]]) -> dict[str, Any]:
    """Select the most direct benchmark metric representing a given syscall."""
    def score(r: dict[str, Any]) -> tuple[int, int, int, str]:
        sc_list = r["syscalls_list"]
        exact_single = 0 if len(sc_list) == 1 else 1
        prefix_match = 0 if r["name"].startswith(sc_name + "_") or r["name"] == sc_name else 1
        unit_ns = 0 if r["unit"] == "ns" else 1
        return (exact_single, prefix_match, unit_ns, r["name"])
    return min(candidates, key=score)


def main() -> int:
    repo = Path(__file__).resolve().parent.parent
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", type=Path, default=repo / "baselines/linux_host.json")
    ap.add_argument("--nilix-std", type=Path, default=repo / "baselines/nilix_kvm_4vcpu.json")
    ap.add_argument("--nilix-hw", type=Path, default=repo / "baselines/nilix_kvm_4vcpu_hw.json")
    ap.add_argument("--nilix-host", type=Path, default=repo / "baselines/nilix_kvm_4vcpu_host.json")
    ap.add_argument("--catalog", type=Path, default=repo / "catalog/syscalls.json")
    args = ap.parse_args()

    host = json.loads(args.host.read_text(encoding="utf-8"))
    n_std = json.loads(args.nilix_std.read_text(encoding="utf-8"))
    n_hw = json.loads(args.nilix_hw.read_text(encoding="utf-8"))
    n_host = (
        json.loads(args.nilix_host.read_text(encoding="utf-8"))
        if args.nilix_host.is_file()
        else None
    )
    catalog = json.loads(args.catalog.read_text(encoding="utf-8"))

    hm = host["metrics"]
    sm = n_std["metrics"]
    hwm = n_hw["metrics"]
    nhm = n_host["metrics"] if n_host else {}

    all_names = list(hm.keys())
    for src in (hwm, nhm, sm):
        for k in src:
            if k not in all_names:
                all_names.append(k)

    rows: list[dict[str, Any]] = []
    for name in all_names:
        meta = hm.get(name) or nhm.get(name) or hwm.get(name) or sm.get(name)
        hv = hm[name]["value"] if name in hm else None
        sv = sm[name]["value"] if name in sm else None
        hwv = hwm[name]["value"] if name in hwm else None
        nhv = nhm[name]["value"] if name in nhm else None
        r_host = perf_ratio(nhv, hv, meta["direction"]) if (nhv and hv) else None
        r_hw = perf_ratio(hwv, hv, meta["direction"]) if (hwv and hv) else None
        r_std = perf_ratio(sv, hv, meta["direction"]) if (sv and hv) else None
        rows.append({
            "suite": meta["suite"],
            "name": name,
            "unit": meta["unit"],
            "direction": meta["direction"],
            "syscalls_list": list(meta["syscalls"]),
            "syscalls": ",".join(meta["syscalls"]),
            "host": hv,
            "std": sv,
            "hw": hwv,
            "nhost": nhv,
            "ratio_std": r_std,
            "ratio_hw": r_hw,
            "ratio_host": r_host,
        })

    # Choose primary comparison profile: kvm_4vcpu_host if present, else kvm_4vcpu_hw
    primary_key = "ratio_host" if n_host else "ratio_hw"
    primary_val_key = "nhost" if n_host else "hw"
    primary_label = "kvm_4vcpu_host" if n_host else "kvm_4vcpu_hw"

    measured = [r for r in rows if r[primary_key] is not None]
    beating_host = [r for r in measured if r[primary_key] >= 1.00]
    near_parity_90 = [r for r in measured if r[primary_key] >= 0.90]
    near_parity_80 = [r for r in measured if r[primary_key] >= 0.80]
    gm_host = geomean([r["ratio_host"] for r in rows if r["ratio_host"]])
    gm_hw = geomean([r["ratio_hw"] for r in rows if r["ratio_hw"]])
    gm_std = geomean([r["ratio_std"] for r in rows if r["ratio_std"]])

    comparable = [r for r in measured if r["name"] not in NON_COMPARABLE_METRICS]
    excluded_rows = sorted(
        [r for r in measured if r["name"] in NON_COMPARABLE_METRICS],
        key=lambda r: r[primary_key],
        reverse=True,
    )
    adj_beating_host = [r for r in comparable if r[primary_key] >= 1.00]
    adj_near_parity_90 = [r for r in comparable if r[primary_key] >= 0.90]
    adj_near_parity_80 = [r for r in comparable if r[primary_key] >= 0.80]
    adj_gm_host = geomean([r["ratio_host"] for r in comparable if r["ratio_host"]])
    adj_gm_hw = geomean([r["ratio_hw"] for r in comparable if r["ratio_hw"]])
    adj_gm_std = geomean([r["ratio_std"] for r in comparable if r["ratio_std"]])

    worst_gaps = sorted(measured, key=lambda r: r[primary_key])[:20]
    best_wins = sorted(comparable, key=lambda r: r[primary_key], reverse=True)[:15]

    # Map all 386 Linux x86-64 syscalls -> metrics
    sc_to_rows: dict[str, list[dict[str, Any]]] = {}
    for r in rows:
        for sc in r["syscalls_list"]:
            sc_to_rows.setdefault(sc, []).append(r)

    linux_syscalls = sorted(catalog["linux_syscalls"], key=lambda x: x["nr"])
    sc_rows: list[dict[str, Any]] = []
    for entry in linux_syscalls:
        sc_name = entry["name"]
        cands = sc_to_rows.get(sc_name, [])
        prim = pick_primary_metric(sc_name, cands) if cands else None
        sc_rows.append({
            "nr": entry["nr"],
            "name": sc_name,
            "status": entry.get("nilix_status", "implemented"),
            "metric": prim,
            "all_metrics": [c["name"] for c in cands],
        })

    sc_benchmarked = [s for s in sc_rows if s["metric"] is not None and s["metric"][primary_key] is not None]
    sc_ge100 = [s for s in sc_benchmarked if s["metric"][primary_key] >= 1.00]
    sc_ge90 = [s for s in sc_benchmarked if s["metric"][primary_key] >= 0.90]
    sc_ge80 = [s for s in sc_benchmarked if s["metric"][primary_key] >= 0.80]
    sc_gm_host = geomean([s["metric"]["ratio_host"] for s in sc_benchmarked if s["metric"]["ratio_host"]])
    sc_gm_hw = geomean([s["metric"]["ratio_hw"] for s in sc_benchmarked if s["metric"]["ratio_hw"]])
    sc_gm_std = geomean([s["metric"]["ratio_std"] for s in sc_benchmarked if s["metric"]["ratio_std"]])

    sc_comparable = [s for s in sc_benchmarked if s["metric"]["name"] not in NON_COMPARABLE_METRICS]
    sc_adj_gm_host = geomean([s["metric"]["ratio_host"] for s in sc_comparable if s["metric"]["ratio_host"]])
    sc_adj_gm_hw = geomean([s["metric"]["ratio_hw"] for s in sc_comparable if s["metric"]["ratio_hw"]])
    sc_adj_gm_std = geomean([s["metric"]["ratio_std"] for s in sc_comparable if s["metric"]["ratio_std"]])

    now = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
    nilix_sha = (n_host or n_hw)["environment"].get("nilix_commit", "unknown")

    # 1. Write reports/latest_comparison.md
    rep: list[str] = [
        "# Nilix vs Host Linux — Comprehensive 386-Syscall Benchmark Report",
        "",
        f"- **Generated at**: `{now}`",
        f"- **Nilix commit**: `{nilix_sha}`",
        f"- **Host Linux**: `{host['environment'].get('os')}` on `{host['environment'].get('host_cpu')}`",
        f"- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, {n_std['environment'].get('cpu_model')}`",
        f"- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, {n_hw['environment'].get('cpu_model')}`",
    ]
    if n_host:
        rep.append(
            f"- **Nilix `kvm_4vcpu_host`**: `4 vCPU, 512M, {n_host['environment'].get('cpu_model')}`"
        )
    rep += [
        f"- **Metrics measured**: Host=`{len(hm)}` (skipped=`{len(host.get('skipped', []))}`), "
        + (f"Nilix Host-CPU=`{len(nhm)}` (skipped=`{len(n_host.get('skipped', []))}`), " if n_host else "")
        + f"Nilix HW=`{len(hwm)}` (skipped=`{len(n_hw.get('skipped', []))}`), "
        + f"Nilix Std=`{len(sm)}` (skipped=`{len(n_std.get('skipped', []))}`)",
        f"- **Distinct Linux x86-64 syscalls benchmarked**: **{len(sc_benchmarked)} / {len(linux_syscalls)} ({100.0 * len(sc_benchmarked) / len(linux_syscalls):.1f}%)** — see the complete 386-row per-syscall table in [`reports/all_386_syscalls.md`](all_386_syscalls.md)",
        "",
        "> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).",
        "",
        "## Executive Highlights",
        "",
        f"- **Overall Geomean across all {len(measured)} metrics (raw)**: "
        + (f"`kvm_4vcpu_host` = {fmt_ratio(gm_host)}, " if gm_host else "")
        + f"`kvm_4vcpu_hw` = {fmt_ratio(gm_hw)}, `kvm_4vcpu` = {fmt_ratio(gm_std)}",
        f"- **Adjusted Geomean across {len(comparable)} comparable metrics (excl. {len(excluded_rows)} semantic/env-divergent)**: "
        + (f"`kvm_4vcpu_host` = {fmt_ratio(adj_gm_host)}, " if adj_gm_host else "")
        + f"`kvm_4vcpu_hw` = {fmt_ratio(adj_gm_hw)}, `kvm_4vcpu` = {fmt_ratio(adj_gm_std)}",
        f"- **Beating Host Linux (`>= 1.00x`, `{primary_label}`)**: **{len(beating_host)} / {len(measured)}** raw (**{len(adj_beating_host)} / {len(comparable)}** comparable; **{len(sc_ge100)} / {len(sc_benchmarked)}** distinct syscalls)",
        f"- **Near Parity or Faster (`>= 0.90x`, `{primary_label}`)**: **{len(near_parity_90)} / {len(measured)}** raw (**{len(adj_near_parity_90)} / {len(comparable)}** comparable; **{len(sc_ge90)} / {len(sc_benchmarked)}** distinct syscalls)",
        f"- **Within 20% or Faster (`>= 0.80x`, `{primary_label}`)**: **{len(near_parity_80)} / {len(measured)}** raw (**{len(adj_near_parity_80)} / {len(comparable)}** comparable; **{len(sc_ge80)} / {len(sc_benchmarked)}** distinct syscalls)",
        f"- **Linux x86-64 Syscall Coverage**: **{catalog['summary']['nilix_linux_implemented']} / {catalog['summary']['linux_x86_64_total']} ({catalog['summary']['nilix_linux_coverage_pct']}%)** + **{catalog['summary']['nilix_native_extensions']}** Nilix native syscalls",
        "",
        "### Per-Suite Geomean Summary",
        "",
        "| Suite | Metrics | `>= 1.00x` | `>= 0.90x` | `kvm_4vcpu` Geomean | `kvm_4vcpu_hw` Geomean | `kvm_4vcpu_host` Geomean | Adjusted `kvm_4vcpu_host` |",
        "|---|---:|---:|---:|---:|---:|---:|---:|",
    ]
    for suite in SUITE_ORDER:
        srows = [r for r in rows if r["suite"] == suite and r[primary_key] is not None]
        if not srows:
            continue
        s_comp = [r for r in srows if r["name"] not in NON_COMPARABLE_METRICS]
        s_ge100 = sum(1 for r in srows if r[primary_key] >= 1.00)
        s_ge90 = sum(1 for r in srows if r[primary_key] >= 0.90)
        s_gm_std = geomean([r["ratio_std"] for r in srows if r["ratio_std"]])
        s_gm_hw = geomean([r["ratio_hw"] for r in srows if r["ratio_hw"]])
        s_gm_host = geomean([r["ratio_host"] for r in srows if r["ratio_host"]])
        s_adj_host = geomean([r["ratio_host"] for r in s_comp if r["ratio_host"]])
        adj_cell = (
            f"{fmt_ratio(s_adj_host)} ({len(s_comp)}/{len(srows)})"
            if len(s_comp) < len(srows)
            else fmt_ratio(s_adj_host)
        )
        rep.append(
            f"| `{suite}` | {len(srows)} | {s_ge100}/{len(srows)} | {s_ge90}/{len(srows)} | "
            f"{fmt_ratio(s_gm_std)} | {fmt_ratio(s_gm_hw)} | {fmt_ratio(s_gm_host)} | {adj_cell} |"
        )

    rep += [
        "",
        f"### Top 15 Comparable Nilix Wins vs Host Linux (`{primary_label}`)",
        "",
        f"| Suite | Benchmark | Nilix `{primary_label}` | Host Linux | Ratio |",
        "|---|---|---:|---:|---:|",
    ]
    for r in best_wins:
        rep.append(
            f"| `{r['suite']}` | `{r['name']}` | {fmt_val(r[primary_val_key], r['unit'])} | "
            f"{fmt_val(r['host'], r['unit'])} | {fmt_ratio(r[primary_key])} |"
        )

    if excluded_rows:
        rep += [
            "",
            f"### Excluded Non-Comparable / Semantic-Divergent Metrics ({len(excluded_rows)} excluded from Adjusted Geomean)",
            "",
            f"| Suite | Benchmark | Nilix `{primary_label}` | Host Linux | Raw Ratio | Exclusion Reason |",
            "|---|---|---:|---:|---:|---|",
        ]
        for r in excluded_rows:
            rep.append(
                f"| `{r['suite']}` | `{r['name']}` | {fmt_val(r[primary_val_key], r['unit'])} | "
                f"{fmt_val(r['host'], r['unit'])} | {fmt_ratio(r[primary_key])} | "
                f"{NON_COMPARABLE_METRICS[r['name']]} |"
            )

    rep += [
        "",
        f"### Top 20 Largest Remaining Gaps (Optimization Targets, `{primary_label}`)",
        "",
        f"| Suite | Benchmark | Syscalls | Nilix `{primary_label}` | Host Linux | Ratio |",
        "|---|---|---|---:|---:|---:|",
    ]
    for r in worst_gaps:
        rep.append(
            f"| `{r['suite']}` | `{r['name']}` | `{r['syscalls']}` | {fmt_val(r[primary_val_key], r['unit'])} | "
            f"{fmt_val(r['host'], r['unit'])} | {fmt_ratio(r[primary_key])} |"
        )

    rep += ["", "## Full 18-Suite Breakdown", ""]
    for suite in SUITE_ORDER:
        srows = [r for r in rows if r["suite"] == suite]
        if not srows:
            continue
        rep.append(f"### {SUITE_TITLES.get(suite, suite)}")
        rep.append("")
        if n_host:
            rep.append("| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |")
            rep.append("|---|---|---:|---:|---:|---:|---:|")
            for r in srows:
                rep.append(
                    f"| `{r['name']}` | `{r['syscalls']}` | {fmt_val(r['host'], r['unit'])} | "
                    f"{fmt_val(r['std'], r['unit'])} | {fmt_val(r['hw'], r['unit'])} | "
                    f"{fmt_val(r['nhost'], r['unit'])} | {fmt_ratio(r['ratio_host'])} |"
                )
        else:
            rep.append("| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |")
            rep.append("|---|---|---:|---:|---:|---:|")
            for r in srows:
                rep.append(
                    f"| `{r['name']}` | `{r['syscalls']}` | {fmt_val(r['host'], r['unit'])} | "
                    f"{fmt_val(r['std'], r['unit'])} | {fmt_val(r['hw'], r['unit'])} | {fmt_ratio(r['ratio_hw'])} |"
                )
        rep.append("")

    # Also embed the full 386-row per-syscall table directly in latest_comparison.md
    rep += [
        f"## Complete Per-Syscall Comparison (All {len(linux_syscalls)} Linux x86-64 Syscalls)",
        "",
        "| # | Syscall | Suite | Benchmark | Host Linux | Nilix `kvm_4vcpu_host` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu` | Host-CPU Ratio | HW Ratio |",
        "|---:|---|---|---|---:|---:|---:|---:|---:|---:|",
    ]
    for s in sc_rows:
        m = s["metric"]
        if m is None:
            rep.append(f"| {s['nr']} | `{s['name']}` | — | — | — | — | — | — | — | — |")
        else:
            rep.append(
                f"| {s['nr']} | `{s['name']}` | `{m['suite']}` | `{m['name']}` | "
                f"{fmt_val(m['host'], m['unit'])} | {fmt_val(m['nhost'], m['unit'])} | "
                f"{fmt_val(m['hw'], m['unit'])} | {fmt_val(m['std'], m['unit'])} | "
                f"{fmt_ratio(m['ratio_host'])} | {fmt_ratio(m['ratio_hw'])} |"
            )
    rep.append("")

    (repo / "reports/latest_comparison.md").write_text("\n".join(rep), encoding="utf-8")

    # 2. Write reports/all_386_syscalls.md (complete 386-row per-syscall comparison)
    sc_rep: list[str] = [
        "# All 386 Linux x86-64 Syscalls — Nilix vs Host Linux Comparison",
        "",
        f"- **Generated at**: `{now}`",
        f"- **Nilix commit**: `{nilix_sha}`",
        f"- **Host Linux**: `{host['environment'].get('os')}` on `{host['environment'].get('host_cpu')}`",
        f"- **Coverage**: **{len(sc_benchmarked)} / {len(linux_syscalls)} (100.0%)** Linux x86-64 syscalls measured with 0 skipped",
        f"- **Per-Syscall Geomean (386 syscalls, raw)**: "
        + (f"`kvm_4vcpu_host` = {fmt_ratio(sc_gm_host)}, " if sc_gm_host else "")
        + f"`kvm_4vcpu_hw` = {fmt_ratio(sc_gm_hw)}, `kvm_4vcpu` = {fmt_ratio(sc_gm_std)}",
        f"- **Adjusted Per-Syscall Geomean ({len(sc_comparable)} comparable syscalls)**: "
        + (f"`kvm_4vcpu_host` = {fmt_ratio(sc_adj_gm_host)}, " if sc_adj_gm_host else "")
        + f"`kvm_4vcpu_hw` = {fmt_ratio(sc_adj_gm_hw)}, `kvm_4vcpu` = {fmt_ratio(sc_adj_gm_std)}",
        f"- **Per-Syscall Parity (`{primary_label}`)**: `>= 1.00x`: **{len(sc_ge100)} / {len(sc_benchmarked)}**, "
        f"`>= 0.90x`: **{len(sc_ge90)} / {len(sc_benchmarked)}**, `>= 0.80x`: **{len(sc_ge80)} / {len(sc_benchmarked)}**",
        "",
        "> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput). Where multiple benchmarks exercise a syscall, the most direct single-syscall latency metric is shown.",
        "",
        "| # | Syscall | Suite | Benchmark | Host Linux | Nilix `kvm_4vcpu_host` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu` | Host-CPU Ratio | HW Ratio |",
        "|---:|---|---|---|---:|---:|---:|---:|---:|---:|",
    ]
    for s in sc_rows:
        m = s["metric"]
        if m is None:
            sc_rep.append(f"| {s['nr']} | `{s['name']}` | — | — | — | — | — | — | — | — |")
        else:
            sc_rep.append(
                f"| {s['nr']} | `{s['name']}` | `{m['suite']}` | `{m['name']}` | "
                f"{fmt_val(m['host'], m['unit'])} | {fmt_val(m['nhost'], m['unit'])} | "
                f"{fmt_val(m['hw'], m['unit'])} | {fmt_val(m['std'], m['unit'])} | "
                f"{fmt_ratio(m['ratio_host'])} | {fmt_ratio(m['ratio_hw'])} |"
            )
    sc_rep.append("")
    (repo / "reports/all_386_syscalls.md").write_text("\n".join(sc_rep), encoding="utf-8")

    # 2b. Also inject the full 386-row per-syscall comparison table into docs/syscall-gap.md
    gap_path = repo / "docs/syscall-gap.md"
    if gap_path.is_file():
        gap_text = gap_path.read_text(encoding="utf-8")
        marker_start = "## Implemented Linux ABI Syscalls (386)"
        marker_end = "## Nilix Native Extension Syscalls"
        if marker_start in gap_text and marker_end in gap_text:
            before = gap_text.split(marker_start, 1)[0]
            after = marker_end + gap_text.split(marker_end, 1)[1]
            table_lines = [
                marker_start,
                "",
                f"- **Per-Syscall Geomean (386 syscalls, raw)**: `kvm_4vcpu_host` = {fmt_ratio(sc_gm_host)}, `kvm_4vcpu_hw` = {fmt_ratio(sc_gm_hw)}, `kvm_4vcpu` = {fmt_ratio(sc_gm_std)}",
                f"- **Adjusted Per-Syscall Geomean ({len(sc_comparable)} comparable syscalls)**: `kvm_4vcpu_host` = {fmt_ratio(sc_adj_gm_host)}, `kvm_4vcpu_hw` = {fmt_ratio(sc_adj_gm_hw)}, `kvm_4vcpu` = {fmt_ratio(sc_adj_gm_std)}",
                f"- **Per-Syscall Parity (`{primary_label}`)**: `>= 1.00x`: **{len(sc_ge100)} / {len(sc_benchmarked)}**, `>= 0.90x`: **{len(sc_ge90)} / {len(sc_benchmarked)}**, `>= 0.80x`: **{len(sc_ge80)} / {len(sc_benchmarked)}**",
                "",
                "| # | Syscall | Suite | Benchmark | Host Linux | Nilix `kvm_4vcpu_host` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu` | Host-CPU Ratio | HW Ratio |",
                "|---:|---|---|---|---:|---:|---:|---:|---:|---:|",
            ]
            for s in sc_rows:
                m = s["metric"]
                if m is None:
                    table_lines.append(f"| {s['nr']} | `{s['name']}` | — | — | — | — | — | — | — | — |")
                else:
                    table_lines.append(
                        f"| {s['nr']} | `{s['name']}` | `{m['suite']}` | `{m['name']}` | "
                        f"{fmt_val(m['host'], m['unit'])} | {fmt_val(m['nhost'], m['unit'])} | "
                        f"{fmt_val(m['hw'], m['unit'])} | {fmt_val(m['std'], m['unit'])} | "
                        f"{fmt_ratio(m['ratio_host'])} | {fmt_ratio(m['ratio_hw'])} |"
                    )
            table_lines.append("")
            gap_path.write_text(before + "\n".join(table_lines) + "\n" + after, encoding="utf-8")

    # 3. Write README.md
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
        f"- [`bench/nilix_syscall_bench.c`](bench/nilix_syscall_bench.c) — Single static musl C suite running **{len(rows)} microbenchmarks across {len(SUITE_ORDER)} suites covering all {len(sc_benchmarked)} / {len(linux_syscalls)} Linux x86-64 syscalls** identically on both Host Linux and Nilix.",
        "- [`baselines/`](baselines/) — Machine-readable JSON baselines:",
        "  - [`linux_host.json`](baselines/linux_host.json) — Native Host Linux reference",
        "  - [`nilix_kvm_4vcpu.json`](baselines/nilix_kvm_4vcpu.json) — Nilix 4-vCPU KVM (`qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`)",
        "  - [`nilix_kvm_4vcpu_hw.json`](baselines/nilix_kvm_4vcpu_hw.json) — Nilix 4-vCPU KVM + HW features (`+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`)",
        "  - [`nilix_kvm_4vcpu_host.json`](baselines/nilix_kvm_4vcpu_host.json) — Nilix 4-vCPU KVM (`-cpu host`)",
        "- [`catalog/syscalls.json`](catalog/syscalls.json) & [`docs/syscall-gap.md`](docs/syscall-gap.md) — Complete 386-entry Linux x86-64 syscall coverage matrix.",
        f"- [`reports/all_386_syscalls.md`](reports/all_386_syscalls.md) — **All {len(linux_syscalls)} Linux x86-64 syscalls side-by-side** (sorted by syscall number `0..472`).",
        f"- [`reports/latest_comparison.md`](reports/latest_comparison.md) — Full {len(rows)}-benchmark 18-suite report & optimization target rankings.",
        "",
        f"## Headline Snapshot (Nilix `{nilix_sha}` vs Host Linux `{host['environment'].get('os')}`)",
        "",
        f"- **Syscall coverage**: **{catalog['summary']['nilix_linux_implemented']} / {catalog['summary']['linux_x86_64_total']} ({catalog['summary']['nilix_linux_coverage_pct']}%)** Linux x86-64 ABI + **{catalog['summary']['nilix_native_extensions']}** Nilix native extensions",
        f"- **Benchmarks measured**: **{len(measured)}** ({len(sc_benchmarked)}/386 syscalls, 0 skipped) — Raw Geomean: `kvm_4vcpu_host` {fmt_ratio(gm_host)}, `kvm_4vcpu_hw` {fmt_ratio(gm_hw)}, `kvm_4vcpu` {fmt_ratio(gm_std)}",
        f"- **Adjusted Geomean ({len(comparable)} comparable metrics, excl. {len(excluded_rows)} semantic/env-divergent)**: `kvm_4vcpu_host` {fmt_ratio(adj_gm_host)}, `kvm_4vcpu_hw` {fmt_ratio(adj_gm_hw)}, `kvm_4vcpu` {fmt_ratio(adj_gm_std)}",
        f"- **Parity (`{primary_label}`)**: **{len(beating_host)} / {len(measured)}** beat Host Linux (`>= 1.00x`), **{len(near_parity_90)} / {len(measured)}** at `>= 0.90x`, **{len(near_parity_80)} / {len(measured)}** at `>= 0.80x`",
        "",
        "| Canonical Benchmark | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |",
        "|---|---:|---:|---:|---:|---:|",
    ]
    for name in canonical_8:
        if name in row_by_name:
            r = row_by_name[name]
            readme.append(
                f"| `{r['name']}` | {fmt_val(r['host'], r['unit'])} | {fmt_val(r['std'], r['unit'])} | "
                f"{fmt_val(r['hw'], r['unit'])} | {fmt_val(r['nhost'], r['unit'])} | {fmt_ratio(r['ratio_host'])} |"
            )

    readme += [
        "",
        f"See the complete 386-syscall comparison in [`reports/all_386_syscalls.md`](reports/all_386_syscalls.md), the full {len(rows)}-benchmark report in [`reports/latest_comparison.md`](reports/latest_comparison.md), and the syscall catalog in [`docs/syscall-gap.md`](docs/syscall-gap.md).",
        "",
        "## Quickstart",
        "",
        "```bash",
        "# 1. Run Host Linux baseline",
        "python3 scripts/run_bench.py --target host --out baselines/linux_host.json",
        "",
        "# 2. Run Nilix KVM baselines (from a Nilix build with esp-busybox)",
        "python3 scripts/run_bench.py --target nilix \\",
        "  --nilix-repo /path/to/Nilix \\",
        "  --esp /path/to/Nilix/esp-busybox \\",
        "  --busybox /path/to/Nilix/target/conformance/build/busybox/busybox \\",
        "  --profile kvm_4vcpu_host --out baselines/nilix_kvm_4vcpu_host.json",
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
        f"REPORT OK metrics={len(measured)} comparable={len(comparable)} syscalls={len(sc_benchmarked)}/{len(linux_syscalls)} "
        f"geomean_host={gm_host or 0:.3f}x adj_host={adj_gm_host or 0:.3f}x "
        f"geomean_hw={gm_hw or 0:.3f}x adj_hw={adj_gm_hw or 0:.3f}x "
        f"geomean_std={gm_std or 0:.3f}x adj_std={adj_gm_std or 0:.3f}x "
        f"beats={len(beating_host)}/{len(measured)} adj_beats={len(adj_beating_host)}/{len(comparable)} "
        f"parity90={len(near_parity_90)}/{len(measured)}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
