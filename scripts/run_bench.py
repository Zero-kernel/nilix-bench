#!/usr/bin/env python3
"""Compile and execute nilix-bench on Host Linux and/or Nilix (QEMU/KVM).

Examples:
  # Run on Host Linux and save baselines/linux_host.json
  python3 scripts/run_bench.py --target host --out baselines/linux_host.json

  # Run on Nilix KVM (standard qemu64)
  python3 scripts/run_bench.py --target nilix --nilix-repo /path/to/Nilix \
      --esp /path/to/esp-busybox --busybox /path/to/busybox \
      --profile kvm_4vcpu --out baselines/nilix_kvm_4vcpu.json

  # Run on Nilix KVM (HW features: PCID/INVPCID + SHA-NI + ERMS/FSRM)
  python3 scripts/run_bench.py --target nilix --nilix-repo /path/to/Nilix \
      --esp /path/to/esp-busybox --busybox /path/to/busybox \
      --profile kvm_4vcpu_hw --out baselines/nilix_kvm_4vcpu_hw.json
"""
from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import platform
import re
import select
import shutil
import subprocess
import sys
import tempfile
import time
from typing import Any

CPU_MODEL_BASE = "qemu64,+smep,+smap,+umip,+rdrand,+rdtscp"
CPU_MODEL_HW = CPU_MODEL_BASE + ",+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm"
CPU_MODEL_HOST = "host"

METRIC_RE = re.compile(
    r"^BENCH-METRIC\s+suite=([a-z0-9_]+)\s+name=([a-z0-9_]+)\s+value=([0-9]+)\s+"
    r"unit=([a-zA-Z0-9_/]+)\s+direction=(lower|higher)\s+syscalls=([a-zA-Z0-9_,]+)\s*$",
    re.MULTILINE,
)
SKIP_RE = re.compile(
    r"^BENCH-SKIP\s+suite=([a-z0-9_]+)\s+name=([a-z0-9_]+)\s+errno=([0-9]+)\s*$",
    re.MULTILINE,
)
DONE_RE = re.compile(
    r"^NILIX-BENCH-OK\s+suites=([0-9]+)\s+metrics=([0-9]+)\s+skipped=([0-9]+)\s*$",
    re.MULTILINE,
)
PID1_EXIT_RE = re.compile(
    r"Process 1 (?:exited with code|terminated with exit code) (-?[0-9]+)\s*$",
    re.MULTILINE,
)
FATAL_RE = re.compile(
    r"\bKERNEL PANIC\b|\bpanicked at\b|\bPANIC:|\btriple fault\b",
    re.MULTILINE,
)


def host_cpu_model() -> str:
    p = Path("/proc/cpuinfo")
    if p.is_file():
        for line in p.read_text(encoding="utf-8", errors="replace").splitlines():
            if line.lower().startswith("model name"):
                return line.split(":", 1)[1].strip()
    return platform.processor() or "unknown"


def git_rev(repo: Path | None) -> str:
    if repo is None:
        return "unknown"
    try:
        return subprocess.check_output(
            ["git", "-C", str(repo), "rev-parse", "--short", "HEAD"], text=True
        ).strip()
    except Exception:
        return "unknown"


def compile_bench(src: Path, out_bin: Path) -> None:
    if not shutil.which("musl-gcc"):
        raise RuntimeError("musl-gcc not found in PATH")
    out_bin.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(
        [
            "musl-gcc",
            "-O2",
            "-Wall",
            "-Wextra",
            "-Wno-unused-parameter",
            "-static",
            "-no-pie",
            "-pthread",
            "-o",
            str(out_bin),
            str(src),
        ],
        check=True,
    )


def find_ovmf() -> Path:
    env = os.environ.get("OVMF_PATH")
    if env and Path(env).is_file():
        return Path(env)
    for cand in (
        "/usr/share/edk2/ovmf/OVMF_CODE.fd",
        "/usr/share/OVMF/OVMF_CODE.fd",
        "/usr/share/ovmf/OVMF.fd",
        "/usr/share/qemu/OVMF.fd",
    ):
        if Path(cand).is_file():
            return Path(cand)
    raise RuntimeError("OVMF firmware not found; set OVMF_PATH")


