#!/usr/bin/env python3
"""Sync Nilix canonical syscall catalog & Linux x86-64 gap documentation.

Reads Nilix's single authoritative syscall table (`kernel/seccomp/syscall_table.rs`)
and the host Linux x86-64 syscall table (`/usr/include/asm/unistd_64.h`), then writes:
  - catalog/syscalls.json
  - docs/syscall-gap.md
"""
from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
from pathlib import Path
import re
import subprocess
from typing import Any

# Curated priority & subsystem taxonomy for missing Linux x86-64 syscalls
P0_SYSCALLS: dict[str, tuple[str, str]] = {
    "mount": ("Mount & Container", "Userspace filesystem & bind mounts (tmpfs/procfs/overlay)"),
    "umount2": ("Mount & Container", "Userspace unmount with MNT_DETACH/MNT_FORCE"),
    "flock": ("VFS Locking & Zero-Copy I/O", "BSD advisory file locking (SQLite/pkg managers/daemons)"),
    "sendfile": ("VFS Locking & Zero-Copy I/O", "Zero-copy file-to-socket transfer (nginx/web servers)"),
    "copy_file_range": ("VFS Locking & Zero-Copy I/O", "In-kernel file-to-file copy (coreutils/Rust std::fs::copy)"),
    "splice": ("VFS Locking & Zero-Copy I/O", "Zero-copy pipe/socket/file data movement"),
    "tee": ("VFS Locking & Zero-Copy I/O", "Zero-copy pipe-to-pipe duplication"),
    "vmsplice": ("VFS Locking & Zero-Copy I/O", "Splice user pages into pipe"),
    "fallocate": ("VFS Locking & Zero-Copy I/O", "Preallocate / punch holes in files (DBs/archives)"),
    "preadv": ("Vectored & Batch I/O", "Positioned scatter-gather read"),
    "pwritev": ("Vectored & Batch I/O", "Positioned scatter-gather write"),
    "preadv2": ("Vectored & Batch I/O", "Positioned scatter-gather read with RWF_* flags"),
    "pwritev2": ("Vectored & Batch I/O", "Positioned scatter-gather write with RWF_* flags"),
    "sendmmsg": ("Vectored & Batch I/O", "Batched UDP/socket sends (DNS/QUIC/high-PPS)"),
    "recvmmsg": ("Vectored & Batch I/O", "Batched UDP/socket receives"),
    "close_range": ("Modern FD & Event", "Bulk close / CLOEXEC FD range (musl/glibc/Rust/Python spawn)"),
    "epoll_pwait2": ("Modern FD & Event", "Nanosecond-timeout epoll_pwait"),
    "ptrace": ("Process, Debug & Scheduling", "Debugger & tracer primitive (gdb/strace/rr)"),
    "execveat": ("Process, Debug & Scheduling", "Execute relative to dirfd / AT_EMPTY_PATH (fexecve)"),
    "pidfd_open": ("Process, Debug & Scheduling", "Race-free PID file descriptor (runc/systemd/Rust)"),
    "pidfd_send_signal": ("Process, Debug & Scheduling", "Race-free signal delivery via pidfd"),
    "pidfd_getfd": ("Process, Debug & Scheduling", "Duplicate FD from target process via pidfd"),
    "sched_setscheduler": ("Process, Debug & Scheduling", "POSIX scheduling policy control"),
    "sched_getscheduler": ("Process, Debug & Scheduling", "Query POSIX scheduling policy"),
    "sched_setparam": ("Process, Debug & Scheduling", "POSIX scheduling priority parameter"),
    "sched_getparam": ("Process, Debug & Scheduling", "Query POSIX scheduling parameter"),
    "sched_get_priority_max": ("Process, Debug & Scheduling", "POSIX policy max priority"),
    "sched_get_priority_min": ("Process, Debug & Scheduling", "POSIX policy min priority"),
    "sched_rr_get_interval": ("Process, Debug & Scheduling", "Query SCHED_RR quantum"),
    "sched_setattr": ("Process, Debug & Scheduling", "Extended scheduler attributes (SCHED_DEADLINE/util clamp)"),
    "sched_getattr": ("Process, Debug & Scheduling", "Query extended scheduler attributes"),
}

P1_SYSCALLS: dict[str, tuple[str, str]] = {
    "inotify_init": ("Filesystem Watch & xattr", "Legacy inotify instance creation"),
    "inotify_init1": ("Filesystem Watch & xattr", "File/directory change notification (hot-reload/systemd)"),
    "inotify_add_watch": ("Filesystem Watch & xattr", "Register watched path & event mask"),
    "inotify_rm_watch": ("Filesystem Watch & xattr", "Remove inotify watch"),
    "fanotify_init": ("Filesystem Watch & xattr", "Filesystem-wide access/security notification"),
    "fanotify_mark": ("Filesystem Watch & xattr", "Attach fanotify mark"),
    "setxattr": ("Filesystem Watch & xattr", "Extended attributes (SELinux/capabilities/tar/cp)"),
    "lsetxattr": ("Filesystem Watch & xattr", "Extended attributes (no-follow symlink)"),
    "fsetxattr": ("Filesystem Watch & xattr", "Extended attributes by FD"),
    "getxattr": ("Filesystem Watch & xattr", "Read extended attribute"),
    "lgetxattr": ("Filesystem Watch & xattr", "Read extended attribute (no-follow)"),
    "fgetxattr": ("Filesystem Watch & xattr", "Read extended attribute by FD"),
    "listxattr": ("Filesystem Watch & xattr", "List extended attributes"),
    "llistxattr": ("Filesystem Watch & xattr", "List extended attributes (no-follow)"),
    "flistxattr": ("Filesystem Watch & xattr", "List extended attributes by FD"),
    "removexattr": ("Filesystem Watch & xattr", "Remove extended attribute"),
    "lremovexattr": ("Filesystem Watch & xattr", "Remove extended attribute (no-follow)"),
    "fremovexattr": ("Filesystem Watch & xattr", "Remove extended attribute by FD"),
    "syncfs": ("Filesystem Watch & xattr", "Sync single filesystem containing FD"),
    "fadvise64": ("Filesystem Watch & xattr", "Page cache access-pattern hints"),
    "readahead": ("Filesystem Watch & xattr", "Initiate file readahead"),
    "sethostname": ("System & Clock Compat", "Set UTS namespace hostname"),
    "setdomainname": ("System & Clock Compat", "Set UTS NIS domain name"),
    "reboot": ("System & Clock Compat", "System reboot / poweroff / kexec trigger"),
    "syslog": ("System & Clock Compat", "Kernel log ring buffer read/control (dmesg)"),
    "clock_settime": ("System & Clock Compat", "Set system wall clock"),
    "settimeofday": ("System & Clock Compat", "Legacy wall clock setter"),
    "time": ("System & Clock Compat", "Legacy epoch seconds query"),
    "pause": ("System & Clock Compat", "Sleep until signal delivered"),
    "creat": ("System & Clock Compat", "Legacy open(O_CREAT|O_WRONLY|O_TRUNC)"),
    "utime": ("System & Clock Compat", "Legacy timestamp update"),
    "utimes": ("System & Clock Compat", "Microsecond timestamp update"),
    "futimesat": ("System & Clock Compat", "Legacy dirfd timestamp update"),
    "vfork": ("System & Clock Compat", "Intentional NoArm in Nilix (charge-neutral invariant; libc falls back to fork/clone)"),
    "mincore": ("Memory & IPC Compat", "Query resident pages in memory range"),
    "mlock2": ("Memory & IPC Compat", "mlock with MLOCK_ONFAULT"),
    "process_vm_readv": ("Memory & IPC Compat", "Cross-process memory read"),
    "process_vm_writev": ("Memory & IPC Compat", "Cross-process memory write"),
    "shmget": ("Memory & IPC Compat", "SysV shared memory segment create/lookup"),
    "shmat": ("Memory & IPC Compat", "Attach SysV shared memory"),
    "shmdt": ("Memory & IPC Compat", "Detach SysV shared memory"),
    "shmctl": ("Memory & IPC Compat", "Control SysV shared memory"),
    "semget": ("Memory & IPC Compat", "SysV semaphore set"),
    "semop": ("Memory & IPC Compat", "SysV semaphore ops"),
    "semtimedop": ("Memory & IPC Compat", "Timed SysV semaphore ops"),
    "semctl": ("Memory & IPC Compat", "SysV semaphore control"),
    "msgget": ("Memory & IPC Compat", "SysV message queue"),
    "msgsnd": ("Memory & IPC Compat", "SysV message send"),
    "msgrcv": ("Memory & IPC Compat", "SysV message receive"),
    "msgctl": ("Memory & IPC Compat", "SysV message queue control"),
    "mq_open": ("Memory & IPC Compat", "POSIX message queue open"),
    "mq_unlink": ("Memory & IPC Compat", "POSIX message queue unlink"),
    "mq_timedsend": ("Memory & IPC Compat", "POSIX message queue timed send"),
    "mq_timedreceive": ("Memory & IPC Compat", "POSIX message queue timed receive"),
    "mq_notify": ("Memory & IPC Compat", "POSIX message queue notification"),
    "mq_getsetattr": ("Memory & IPC Compat", "POSIX message queue attributes"),
}