def stage_disk(disk_path: Path, busybox_bin: Path, bench_bin: Path, suite: str | None) -> None:
    suite_arg = f" --suite {suite}" if suite else ""
    guest_sh = f"#!/mnt/test/bin/busybox sh\nset -eu\n/mnt/test/bin/nilix_syscall_bench{suite_arg}\n"
    with tempfile.TemporaryDirectory(prefix="nilix-bench-stage-") as td:
        tmp = Path(td)
        img = tmp / "bench.img"
        with img.open("wb") as fp:
            fp.truncate(32 * 1024 * 1024)
        subprocess.run(
            ["mkfs.ext3", "-q", "-F", "-b", "4096", "-I", "256", "-J", "size=4", "-L", "nilix-bn", str(img)],
            check=True,
        )
        run_sh = tmp / "verify_persist.sh"
        run_sh.write_text(guest_sh, encoding="utf-8")
        flag = tmp / "boot2.flag"
        flag.write_text("1\n", encoding="utf-8")
        cmds = [
            "mkdir /test",
            "mkdir /test/bin",
            f"write {busybox_bin} /test/bin/busybox",
            "set_inode_field /test/bin/busybox mode 0100755",
            f"write {bench_bin} /test/bin/nilix_syscall_bench",
            "set_inode_field /test/bin/nilix_syscall_bench mode 0100755",
            f"write {run_sh} /test/verify_persist.sh",
            "set_inode_field /test/verify_persist.sh mode 0100755",
            f"write {flag} /test/boot2.flag",
            "set_inode_field /test/boot2.flag mode 0100644",
        ]
        cmd_file = tmp / "debugfs.cmds"
        cmd_file.write_text("\n".join(cmds) + "\n", encoding="utf-8")
        subprocess.run(
            ["debugfs", "-w", "-f", str(cmd_file), str(img)],
            check=True,
            stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL,
        )
        shutil.move(str(img), str(disk_path))


def run_guest(
    esp: Path,
    disk: Path,
    ovmf: Path,
    *,
    cpus: int,
    mem: str,
    accel: str,
    cpu_model: str,
    timeout: int,
) -> str:
    qemu = shutil.which("qemu-system-x86_64")
    if not qemu:
        raise RuntimeError("qemu-system-x86_64 not found in PATH")
    cmd = [
        qemu,
        "-bios", str(ovmf),
        "-drive", f"format=raw,file=fat:{esp},snapshot=on",
        "-drive", f"if=none,file={disk},format=raw,id=vdisk0,cache=writeback",
        "-device", "virtio-blk-pci,drive=vdisk0,logical_block_size=512,physical_block_size=512",
        "-m", mem,
        "-smp", str(cpus),
        "-vga", "std",
        "-no-reboot",
        "-no-shutdown",
        "-cpu", cpu_model,
        "-netdev", "user,id=net0,restrict=on,ipv6=off",
        "-device", "virtio-net-pci,netdev=net0,romfile=",
        "-display", "none",
        "-serial", "stdio",
        "-monitor", "none",
    ]
    if accel == "kvm":
        cmd.extend(["-enable-kvm"])
    else:
        cmd.extend(["-accel", "tcg"])

    proc = subprocess.Popen(
        cmd,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        bufsize=0,
    )
    assert proc.stdout is not None
    chunks: list[bytes] = []
    deadline = time.monotonic() + timeout
    done = False
    try:
        while time.monotonic() < deadline:
            rlist, _, _ = select.select([proc.stdout], [], [], 0.25)
            if rlist:
                data = os.read(proc.stdout.fileno(), 8192)
                if not data:
                    break
                chunks.append(data)
                text = b"".join(chunks).decode("utf-8", errors="replace")
                if DONE_RE.search(text) or FATAL_RE.search(text):
                    # Give guest 1s to finish flushing stdout then terminate QEMU cleanly.
                    done = True
                    time.sleep(0.5)
                    break
            elif proc.poll() is not None:
                break
    finally:
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait(timeout=5)
        try:
            rem = proc.stdout.read()
            if rem:
                chunks.append(rem)
        except Exception:
            pass
    out = b"".join(chunks).decode("utf-8", errors="replace")
    if not done and not DONE_RE.search(out):
        raise RuntimeError(f"Guest benchmark did not reach NILIX-BENCH-OK within {timeout}s.\nTail:\n{out[-2000:]}")
    if FATAL_RE.search(out):
        raise RuntimeError(f"Kernel panic / fatal error detected during benchmark!\nTail:\n{out[-2000:]}")
    return out