P2_SYSCALLS: dict[str, tuple[str, str]] = {
    "io_uring_setup": ("Modern Linux 5.x/6.x Async & Security", "io_uring submission/completion ring setup"),
    "io_uring_enter": ("Modern Linux 5.x/6.x Async & Security", "io_uring submit & wait"),
    "io_uring_register": ("Modern Linux 5.x/6.x Async & Security", "io_uring fixed buffers/files registration"),
    "bpf": ("Modern Linux 5.x/6.x Async & Security", "eBPF programs & maps"),
    "userfaultfd": ("Modern Linux 5.x/6.x Async & Security", "Userspace page-fault handling (live migration/GC)"),
    "perf_event_open": ("Modern Linux 5.x/6.x Async & Security", "Hardware/software PMU counters"),
    "landlock_create_ruleset": ("Modern Linux 5.x/6.x Async & Security", "Unprivileged Landlock sandboxing"),
    "landlock_add_rule": ("Modern Linux 5.x/6.x Async & Security", "Add Landlock rule"),
    "landlock_restrict_self": ("Modern Linux 5.x/6.x Async & Security", "Enforce Landlock ruleset"),
    "futex_waitv": ("Modern Linux 5.x/6.x Async & Security", "Wait on multiple futexes simultaneously"),
    "futex_wake": ("Modern Linux 5.x/6.x Async & Security", "Modern futex2 wake"),
    "futex_wait": ("Modern Linux 5.x/6.x Async & Security", "Modern futex2 wait"),
    "futex_requeue": ("Modern Linux 5.x/6.x Async & Security", "Modern futex2 requeue"),
    "mseal": ("Modern Linux 5.x/6.x Async & Security", "Memory mapping sealing (Chrome/glibc)"),
    "memfd_secret": ("Modern Linux 5.x/6.x Async & Security", "Direct-map-unmapped secret memory"),
    "map_shadow_stack": ("Modern Linux 5.x/6.x Async & Security", "Intel CET shadow stack mapping"),
    "process_madvise": ("Modern Linux 5.x/6.x Async & Security", "Remote process memory advice"),
    "process_mrelease": ("Modern Linux 5.x/6.x Async & Security", "Reap dying process memory via pidfd"),
    "cachestat": ("Modern Linux 5.x/6.x Async & Security", "Query page cache residency stats"),
    "open_tree": ("Modern Linux 5.x/6.x Async & Security", "New mount API: clone/open mount tree"),
    "move_mount": ("Modern Linux 5.x/6.x Async & Security", "New mount API: attach mount"),
    "fsopen": ("Modern Linux 5.x/6.x Async & Security", "New mount API: open fs context"),
    "fsconfig": ("Modern Linux 5.x/6.x Async & Security", "New mount API: configure fs context"),
    "fsmount": ("Modern Linux 5.x/6.x Async & Security", "New mount API: create mount fd"),
    "fspick": ("Modern Linux 5.x/6.x Async & Security", "New mount API: reconfigure existing mount"),
    "mount_setattr": ("Modern Linux 5.x/6.x Async & Security", "ID-mapped / recursive mount attributes"),
    "statmount": ("Modern Linux 5.x/6.x Async & Security", "Structured mount metadata query"),
    "listmount": ("Modern Linux 5.x/6.x Async & Security", "Enumerate mounts in namespace"),
    "lsm_get_self_attr": ("Modern Linux 5.x/6.x Async & Security", "Structured LSM self attributes"),
    "lsm_set_self_attr": ("Modern Linux 5.x/6.x Async & Security", "Modify LSM self attributes"),
    "lsm_list_modules": ("Modern Linux 5.x/6.x Async & Security", "List active LSM modules"),
    "setxattrat": ("Modern Linux 5.x/6.x Async & Security", "Linux 6.13 dirfd xattr set"),
    "getxattrat": ("Modern Linux 5.x/6.x Async & Security", "Linux 6.13 dirfd xattr get"),
    "listxattrat": ("Modern Linux 5.x/6.x Async & Security", "Linux 6.13 dirfd xattr list"),
    "removexattrat": ("Modern Linux 5.x/6.x Async & Security", "Linux 6.13 dirfd xattr remove"),
    "open_tree_attr": ("Modern Linux 5.x/6.x Async & Security", "Linux 6.15 open_tree + mount_setattr"),
    "file_getattr": ("Modern Linux 5.x/6.x Async & Security", "Linux 6.17 extended fsxattr get"),
    "file_setattr": ("Modern Linux 5.x/6.x Async & Security", "Linux 6.17 extended fsxattr set"),
    "listns": ("Modern Linux 5.x/6.x Async & Security", "Linux 6.18 namespace enumeration"),
    "rseq_slice_yield": ("Modern Linux 5.x/6.x Async & Security", "Linux 6.19 rseq time-slice extension yield"),
    "fchroot": ("Modern Linux 5.x/6.x Async & Security", "Change root via directory FD"),
}


def classify_missing(name: str) -> tuple[str, str, str]:
    if name in P0_SYSCALLS:
        sub, note = P0_SYSCALLS[name]
        return ("P0", sub, note)
    if name in P1_SYSCALLS:
        sub, note = P1_SYSCALLS[name]
        return ("P1", sub, note)
    if name in P2_SYSCALLS:
        sub, note = P2_SYSCALLS[name]
        return ("P2", sub, note)
    return ("P3", "Legacy / NUMA / Kernel Modules / Niche", "Rarely required by modern Linux userspace")


def load_linux_unistd(path: Path) -> dict[int, str]:
    out: dict[int, str] = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        m = re.match(r"#define\s+__NR_(\w+)\s+(\d+)", line)
        if m:
            out[int(m.group(2))] = m.group(1)
    return out


def load_nilix_table(path: Path) -> tuple[dict[int, dict[str, Any]], dict[int, dict[str, Any]]]:
    src = path.read_text(encoding="utf-8")
    disp_re = re.compile(
        r"\(\s*(\d+)\s*,\s*(\w+)\s*,\s*(\w+)\s*,\s*\"([^\"]+)\"\s*,"
        r"\s*strict:\s*(true|false)\s*,\s*drop_proc:\s*(true|false)\s*,"
        r"\s*status:\s*(\w+)\s*,\s*pledge:\s*([^,\n]+),\s*reason:\s*\"([^\"]*)\"\s*,?\s*\)",
        re.S,
    )
    noarm_re = re.compile(
        r"\(\s*(\d+)\s*,\s*(\w+)\s*,\s*\"([^\"]+)\"\s*,"
        r"\s*pledge:\s*([^,\n]+),\s*reason:\s*\"([^\"]*)\"\s*,?\s*\)",
        re.S,
    )
    dispatched: dict[int, dict[str, Any]] = {}
    no_arm: dict[int, dict[str, Any]] = {}
    for m in disp_re.finditer(src):
        nr = int(m.group(1))
        dispatched[nr] = {
            "nr": nr,
            "const": m.group(2),
            "variant": m.group(3),
            "name": m.group(4),
            "strict_allowed": m.group(5) == "true",
            "drops_entry_proc": m.group(6) == "true",
            "status": m.group(7),
            "pledge": m.group(8).strip(),
            "reason": m.group(9),
        }
    for m in noarm_re.finditer(src):
        nr = int(m.group(1))
        no_arm[nr] = {
            "nr": nr,
            "const": m.group(2),
            "name": m.group(3),
            "status": "IntentionalNoArm",
            "pledge": m.group(4).strip(),
            "reason": m.group(5),
        }
    return dispatched, no_arm