def parse_output(text: str) -> tuple[list[dict[str, Any]], list[dict[str, Any]]]:
    metrics: list[dict[str, Any]] = []
    for m in METRIC_RE.finditer(text):
        metrics.append({
            "suite": m.group(1),
            "name": m.group(2),
            "value": int(m.group(3)),
            "unit": m.group(4),
            "direction": m.group(5),
            "syscalls": m.group(6).split(","),
        })
    skipped: list[dict[str, Any]] = []
    for m in SKIP_RE.finditer(text):
        skipped.append({
            "suite": m.group(1),
            "name": m.group(2),
            "errno": int(m.group(3)),
        })
    return metrics, skipped


def main() -> int:
    repo_root = Path(__file__).resolve().parent.parent
    ap = argparse.ArgumentParser()
    ap.add_argument("--target", choices=["host", "nilix"], required=True)
    ap.add_argument(
        "--profile",
        choices=["linux_host", "kvm_4vcpu", "kvm_4vcpu_hw", "kvm_4vcpu_host"],
        default=None,
    )
    ap.add_argument("--src", type=Path, default=repo_root / "bench/nilix_syscall_bench.c")
    ap.add_argument("--bin", type=Path, default=repo_root / "bench/build/nilix_syscall_bench")
    ap.add_argument("--nilix-repo", type=Path, default=None)
    ap.add_argument("--esp", type=Path, default=None)
    ap.add_argument("--busybox", type=Path, default=None)
    ap.add_argument("--cpus", type=int, default=4)
    ap.add_argument("--mem", default="512M")
    ap.add_argument("--accel", choices=["kvm", "tcg"], default="kvm")
    ap.add_argument("--timeout", type=int, default=180)
    ap.add_argument("--suite", default=None, help="Optional single suite filter")
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()

    compile_bench(args.src, args.bin)
    now = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")

    if args.target == "host":
        cmd = [str(args.bin)]
        if args.suite:
            cmd.extend(["--suite", args.suite])
        res = subprocess.run(cmd, check=True, text=True, capture_output=True)
        raw_out = res.stdout
        profile = args.profile or "linux_host"
        env_meta: dict[str, Any] = {
            "os": f"{platform.system()} {platform.release()}",
            "arch": platform.machine(),
            "host_cpu": host_cpu_model(),
            "host_cpus": os.cpu_count(),
        }
    else:
        if not args.esp or not args.busybox:
            ap.error("--esp and --busybox are required for --target nilix")
        profile = args.profile or "kvm_4vcpu_hw"
        if profile == "kvm_4vcpu_host":
            cpu_model = CPU_MODEL_HOST
        elif profile == "kvm_4vcpu_hw":
            cpu_model = CPU_MODEL_HW
        else:
            cpu_model = CPU_MODEL_BASE
        ovmf = find_ovmf()
        with tempfile.TemporaryDirectory(prefix="nilix-bench-run-") as td:
            disk = Path(td) / "bench.img"
            stage_disk(disk, args.busybox, args.bin, args.suite)
            raw_out = run_guest(
                args.esp,
                disk,
                ovmf,
                cpus=args.cpus,
                mem=args.mem,
                accel=args.accel,
                cpu_model=cpu_model,
                timeout=args.timeout,
            )
        env_meta = {
            "os": "Nilix",
            "nilix_commit": git_rev(args.nilix_repo),
            "accel": args.accel,
            "cpus": args.cpus,
            "mem": args.mem,
            "cpu_model": cpu_model,
            "host_cpu": host_cpu_model(),
            "host_kernel": platform.release(),
        }

    metrics, skipped = parse_output(raw_out)
    payload = {
        "schema": "nilix-bench.results.v1",
        "profile": profile,
        "measured_at": now,
        "environment": env_meta,
        "summary": {
            "metrics_count": len(metrics),
            "skipped_count": len(skipped),
        },
        "metrics": {m["name"]: m for m in metrics},
        "skipped": skipped,
    }
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    print(f"RUN-BENCH OK profile={profile} metrics={len(metrics)} skipped={len(skipped)} out={args.out}")
    if skipped:
        print("  Skipped:", ", ".join(f"{s['name']}(errno={s['errno']})" for s in skipped))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