def git_rev(repo: Path) -> str:
    try:
        return subprocess.check_output(
            ["git", "-C", str(repo), "rev-parse", "--short", "HEAD"], text=True
        ).strip()
    except Exception:
        return "unknown"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--nilix-repo", type=Path, required=True)
    ap.add_argument("--unistd", type=Path, default=Path("/usr/include/asm/unistd_64.h"))
    ap.add_argument("--out-dir", type=Path, default=Path(__file__).resolve().parent.parent)
    args = ap.parse_args()

    unistd_path = args.unistd
    if not unistd_path.exists():
        alt = Path("/usr/include/x86_64-linux-gnu/asm/unistd_64.h")
        if alt.exists():
            unistd_path = alt
    linux_map = load_linux_unistd(unistd_path)
    nilix_disp, nilix_noarm = load_nilix_table(
        args.nilix_repo / "kernel/seccomp/syscall_table.rs"
    )
    nilix_sha = git_rev(args.nilix_repo)
    now = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")

    linux_entries: list[dict[str, Any]] = []
    counts = {"implemented": 0, "missing_p0": 0, "missing_p1": 0, "missing_p2": 0, "missing_p3": 0}
    for nr in sorted(linux_map):
        lname = linux_map[nr]
        if nr in nilix_disp and nilix_disp[nr]["status"] == "Dispatched":
            d = nilix_disp[nr]
            counts["implemented"] += 1
            linux_entries.append({
                "nr": nr,
                "name": lname,
                "nilix_status": "implemented",
                "nilix_variant": d["variant"],
                "strict_allowed": d["strict_allowed"],
                "pledge": d["pledge"],
            })
        else:
            prio, subsys, note = classify_missing(lname)
            counts[f"missing_{prio.lower()}"] += 1
            extra_reason = ""
            if nr in nilix_noarm:
                extra_reason = nilix_noarm[nr]["reason"]
            elif nr in nilix_disp:
                extra_reason = nilix_disp[nr]["reason"]
            linux_entries.append({
                "nr": nr,
                "name": lname,
                "nilix_status": "intentional_no_arm" if nr in nilix_noarm else "missing",
                "priority": prio,
                "subsystem": subsys,
                "note": extra_reason or note,
            })

    native_entries = [
        {
            "nr": d["nr"],
            "name": d["name"],
            "variant": d["variant"],
            "pledge": d["pledge"],
        }
        for nr, d in sorted(nilix_disp.items())
        if nr not in linux_map
    ]

    catalog = {
        "schema": "nilix-bench.syscalls.v1",
        "generated_at": now,
        "nilix_commit": nilix_sha,
        "linux_unistd_source": str(unistd_path),
        "summary": {
            "linux_x86_64_total": len(linux_map),
            "nilix_linux_implemented": counts["implemented"],
            "nilix_linux_coverage_pct": round(100.0 * counts["implemented"] / len(linux_map), 2),
            "nilix_native_extensions": len(native_entries),
            "missing_total": len(linux_map) - counts["implemented"],
            "missing_by_priority": {
                "P0": counts["missing_p0"],
                "P1": counts["missing_p1"],
                "P2": counts["missing_p2"],
                "P3": counts["missing_p3"],
            },
        },
        "linux_syscalls": linux_entries,
        "nilix_native_syscalls": native_entries,
    }

    (args.out_dir / "catalog/syscalls.json").write_text(
        json.dumps(catalog, indent=2) + "\n", encoding="utf-8"
    )

    # Generate docs/syscall-gap.md
    md: list[str] = [
        "# Nilix vs Linux x86-64 Syscall Coverage & Gap Report",
        "",
        f"- **Generated at**: `{now}`",
        f"- **Nilix commit**: `{nilix_sha}` (`kernel/seccomp/syscall_table.rs`)",
        f"- **Linux x86-64 reference**: `{unistd_path}` ({len(linux_map)} syscalls)",
        "",
        "## Coverage Summary",
        "",
        "| Category | Count | Share |",
        "|---|---:|---:|",
        f"| **Implemented Linux ABI syscalls** | **{counts['implemented']}** | **{catalog['summary']['nilix_linux_coverage_pct']}%** |",
        f"| Missing — **P0** (High-impact app/runtime/container) | {counts['missing_p0']} | {100.0*counts['missing_p0']/len(linux_map):.1f}% |",
        f"| Missing — **P1** (Common POSIX/middleware/SysV/inotify/xattr) | {counts['missing_p1']} | {100.0*counts['missing_p1']/len(linux_map):.1f}% |",
        f"| Missing — **P2** (Modern Linux 5.x/6.x: io_uring/bpf/landlock/new mount API) | {counts['missing_p2']} | {100.0*counts['missing_p2']/len(linux_map):.1f}% |",
        f"| Missing — **P3** (Legacy/NUMA/modules/deprecated ABI) | {counts['missing_p3']} | {100.0*counts['missing_p3']/len(linux_map):.1f}% |",
        f"| **Nilix native extension syscalls (500–524)** | **{len(native_entries)}** | — |",
        "",
    ]

    for prio, title in [
        ("P0", "P0 Missing Syscalls (Highest Practical Impact)"),
        ("P1", "P1 Missing Syscalls (Common Middleware & POSIX Compatibility)"),
        ("P2", "P2 Missing Syscalls (Modern Linux 5.x/6.x Features)"),
    ]:
        items = [e for e in linux_entries if e.get("priority") == prio]
        md.append(f"## {title} ({len(items)})")
        md.append("")
        md.append("| NR | Syscall | Subsystem | Notes |")
        md.append("|---:|---|---|---|")
        for e in items:
            md.append(f"| `{e['nr']}` | `{e['name']}` | {e['subsystem']} | {e['note']} |")
        md.append("")

    p3 = [e for e in linux_entries if e.get("priority") == "P3"]
    md.append(f"## P3 Missing Syscalls — Legacy / NUMA / Kernel Modules / Niche ({len(p3)})")
    md.append("")
    md.append(", ".join(f"`{e['name']}({e['nr']})`" for e in p3))
    md.append("")

    impl = [e for e in linux_entries if e["nilix_status"] == "implemented"]
    md.append(f"## Implemented Linux ABI Syscalls ({len(impl)})")
    md.append("")
    md.append(", ".join(f"`{e['name']}({e['nr']})`" for e in impl))
    md.append("")

    md.append(f"## Nilix Native Extension Syscalls ({len(native_entries)})")
    md.append("")
    md.append("| NR | Name | Variant | Pledge Policy |")
    md.append("|---:|---|---|---|")
    for e in native_entries:
        md.append(f"| `{e['nr']}` | `{e['name']}` | `{e['variant']}` | `{e['pledge']}` |")
    md.append("")

    (args.out_dir / "docs/syscall-gap.md").write_text("\n".join(md), encoding="utf-8")
    print(
        f"Synced catalog: {counts['implemented']}/{len(linux_map)} Linux syscalls "
        f"({catalog['summary']['nilix_linux_coverage_pct']}%), "
        f"P0={counts['missing_p0']} P1={counts['missing_p1']} P2={counts['missing_p2']} P3={counts['missing_p3']}, "
        f"native={len(native_entries)}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
