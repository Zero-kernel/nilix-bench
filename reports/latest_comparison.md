# Nilix vs Host Linux — Comprehensive 386-Syscall Benchmark Report

- **Generated at**: `2026-12-12T17:32:35Z`
- **Nilix commit**: `22914146`
- **Host Linux**: `Linux 7.3.6-300.fc45.x86_64` on `11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz`
- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`
- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp,+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`
- **Nilix `kvm_4vcpu_host`**: `4 vCPU, 512M, host`
- **Metrics measured**: Host=`373` (skipped=`0`), Nilix Host-CPU=`373` (skipped=`0`), Nilix HW=`373` (skipped=`0`), Nilix Std=`373` (skipped=`0`)
- **Distinct Linux x86-64 syscalls benchmarked**: **386 / 386 (100.0%)** — see the complete 386-row per-syscall table in [`reports/all_386_syscalls.md`](all_386_syscalls.md)

> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).

## Executive Highlights

- **Overall Geomean across all 373 metrics (raw)**: `kvm_4vcpu_host` = **1.07x**, `kvm_4vcpu_hw` = 0.65x, `kvm_4vcpu` = 0.35x
- **Adjusted Geomean across 365 comparable metrics (excl. 8 semantic/env-divergent)**: `kvm_4vcpu_host` = **1.02x**, `kvm_4vcpu_hw` = 0.61x, `kvm_4vcpu` = 0.33x
- **Beating Host Linux (`>= 1.00x`, `kvm_4vcpu_host`)**: **214 / 373** raw (**207 / 365** comparable; **225 / 386** distinct syscalls)
- **Near Parity or Faster (`>= 0.90x`, `kvm_4vcpu_host`)**: **255 / 373** raw (**247 / 365** comparable; **264 / 386** distinct syscalls)
- **Within 20% or Faster (`>= 0.80x`, `kvm_4vcpu_host`)**: **299 / 373** raw (**291 / 365** comparable; **308 / 386** distinct syscalls)
- **Linux x86-64 Syscall Coverage**: **386 / 386 (100.0%)** + **24** Nilix native syscalls

### Per-Suite Geomean Summary

| Suite | Metrics | `>= 1.00x` | `>= 0.90x` | `kvm_4vcpu` Geomean | `kvm_4vcpu_hw` Geomean | `kvm_4vcpu_host` Geomean | Adjusted `kvm_4vcpu_host` |
|---|---:|---:|---:|---:|---:|---:|---:|
| `proc` | 28 | 22/28 | 24/28 | 0.26x | 0.49x | **1.07x** | **1.07x** |
| `time` | 7 | 1/7 | 1/7 | 0.33x | 0.59x | 0.76x | 0.76x |
| `vfs_meta` | 26 | 19/26 | 19/26 | 0.47x | 0.81x | **1.15x** | **1.15x** |
| `vfs_io` | 10 | 5/10 | 10/10 | 0.32x | 0.60x | **1.09x** | **1.09x** |
| `mm` | 8 | 6/8 | 6/8 | 0.55x | 0.81x | **1.18x** | **1.18x** |
| `ipc` | 17 | 13/17 | 16/17 | 0.38x | 0.67x | **1.18x** | **1.18x** |
| `signal` | 5 | 3/5 | 5/5 | 0.28x | 0.46x | **1.07x** | **1.07x** |
| `net` | 9 | 8/9 | 8/9 | 0.80x | **1.15x** | **1.40x** | **1.40x** |
| `io_ext` | 20 | 19/20 | 19/20 | 0.43x | 0.83x | **1.32x** | **1.32x** |
| `sched_ext` | 27 | 25/27 | 27/27 | 0.45x | 0.92x | **1.70x** | **1.70x** |
| `xattr_notify` | 19 | 14/19 | 18/19 | 0.61x | **1.07x** | **1.32x** | **1.32x** |
| `sysv_mq` | 14 | 14/14 | 14/14 | 0.55x | **1.02x** | **1.79x** | **1.79x** |
| `modern_vfs_mm` | 10 | 10/10 | 10/10 | 0.48x | 0.99x | **1.58x** | **1.35x** (9/10) |
| `sec_uring` | 21 | 15/21 | 18/21 | 0.80x | **1.46x** | **2.18x** | **1.17x** (16/21) |
| `full_vfs_net` | 37 | 17/37 | 24/37 | 0.50x | 0.89x | **1.09x** | **1.00x** (36/37) |
| `full_proc_sig` | 44 | 16/44 | 21/44 | 0.22x | 0.43x | 0.72x | 0.72x |
| `full_admin_ns` | 37 | 6/37 | 12/37 | 0.16x | 0.34x | 0.59x | 0.57x (36/37) |
| `full_compat_abi` | 34 | 1/34 | 3/34 | 0.20x | 0.32x | 0.76x | 0.76x |

### Top 15 Comparable Nilix Wins vs Host Linux (`kvm_4vcpu_host`)

| Suite | Benchmark | Nilix `kvm_4vcpu_host` | Host Linux | Ratio |
|---|---|---:|---:|---:|
| `full_admin_ns` | `mount_gate_ns` | 207 ns | 994 ns | **4.80x** |
| `ipc` | `ctx_switch_pipe_ns` | 650 ns | 2,652 ns | **4.08x** |
| `sysv_mq` | `semget_semctl_rmid_ns` | 302 ns | 1,128 ns | **3.74x** |
| `sysv_mq` | `msgget_msgctl_rmid_ns` | 300 ns | 1,069 ns | **3.56x** |
| `sched_ext` | `kcmp_vm_ns` | 107 ns | 358 ns | **3.35x** |
| `vfs_meta` | `fstatfs_ns` | 158 ns | 503 ns | **3.18x** |
| `sched_ext` | `adjtimex_query_ns` | 393 ns | 1,231 ns | **3.13x** |
| `xattr_notify` | `fsetxattr_ns` | 322 ns | 978 ns | **3.04x** |
| `sched_ext` | `mlock2_munlock_4k_ns` | 1,053 ns | 3,119 ns | **2.96x** |
| `io_ext` | `syncfs_ns` | 121 ns | 356 ns | **2.94x** |
| `net` | `unix_dgram_1k_rtt_ns` | 436 ns | 1,274 ns | **2.92x** |
| `sched_ext` | `sendmmsg_recvmmsg_1k_ns` | 1,457 ns | 4,191 ns | **2.88x** |
| `xattr_notify` | `setxattr_ns` | 495 ns | 1,413 ns | **2.85x** |
| `full_proc_sig` | `sched_setaffinity_ns` | 149 ns | 404 ns | **2.71x** |
| `xattr_notify` | `lsetxattr_ns` | 500 ns | 1,355 ns | **2.71x** |

### Excluded Non-Comparable / Semantic-Divergent Metrics (8 excluded from Adjusted Geomean)

| Suite | Benchmark | Nilix `kvm_4vcpu_host` | Host Linux | Raw Ratio | Exclusion Reason |
|---|---|---:|---:|---:|---|
| `sec_uring` | `io_setup_destroy_ns` | 1,707 ns | 20,461,692 ns | **11986.93x** | Semantic gap: Nilix allocates a 256B heap handle vs Host Linux user-mapped aio_ring VMA + percpu_ref RCU grace period (~20 ms) |
| `sec_uring` | `migrate_pages_noop_ns` | 397 ns | 9,215 ns | **23.21x** | Semantic gap: Nilix single-node UMA stub returns 0 directly vs Host Linux running cross-CPU lru_add_drain_all() |
| `full_vfs_net` | `sync_ns` | 16,138 ns | 365,414 ns | **22.64x** | Environment gap: Nilix virtual disk sits on host tmpfs (1 mount) vs Host Linux flushing all host mounts including physical storage |
| `modern_vfs_mm` | `listns_ns` | 315 ns | 2,064 ns | **6.55x** | Semantic gap: Nilix returns only the caller's 5 namespaces vs Host Linux walking the system-wide namespace rbtree |
| `full_admin_ns` | `open_by_handle_at_gate_ns` | 238 ns | 599 ns | **2.52x** | Stub/privilege gap: Nilix returns EOPNOTSUPP stub and runs as root vs non-root Host SELinux/audit denial |
| `sec_uring` | `io_uring_setup_close_ns` | 3,782 ns | 8,699 ns | **2.30x** | Semantic gap: Nilix synchronously drops anonymous ring pages vs Host Linux io_uring worker/percpu_ref/RCU teardown |
| `sec_uring` | `mbind_4k_ns` | 220 ns | 407 ns | **1.85x** | Semantic gap: Nilix UMA records intervals in a small vector vs Host Linux VMA split/merge and page migration scan |
| `sec_uring` | `lsm_get_self_attr_ns` | 366 ns | 347 ns | 0.95x | Semantic gap: Nilix has no string LSM context (returns size=0) vs Host Linux SELinux enforcing serialization |

### Top 20 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_host`)

| Suite | Benchmark | Syscalls | Nilix `kvm_4vcpu_host` | Host Linux | Ratio |
|---|---|---|---:|---:|---:|
| `full_admin_ns` | `swapon_gate_ns` | `swapon` | 1,413 ns | 102 ns | 0.07x |
| `full_admin_ns` | `swapoff_gate_ns` | `swapoff` | 1,212 ns | 101 ns | 0.08x |
| `full_compat_abi` | `bpf_validate_ns` | `bpf` | 771 ns | 130 ns | 0.17x |
| `full_admin_ns` | `sethostname_validate_ns` | `sethostname` | 513 ns | 103 ns | 0.20x |
| `full_admin_ns` | `delete_module_gate_ns` | `delete_module` | 487 ns | 105 ns | 0.22x |
| `full_admin_ns` | `setdomainname_validate_ns` | `setdomainname` | 468 ns | 103 ns | 0.22x |
| `full_admin_ns` | `finit_module_gate_ns` | `finit_module` | 468 ns | 103 ns | 0.22x |
| `full_admin_ns` | `init_module_gate_ns` | `init_module` | 472 ns | 104 ns | 0.22x |
| `full_proc_sig` | `setgroups_empty_ns` | `setgroups` | 574 ns | 127 ns | 0.22x |
| `full_admin_ns` | `setns_validate_ns` | `setns` | 455 ns | 102 ns | 0.22x |
| `full_proc_sig` | `setfsgid_query_ns` | `setfsgid` | 522 ns | 131 ns | 0.25x |
| `full_admin_ns` | `unshare_noop_ns` | `unshare` | 422 ns | 107 ns | 0.25x |
| `full_proc_sig` | `setrlimit_nofile_ns` | `setrlimit` | 633 ns | 171 ns | 0.27x |
| `full_proc_sig` | `setfsuid_query_ns` | `setfsuid` | 460 ns | 131 ns | 0.28x |
| `full_proc_sig` | `setpriority_self_ns` | `setpriority` | 470 ns | 147 ns | 0.31x |
| `io_ext` | `readahead_ns` | `readahead` | 442 ns | 140 ns | 0.32x |
| `full_proc_sig` | `setresgid_self_ns` | `setresgid` | 416 ns | 132 ns | 0.32x |
| `full_proc_sig` | `setresuid_self_ns` | `setresuid` | 416 ns | 135 ns | 0.32x |
| `full_proc_sig` | `setsid_probe_ns` | `setsid` | 416 ns | 141 ns | 0.34x |
| `full_admin_ns` | `reboot_gate_ns` | `reboot` | 303 ns | 109 ns | 0.36x |

## Full 18-Suite Breakdown

### Process, Identity, Credentials & Scheduling (`proc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `getpid_ns` | `getpid` | 105 ns | 490 ns | 332 ns | 89 ns | **1.18x** |
| `gettid_ns` | `gettid` | 99 ns | 449 ns | 290 ns | 90 ns | **1.10x** |
| `getppid_ns` | `getppid` | 101 ns | 420 ns | 268 ns | 90 ns | **1.12x** |
| `getuid_ns` | `getuid` | 96 ns | 400 ns | 262 ns | 116 ns | 0.83x |
| `geteuid_ns` | `geteuid` | 99 ns | 429 ns | 247 ns | 89 ns | **1.11x** |
| `getgid_ns` | `getgid` | 95 ns | 421 ns | 241 ns | 90 ns | **1.06x** |
| `getegid_ns` | `getegid` | 96 ns | 433 ns | 243 ns | 89 ns | **1.08x** |
| `getpgrp_ns` | `getpgrp` | 98 ns | 443 ns | 231 ns | 91 ns | **1.08x** |
| `getpgid_ns` | `getpgid` | 97 ns | 444 ns | 232 ns | 92 ns | **1.05x** |
| `getsid_ns` | `getsid` | 99 ns | 454 ns | 232 ns | 95 ns | **1.04x** |
| `getresuid_ns` | `getresuid` | 143 ns | 599 ns | 264 ns | 130 ns | **1.10x** |
| `getresgid_ns` | `getresgid` | 144 ns | 584 ns | 268 ns | 130 ns | **1.11x** |
| `getgroups_ns` | `getgroups` | 150 ns | 449 ns | 230 ns | 97 ns | **1.55x** |
| `getcpu_ns` | `getcpu` | 125 ns | 573 ns | 259 ns | 131 ns | 0.95x |
| `umask_ns` | `umask` | 98 ns | 551 ns | 256 ns | 111 ns | 0.88x |
| `getpriority_ns` | `getpriority` | 97 ns | 460 ns | 258 ns | 96 ns | **1.01x** |
| `uname_ns` | `uname` | 163 ns | 657 ns | 321 ns | 146 ns | **1.12x** |
| `sysinfo_ns` | `sysinfo` | 167 ns | 679 ns | 312 ns | 163 ns | **1.02x** |
| `getrlimit_ns` | `getrlimit` | 126 ns | 596 ns | 298 ns | 134 ns | 0.94x |
| `prlimit64_ns` | `prlimit64` | 144 ns | 580 ns | 304 ns | 134 ns | **1.07x** |
| `getrusage_ns` | `getrusage` | 270 ns | 681 ns | 354 ns | 207 ns | **1.30x** |
| `times_ns` | `times` | 228 ns | 603 ns | 302 ns | 148 ns | **1.54x** |
| `prctl_get_name_ns` | `prctl` | 165 ns | 624 ns | 294 ns | 135 ns | **1.22x** |
| `sched_yield_ns` | `sched_yield` | 186 ns | 637 ns | 273 ns | 121 ns | **1.54x** |
| `sched_getaffinity_ns` | `sched_getaffinity` | 196 ns | 620 ns | 301 ns | 145 ns | **1.35x** |
| `capget_ns` | `capget` | 187 ns | 627 ns | 327 ns | 176 ns | **1.06x** |
| `fork_exit_wait4_ns` | `fork,exit_group,wait4` | 65,829 ns | 100,541 ns | 97,148 ns | 101,042 ns | 0.65x |
| `clone_thread_join_ns` | `clone,futex,exit` | 24,674 ns | 42,758 ns | 36,791 ns | 41,724 ns | 0.59x |

### Clocks, Sleep & CSPRNG (`time`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `clock_gettime_raw_ns` | `clock_gettime` | 140 ns | 629 ns | 328 ns | 163 ns | 0.86x |
| `clock_getres_ns` | `clock_getres` | 121 ns | 535 ns | 260 ns | 161 ns | 0.75x |
| `gettimeofday_raw_ns` | `gettimeofday` | 141 ns | 546 ns | 305 ns | 189 ns | 0.75x |
| `getrandom_32b_ns` | `getrandom` | 275 ns | 752 ns | 393 ns | 383 ns | 0.72x |
| `getrandom_4k_ns` | `getrandom` | 9,894 ns | 8,792 ns | 8,955 ns | 11,372 ns | 0.87x |
| `nanosleep_0_ns` | `nanosleep` | 245 ns | 891 ns | 478 ns | 508 ns | 0.48x |
| `clock_nanosleep_0_ns` | `clock_nanosleep` | 217 ns | 777 ns | 330 ns | 206 ns | **1.05x** |

### VFS Path Lookup, Metadata & FD Table (`vfs_meta`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `open_read_close_ops_sec` | `open,read,close` | 795,460 ops/s | 233,156 ops/s | 371,962 ops/s | 365,147 ops/s | 0.46x |
| `openat_close_ns` | `openat,close` | 1,006 ns | 3,359 ns | 2,167 ns | 2,329 ns | 0.43x |
| `openat2_close_ns` | `openat2,close` | 1,033 ns | 3,486 ns | 2,213 ns | 2,394 ns | 0.43x |
| `stat_ns` | `stat` | 527 ns | 1,551 ns | 840 ns | 884 ns | 0.60x |
| `fstat_ns` | `fstat` | 210 ns | 805 ns | 359 ns | 249 ns | 0.84x |
| `lstat_ns` | `lstat` | 865 ns | 1,503 ns | 853 ns | 749 ns | **1.15x** |
| `newfstatat_ns` | `newfstatat` | 963 ns | 1,534 ns | 826 ns | 698 ns | **1.38x** |
| `statx_ns` | `statx` | 1,034 ns | 1,408 ns | 786 ns | 660 ns | **1.57x** |
| `access_ns` | `access` | 847 ns | 1,345 ns | 748 ns | 613 ns | **1.38x** |
| `faccessat2_ns` | `faccessat2` | 788 ns | 1,336 ns | 813 ns | 590 ns | **1.34x** |
| `getcwd_ns` | `getcwd` | 419 ns | 917 ns | 494 ns | 334 ns | **1.25x** |
| `statfs_ns` | `statfs` | 805 ns | 1,510 ns | 928 ns | 713 ns | **1.13x** |
| `fstatfs_ns` | `fstatfs` | 503 ns | 761 ns | 324 ns | 158 ns | **3.18x** |
| `readlink_ns` | `readlink` | 1,126 ns | 1,129 ns | 688 ns | 503 ns | **2.24x** |
| `getdents64_ns` | `getdents64,lseek` | 606 ns | 1,476 ns | 734 ns | 365 ns | **1.66x** |
| `fcntl_getfl_ns` | `fcntl` | 162 ns | 513 ns | 278 ns | 115 ns | **1.41x** |
| `fcntl_getfd_ns` | `fcntl` | 160 ns | 486 ns | 277 ns | 109 ns | **1.47x** |
| `dup_close_ns` | `dup,close` | 340 ns | 1,248 ns | 670 ns | 288 ns | **1.18x** |
| `dup2_close_ns` | `dup2,close` | 332 ns | 1,266 ns | 652 ns | 292 ns | **1.14x** |
| `dup3_close_ns` | `dup3,close` | 344 ns | 1,299 ns | 707 ns | 305 ns | **1.13x** |
| `create_unlink_ns` | `open,close,unlink` | 7,099 ns | 5,922 ns | 4,493 ns | 3,715 ns | **1.91x** |
| `mkdir_rmdir_ns` | `mkdir,rmdir` | 5,101 ns | 7,419 ns | 5,427 ns | 5,032 ns | **1.01x** |
| `rename_pair_ns` | `rename` | 4,054 ns | 6,889 ns | 5,230 ns | 4,776 ns | 0.85x |
| `link_unlink_ns` | `link,unlink` | 2,501 ns | 4,729 ns | 3,340 ns | 2,956 ns | 0.85x |
| `chmod_ns` | `chmod` | 614 ns | 979 ns | 591 ns | 384 ns | **1.60x** |
| `utimensat_ns` | `utimensat` | 575 ns | 913 ns | 551 ns | 380 ns | **1.51x** |

### VFS Data I/O & Memfd (`vfs_io`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `lseek_ns` | `lseek` | 115 ns | 615 ns | 274 ns | 118 ns | 0.97x |
| `pread64_4k_ns` | `pread64` | 275 ns | 836 ns | 451 ns | 274 ns | **1.00x** |
| `pwrite64_4k_ns` | `pwrite64` | 341 ns | 916 ns | 485 ns | 305 ns | **1.12x** |
| `read_4k_ramfs_ns` | `lseek,read` | 389 ns | 1,439 ns | 738 ns | 412 ns | 0.94x |
| `write_4k_ramfs_ns` | `lseek,write` | 393 ns | 1,520 ns | 804 ns | 432 ns | 0.91x |
| `readv_4k_ns` | `lseek,readv` | 500 ns | 1,547 ns | 766 ns | 458 ns | **1.09x** |
| `writev_4k_ns` | `lseek,writev` | 518 ns | 1,509 ns | 798 ns | 451 ns | **1.15x** |
| `ftruncate_4k_ns` | `ftruncate` | 342 ns | 667 ns | 356 ns | 159 ns | **2.15x** |
| `fsync_ramfs_ns` | `fsync` | 114 ns | 526 ns | 279 ns | 116 ns | 0.98x |
| `memfd_rw_close_ns` | `memfd_create,write,pread64,close` | 3,762 ns | 6,671 ns | 4,576 ns | 3,949 ns | 0.95x |

### Virtual Memory & Page Faults (`mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `brk_noop_ns` | `brk` | 128 ns | 448 ns | 262 ns | 102 ns | **1.25x** |
| `mmap_munmap_4k_ns` | `mmap,munmap` | 1,564 ns | 2,221 ns | 1,336 ns | 982 ns | **1.59x** |
| `mmap_touch_munmap_ops_sec` | `mmap,munmap` | 264,589 ops/s | 170,148 ops/s | 197,416 ops/s | 232,004 ops/s | 0.88x |
| `page_fault_anon_4k_ns` | `mmap,munmap` | 1,302 ns | 2,130 ns | 1,521 ns | 1,258 ns | **1.03x** |
| `mprotect_toggle_4k_ns` | `mprotect` | 1,587 ns | 2,438 ns | 2,025 ns | 1,289 ns | **1.23x** |
| `madvise_dontneed_4k_ns` | `madvise` | 1,564 ns | 3,314 ns | 2,633 ns | 2,151 ns | 0.73x |
| `mlock_munlock_4k_ns` | `mlock,munlock` | 1,305 ns | 2,413 ns | 1,323 ns | 864 ns | **1.51x** |
| `mremap_4k_8k_ns` | `mmap,mremap,munmap` | 3,212 ns | 4,857 ns | 2,779 ns | 2,163 ns | **1.48x** |

### Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `pipe_create_close_ns` | `pipe,close` | 2,063 ns | 5,794 ns | 2,286 ns | 1,834 ns | **1.12x** |
| `pipe2_create_close_ns` | `pipe2,close` | 2,126 ns | 5,945 ns | 2,829 ns | 1,953 ns | **1.09x** |
| `pipe_1b_rtt_ns` | `write,read` | 469 ns | 1,575 ns | 809 ns | 483 ns | 0.97x |
| `epoll_pipe_rtt_ns` | `write,epoll_wait,read` | 754 ns | 2,375 ns | 1,140 ns | 700 ns | **1.08x** |
| `epoll_ctl_add_del_ns` | `epoll_ctl` | 729 ns | 1,926 ns | 1,138 ns | 835 ns | 0.87x |
| `poll_pipe_ready_ns` | `poll` | 209 ns | 687 ns | 341 ns | 181 ns | **1.15x** |
| `ppoll_pipe_ready_ns` | `ppoll` | 239 ns | 700 ns | 396 ns | 211 ns | **1.13x** |
| `select_pipe_ready_ns` | `select` | 278 ns | 695 ns | 402 ns | 237 ns | **1.17x** |
| `pselect6_pipe_ready_ns` | `pselect6` | 286 ns | 776 ns | 427 ns | 260 ns | **1.10x** |
| `ctx_switch_pipe_ns` | `write,read` | 2,652 ns | 1,318 ns | 852 ns | 650 ns | **4.08x** |
| `pipe_4k_bw_mbps` | `write,read` | 22,033 Mbps | 19,328 Mbps | 19,958 Mbps | 21,120 Mbps | 0.96x |
| `futex_wake_empty_ns` | `futex` | 138 ns | 607 ns | 312 ns | 136 ns | **1.01x** |
| `futex_wait_eagain_ns` | `futex` | 186 ns | 600 ns | 334 ns | 136 ns | **1.37x** |
| `eventfd2_rw_ns` | `eventfd2,write,read` | 343 ns | 1,451 ns | 797 ns | 378 ns | 0.91x |
| `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 465 ns | 1,441 ns | 865 ns | 435 ns | **1.07x** |
| `signalfd4_read_ns` | `kill,signalfd4,read` | 622 ns | 1,454 ns | 832 ns | 376 ns | **1.65x** |
| `membarrier_query_ns` | `membarrier` | 106 ns | 460 ns | 294 ns | 98 ns | **1.08x** |

### Signal Mask, Action & Full Delivery RTT (`signal`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 128 ns | 588 ns | 326 ns | 133 ns | 0.96x |
| `rt_sigaction_query_ns` | `rt_sigaction` | 165 ns | 630 ns | 369 ns | 152 ns | **1.09x** |
| `rt_sigpending_ns` | `rt_sigpending` | 137 ns | 588 ns | 348 ns | 133 ns | **1.03x** |
| `sigaltstack_query_ns` | `sigaltstack` | 131 ns | 577 ns | 355 ns | 135 ns | 0.97x |
| `kill_sigusr1_rtt_ns` | `kill,rt_sigreturn` | 1,261 ns | 2,047 ns | 1,521 ns | 928 ns | **1.36x** |

### Networking — AF_UNIX, TCP & UDP Loopback (`net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `socket_close_unix_ns` | `socket,close` | 2,655 ns | 3,167 ns | 2,687 ns | 2,146 ns | **1.24x** |
| `socket_close_inet_ns` | `socket,close` | 3,453 ns | 4,106 ns | 3,149 ns | 2,756 ns | **1.25x** |
| `socketpair_unix_close_ns` | `socketpair,close` | 6,352 ns | 5,804 ns | 4,116 ns | 4,317 ns | **1.47x** |
| `unix_stream_64k_mbps` | `socketpair,write,read` | 41,143 Mbps | 53,268 Mbps | 56,231 Mbps | 49,670 Mbps | **1.21x** |
| `unix_dgram_1k_rtt_ns` | `sendto,recvfrom` | 1,274 ns | 1,587 ns | 698 ns | 436 ns | **2.92x** |
| `setsockopt_getsockopt_ns` | `setsockopt,getsockopt` | 539 ns | 1,822 ns | 1,067 ns | 768 ns | 0.70x |
| `getsockname_ns` | `getsockname` | 254 ns | 751 ns | 399 ns | 216 ns | **1.18x** |
| `tcp_loopback_64k_mbps` | `socket,bind,listen,accept,connect,write,read` | 28,922 Mbps | 40,325 Mbps | 43,007 Mbps | 38,191 Mbps | **1.32x** |
| `udp_loopback_1k_rtt_ns` | `sendto,recvfrom` | 3,483 ns | 3,020 ns | 1,906 ns | 1,482 ns | **2.35x** |

### Extended VFS I/O, Zero-Copy, Locking & Dir Ops (`io_ext`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `preadv_4k_ns` | `preadv` | 392 ns | 959 ns | 508 ns | 312 ns | **1.26x** |
| `pwritev_4k_ns` | `pwritev` | 423 ns | 950 ns | 509 ns | 303 ns | **1.40x** |
| `preadv2_4k_ns` | `preadv2` | 397 ns | 887 ns | 513 ns | 314 ns | **1.26x** |
| `pwritev2_4k_ns` | `pwritev2` | 416 ns | 898 ns | 506 ns | 310 ns | **1.34x** |
| `sendfile_4k_ns` | `sendfile` | 719 ns | 1,544 ns | 866 ns | 473 ns | **1.52x** |
| `copy_file_range_4k_ns` | `copy_file_range` | 674 ns | 980 ns | 608 ns | 422 ns | **1.60x** |
| `splice_4k_ns` | `splice` | 646 ns | 1,819 ns | 1,000 ns | 624 ns | **1.04x** |
| `tee_4k_ns` | `tee` | 1,493 ns | 3,453 ns | 1,908 ns | 1,249 ns | **1.20x** |
| `vmsplice_4k_ns` | `vmsplice` | 684 ns | 1,861 ns | 936 ns | 661 ns | **1.03x** |
| `flock_cycle_ns` | `flock` | 472 ns | 1,400 ns | 640 ns | 347 ns | **1.36x** |
| `fallocate_4k_ns` | `fallocate` | 264 ns | 711 ns | 289 ns | 147 ns | **1.80x** |
| `close_range_ns` | `dup2,close_range` | 322 ns | 1,399 ns | 580 ns | 314 ns | **1.03x** |
| `creat_unlink_ns` | `creat,close,unlink` | 6,774 ns | 6,338 ns | 4,047 ns | 3,694 ns | **1.83x** |
| `utime_ns` | `utime` | 722 ns | 1,096 ns | 525 ns | 399 ns | **1.81x** |
| `utimes_ns` | `utimes` | 665 ns | 1,106 ns | 537 ns | 397 ns | **1.68x** |
| `futimesat_ns` | `futimesat` | 645 ns | 1,114 ns | 539 ns | 398 ns | **1.62x** |
| `fadvise64_ns` | `fadvise64` | 145 ns | 648 ns | 297 ns | 134 ns | **1.08x** |
| `readahead_ns` | `readahead` | 140 ns | 1,078 ns | 608 ns | 442 ns | 0.32x |
| `syncfs_ns` | `syncfs` | 356 ns | 568 ns | 279 ns | 121 ns | **2.94x** |
| `getdents_ns` | `getdents,lseek` | 927 ns | 1,814 ns | 1,043 ns | 786 ns | **1.18x** |

### Extended Scheduling, Pidfd, Batch Net & VM Cross-IO (`sched_ext`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `epoll_pwait2_ready_ns` | `epoll_pwait2` | 270 ns | 726 ns | 388 ns | 220 ns | **1.23x** |
| `sched_getscheduler_ns` | `sched_getscheduler` | 152 ns | 528 ns | 245 ns | 116 ns | **1.31x** |
| `sched_setscheduler_ns` | `sched_setscheduler` | 1,097 ns | 1,906 ns | 589 ns | 429 ns | **2.56x** |
| `sched_getparam_ns` | `sched_getparam` | 187 ns | 641 ns | 284 ns | 139 ns | **1.35x** |
| `sched_setparam_ns` | `sched_setparam` | 1,114 ns | 2,033 ns | 620 ns | 420 ns | **2.65x** |
| `sched_get_priority_max_ns` | `sched_get_priority_max` | 122 ns | 483 ns | 243 ns | 104 ns | **1.17x** |
| `sched_get_priority_min_ns` | `sched_get_priority_min` | 124 ns | 465 ns | 255 ns | 103 ns | **1.20x** |
| `sched_rr_get_interval_ns` | `sched_rr_get_interval` | 226 ns | 610 ns | 347 ns | 194 ns | **1.16x** |
| `sched_getattr_ns` | `sched_getattr` | 203 ns | 596 ns | 306 ns | 143 ns | **1.42x** |
| `sched_setattr_ns` | `sched_setattr` | 298 ns | 1,978 ns | 755 ns | 287 ns | **1.04x** |
| `pidfd_open_close_ns` | `pidfd_open,close` | 1,796 ns | 3,591 ns | 1,929 ns | 1,427 ns | **1.26x** |
| `pidfd_send_signal_0_ns` | `pidfd_send_signal` | 217 ns | 1,987 ns | 560 ns | 179 ns | **1.21x** |
| `pidfd_getfd_close_ns` | `pidfd_getfd,close` | 415 ns | 3,010 ns | 949 ns | 447 ns | 0.93x |
| `sendmmsg_recvmmsg_1k_ns` | `sendmmsg,recvmmsg` | 4,191 ns | 2,990 ns | 1,734 ns | 1,457 ns | **2.88x** |
| `time_raw_ns` | `time` | 119 ns | 554 ns | 280 ns | 123 ns | 0.97x |
| `mincore_4k_ns` | `mincore` | 402 ns | 956 ns | 465 ns | 291 ns | **1.38x** |
| `mlock2_munlock_4k_ns` | `mlock2,munlock` | 3,119 ns | 2,529 ns | 1,549 ns | 1,053 ns | **2.96x** |
| `process_vm_readv_4k_ns` | `process_vm_readv` | 718 ns | 778 ns | 449 ns | 291 ns | **2.47x** |
| `process_vm_writev_4k_ns` | `process_vm_writev` | 531 ns | 778 ns | 443 ns | 291 ns | **1.82x** |
| `vfork_exit_wait4_ns` | `vfork,exit_group,wait4` | 33,729 ns | 25,263 ns | 26,792 ns | 32,240 ns | **1.05x** |
| `ioprio_get_ns` | `ioprio_get` | 236 ns | 554 ns | 269 ns | 109 ns | **2.17x** |
| `ioprio_set_ns` | `ioprio_set` | 281 ns | 544 ns | 258 ns | 108 ns | **2.60x** |
| `kcmp_vm_ns` | `kcmp` | 358 ns | 543 ns | 252 ns | 107 ns | **3.35x** |
| `personality_query_ns` | `personality` | 183 ns | 449 ns | 245 ns | 95 ns | **1.93x** |
| `adjtimex_query_ns` | `adjtimex` | 1,231 ns | 968 ns | 530 ns | 393 ns | **3.13x** |
| `clock_adjtime_query_ns` | `clock_adjtime` | 960 ns | 954 ns | 523 ns | 382 ns | **2.51x** |
| `sysfs_count_ns` | `sysfs` | 214 ns | 493 ns | 234 ns | 106 ns | **2.02x** |

### Extended Attributes & Inotify (`xattr_notify`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `setxattr_ns` | `setxattr` | 1,413 ns | 1,156 ns | 610 ns | 495 ns | **2.85x** |
| `lsetxattr_ns` | `lsetxattr` | 1,355 ns | 1,177 ns | 648 ns | 500 ns | **2.71x** |
| `fsetxattr_ns` | `fsetxattr` | 978 ns | 1,028 ns | 487 ns | 322 ns | **3.04x** |
| `getxattr_ns` | `getxattr` | 776 ns | 1,219 ns | 698 ns | 548 ns | **1.42x** |
| `lgetxattr_ns` | `lgetxattr` | 717 ns | 1,234 ns | 707 ns | 562 ns | **1.28x** |
| `fgetxattr_ns` | `fgetxattr` | 406 ns | 1,075 ns | 548 ns | 380 ns | **1.07x** |
| `listxattr_ns` | `listxattr` | 628 ns | 1,150 ns | 640 ns | 473 ns | **1.33x** |
| `llistxattr_ns` | `llistxattr` | 623 ns | 1,150 ns | 673 ns | 476 ns | **1.31x** |
| `flistxattr_ns` | `flistxattr` | 327 ns | 927 ns | 489 ns | 300 ns | **1.09x** |
| `set_removexattr_ns` | `setxattr,removexattr` | 2,181 ns | 3,073 ns | 2,143 ns | 1,664 ns | **1.31x** |
| `lset_lremovexattr_ns` | `lsetxattr,lremovexattr` | 2,214 ns | 3,172 ns | 2,055 ns | 1,887 ns | **1.17x** |
| `fset_fremovexattr_ns` | `fsetxattr,fremovexattr` | 1,505 ns | 2,811 ns | 1,633 ns | 1,448 ns | **1.04x** |
| `setxattrat_ns` | `setxattrat` | 1,242 ns | 1,330 ns | 708 ns | 645 ns | **1.93x** |
| `getxattrat_ns` | `getxattrat` | 676 ns | 1,405 ns | 780 ns | 690 ns | 0.98x |
| `listxattrat_ns` | `listxattrat` | 597 ns | 1,250 ns | 694 ns | 594 ns | **1.01x** |
| `set_removexattrat_ns` | `setxattrat,removexattrat` | 2,077 ns | 3,508 ns | 2,186 ns | 2,168 ns | 0.96x |
| `inotify_init1_close_ns` | `inotify_init1,close` | 1,114 ns | 2,204 ns | 1,320 ns | 1,137 ns | 0.98x |
| `inotify_init_close_ns` | `inotify_init,close` | 1,082 ns | 2,173 ns | 1,291 ns | 1,124 ns | 0.96x |
| `inotify_watch_add_rm_ns` | `inotify_add_watch,inotify_rm_watch` | 2,120 ns | 3,888 ns | 2,562 ns | 2,608 ns | 0.81x |

### SysV IPC (SHM/SEM/MSG) & POSIX Message Queues (`sysv_mq`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `shmget_shmctl_rmid_ns` | `shmget,shmctl` | 3,047 ns | 2,624 ns | 1,865 ns | 1,679 ns | **1.81x** |
| `shmat_shmdt_4k_ns` | `shmat,shmdt` | 2,786 ns | 3,788 ns | 2,688 ns | 2,286 ns | **1.22x** |
| `shmctl_stat_ns` | `shmctl` | 259 ns | 680 ns | 324 ns | 178 ns | **1.46x** |
| `semget_semctl_rmid_ns` | `semget,semctl` | 1,128 ns | 1,236 ns | 623 ns | 302 ns | **3.74x** |
| `semop_inc_dec_ns` | `semop` | 598 ns | 1,415 ns | 756 ns | 370 ns | **1.62x** |
| `semtimedop_inc_dec_ns` | `semtimedop` | 634 ns | 1,480 ns | 711 ns | 374 ns | **1.70x** |
| `semctl_getval_ns` | `semctl` | 262 ns | 533 ns | 286 ns | 127 ns | **2.06x** |
| `msgget_msgctl_rmid_ns` | `msgget,msgctl` | 1,069 ns | 1,222 ns | 619 ns | 300 ns | **3.56x** |
| `msgsnd_msgrcv_64b_ns` | `msgsnd,msgrcv` | 1,146 ns | 1,610 ns | 953 ns | 557 ns | **2.06x** |
| `msgctl_stat_ns` | `msgctl` | 258 ns | 632 ns | 347 ns | 173 ns | **1.49x** |
| `mq_open_unlink_ns` | `mq_open,close,mq_unlink` | 3,570 ns | 3,211 ns | 2,016 ns | 1,432 ns | **2.49x** |
| `mq_send_recv_64b_ns` | `mq_timedsend,mq_timedreceive` | 707 ns | 1,617 ns | 878 ns | 543 ns | **1.30x** |
| `mq_getsetattr_ns` | `mq_getsetattr` | 180 ns | 661 ns | 290 ns | 159 ns | **1.13x** |
| `mq_notify_clear_ns` | `mq_notify` | 344 ns | 1,218 ns | 575 ns | 278 ns | **1.24x** |

### Futex2, Cachestat, Mount/NS Introspection & Process Madvise (`modern_vfs_mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `futex_wake_empty_v2_ns` | `futex_wake` | 153 ns | 670 ns | 279 ns | 130 ns | **1.18x** |
| `futex_wait_eagain_v2_ns` | `futex_wait` | 210 ns | 760 ns | 290 ns | 138 ns | **1.52x** |
| `futex_waitv_eagain_ns` | `futex_waitv` | 284 ns | 779 ns | 314 ns | 173 ns | **1.64x** |
| `futex_requeue_empty_ns` | `futex_requeue` | 285 ns | 693 ns | 309 ns | 170 ns | **1.68x** |
| `cachestat_4k_ns` | `cachestat` | 214 ns | 756 ns | 337 ns | 203 ns | **1.05x** |
| `file_getattr_ns` | `file_getattr` | 471 ns | 967 ns | 516 ns | 407 ns | **1.16x** |
| `listmount_root_ns` | `listmount` | 453 ns | 725 ns | 387 ns | 268 ns | **1.69x** |
| `statmount_root_ns` | `statmount` | 448 ns | 948 ns | 515 ns | 375 ns | **1.19x** |
| `listns_ns` | `listns` | 2,064 ns | 785 ns | 469 ns | 315 ns | **6.55x** |
| `process_madvise_cold_ns` | `process_madvise` | 759 ns | 1,124 ns | 729 ns | 611 ns | **1.24x** |

### io_uring, Landlock, LSM, Mseal, Keyring, NUMA & Linux AIO (`sec_uring`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `io_uring_setup_close_ns` | `io_uring_setup,close` | 8,699 ns | 4,939 ns | 4,016 ns | 3,782 ns | **2.30x** |
| `io_uring_enter_noop_ns` | `io_uring_enter` | 148 ns | 544 ns | 264 ns | 131 ns | **1.13x** |
| `io_uring_register_probe_ns` | `io_uring_register` | 389 ns | 765 ns | 377 ns | 229 ns | **1.70x** |
| `landlock_version_ns` | `landlock_create_ruleset` | 124 ns | 452 ns | 252 ns | 104 ns | **1.19x** |
| `landlock_ruleset_add_close_ns` | `landlock_create_ruleset,landlock_add_rule,close` | 1,319 ns | 2,502 ns | 1,428 ns | 963 ns | **1.37x** |
| `lsm_list_modules_ns` | `lsm_list_modules` | 318 ns | 639 ns | 358 ns | 206 ns | **1.54x** |
| `lsm_get_self_attr_ns` | `lsm_get_self_attr` | 347 ns | 808 ns | 464 ns | 366 ns | 0.95x |
| `mseal_4k_ns` | `mseal` | 235 ns | 626 ns | 272 ns | 158 ns | **1.49x** |
| `get_mempolicy_ns` | `get_mempolicy` | 193 ns | 636 ns | 380 ns | 237 ns | 0.81x |
| `set_mempolicy_ns` | `set_mempolicy` | 179 ns | 542 ns | 264 ns | 127 ns | **1.41x** |
| `mbind_4k_ns` | `mbind` | 407 ns | 620 ns | 298 ns | 220 ns | **1.85x** |
| `move_pages_status_ns` | `move_pages` | 315 ns | 772 ns | 433 ns | 310 ns | **1.02x** |
| `migrate_pages_noop_ns` | `migrate_pages` | 9,215 ns | 985 ns | 500 ns | 397 ns | **23.21x** |
| `pkey_mprotect_4k_ns` | `pkey_mprotect` | 219 ns | 987 ns | 615 ns | 283 ns | 0.77x |
| `add_key_update_ns` | `add_key` | 712 ns | 989 ns | 639 ns | 724 ns | 0.98x |
| `request_key_ns` | `request_key` | 498 ns | 824 ns | 384 ns | 390 ns | **1.28x** |
| `keyctl_read_ns` | `keyctl` | 482 ns | 831 ns | 437 ns | 297 ns | **1.62x** |
| `io_setup_destroy_ns` | `io_setup,io_destroy` | 20,461,692 ns | 2,675 ns | 1,863 ns | 1,707 ns | **11986.93x** |
| `io_submit_getevents_4k_ns` | `io_submit,io_getevents` | 685 ns | 1,762 ns | 937 ns | 830 ns | 0.83x |
| `io_pgetevents_empty_ns` | `io_pgetevents` | 188 ns | 705 ns | 331 ns | 201 ns | 0.94x |
| `modify_ldt_read_ns` | `modify_ldt` | 122 ns | 441 ns | 239 ns | 106 ns | **1.15x** |

### Full-386 VFS, *at Ops, Legacy Multiplexing & Socket Control (`full_vfs_net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `ioctl_fioclex_ns` | `ioctl` | 149 ns | 518 ns | 298 ns | 137 ns | **1.09x** |
| `fdatasync_ns` | `fdatasync` | 115 ns | 531 ns | 285 ns | 172 ns | 0.67x |
| `truncate_4k_ns` | `truncate` | 873 ns | 874 ns | 514 ns | 540 ns | **1.62x** |
| `fchmod_ns` | `fchmod` | 298 ns | 1,210 ns | 588 ns | 513 ns | 0.58x |
| `chown_noop_ns` | `chown` | 717 ns | 2,247 ns | 858 ns | 881 ns | 0.81x |
| `fchown_noop_ns` | `fchown` | 394 ns | 2,028 ns | 710 ns | 741 ns | 0.53x |
| `lchown_noop_ns` | `lchown` | 771 ns | 2,153 ns | 806 ns | 996 ns | 0.77x |
| `sync_file_range_ns` | `sync_file_range` | 145 ns | 552 ns | 273 ns | 166 ns | 0.87x |
| `chdir_ns` | `chdir` | 455 ns | 855 ns | 475 ns | 481 ns | 0.95x |
| `fchdir_ns` | `fchdir` | 219 ns | 550 ns | 318 ns | 213 ns | **1.03x** |
| `symlink_unlink_ns` | `symlink` | 5,604 ns | 7,279 ns | 5,658 ns | 8,092 ns | 0.69x |
| `mknod_fifo_ns` | `mknod` | 5,333 ns | 8,378 ns | 5,292 ns | 5,736 ns | 0.93x |
| `ustat_ns` | `ustat` | 138 ns | 721 ns | 308 ns | 210 ns | 0.66x |
| `sync_ns` | `sync` | 365,414 ns | 10,336 ns | 15,547 ns | 16,138 ns | **22.64x** |
| `mkdirat_unlinkat_dir_ns` | `mkdirat` | 8,256 ns | 7,230 ns | 5,456 ns | 5,341 ns | **1.55x** |
| `mknodat_fifo_ns` | `mknodat` | 6,271 ns | 8,408 ns | 5,403 ns | 5,320 ns | **1.18x** |
| `fchownat_noop_ns` | `fchownat` | 912 ns | 2,186 ns | 831 ns | 702 ns | **1.30x** |
| `unlinkat_create_ns` | `unlinkat` | 7,764 ns | 5,639 ns | 4,040 ns | 3,541 ns | **2.19x** |
| `renameat_swap_ns` | `renameat` | 4,945 ns | 6,833 ns | 5,126 ns | 4,858 ns | **1.02x** |
| `renameat2_swap_ns` | `renameat2` | 4,834 ns | 6,735 ns | 5,097 ns | 4,802 ns | **1.01x** |
| `linkat_unlink_ns` | `linkat` | 2,902 ns | 4,475 ns | 3,027 ns | 2,715 ns | **1.07x** |
| `symlinkat_unlink_ns` | `symlinkat` | 5,355 ns | 7,931 ns | 6,239 ns | 5,925 ns | 0.90x |
| `readlinkat_ns` | `readlinkat` | 509 ns | 1,118 ns | 690 ns | 533 ns | 0.95x |
| `fchmodat_ns` | `fchmodat` | 691 ns | 2,089 ns | 835 ns | 701 ns | 0.99x |
| `fchmodat2_ns` | `fchmodat2` | 760 ns | 2,169 ns | 829 ns | 700 ns | **1.09x** |
| `faccessat_ns` | `faccessat` | 691 ns | 1,198 ns | 705 ns | 536 ns | **1.29x** |
| `file_setattr_validate_ns` | `file_setattr` | 159 ns | 509 ns | 272 ns | 113 ns | **1.41x** |
| `epoll_create_close_ns` | `epoll_create` | 1,144 ns | 3,269 ns | 1,733 ns | 1,367 ns | 0.84x |
| `epoll_create1_close_ns` | `epoll_create1` | 1,192 ns | 3,496 ns | 1,684 ns | 1,337 ns | 0.89x |
| `epoll_pwait_empty_ns` | `epoll_pwait` | 150 ns | 611 ns | 311 ns | 153 ns | 0.98x |
| `signalfd_create_close_ns` | `signalfd` | 897 ns | 3,487 ns | 1,656 ns | 1,311 ns | 0.68x |
| `timerfd_create_close_ns` | `timerfd_create` | 1,023 ns | 3,406 ns | 1,664 ns | 1,338 ns | 0.76x |
| `eventfd_create_close_ns` | `eventfd` | 1,063 ns | 3,356 ns | 1,623 ns | 1,283 ns | 0.83x |
| `sendmsg_recvmsg_unix_64b_ns` | `sendmsg,recvmsg` | 1,295 ns | 1,749 ns | 942 ns | 527 ns | **2.46x** |
| `getpeername_unix_ns` | `getpeername` | 258 ns | 788 ns | 431 ns | 274 ns | 0.94x |
| `shutdown_unix_ns` | `shutdown` | 6,345 ns | 8,387 ns | 5,058 ns | 4,465 ns | **1.42x** |
| `accept4_unix_ns` | `accept4` | 7,393 ns | 11,724 ns | 6,561 ns | 5,585 ns | **1.32x** |

### Full-386 Process, Credentials, Signals, Timers, Exec & Seccomp (`full_proc_sig`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `msync_4k_ns` | `msync` | 159 ns | 574 ns | 289 ns | 133 ns | **1.20x** |
| `mlockall_validate_ns` | `mlockall` | 149 ns | 475 ns | 265 ns | 95 ns | **1.57x** |
| `munlockall_ns` | `munlockall` | 343 ns | 584 ns | 319 ns | 138 ns | **2.49x** |
| `set_mempolicy_home_node_ns` | `set_mempolicy_home_node` | 200 ns | 1,093 ns | 811 ns | 525 ns | 0.38x |
| `getitimer_ns` | `getitimer` | 205 ns | 638 ns | 376 ns | 158 ns | **1.30x** |
| `alarm_zero_ns` | `alarm` | 238 ns | 772 ns | 475 ns | 241 ns | 0.99x |
| `setitimer_zero_ns` | `setitimer` | 160 ns | 652 ns | 389 ns | 171 ns | 0.94x |
| `arch_prctl_get_fs_ns` | `arch_prctl` | 142 ns | 623 ns | 338 ns | 149 ns | 0.95x |
| `set_tid_address_ns` | `set_tid_address` | 121 ns | 549 ns | 305 ns | 126 ns | 0.96x |
| `get_robust_list_ns` | `get_robust_list` | 202 ns | 678 ns | 422 ns | 229 ns | 0.88x |
| `set_robust_list_ns` | `set_robust_list` | 110 ns | 562 ns | 302 ns | 130 ns | 0.85x |
| `sched_setaffinity_ns` | `sched_setaffinity` | 404 ns | 616 ns | 321 ns | 149 ns | **2.71x** |
| `setpriority_self_ns` | `setpriority` | 147 ns | 1,692 ns | 658 ns | 470 ns | 0.31x |
| `setrlimit_nofile_ns` | `setrlimit` | 171 ns | 1,936 ns | 822 ns | 633 ns | 0.27x |
| `setuid_self_ns` | `setuid` | 392 ns | 1,714 ns | 655 ns | 481 ns | 0.81x |
| `setgid_self_ns` | `setgid` | 430 ns | 1,501 ns | 578 ns | 404 ns | **1.06x** |
| `setreuid_self_ns` | `setreuid` | 809 ns | 1,512 ns | 571 ns | 396 ns | **2.04x** |
| `setregid_self_ns` | `setregid` | 379 ns | 1,498 ns | 579 ns | 419 ns | 0.90x |
| `setresuid_self_ns` | `setresuid` | 135 ns | 1,497 ns | 579 ns | 416 ns | 0.32x |
| `setresgid_self_ns` | `setresgid` | 132 ns | 1,496 ns | 593 ns | 416 ns | 0.32x |
| `setfsuid_query_ns` | `setfsuid` | 131 ns | 1,669 ns | 618 ns | 460 ns | 0.28x |
| `setfsgid_query_ns` | `setfsgid` | 131 ns | 1,814 ns | 720 ns | 522 ns | 0.25x |
| `setpgid_self_ns` | `setpgid` | 192 ns | 1,673 ns | 682 ns | 520 ns | 0.37x |
| `setsid_probe_ns` | `setsid` | 141 ns | 1,508 ns | 615 ns | 416 ns | 0.34x |
| `setgroups_empty_ns` | `setgroups` | 127 ns | 1,582 ns | 732 ns | 574 ns | 0.22x |
| `capset_self_ns` | `capset` | 453 ns | 1,761 ns | 838 ns | 628 ns | 0.72x |
| `tkill_0_ns` | `tkill` | 191 ns | 1,816 ns | 678 ns | 501 ns | 0.38x |
| `tgkill_0_ns` | `tgkill` | 197 ns | 1,840 ns | 656 ns | 478 ns | 0.41x |
| `rt_sigqueueinfo_0_ns` | `rt_sigqueueinfo` | 215 ns | 1,896 ns | 671 ns | 502 ns | 0.43x |
| `rt_tgsigqueueinfo_0_ns` | `rt_tgsigqueueinfo` | 208 ns | 1,883 ns | 648 ns | 487 ns | 0.43x |
| `rt_sigtimedwait_poll_ns` | `rt_sigtimedwait` | 183 ns | 637 ns | 344 ns | 165 ns | **1.11x** |
| `rt_sigsuspend_rtt_ns` | `rt_sigsuspend` | 1,473 ns | 5,078 ns | 2,834 ns | 2,247 ns | 0.66x |
| `pause_signal_wake_ns` | `pause` | 5,108 ns | 9,142 ns | 6,886 ns | 7,250 ns | 0.70x |
| `timer_create_delete_ns` | `timer_create,timer_delete` | 609 ns | 1,475 ns | 923 ns | 512 ns | **1.19x** |
| `timer_settime_disarm_ns` | `timer_settime` | 194 ns | 694 ns | 374 ns | 171 ns | **1.13x** |
| `timer_gettime_ns` | `timer_gettime` | 191 ns | 649 ns | 339 ns | 150 ns | **1.27x** |
| `timer_getoverrun_ns` | `timer_getoverrun` | 134 ns | 523 ns | 322 ns | 123 ns | **1.09x** |
| `waitid_nochild_ns` | `waitid` | 217 ns | 558 ns | 373 ns | 167 ns | **1.30x** |
| `clone3_exit_wait4_ns` | `clone3` | 72,143 ns | 54,370 ns | 69,994 ns | 63,082 ns | **1.14x** |
| `execve_noop_ns` | `execve` | 138,616 ns | 239,657 ns | 245,697 ns | 225,052 ns | 0.62x |
| `execveat_noop_ns` | `execveat` | 135,791 ns | 235,864 ns | 218,682 ns | 232,928 ns | 0.58x |
| `seccomp_validate_ns` | `seccomp` | 106 ns | 593 ns | 314 ns | 183 ns | 0.58x |
| `rseq_validate_ns` | `rseq` | 100 ns | 477 ns | 262 ns | 100 ns | **1.00x** |
| `rseq_slice_yield_ns` | `rseq_slice_yield` | 103 ns | 483 ns | 272 ns | 99 ns | **1.04x** |

### Full-386 Admin, Mount/Namespace APIs & Privileged Gates (`full_admin_ns`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `ptrace_invalid_pid_ns` | `ptrace` | 103 ns | 618 ns | 329 ns | 159 ns | 0.65x |
| `syslog_size_buf_ns` | `syslog` | 107 ns | 512 ns | 288 ns | 115 ns | 0.93x |
| `vhangup_gate_ns` | `vhangup` | 100 ns | 558 ns | 305 ns | 122 ns | 0.82x |
| `pivot_root_gate_ns` | `pivot_root` | 177 ns | 701 ns | 444 ns | 235 ns | 0.75x |
| `chroot_gate_ns` | `chroot` | 171 ns | 927 ns | 440 ns | 260 ns | 0.66x |
| `fchroot_gate_ns` | `fchroot` | 102 ns | 499 ns | 326 ns | 121 ns | 0.84x |
| `acct_gate_ns` | `acct` | 104 ns | 665 ns | 364 ns | 179 ns | 0.58x |
| `settimeofday_validate_ns` | `settimeofday` | 128 ns | 634 ns | 366 ns | 174 ns | 0.74x |
| `clock_settime_validate_ns` | `clock_settime` | 121 ns | 640 ns | 379 ns | 181 ns | 0.67x |
| `mount_gate_ns` | `mount` | 994 ns | 1,002 ns | 399 ns | 207 ns | **4.80x** |
| `umount2_gate_ns` | `umount2` | 240 ns | 2,139 ns | 864 ns | 659 ns | 0.36x |
| `swapon_gate_ns` | `swapon` | 102 ns | 2,056 ns | 1,495 ns | 1,413 ns | 0.07x |
| `swapoff_gate_ns` | `swapoff` | 101 ns | 2,000 ns | 1,329 ns | 1,212 ns | 0.08x |
| `reboot_gate_ns` | `reboot` | 109 ns | 1,522 ns | 317 ns | 303 ns | 0.36x |
| `sethostname_validate_ns` | `sethostname` | 103 ns | 1,653 ns | 304 ns | 513 ns | 0.20x |
| `setdomainname_validate_ns` | `setdomainname` | 103 ns | 1,788 ns | 355 ns | 468 ns | 0.22x |
| `iopl_validate_ns` | `iopl` | 98 ns | 475 ns | 282 ns | 100 ns | 0.98x |
| `ioperm_validate_ns` | `ioperm` | 95 ns | 488 ns | 258 ns | 101 ns | 0.94x |
| `init_module_gate_ns` | `init_module` | 104 ns | 1,786 ns | 328 ns | 472 ns | 0.22x |
| `finit_module_gate_ns` | `finit_module` | 103 ns | 1,793 ns | 378 ns | 468 ns | 0.22x |
| `delete_module_gate_ns` | `delete_module` | 105 ns | 1,862 ns | 395 ns | 487 ns | 0.22x |
| `quotactl_gate_ns` | `quotactl` | 102 ns | 600 ns | 333 ns | 115 ns | 0.89x |
| `quotactl_fd_gate_ns` | `quotactl_fd` | 103 ns | 475 ns | 308 ns | 100 ns | **1.03x** |
| `kexec_load_gate_ns` | `kexec_load` | 106 ns | 500 ns | 323 ns | 114 ns | 0.93x |
| `kexec_file_load_gate_ns` | `kexec_file_load` | 106 ns | 450 ns | 313 ns | 104 ns | **1.02x** |
| `unshare_noop_ns` | `unshare` | 107 ns | 1,566 ns | 386 ns | 422 ns | 0.25x |
| `setns_validate_ns` | `setns` | 102 ns | 1,739 ns | 388 ns | 455 ns | 0.22x |
| `open_tree_validate_ns` | `open_tree` | 208 ns | 711 ns | 456 ns | 208 ns | **1.00x** |
| `open_tree_attr_validate_ns` | `open_tree_attr` | 206 ns | 681 ns | 423 ns | 215 ns | 0.96x |
| `move_mount_validate_ns` | `move_mount` | 113 ns | 584 ns | 355 ns | 151 ns | 0.75x |
| `fsopen_validate_ns` | `fsopen` | 104 ns | 587 ns | 369 ns | 158 ns | 0.66x |
| `fsconfig_validate_ns` | `fsconfig` | 101 ns | 475 ns | 309 ns | 115 ns | 0.88x |
| `fsmount_validate_ns` | `fsmount` | 109 ns | 457 ns | 311 ns | 116 ns | 0.94x |
| `fspick_validate_ns` | `fspick` | 105 ns | 582 ns | 378 ns | 167 ns | 0.63x |
| `mount_setattr_validate_ns` | `mount_setattr` | 104 ns | 456 ns | 301 ns | 120 ns | 0.87x |
| `name_to_handle_at_validate_ns` | `name_to_handle_at` | 176 ns | 523 ns | 332 ns | 137 ns | **1.28x** |
| `open_by_handle_at_gate_ns` | `open_by_handle_at` | 599 ns | 612 ns | 438 ns | 238 ns | **2.52x** |

### Full-386 Modern/Legacy ABI, BPF, Tracing & Compatibility Stubs (`full_compat_abi`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `io_cancel_validate_ns` | `io_cancel` | 147 ns | 744 ns | 435 ns | 231 ns | 0.64x |
| `perf_event_open_validate_ns` | `perf_event_open` | 95 ns | 451 ns | 316 ns | 158 ns | 0.60x |
| `fanotify_init_validate_ns` | `fanotify_init` | 91 ns | 456 ns | 311 ns | 166 ns | 0.55x |
| `fanotify_mark_validate_ns` | `fanotify_mark` | 89 ns | 469 ns | 327 ns | 164 ns | 0.54x |
| `bpf_validate_ns` | `bpf` | 130 ns | 1,797 ns | 408 ns | 771 ns | 0.17x |
| `userfaultfd_validate_ns` | `userfaultfd` | 89 ns | 503 ns | 308 ns | 125 ns | 0.71x |
| `landlock_restrict_self_validate_ns` | `landlock_restrict_self` | 92 ns | 496 ns | 307 ns | 130 ns | 0.71x |
| `lsm_set_self_attr_validate_ns` | `lsm_set_self_attr` | 98 ns | 497 ns | 325 ns | 120 ns | 0.82x |
| `memfd_secret_validate_ns` | `memfd_secret` | 90 ns | 500 ns | 313 ns | 120 ns | 0.75x |
| `process_mrelease_validate_ns` | `process_mrelease` | 93 ns | 484 ns | 323 ns | 120 ns | 0.78x |
| `map_shadow_stack_validate_ns` | `map_shadow_stack` | 90 ns | 490 ns | 319 ns | 122 ns | 0.74x |
| `pkey_alloc_validate_ns` | `pkey_alloc` | 89 ns | 455 ns | 323 ns | 121 ns | 0.74x |
| `pkey_free_validate_ns` | `pkey_free` | 106 ns | 487 ns | 317 ns | 118 ns | 0.90x |
| `remap_file_pages_validate_ns` | `remap_file_pages` | 94 ns | 490 ns | 316 ns | 117 ns | 0.80x |
| `restart_syscall_ns` | `restart_syscall` | 91 ns | 547 ns | 317 ns | 111 ns | 0.82x |
| `uselib_stub_ns` | `uselib` | 92 ns | 599 ns | 330 ns | 111 ns | 0.83x |
| `sysctl_stub_ns` | `_sysctl` | 93 ns | 609 ns | 315 ns | 111 ns | 0.84x |
| `create_module_stub_ns` | `create_module` | 92 ns | 575 ns | 303 ns | 111 ns | 0.83x |
| `get_kernel_syms_stub_ns` | `get_kernel_syms` | 96 ns | 547 ns | 297 ns | 111 ns | 0.86x |
| `query_module_stub_ns` | `query_module` | 96 ns | 560 ns | 305 ns | 114 ns | 0.84x |
| `nfsservctl_stub_ns` | `nfsservctl` | 96 ns | 545 ns | 312 ns | 114 ns | 0.84x |
| `getpmsg_stub_ns` | `getpmsg` | 97 ns | 503 ns | 294 ns | 112 ns | 0.87x |
| `putpmsg_stub_ns` | `putpmsg` | 97 ns | 485 ns | 299 ns | 111 ns | 0.87x |
| `afs_syscall_stub_ns` | `afs_syscall` | 95 ns | 444 ns | 298 ns | 113 ns | 0.84x |
| `tuxcall_stub_ns` | `tuxcall` | 100 ns | 438 ns | 302 ns | 111 ns | 0.90x |
| `security_stub_ns` | `security` | 117 ns | 423 ns | 291 ns | 115 ns | **1.02x** |
| `set_thread_area_stub_ns` | `set_thread_area` | 99 ns | 440 ns | 300 ns | 112 ns | 0.88x |
| `get_thread_area_stub_ns` | `get_thread_area` | 99 ns | 432 ns | 321 ns | 111 ns | 0.89x |
| `lookup_dcookie_stub_ns` | `lookup_dcookie` | 99 ns | 453 ns | 312 ns | 118 ns | 0.84x |
| `epoll_ctl_old_stub_ns` | `epoll_ctl_old` | 99 ns | 453 ns | 315 ns | 117 ns | 0.85x |
| `epoll_wait_old_stub_ns` | `epoll_wait_old` | 101 ns | 470 ns | 293 ns | 117 ns | 0.86x |
| `vserver_stub_ns` | `vserver` | 100 ns | 468 ns | 294 ns | 119 ns | 0.84x |
| `uprobe_stub_ns` | `uprobe` | 117 ns | 444 ns | 313 ns | 118 ns | 0.99x |
| `uretprobe_child_ns` | `uretprobe` | 71,822 ns | 73,342 ns | 87,999 ns | 91,457 ns | 0.79x |

## Complete Per-Syscall Comparison (All 386 Linux x86-64 Syscalls)

| # | Syscall | Suite | Benchmark | Host Linux | Nilix `kvm_4vcpu_host` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu` | Host-CPU Ratio | HW Ratio |
|---:|---|---|---|---:|---:|---:|---:|---:|---:|
| 0 | `read` | `vfs_io` | `read_4k_ramfs_ns` | 389 ns | 412 ns | 738 ns | 1,439 ns | 0.94x | 0.53x |
| 1 | `write` | `vfs_io` | `write_4k_ramfs_ns` | 393 ns | 432 ns | 804 ns | 1,520 ns | 0.91x | 0.49x |
| 2 | `open` | `vfs_meta` | `open_read_close_ops_sec` | 795,460 ops/s | 365,147 ops/s | 371,962 ops/s | 233,156 ops/s | 0.46x | 0.47x |
| 3 | `close` | `io_ext` | `creat_unlink_ns` | 6,774 ns | 3,694 ns | 4,047 ns | 6,338 ns | **1.83x** | **1.67x** |
| 4 | `stat` | `vfs_meta` | `stat_ns` | 527 ns | 884 ns | 840 ns | 1,551 ns | 0.60x | 0.63x |
| 5 | `fstat` | `vfs_meta` | `fstat_ns` | 210 ns | 249 ns | 359 ns | 805 ns | 0.84x | 0.58x |
| 6 | `lstat` | `vfs_meta` | `lstat_ns` | 865 ns | 749 ns | 853 ns | 1,503 ns | **1.15x** | **1.01x** |
| 7 | `poll` | `ipc` | `poll_pipe_ready_ns` | 209 ns | 181 ns | 341 ns | 687 ns | **1.15x** | 0.61x |
| 8 | `lseek` | `vfs_io` | `lseek_ns` | 115 ns | 118 ns | 274 ns | 615 ns | 0.97x | 0.42x |
| 9 | `mmap` | `mm` | `mmap_munmap_4k_ns` | 1,564 ns | 982 ns | 1,336 ns | 2,221 ns | **1.59x** | **1.17x** |
| 10 | `mprotect` | `mm` | `mprotect_toggle_4k_ns` | 1,587 ns | 1,289 ns | 2,025 ns | 2,438 ns | **1.23x** | 0.78x |
| 11 | `munmap` | `mm` | `mmap_munmap_4k_ns` | 1,564 ns | 982 ns | 1,336 ns | 2,221 ns | **1.59x** | **1.17x** |
| 12 | `brk` | `mm` | `brk_noop_ns` | 128 ns | 102 ns | 262 ns | 448 ns | **1.25x** | 0.49x |
| 13 | `rt_sigaction` | `signal` | `rt_sigaction_query_ns` | 165 ns | 152 ns | 369 ns | 630 ns | **1.09x** | 0.45x |
| 14 | `rt_sigprocmask` | `signal` | `rt_sigprocmask_noop_ns` | 128 ns | 133 ns | 326 ns | 588 ns | 0.96x | 0.39x |
| 15 | `rt_sigreturn` | `signal` | `kill_sigusr1_rtt_ns` | 1,261 ns | 928 ns | 1,521 ns | 2,047 ns | **1.36x** | 0.83x |
| 16 | `ioctl` | `full_vfs_net` | `ioctl_fioclex_ns` | 149 ns | 137 ns | 298 ns | 518 ns | **1.09x** | 0.50x |
| 17 | `pread64` | `vfs_io` | `pread64_4k_ns` | 275 ns | 274 ns | 451 ns | 836 ns | **1.00x** | 0.61x |
| 18 | `pwrite64` | `vfs_io` | `pwrite64_4k_ns` | 341 ns | 305 ns | 485 ns | 916 ns | **1.12x** | 0.70x |
| 19 | `readv` | `vfs_io` | `readv_4k_ns` | 500 ns | 458 ns | 766 ns | 1,547 ns | **1.09x** | 0.65x |
| 20 | `writev` | `vfs_io` | `writev_4k_ns` | 518 ns | 451 ns | 798 ns | 1,509 ns | **1.15x** | 0.65x |
| 21 | `access` | `vfs_meta` | `access_ns` | 847 ns | 613 ns | 748 ns | 1,345 ns | **1.38x** | **1.13x** |
| 22 | `pipe` | `ipc` | `pipe_create_close_ns` | 2,063 ns | 1,834 ns | 2,286 ns | 5,794 ns | **1.12x** | 0.90x |
| 23 | `select` | `ipc` | `select_pipe_ready_ns` | 278 ns | 237 ns | 402 ns | 695 ns | **1.17x** | 0.69x |
| 24 | `sched_yield` | `proc` | `sched_yield_ns` | 186 ns | 121 ns | 273 ns | 637 ns | **1.54x** | 0.68x |
| 25 | `mremap` | `mm` | `mremap_4k_8k_ns` | 3,212 ns | 2,163 ns | 2,779 ns | 4,857 ns | **1.48x** | **1.16x** |
| 26 | `msync` | `full_proc_sig` | `msync_4k_ns` | 159 ns | 133 ns | 289 ns | 574 ns | **1.20x** | 0.55x |
| 27 | `mincore` | `sched_ext` | `mincore_4k_ns` | 402 ns | 291 ns | 465 ns | 956 ns | **1.38x** | 0.86x |
| 28 | `madvise` | `mm` | `madvise_dontneed_4k_ns` | 1,564 ns | 2,151 ns | 2,633 ns | 3,314 ns | 0.73x | 0.59x |
| 29 | `shmget` | `sysv_mq` | `shmget_shmctl_rmid_ns` | 3,047 ns | 1,679 ns | 1,865 ns | 2,624 ns | **1.81x** | **1.63x** |
| 30 | `shmat` | `sysv_mq` | `shmat_shmdt_4k_ns` | 2,786 ns | 2,286 ns | 2,688 ns | 3,788 ns | **1.22x** | **1.04x** |
| 31 | `shmctl` | `sysv_mq` | `shmctl_stat_ns` | 259 ns | 178 ns | 324 ns | 680 ns | **1.46x** | 0.80x |
| 32 | `dup` | `vfs_meta` | `dup_close_ns` | 340 ns | 288 ns | 670 ns | 1,248 ns | **1.18x** | 0.51x |
| 33 | `dup2` | `vfs_meta` | `dup2_close_ns` | 332 ns | 292 ns | 652 ns | 1,266 ns | **1.14x** | 0.51x |
| 34 | `pause` | `full_proc_sig` | `pause_signal_wake_ns` | 5,108 ns | 7,250 ns | 6,886 ns | 9,142 ns | 0.70x | 0.74x |
| 35 | `nanosleep` | `time` | `nanosleep_0_ns` | 245 ns | 508 ns | 478 ns | 891 ns | 0.48x | 0.51x |
| 36 | `getitimer` | `full_proc_sig` | `getitimer_ns` | 205 ns | 158 ns | 376 ns | 638 ns | **1.30x** | 0.55x |
| 37 | `alarm` | `full_proc_sig` | `alarm_zero_ns` | 238 ns | 241 ns | 475 ns | 772 ns | 0.99x | 0.50x |
| 38 | `setitimer` | `full_proc_sig` | `setitimer_zero_ns` | 160 ns | 171 ns | 389 ns | 652 ns | 0.94x | 0.41x |
| 39 | `getpid` | `proc` | `getpid_ns` | 105 ns | 89 ns | 332 ns | 490 ns | **1.18x** | 0.32x |
| 40 | `sendfile` | `io_ext` | `sendfile_4k_ns` | 719 ns | 473 ns | 866 ns | 1,544 ns | **1.52x** | 0.83x |
| 41 | `socket` | `net` | `socket_close_inet_ns` | 3,453 ns | 2,756 ns | 3,149 ns | 4,106 ns | **1.25x** | **1.10x** |
| 42 | `connect` | `net` | `tcp_loopback_64k_mbps` | 28,922 Mbps | 38,191 Mbps | 43,007 Mbps | 40,325 Mbps | **1.32x** | **1.49x** |
| 43 | `accept` | `net` | `tcp_loopback_64k_mbps` | 28,922 Mbps | 38,191 Mbps | 43,007 Mbps | 40,325 Mbps | **1.32x** | **1.49x** |
| 44 | `sendto` | `net` | `udp_loopback_1k_rtt_ns` | 3,483 ns | 1,482 ns | 1,906 ns | 3,020 ns | **2.35x** | **1.83x** |
| 45 | `recvfrom` | `net` | `udp_loopback_1k_rtt_ns` | 3,483 ns | 1,482 ns | 1,906 ns | 3,020 ns | **2.35x** | **1.83x** |
| 46 | `sendmsg` | `full_vfs_net` | `sendmsg_recvmsg_unix_64b_ns` | 1,295 ns | 527 ns | 942 ns | 1,749 ns | **2.46x** | **1.37x** |
| 47 | `recvmsg` | `full_vfs_net` | `sendmsg_recvmsg_unix_64b_ns` | 1,295 ns | 527 ns | 942 ns | 1,749 ns | **2.46x** | **1.37x** |
| 48 | `shutdown` | `full_vfs_net` | `shutdown_unix_ns` | 6,345 ns | 4,465 ns | 5,058 ns | 8,387 ns | **1.42x** | **1.25x** |
| 49 | `bind` | `net` | `tcp_loopback_64k_mbps` | 28,922 Mbps | 38,191 Mbps | 43,007 Mbps | 40,325 Mbps | **1.32x** | **1.49x** |
| 50 | `listen` | `net` | `tcp_loopback_64k_mbps` | 28,922 Mbps | 38,191 Mbps | 43,007 Mbps | 40,325 Mbps | **1.32x** | **1.49x** |
| 51 | `getsockname` | `net` | `getsockname_ns` | 254 ns | 216 ns | 399 ns | 751 ns | **1.18x** | 0.64x |
| 52 | `getpeername` | `full_vfs_net` | `getpeername_unix_ns` | 258 ns | 274 ns | 431 ns | 788 ns | 0.94x | 0.60x |
| 53 | `socketpair` | `net` | `socketpair_unix_close_ns` | 6,352 ns | 4,317 ns | 4,116 ns | 5,804 ns | **1.47x** | **1.54x** |
| 54 | `setsockopt` | `net` | `setsockopt_getsockopt_ns` | 539 ns | 768 ns | 1,067 ns | 1,822 ns | 0.70x | 0.51x |
| 55 | `getsockopt` | `net` | `setsockopt_getsockopt_ns` | 539 ns | 768 ns | 1,067 ns | 1,822 ns | 0.70x | 0.51x |
| 56 | `clone` | `proc` | `clone_thread_join_ns` | 24,674 ns | 41,724 ns | 36,791 ns | 42,758 ns | 0.59x | 0.67x |
| 57 | `fork` | `proc` | `fork_exit_wait4_ns` | 65,829 ns | 101,042 ns | 97,148 ns | 100,541 ns | 0.65x | 0.68x |
| 58 | `vfork` | `sched_ext` | `vfork_exit_wait4_ns` | 33,729 ns | 32,240 ns | 26,792 ns | 25,263 ns | **1.05x** | **1.26x** |
| 59 | `execve` | `full_proc_sig` | `execve_noop_ns` | 138,616 ns | 225,052 ns | 245,697 ns | 239,657 ns | 0.62x | 0.56x |
| 60 | `exit` | `proc` | `clone_thread_join_ns` | 24,674 ns | 41,724 ns | 36,791 ns | 42,758 ns | 0.59x | 0.67x |
| 61 | `wait4` | `proc` | `fork_exit_wait4_ns` | 65,829 ns | 101,042 ns | 97,148 ns | 100,541 ns | 0.65x | 0.68x |
| 62 | `kill` | `signal` | `kill_sigusr1_rtt_ns` | 1,261 ns | 928 ns | 1,521 ns | 2,047 ns | **1.36x** | 0.83x |
| 63 | `uname` | `proc` | `uname_ns` | 163 ns | 146 ns | 321 ns | 657 ns | **1.12x** | 0.51x |
| 64 | `semget` | `sysv_mq` | `semget_semctl_rmid_ns` | 1,128 ns | 302 ns | 623 ns | 1,236 ns | **3.74x** | **1.81x** |
| 65 | `semop` | `sysv_mq` | `semop_inc_dec_ns` | 598 ns | 370 ns | 756 ns | 1,415 ns | **1.62x** | 0.79x |
| 66 | `semctl` | `sysv_mq` | `semctl_getval_ns` | 262 ns | 127 ns | 286 ns | 533 ns | **2.06x** | 0.92x |
| 67 | `shmdt` | `sysv_mq` | `shmat_shmdt_4k_ns` | 2,786 ns | 2,286 ns | 2,688 ns | 3,788 ns | **1.22x** | **1.04x** |
| 68 | `msgget` | `sysv_mq` | `msgget_msgctl_rmid_ns` | 1,069 ns | 300 ns | 619 ns | 1,222 ns | **3.56x** | **1.73x** |
| 69 | `msgsnd` | `sysv_mq` | `msgsnd_msgrcv_64b_ns` | 1,146 ns | 557 ns | 953 ns | 1,610 ns | **2.06x** | **1.20x** |
| 70 | `msgrcv` | `sysv_mq` | `msgsnd_msgrcv_64b_ns` | 1,146 ns | 557 ns | 953 ns | 1,610 ns | **2.06x** | **1.20x** |
| 71 | `msgctl` | `sysv_mq` | `msgctl_stat_ns` | 258 ns | 173 ns | 347 ns | 632 ns | **1.49x** | 0.74x |
| 72 | `fcntl` | `vfs_meta` | `fcntl_getfd_ns` | 160 ns | 109 ns | 277 ns | 486 ns | **1.47x** | 0.58x |
| 73 | `flock` | `io_ext` | `flock_cycle_ns` | 472 ns | 347 ns | 640 ns | 1,400 ns | **1.36x** | 0.74x |
| 74 | `fsync` | `vfs_io` | `fsync_ramfs_ns` | 114 ns | 116 ns | 279 ns | 526 ns | 0.98x | 0.41x |
| 75 | `fdatasync` | `full_vfs_net` | `fdatasync_ns` | 115 ns | 172 ns | 285 ns | 531 ns | 0.67x | 0.40x |
| 76 | `truncate` | `full_vfs_net` | `truncate_4k_ns` | 873 ns | 540 ns | 514 ns | 874 ns | **1.62x** | **1.70x** |
| 77 | `ftruncate` | `vfs_io` | `ftruncate_4k_ns` | 342 ns | 159 ns | 356 ns | 667 ns | **2.15x** | 0.96x |
| 78 | `getdents` | `io_ext` | `getdents_ns` | 927 ns | 786 ns | 1,043 ns | 1,814 ns | **1.18x** | 0.89x |
| 79 | `getcwd` | `vfs_meta` | `getcwd_ns` | 419 ns | 334 ns | 494 ns | 917 ns | **1.25x** | 0.85x |
| 80 | `chdir` | `full_vfs_net` | `chdir_ns` | 455 ns | 481 ns | 475 ns | 855 ns | 0.95x | 0.96x |
| 81 | `fchdir` | `full_vfs_net` | `fchdir_ns` | 219 ns | 213 ns | 318 ns | 550 ns | **1.03x** | 0.69x |
| 82 | `rename` | `vfs_meta` | `rename_pair_ns` | 4,054 ns | 4,776 ns | 5,230 ns | 6,889 ns | 0.85x | 0.78x |
| 83 | `mkdir` | `vfs_meta` | `mkdir_rmdir_ns` | 5,101 ns | 5,032 ns | 5,427 ns | 7,419 ns | **1.01x** | 0.94x |
| 84 | `rmdir` | `vfs_meta` | `mkdir_rmdir_ns` | 5,101 ns | 5,032 ns | 5,427 ns | 7,419 ns | **1.01x** | 0.94x |
| 85 | `creat` | `io_ext` | `creat_unlink_ns` | 6,774 ns | 3,694 ns | 4,047 ns | 6,338 ns | **1.83x** | **1.67x** |
| 86 | `link` | `vfs_meta` | `link_unlink_ns` | 2,501 ns | 2,956 ns | 3,340 ns | 4,729 ns | 0.85x | 0.75x |
| 87 | `unlink` | `io_ext` | `creat_unlink_ns` | 6,774 ns | 3,694 ns | 4,047 ns | 6,338 ns | **1.83x** | **1.67x** |
| 88 | `symlink` | `full_vfs_net` | `symlink_unlink_ns` | 5,604 ns | 8,092 ns | 5,658 ns | 7,279 ns | 0.69x | 0.99x |
| 89 | `readlink` | `vfs_meta` | `readlink_ns` | 1,126 ns | 503 ns | 688 ns | 1,129 ns | **2.24x** | **1.64x** |
| 90 | `chmod` | `vfs_meta` | `chmod_ns` | 614 ns | 384 ns | 591 ns | 979 ns | **1.60x** | **1.04x** |
| 91 | `fchmod` | `full_vfs_net` | `fchmod_ns` | 298 ns | 513 ns | 588 ns | 1,210 ns | 0.58x | 0.51x |
| 92 | `chown` | `full_vfs_net` | `chown_noop_ns` | 717 ns | 881 ns | 858 ns | 2,247 ns | 0.81x | 0.84x |
| 93 | `fchown` | `full_vfs_net` | `fchown_noop_ns` | 394 ns | 741 ns | 710 ns | 2,028 ns | 0.53x | 0.55x |
| 94 | `lchown` | `full_vfs_net` | `lchown_noop_ns` | 771 ns | 996 ns | 806 ns | 2,153 ns | 0.77x | 0.96x |
| 95 | `umask` | `proc` | `umask_ns` | 98 ns | 111 ns | 256 ns | 551 ns | 0.88x | 0.38x |
| 96 | `gettimeofday` | `time` | `gettimeofday_raw_ns` | 141 ns | 189 ns | 305 ns | 546 ns | 0.75x | 0.46x |
| 97 | `getrlimit` | `proc` | `getrlimit_ns` | 126 ns | 134 ns | 298 ns | 596 ns | 0.94x | 0.42x |
| 98 | `getrusage` | `proc` | `getrusage_ns` | 270 ns | 207 ns | 354 ns | 681 ns | **1.30x** | 0.76x |
| 99 | `sysinfo` | `proc` | `sysinfo_ns` | 167 ns | 163 ns | 312 ns | 679 ns | **1.02x** | 0.54x |
| 100 | `times` | `proc` | `times_ns` | 228 ns | 148 ns | 302 ns | 603 ns | **1.54x** | 0.75x |
| 101 | `ptrace` | `full_admin_ns` | `ptrace_invalid_pid_ns` | 103 ns | 159 ns | 329 ns | 618 ns | 0.65x | 0.31x |
| 102 | `getuid` | `proc` | `getuid_ns` | 96 ns | 116 ns | 262 ns | 400 ns | 0.83x | 0.37x |
| 103 | `syslog` | `full_admin_ns` | `syslog_size_buf_ns` | 107 ns | 115 ns | 288 ns | 512 ns | 0.93x | 0.37x |
| 104 | `getgid` | `proc` | `getgid_ns` | 95 ns | 90 ns | 241 ns | 421 ns | **1.06x** | 0.39x |
| 105 | `setuid` | `full_proc_sig` | `setuid_self_ns` | 392 ns | 481 ns | 655 ns | 1,714 ns | 0.81x | 0.60x |
| 106 | `setgid` | `full_proc_sig` | `setgid_self_ns` | 430 ns | 404 ns | 578 ns | 1,501 ns | **1.06x** | 0.74x |
| 107 | `geteuid` | `proc` | `geteuid_ns` | 99 ns | 89 ns | 247 ns | 429 ns | **1.11x** | 0.40x |
| 108 | `getegid` | `proc` | `getegid_ns` | 96 ns | 89 ns | 243 ns | 433 ns | **1.08x** | 0.40x |
| 109 | `setpgid` | `full_proc_sig` | `setpgid_self_ns` | 192 ns | 520 ns | 682 ns | 1,673 ns | 0.37x | 0.28x |
| 110 | `getppid` | `proc` | `getppid_ns` | 101 ns | 90 ns | 268 ns | 420 ns | **1.12x** | 0.38x |
| 111 | `getpgrp` | `proc` | `getpgrp_ns` | 98 ns | 91 ns | 231 ns | 443 ns | **1.08x** | 0.42x |
| 112 | `setsid` | `full_proc_sig` | `setsid_probe_ns` | 141 ns | 416 ns | 615 ns | 1,508 ns | 0.34x | 0.23x |
| 113 | `setreuid` | `full_proc_sig` | `setreuid_self_ns` | 809 ns | 396 ns | 571 ns | 1,512 ns | **2.04x** | **1.42x** |
| 114 | `setregid` | `full_proc_sig` | `setregid_self_ns` | 379 ns | 419 ns | 579 ns | 1,498 ns | 0.90x | 0.65x |
| 115 | `getgroups` | `proc` | `getgroups_ns` | 150 ns | 97 ns | 230 ns | 449 ns | **1.55x** | 0.65x |
| 116 | `setgroups` | `full_proc_sig` | `setgroups_empty_ns` | 127 ns | 574 ns | 732 ns | 1,582 ns | 0.22x | 0.17x |
| 117 | `setresuid` | `full_proc_sig` | `setresuid_self_ns` | 135 ns | 416 ns | 579 ns | 1,497 ns | 0.32x | 0.23x |
| 118 | `getresuid` | `proc` | `getresuid_ns` | 143 ns | 130 ns | 264 ns | 599 ns | **1.10x** | 0.54x |
| 119 | `setresgid` | `full_proc_sig` | `setresgid_self_ns` | 132 ns | 416 ns | 593 ns | 1,496 ns | 0.32x | 0.22x |
| 120 | `getresgid` | `proc` | `getresgid_ns` | 144 ns | 130 ns | 268 ns | 584 ns | **1.11x** | 0.54x |
| 121 | `getpgid` | `proc` | `getpgid_ns` | 97 ns | 92 ns | 232 ns | 444 ns | **1.05x** | 0.42x |
| 122 | `setfsuid` | `full_proc_sig` | `setfsuid_query_ns` | 131 ns | 460 ns | 618 ns | 1,669 ns | 0.28x | 0.21x |
| 123 | `setfsgid` | `full_proc_sig` | `setfsgid_query_ns` | 131 ns | 522 ns | 720 ns | 1,814 ns | 0.25x | 0.18x |
| 124 | `getsid` | `proc` | `getsid_ns` | 99 ns | 95 ns | 232 ns | 454 ns | **1.04x** | 0.43x |
| 125 | `capget` | `proc` | `capget_ns` | 187 ns | 176 ns | 327 ns | 627 ns | **1.06x** | 0.57x |
| 126 | `capset` | `full_proc_sig` | `capset_self_ns` | 453 ns | 628 ns | 838 ns | 1,761 ns | 0.72x | 0.54x |
| 127 | `rt_sigpending` | `signal` | `rt_sigpending_ns` | 137 ns | 133 ns | 348 ns | 588 ns | **1.03x** | 0.39x |
| 128 | `rt_sigtimedwait` | `full_proc_sig` | `rt_sigtimedwait_poll_ns` | 183 ns | 165 ns | 344 ns | 637 ns | **1.11x** | 0.53x |
| 129 | `rt_sigqueueinfo` | `full_proc_sig` | `rt_sigqueueinfo_0_ns` | 215 ns | 502 ns | 671 ns | 1,896 ns | 0.43x | 0.32x |
| 130 | `rt_sigsuspend` | `full_proc_sig` | `rt_sigsuspend_rtt_ns` | 1,473 ns | 2,247 ns | 2,834 ns | 5,078 ns | 0.66x | 0.52x |
| 131 | `sigaltstack` | `signal` | `sigaltstack_query_ns` | 131 ns | 135 ns | 355 ns | 577 ns | 0.97x | 0.37x |
| 132 | `utime` | `io_ext` | `utime_ns` | 722 ns | 399 ns | 525 ns | 1,096 ns | **1.81x** | **1.38x** |
| 133 | `mknod` | `full_vfs_net` | `mknod_fifo_ns` | 5,333 ns | 5,736 ns | 5,292 ns | 8,378 ns | 0.93x | **1.01x** |
| 134 | `uselib` | `full_compat_abi` | `uselib_stub_ns` | 92 ns | 111 ns | 330 ns | 599 ns | 0.83x | 0.28x |
| 135 | `personality` | `sched_ext` | `personality_query_ns` | 183 ns | 95 ns | 245 ns | 449 ns | **1.93x** | 0.75x |
| 136 | `ustat` | `full_vfs_net` | `ustat_ns` | 138 ns | 210 ns | 308 ns | 721 ns | 0.66x | 0.45x |
| 137 | `statfs` | `vfs_meta` | `statfs_ns` | 805 ns | 713 ns | 928 ns | 1,510 ns | **1.13x** | 0.87x |
| 138 | `fstatfs` | `vfs_meta` | `fstatfs_ns` | 503 ns | 158 ns | 324 ns | 761 ns | **3.18x** | **1.55x** |
| 139 | `sysfs` | `sched_ext` | `sysfs_count_ns` | 214 ns | 106 ns | 234 ns | 493 ns | **2.02x** | 0.91x |
| 140 | `getpriority` | `proc` | `getpriority_ns` | 97 ns | 96 ns | 258 ns | 460 ns | **1.01x** | 0.38x |
| 141 | `setpriority` | `full_proc_sig` | `setpriority_self_ns` | 147 ns | 470 ns | 658 ns | 1,692 ns | 0.31x | 0.22x |
| 142 | `sched_setparam` | `sched_ext` | `sched_setparam_ns` | 1,114 ns | 420 ns | 620 ns | 2,033 ns | **2.65x** | **1.80x** |
| 143 | `sched_getparam` | `sched_ext` | `sched_getparam_ns` | 187 ns | 139 ns | 284 ns | 641 ns | **1.35x** | 0.66x |
| 144 | `sched_setscheduler` | `sched_ext` | `sched_setscheduler_ns` | 1,097 ns | 429 ns | 589 ns | 1,906 ns | **2.56x** | **1.86x** |
| 145 | `sched_getscheduler` | `sched_ext` | `sched_getscheduler_ns` | 152 ns | 116 ns | 245 ns | 528 ns | **1.31x** | 0.62x |
| 146 | `sched_get_priority_max` | `sched_ext` | `sched_get_priority_max_ns` | 122 ns | 104 ns | 243 ns | 483 ns | **1.17x** | 0.50x |
| 147 | `sched_get_priority_min` | `sched_ext` | `sched_get_priority_min_ns` | 124 ns | 103 ns | 255 ns | 465 ns | **1.20x** | 0.49x |
| 148 | `sched_rr_get_interval` | `sched_ext` | `sched_rr_get_interval_ns` | 226 ns | 194 ns | 347 ns | 610 ns | **1.16x** | 0.65x |
| 149 | `mlock` | `mm` | `mlock_munlock_4k_ns` | 1,305 ns | 864 ns | 1,323 ns | 2,413 ns | **1.51x** | 0.99x |
| 150 | `munlock` | `sched_ext` | `mlock2_munlock_4k_ns` | 3,119 ns | 1,053 ns | 1,549 ns | 2,529 ns | **2.96x** | **2.01x** |
| 151 | `mlockall` | `full_proc_sig` | `mlockall_validate_ns` | 149 ns | 95 ns | 265 ns | 475 ns | **1.57x** | 0.56x |
| 152 | `munlockall` | `full_proc_sig` | `munlockall_ns` | 343 ns | 138 ns | 319 ns | 584 ns | **2.49x** | **1.08x** |
| 153 | `vhangup` | `full_admin_ns` | `vhangup_gate_ns` | 100 ns | 122 ns | 305 ns | 558 ns | 0.82x | 0.33x |
| 154 | `modify_ldt` | `sec_uring` | `modify_ldt_read_ns` | 122 ns | 106 ns | 239 ns | 441 ns | **1.15x** | 0.51x |
| 155 | `pivot_root` | `full_admin_ns` | `pivot_root_gate_ns` | 177 ns | 235 ns | 444 ns | 701 ns | 0.75x | 0.40x |
| 156 | `_sysctl` | `full_compat_abi` | `sysctl_stub_ns` | 93 ns | 111 ns | 315 ns | 609 ns | 0.84x | 0.30x |
| 157 | `prctl` | `proc` | `prctl_get_name_ns` | 165 ns | 135 ns | 294 ns | 624 ns | **1.22x** | 0.56x |
| 158 | `arch_prctl` | `full_proc_sig` | `arch_prctl_get_fs_ns` | 142 ns | 149 ns | 338 ns | 623 ns | 0.95x | 0.42x |
| 159 | `adjtimex` | `sched_ext` | `adjtimex_query_ns` | 1,231 ns | 393 ns | 530 ns | 968 ns | **3.13x** | **2.32x** |
| 160 | `setrlimit` | `full_proc_sig` | `setrlimit_nofile_ns` | 171 ns | 633 ns | 822 ns | 1,936 ns | 0.27x | 0.21x |
| 161 | `chroot` | `full_admin_ns` | `chroot_gate_ns` | 171 ns | 260 ns | 440 ns | 927 ns | 0.66x | 0.39x |
| 162 | `sync` | `full_vfs_net` | `sync_ns` | 365,414 ns | 16,138 ns | 15,547 ns | 10,336 ns | **22.64x** | **23.50x** |
| 163 | `acct` | `full_admin_ns` | `acct_gate_ns` | 104 ns | 179 ns | 364 ns | 665 ns | 0.58x | 0.29x |
| 164 | `settimeofday` | `full_admin_ns` | `settimeofday_validate_ns` | 128 ns | 174 ns | 366 ns | 634 ns | 0.74x | 0.35x |
| 165 | `mount` | `full_admin_ns` | `mount_gate_ns` | 994 ns | 207 ns | 399 ns | 1,002 ns | **4.80x** | **2.49x** |
| 166 | `umount2` | `full_admin_ns` | `umount2_gate_ns` | 240 ns | 659 ns | 864 ns | 2,139 ns | 0.36x | 0.28x |
| 167 | `swapon` | `full_admin_ns` | `swapon_gate_ns` | 102 ns | 1,413 ns | 1,495 ns | 2,056 ns | 0.07x | 0.07x |
| 168 | `swapoff` | `full_admin_ns` | `swapoff_gate_ns` | 101 ns | 1,212 ns | 1,329 ns | 2,000 ns | 0.08x | 0.08x |
| 169 | `reboot` | `full_admin_ns` | `reboot_gate_ns` | 109 ns | 303 ns | 317 ns | 1,522 ns | 0.36x | 0.34x |
| 170 | `sethostname` | `full_admin_ns` | `sethostname_validate_ns` | 103 ns | 513 ns | 304 ns | 1,653 ns | 0.20x | 0.34x |
| 171 | `setdomainname` | `full_admin_ns` | `setdomainname_validate_ns` | 103 ns | 468 ns | 355 ns | 1,788 ns | 0.22x | 0.29x |
| 172 | `iopl` | `full_admin_ns` | `iopl_validate_ns` | 98 ns | 100 ns | 282 ns | 475 ns | 0.98x | 0.35x |
| 173 | `ioperm` | `full_admin_ns` | `ioperm_validate_ns` | 95 ns | 101 ns | 258 ns | 488 ns | 0.94x | 0.37x |
| 174 | `create_module` | `full_compat_abi` | `create_module_stub_ns` | 92 ns | 111 ns | 303 ns | 575 ns | 0.83x | 0.30x |
| 175 | `init_module` | `full_admin_ns` | `init_module_gate_ns` | 104 ns | 472 ns | 328 ns | 1,786 ns | 0.22x | 0.32x |
| 176 | `delete_module` | `full_admin_ns` | `delete_module_gate_ns` | 105 ns | 487 ns | 395 ns | 1,862 ns | 0.22x | 0.27x |
| 177 | `get_kernel_syms` | `full_compat_abi` | `get_kernel_syms_stub_ns` | 96 ns | 111 ns | 297 ns | 547 ns | 0.86x | 0.32x |
| 178 | `query_module` | `full_compat_abi` | `query_module_stub_ns` | 96 ns | 114 ns | 305 ns | 560 ns | 0.84x | 0.31x |
| 179 | `quotactl` | `full_admin_ns` | `quotactl_gate_ns` | 102 ns | 115 ns | 333 ns | 600 ns | 0.89x | 0.31x |
| 180 | `nfsservctl` | `full_compat_abi` | `nfsservctl_stub_ns` | 96 ns | 114 ns | 312 ns | 545 ns | 0.84x | 0.31x |
| 181 | `getpmsg` | `full_compat_abi` | `getpmsg_stub_ns` | 97 ns | 112 ns | 294 ns | 503 ns | 0.87x | 0.33x |
| 182 | `putpmsg` | `full_compat_abi` | `putpmsg_stub_ns` | 97 ns | 111 ns | 299 ns | 485 ns | 0.87x | 0.32x |
| 183 | `afs_syscall` | `full_compat_abi` | `afs_syscall_stub_ns` | 95 ns | 113 ns | 298 ns | 444 ns | 0.84x | 0.32x |
| 184 | `tuxcall` | `full_compat_abi` | `tuxcall_stub_ns` | 100 ns | 111 ns | 302 ns | 438 ns | 0.90x | 0.33x |
| 185 | `security` | `full_compat_abi` | `security_stub_ns` | 117 ns | 115 ns | 291 ns | 423 ns | **1.02x** | 0.40x |
| 186 | `gettid` | `proc` | `gettid_ns` | 99 ns | 90 ns | 290 ns | 449 ns | **1.10x** | 0.34x |
| 187 | `readahead` | `io_ext` | `readahead_ns` | 140 ns | 442 ns | 608 ns | 1,078 ns | 0.32x | 0.23x |
| 188 | `setxattr` | `xattr_notify` | `setxattr_ns` | 1,413 ns | 495 ns | 610 ns | 1,156 ns | **2.85x** | **2.32x** |
| 189 | `lsetxattr` | `xattr_notify` | `lsetxattr_ns` | 1,355 ns | 500 ns | 648 ns | 1,177 ns | **2.71x** | **2.09x** |
| 190 | `fsetxattr` | `xattr_notify` | `fsetxattr_ns` | 978 ns | 322 ns | 487 ns | 1,028 ns | **3.04x** | **2.01x** |
| 191 | `getxattr` | `xattr_notify` | `getxattr_ns` | 776 ns | 548 ns | 698 ns | 1,219 ns | **1.42x** | **1.11x** |
| 192 | `lgetxattr` | `xattr_notify` | `lgetxattr_ns` | 717 ns | 562 ns | 707 ns | 1,234 ns | **1.28x** | **1.01x** |
| 193 | `fgetxattr` | `xattr_notify` | `fgetxattr_ns` | 406 ns | 380 ns | 548 ns | 1,075 ns | **1.07x** | 0.74x |
| 194 | `listxattr` | `xattr_notify` | `listxattr_ns` | 628 ns | 473 ns | 640 ns | 1,150 ns | **1.33x** | 0.98x |
| 195 | `llistxattr` | `xattr_notify` | `llistxattr_ns` | 623 ns | 476 ns | 673 ns | 1,150 ns | **1.31x** | 0.93x |
| 196 | `flistxattr` | `xattr_notify` | `flistxattr_ns` | 327 ns | 300 ns | 489 ns | 927 ns | **1.09x** | 0.67x |
| 197 | `removexattr` | `xattr_notify` | `set_removexattr_ns` | 2,181 ns | 1,664 ns | 2,143 ns | 3,073 ns | **1.31x** | **1.02x** |
| 198 | `lremovexattr` | `xattr_notify` | `lset_lremovexattr_ns` | 2,214 ns | 1,887 ns | 2,055 ns | 3,172 ns | **1.17x** | **1.08x** |
| 199 | `fremovexattr` | `xattr_notify` | `fset_fremovexattr_ns` | 1,505 ns | 1,448 ns | 1,633 ns | 2,811 ns | **1.04x** | 0.92x |
| 200 | `tkill` | `full_proc_sig` | `tkill_0_ns` | 191 ns | 501 ns | 678 ns | 1,816 ns | 0.38x | 0.28x |
| 201 | `time` | `sched_ext` | `time_raw_ns` | 119 ns | 123 ns | 280 ns | 554 ns | 0.97x | 0.42x |
| 202 | `futex` | `ipc` | `futex_wait_eagain_ns` | 186 ns | 136 ns | 334 ns | 600 ns | **1.37x** | 0.56x |
| 203 | `sched_setaffinity` | `full_proc_sig` | `sched_setaffinity_ns` | 404 ns | 149 ns | 321 ns | 616 ns | **2.71x** | **1.26x** |
| 204 | `sched_getaffinity` | `proc` | `sched_getaffinity_ns` | 196 ns | 145 ns | 301 ns | 620 ns | **1.35x** | 0.65x |
| 205 | `set_thread_area` | `full_compat_abi` | `set_thread_area_stub_ns` | 99 ns | 112 ns | 300 ns | 440 ns | 0.88x | 0.33x |
| 206 | `io_setup` | `sec_uring` | `io_setup_destroy_ns` | 20,461,692 ns | 1,707 ns | 1,863 ns | 2,675 ns | **11986.93x** | **10983.19x** |
| 207 | `io_destroy` | `sec_uring` | `io_setup_destroy_ns` | 20,461,692 ns | 1,707 ns | 1,863 ns | 2,675 ns | **11986.93x** | **10983.19x** |
| 208 | `io_getevents` | `sec_uring` | `io_submit_getevents_4k_ns` | 685 ns | 830 ns | 937 ns | 1,762 ns | 0.83x | 0.73x |
| 209 | `io_submit` | `sec_uring` | `io_submit_getevents_4k_ns` | 685 ns | 830 ns | 937 ns | 1,762 ns | 0.83x | 0.73x |
| 210 | `io_cancel` | `full_compat_abi` | `io_cancel_validate_ns` | 147 ns | 231 ns | 435 ns | 744 ns | 0.64x | 0.34x |
| 211 | `get_thread_area` | `full_compat_abi` | `get_thread_area_stub_ns` | 99 ns | 111 ns | 321 ns | 432 ns | 0.89x | 0.31x |
| 212 | `lookup_dcookie` | `full_compat_abi` | `lookup_dcookie_stub_ns` | 99 ns | 118 ns | 312 ns | 453 ns | 0.84x | 0.32x |
| 213 | `epoll_create` | `full_vfs_net` | `epoll_create_close_ns` | 1,144 ns | 1,367 ns | 1,733 ns | 3,269 ns | 0.84x | 0.66x |
| 214 | `epoll_ctl_old` | `full_compat_abi` | `epoll_ctl_old_stub_ns` | 99 ns | 117 ns | 315 ns | 453 ns | 0.85x | 0.31x |
| 215 | `epoll_wait_old` | `full_compat_abi` | `epoll_wait_old_stub_ns` | 101 ns | 117 ns | 293 ns | 470 ns | 0.86x | 0.34x |
| 216 | `remap_file_pages` | `full_compat_abi` | `remap_file_pages_validate_ns` | 94 ns | 117 ns | 316 ns | 490 ns | 0.80x | 0.30x |
| 217 | `getdents64` | `vfs_meta` | `getdents64_ns` | 606 ns | 365 ns | 734 ns | 1,476 ns | **1.66x** | 0.83x |
| 218 | `set_tid_address` | `full_proc_sig` | `set_tid_address_ns` | 121 ns | 126 ns | 305 ns | 549 ns | 0.96x | 0.40x |
| 219 | `restart_syscall` | `full_compat_abi` | `restart_syscall_ns` | 91 ns | 111 ns | 317 ns | 547 ns | 0.82x | 0.29x |
| 220 | `semtimedop` | `sysv_mq` | `semtimedop_inc_dec_ns` | 634 ns | 374 ns | 711 ns | 1,480 ns | **1.70x** | 0.89x |
| 221 | `fadvise64` | `io_ext` | `fadvise64_ns` | 145 ns | 134 ns | 297 ns | 648 ns | **1.08x** | 0.49x |
| 222 | `timer_create` | `full_proc_sig` | `timer_create_delete_ns` | 609 ns | 512 ns | 923 ns | 1,475 ns | **1.19x** | 0.66x |
| 223 | `timer_settime` | `full_proc_sig` | `timer_settime_disarm_ns` | 194 ns | 171 ns | 374 ns | 694 ns | **1.13x** | 0.52x |
| 224 | `timer_gettime` | `full_proc_sig` | `timer_gettime_ns` | 191 ns | 150 ns | 339 ns | 649 ns | **1.27x** | 0.56x |
| 225 | `timer_getoverrun` | `full_proc_sig` | `timer_getoverrun_ns` | 134 ns | 123 ns | 322 ns | 523 ns | **1.09x** | 0.42x |
| 226 | `timer_delete` | `full_proc_sig` | `timer_create_delete_ns` | 609 ns | 512 ns | 923 ns | 1,475 ns | **1.19x** | 0.66x |
| 227 | `clock_settime` | `full_admin_ns` | `clock_settime_validate_ns` | 121 ns | 181 ns | 379 ns | 640 ns | 0.67x | 0.32x |
| 228 | `clock_gettime` | `time` | `clock_gettime_raw_ns` | 140 ns | 163 ns | 328 ns | 629 ns | 0.86x | 0.43x |
| 229 | `clock_getres` | `time` | `clock_getres_ns` | 121 ns | 161 ns | 260 ns | 535 ns | 0.75x | 0.47x |
| 230 | `clock_nanosleep` | `time` | `clock_nanosleep_0_ns` | 217 ns | 206 ns | 330 ns | 777 ns | **1.05x** | 0.66x |
| 231 | `exit_group` | `proc` | `fork_exit_wait4_ns` | 65,829 ns | 101,042 ns | 97,148 ns | 100,541 ns | 0.65x | 0.68x |
| 232 | `epoll_wait` | `ipc` | `epoll_pipe_rtt_ns` | 754 ns | 700 ns | 1,140 ns | 2,375 ns | **1.08x** | 0.66x |
| 233 | `epoll_ctl` | `ipc` | `epoll_ctl_add_del_ns` | 729 ns | 835 ns | 1,138 ns | 1,926 ns | 0.87x | 0.64x |
| 234 | `tgkill` | `full_proc_sig` | `tgkill_0_ns` | 197 ns | 478 ns | 656 ns | 1,840 ns | 0.41x | 0.30x |
| 235 | `utimes` | `io_ext` | `utimes_ns` | 665 ns | 397 ns | 537 ns | 1,106 ns | **1.68x** | **1.24x** |
| 236 | `vserver` | `full_compat_abi` | `vserver_stub_ns` | 100 ns | 119 ns | 294 ns | 468 ns | 0.84x | 0.34x |
| 237 | `mbind` | `sec_uring` | `mbind_4k_ns` | 407 ns | 220 ns | 298 ns | 620 ns | **1.85x** | **1.37x** |
| 238 | `set_mempolicy` | `sec_uring` | `set_mempolicy_ns` | 179 ns | 127 ns | 264 ns | 542 ns | **1.41x** | 0.68x |
| 239 | `get_mempolicy` | `sec_uring` | `get_mempolicy_ns` | 193 ns | 237 ns | 380 ns | 636 ns | 0.81x | 0.51x |
| 240 | `mq_open` | `sysv_mq` | `mq_open_unlink_ns` | 3,570 ns | 1,432 ns | 2,016 ns | 3,211 ns | **2.49x** | **1.77x** |
| 241 | `mq_unlink` | `sysv_mq` | `mq_open_unlink_ns` | 3,570 ns | 1,432 ns | 2,016 ns | 3,211 ns | **2.49x** | **1.77x** |
| 242 | `mq_timedsend` | `sysv_mq` | `mq_send_recv_64b_ns` | 707 ns | 543 ns | 878 ns | 1,617 ns | **1.30x** | 0.81x |
| 243 | `mq_timedreceive` | `sysv_mq` | `mq_send_recv_64b_ns` | 707 ns | 543 ns | 878 ns | 1,617 ns | **1.30x** | 0.81x |
| 244 | `mq_notify` | `sysv_mq` | `mq_notify_clear_ns` | 344 ns | 278 ns | 575 ns | 1,218 ns | **1.24x** | 0.60x |
| 245 | `mq_getsetattr` | `sysv_mq` | `mq_getsetattr_ns` | 180 ns | 159 ns | 290 ns | 661 ns | **1.13x** | 0.62x |
| 246 | `kexec_load` | `full_admin_ns` | `kexec_load_gate_ns` | 106 ns | 114 ns | 323 ns | 500 ns | 0.93x | 0.33x |
| 247 | `waitid` | `full_proc_sig` | `waitid_nochild_ns` | 217 ns | 167 ns | 373 ns | 558 ns | **1.30x** | 0.58x |
| 248 | `add_key` | `sec_uring` | `add_key_update_ns` | 712 ns | 724 ns | 639 ns | 989 ns | 0.98x | **1.11x** |
| 249 | `request_key` | `sec_uring` | `request_key_ns` | 498 ns | 390 ns | 384 ns | 824 ns | **1.28x** | **1.30x** |
| 250 | `keyctl` | `sec_uring` | `keyctl_read_ns` | 482 ns | 297 ns | 437 ns | 831 ns | **1.62x** | **1.10x** |
| 251 | `ioprio_set` | `sched_ext` | `ioprio_set_ns` | 281 ns | 108 ns | 258 ns | 544 ns | **2.60x** | **1.09x** |
| 252 | `ioprio_get` | `sched_ext` | `ioprio_get_ns` | 236 ns | 109 ns | 269 ns | 554 ns | **2.17x** | 0.88x |
| 253 | `inotify_init` | `xattr_notify` | `inotify_init_close_ns` | 1,082 ns | 1,124 ns | 1,291 ns | 2,173 ns | 0.96x | 0.84x |
| 254 | `inotify_add_watch` | `xattr_notify` | `inotify_watch_add_rm_ns` | 2,120 ns | 2,608 ns | 2,562 ns | 3,888 ns | 0.81x | 0.83x |
| 255 | `inotify_rm_watch` | `xattr_notify` | `inotify_watch_add_rm_ns` | 2,120 ns | 2,608 ns | 2,562 ns | 3,888 ns | 0.81x | 0.83x |
| 256 | `migrate_pages` | `sec_uring` | `migrate_pages_noop_ns` | 9,215 ns | 397 ns | 500 ns | 985 ns | **23.21x** | **18.43x** |
| 257 | `openat` | `vfs_meta` | `openat_close_ns` | 1,006 ns | 2,329 ns | 2,167 ns | 3,359 ns | 0.43x | 0.46x |
| 258 | `mkdirat` | `full_vfs_net` | `mkdirat_unlinkat_dir_ns` | 8,256 ns | 5,341 ns | 5,456 ns | 7,230 ns | **1.55x** | **1.51x** |
| 259 | `mknodat` | `full_vfs_net` | `mknodat_fifo_ns` | 6,271 ns | 5,320 ns | 5,403 ns | 8,408 ns | **1.18x** | **1.16x** |
| 260 | `fchownat` | `full_vfs_net` | `fchownat_noop_ns` | 912 ns | 702 ns | 831 ns | 2,186 ns | **1.30x** | **1.10x** |
| 261 | `futimesat` | `io_ext` | `futimesat_ns` | 645 ns | 398 ns | 539 ns | 1,114 ns | **1.62x** | **1.20x** |
| 262 | `newfstatat` | `vfs_meta` | `newfstatat_ns` | 963 ns | 698 ns | 826 ns | 1,534 ns | **1.38x** | **1.17x** |
| 263 | `unlinkat` | `full_vfs_net` | `unlinkat_create_ns` | 7,764 ns | 3,541 ns | 4,040 ns | 5,639 ns | **2.19x** | **1.92x** |
| 264 | `renameat` | `full_vfs_net` | `renameat_swap_ns` | 4,945 ns | 4,858 ns | 5,126 ns | 6,833 ns | **1.02x** | 0.96x |
| 265 | `linkat` | `full_vfs_net` | `linkat_unlink_ns` | 2,902 ns | 2,715 ns | 3,027 ns | 4,475 ns | **1.07x** | 0.96x |
| 266 | `symlinkat` | `full_vfs_net` | `symlinkat_unlink_ns` | 5,355 ns | 5,925 ns | 6,239 ns | 7,931 ns | 0.90x | 0.86x |
| 267 | `readlinkat` | `full_vfs_net` | `readlinkat_ns` | 509 ns | 533 ns | 690 ns | 1,118 ns | 0.95x | 0.74x |
| 268 | `fchmodat` | `full_vfs_net` | `fchmodat_ns` | 691 ns | 701 ns | 835 ns | 2,089 ns | 0.99x | 0.83x |
| 269 | `faccessat` | `full_vfs_net` | `faccessat_ns` | 691 ns | 536 ns | 705 ns | 1,198 ns | **1.29x** | 0.98x |
| 270 | `pselect6` | `ipc` | `pselect6_pipe_ready_ns` | 286 ns | 260 ns | 427 ns | 776 ns | **1.10x** | 0.67x |
| 271 | `ppoll` | `ipc` | `ppoll_pipe_ready_ns` | 239 ns | 211 ns | 396 ns | 700 ns | **1.13x** | 0.60x |
| 272 | `unshare` | `full_admin_ns` | `unshare_noop_ns` | 107 ns | 422 ns | 386 ns | 1,566 ns | 0.25x | 0.28x |
| 273 | `set_robust_list` | `full_proc_sig` | `set_robust_list_ns` | 110 ns | 130 ns | 302 ns | 562 ns | 0.85x | 0.36x |
| 274 | `get_robust_list` | `full_proc_sig` | `get_robust_list_ns` | 202 ns | 229 ns | 422 ns | 678 ns | 0.88x | 0.48x |
| 275 | `splice` | `io_ext` | `splice_4k_ns` | 646 ns | 624 ns | 1,000 ns | 1,819 ns | **1.04x** | 0.65x |
| 276 | `tee` | `io_ext` | `tee_4k_ns` | 1,493 ns | 1,249 ns | 1,908 ns | 3,453 ns | **1.20x** | 0.78x |
| 277 | `sync_file_range` | `full_vfs_net` | `sync_file_range_ns` | 145 ns | 166 ns | 273 ns | 552 ns | 0.87x | 0.53x |
| 278 | `vmsplice` | `io_ext` | `vmsplice_4k_ns` | 684 ns | 661 ns | 936 ns | 1,861 ns | **1.03x** | 0.73x |
| 279 | `move_pages` | `sec_uring` | `move_pages_status_ns` | 315 ns | 310 ns | 433 ns | 772 ns | **1.02x** | 0.73x |
| 280 | `utimensat` | `vfs_meta` | `utimensat_ns` | 575 ns | 380 ns | 551 ns | 913 ns | **1.51x** | **1.04x** |
| 281 | `epoll_pwait` | `full_vfs_net` | `epoll_pwait_empty_ns` | 150 ns | 153 ns | 311 ns | 611 ns | 0.98x | 0.48x |
| 282 | `signalfd` | `full_vfs_net` | `signalfd_create_close_ns` | 897 ns | 1,311 ns | 1,656 ns | 3,487 ns | 0.68x | 0.54x |
| 283 | `timerfd_create` | `full_vfs_net` | `timerfd_create_close_ns` | 1,023 ns | 1,338 ns | 1,664 ns | 3,406 ns | 0.76x | 0.61x |
| 284 | `eventfd` | `full_vfs_net` | `eventfd_create_close_ns` | 1,063 ns | 1,283 ns | 1,623 ns | 3,356 ns | 0.83x | 0.65x |
| 285 | `fallocate` | `io_ext` | `fallocate_4k_ns` | 264 ns | 147 ns | 289 ns | 711 ns | **1.80x** | 0.91x |
| 286 | `timerfd_settime` | `ipc` | `timerfd_set_get_ns` | 465 ns | 435 ns | 865 ns | 1,441 ns | **1.07x** | 0.54x |
| 287 | `timerfd_gettime` | `ipc` | `timerfd_set_get_ns` | 465 ns | 435 ns | 865 ns | 1,441 ns | **1.07x** | 0.54x |
| 288 | `accept4` | `full_vfs_net` | `accept4_unix_ns` | 7,393 ns | 5,585 ns | 6,561 ns | 11,724 ns | **1.32x** | **1.13x** |
| 289 | `signalfd4` | `ipc` | `signalfd4_read_ns` | 622 ns | 376 ns | 832 ns | 1,454 ns | **1.65x** | 0.75x |
| 290 | `eventfd2` | `ipc` | `eventfd2_rw_ns` | 343 ns | 378 ns | 797 ns | 1,451 ns | 0.91x | 0.43x |
| 291 | `epoll_create1` | `full_vfs_net` | `epoll_create1_close_ns` | 1,192 ns | 1,337 ns | 1,684 ns | 3,496 ns | 0.89x | 0.71x |
| 292 | `dup3` | `vfs_meta` | `dup3_close_ns` | 344 ns | 305 ns | 707 ns | 1,299 ns | **1.13x** | 0.49x |
| 293 | `pipe2` | `ipc` | `pipe2_create_close_ns` | 2,126 ns | 1,953 ns | 2,829 ns | 5,945 ns | **1.09x** | 0.75x |
| 294 | `inotify_init1` | `xattr_notify` | `inotify_init1_close_ns` | 1,114 ns | 1,137 ns | 1,320 ns | 2,204 ns | 0.98x | 0.84x |
| 295 | `preadv` | `io_ext` | `preadv_4k_ns` | 392 ns | 312 ns | 508 ns | 959 ns | **1.26x** | 0.77x |
| 296 | `pwritev` | `io_ext` | `pwritev_4k_ns` | 423 ns | 303 ns | 509 ns | 950 ns | **1.40x** | 0.83x |
| 297 | `rt_tgsigqueueinfo` | `full_proc_sig` | `rt_tgsigqueueinfo_0_ns` | 208 ns | 487 ns | 648 ns | 1,883 ns | 0.43x | 0.32x |
| 298 | `perf_event_open` | `full_compat_abi` | `perf_event_open_validate_ns` | 95 ns | 158 ns | 316 ns | 451 ns | 0.60x | 0.30x |
| 299 | `recvmmsg` | `sched_ext` | `sendmmsg_recvmmsg_1k_ns` | 4,191 ns | 1,457 ns | 1,734 ns | 2,990 ns | **2.88x** | **2.42x** |
| 300 | `fanotify_init` | `full_compat_abi` | `fanotify_init_validate_ns` | 91 ns | 166 ns | 311 ns | 456 ns | 0.55x | 0.29x |
| 301 | `fanotify_mark` | `full_compat_abi` | `fanotify_mark_validate_ns` | 89 ns | 164 ns | 327 ns | 469 ns | 0.54x | 0.27x |
| 302 | `prlimit64` | `proc` | `prlimit64_ns` | 144 ns | 134 ns | 304 ns | 580 ns | **1.07x** | 0.47x |
| 303 | `name_to_handle_at` | `full_admin_ns` | `name_to_handle_at_validate_ns` | 176 ns | 137 ns | 332 ns | 523 ns | **1.28x** | 0.53x |
| 304 | `open_by_handle_at` | `full_admin_ns` | `open_by_handle_at_gate_ns` | 599 ns | 238 ns | 438 ns | 612 ns | **2.52x** | **1.37x** |
| 305 | `clock_adjtime` | `sched_ext` | `clock_adjtime_query_ns` | 960 ns | 382 ns | 523 ns | 954 ns | **2.51x** | **1.84x** |
| 306 | `syncfs` | `io_ext` | `syncfs_ns` | 356 ns | 121 ns | 279 ns | 568 ns | **2.94x** | **1.28x** |
| 307 | `sendmmsg` | `sched_ext` | `sendmmsg_recvmmsg_1k_ns` | 4,191 ns | 1,457 ns | 1,734 ns | 2,990 ns | **2.88x** | **2.42x** |
| 308 | `setns` | `full_admin_ns` | `setns_validate_ns` | 102 ns | 455 ns | 388 ns | 1,739 ns | 0.22x | 0.26x |
| 309 | `getcpu` | `proc` | `getcpu_ns` | 125 ns | 131 ns | 259 ns | 573 ns | 0.95x | 0.48x |
| 310 | `process_vm_readv` | `sched_ext` | `process_vm_readv_4k_ns` | 718 ns | 291 ns | 449 ns | 778 ns | **2.47x** | **1.60x** |
| 311 | `process_vm_writev` | `sched_ext` | `process_vm_writev_4k_ns` | 531 ns | 291 ns | 443 ns | 778 ns | **1.82x** | **1.20x** |
| 312 | `kcmp` | `sched_ext` | `kcmp_vm_ns` | 358 ns | 107 ns | 252 ns | 543 ns | **3.35x** | **1.42x** |
| 313 | `finit_module` | `full_admin_ns` | `finit_module_gate_ns` | 103 ns | 468 ns | 378 ns | 1,793 ns | 0.22x | 0.27x |
| 314 | `sched_setattr` | `sched_ext` | `sched_setattr_ns` | 298 ns | 287 ns | 755 ns | 1,978 ns | **1.04x** | 0.39x |
| 315 | `sched_getattr` | `sched_ext` | `sched_getattr_ns` | 203 ns | 143 ns | 306 ns | 596 ns | **1.42x** | 0.66x |
| 316 | `renameat2` | `full_vfs_net` | `renameat2_swap_ns` | 4,834 ns | 4,802 ns | 5,097 ns | 6,735 ns | **1.01x** | 0.95x |
| 317 | `seccomp` | `full_proc_sig` | `seccomp_validate_ns` | 106 ns | 183 ns | 314 ns | 593 ns | 0.58x | 0.34x |
| 318 | `getrandom` | `time` | `getrandom_32b_ns` | 275 ns | 383 ns | 393 ns | 752 ns | 0.72x | 0.70x |
| 319 | `memfd_create` | `vfs_io` | `memfd_rw_close_ns` | 3,762 ns | 3,949 ns | 4,576 ns | 6,671 ns | 0.95x | 0.82x |
| 320 | `kexec_file_load` | `full_admin_ns` | `kexec_file_load_gate_ns` | 106 ns | 104 ns | 313 ns | 450 ns | **1.02x** | 0.34x |
| 321 | `bpf` | `full_compat_abi` | `bpf_validate_ns` | 130 ns | 771 ns | 408 ns | 1,797 ns | 0.17x | 0.32x |
| 322 | `execveat` | `full_proc_sig` | `execveat_noop_ns` | 135,791 ns | 232,928 ns | 218,682 ns | 235,864 ns | 0.58x | 0.62x |
| 323 | `userfaultfd` | `full_compat_abi` | `userfaultfd_validate_ns` | 89 ns | 125 ns | 308 ns | 503 ns | 0.71x | 0.29x |
| 324 | `membarrier` | `ipc` | `membarrier_query_ns` | 106 ns | 98 ns | 294 ns | 460 ns | **1.08x** | 0.36x |
| 325 | `mlock2` | `sched_ext` | `mlock2_munlock_4k_ns` | 3,119 ns | 1,053 ns | 1,549 ns | 2,529 ns | **2.96x** | **2.01x** |
| 326 | `copy_file_range` | `io_ext` | `copy_file_range_4k_ns` | 674 ns | 422 ns | 608 ns | 980 ns | **1.60x** | **1.11x** |
| 327 | `preadv2` | `io_ext` | `preadv2_4k_ns` | 397 ns | 314 ns | 513 ns | 887 ns | **1.26x** | 0.77x |
| 328 | `pwritev2` | `io_ext` | `pwritev2_4k_ns` | 416 ns | 310 ns | 506 ns | 898 ns | **1.34x** | 0.82x |
| 329 | `pkey_mprotect` | `sec_uring` | `pkey_mprotect_4k_ns` | 219 ns | 283 ns | 615 ns | 987 ns | 0.77x | 0.36x |
| 330 | `pkey_alloc` | `full_compat_abi` | `pkey_alloc_validate_ns` | 89 ns | 121 ns | 323 ns | 455 ns | 0.74x | 0.28x |
| 331 | `pkey_free` | `full_compat_abi` | `pkey_free_validate_ns` | 106 ns | 118 ns | 317 ns | 487 ns | 0.90x | 0.33x |
| 332 | `statx` | `vfs_meta` | `statx_ns` | 1,034 ns | 660 ns | 786 ns | 1,408 ns | **1.57x** | **1.32x** |
| 333 | `io_pgetevents` | `sec_uring` | `io_pgetevents_empty_ns` | 188 ns | 201 ns | 331 ns | 705 ns | 0.94x | 0.57x |
| 334 | `rseq` | `full_proc_sig` | `rseq_validate_ns` | 100 ns | 100 ns | 262 ns | 477 ns | **1.00x** | 0.38x |
| 335 | `uretprobe` | `full_compat_abi` | `uretprobe_child_ns` | 71,822 ns | 91,457 ns | 87,999 ns | 73,342 ns | 0.79x | 0.82x |
| 336 | `uprobe` | `full_compat_abi` | `uprobe_stub_ns` | 117 ns | 118 ns | 313 ns | 444 ns | 0.99x | 0.37x |
| 424 | `pidfd_send_signal` | `sched_ext` | `pidfd_send_signal_0_ns` | 217 ns | 179 ns | 560 ns | 1,987 ns | **1.21x** | 0.39x |
| 425 | `io_uring_setup` | `sec_uring` | `io_uring_setup_close_ns` | 8,699 ns | 3,782 ns | 4,016 ns | 4,939 ns | **2.30x** | **2.17x** |
| 426 | `io_uring_enter` | `sec_uring` | `io_uring_enter_noop_ns` | 148 ns | 131 ns | 264 ns | 544 ns | **1.13x** | 0.56x |
| 427 | `io_uring_register` | `sec_uring` | `io_uring_register_probe_ns` | 389 ns | 229 ns | 377 ns | 765 ns | **1.70x** | **1.03x** |
| 428 | `open_tree` | `full_admin_ns` | `open_tree_validate_ns` | 208 ns | 208 ns | 456 ns | 711 ns | **1.00x** | 0.46x |
| 429 | `move_mount` | `full_admin_ns` | `move_mount_validate_ns` | 113 ns | 151 ns | 355 ns | 584 ns | 0.75x | 0.32x |
| 430 | `fsopen` | `full_admin_ns` | `fsopen_validate_ns` | 104 ns | 158 ns | 369 ns | 587 ns | 0.66x | 0.28x |
| 431 | `fsconfig` | `full_admin_ns` | `fsconfig_validate_ns` | 101 ns | 115 ns | 309 ns | 475 ns | 0.88x | 0.33x |
| 432 | `fsmount` | `full_admin_ns` | `fsmount_validate_ns` | 109 ns | 116 ns | 311 ns | 457 ns | 0.94x | 0.35x |
| 433 | `fspick` | `full_admin_ns` | `fspick_validate_ns` | 105 ns | 167 ns | 378 ns | 582 ns | 0.63x | 0.28x |
| 434 | `pidfd_open` | `sched_ext` | `pidfd_open_close_ns` | 1,796 ns | 1,427 ns | 1,929 ns | 3,591 ns | **1.26x** | 0.93x |
| 435 | `clone3` | `full_proc_sig` | `clone3_exit_wait4_ns` | 72,143 ns | 63,082 ns | 69,994 ns | 54,370 ns | **1.14x** | **1.03x** |
| 436 | `close_range` | `io_ext` | `close_range_ns` | 322 ns | 314 ns | 580 ns | 1,399 ns | **1.03x** | 0.56x |
| 437 | `openat2` | `vfs_meta` | `openat2_close_ns` | 1,033 ns | 2,394 ns | 2,213 ns | 3,486 ns | 0.43x | 0.47x |
| 438 | `pidfd_getfd` | `sched_ext` | `pidfd_getfd_close_ns` | 415 ns | 447 ns | 949 ns | 3,010 ns | 0.93x | 0.44x |
| 439 | `faccessat2` | `vfs_meta` | `faccessat2_ns` | 788 ns | 590 ns | 813 ns | 1,336 ns | **1.34x** | 0.97x |
| 440 | `process_madvise` | `modern_vfs_mm` | `process_madvise_cold_ns` | 759 ns | 611 ns | 729 ns | 1,124 ns | **1.24x** | **1.04x** |
| 441 | `epoll_pwait2` | `sched_ext` | `epoll_pwait2_ready_ns` | 270 ns | 220 ns | 388 ns | 726 ns | **1.23x** | 0.70x |
| 442 | `mount_setattr` | `full_admin_ns` | `mount_setattr_validate_ns` | 104 ns | 120 ns | 301 ns | 456 ns | 0.87x | 0.35x |
| 443 | `quotactl_fd` | `full_admin_ns` | `quotactl_fd_gate_ns` | 103 ns | 100 ns | 308 ns | 475 ns | **1.03x** | 0.33x |
| 444 | `landlock_create_ruleset` | `sec_uring` | `landlock_version_ns` | 124 ns | 104 ns | 252 ns | 452 ns | **1.19x** | 0.49x |
| 445 | `landlock_add_rule` | `sec_uring` | `landlock_ruleset_add_close_ns` | 1,319 ns | 963 ns | 1,428 ns | 2,502 ns | **1.37x** | 0.92x |
| 446 | `landlock_restrict_self` | `full_compat_abi` | `landlock_restrict_self_validate_ns` | 92 ns | 130 ns | 307 ns | 496 ns | 0.71x | 0.30x |
| 447 | `memfd_secret` | `full_compat_abi` | `memfd_secret_validate_ns` | 90 ns | 120 ns | 313 ns | 500 ns | 0.75x | 0.29x |
| 448 | `process_mrelease` | `full_compat_abi` | `process_mrelease_validate_ns` | 93 ns | 120 ns | 323 ns | 484 ns | 0.78x | 0.29x |
| 449 | `futex_waitv` | `modern_vfs_mm` | `futex_waitv_eagain_ns` | 284 ns | 173 ns | 314 ns | 779 ns | **1.64x** | 0.90x |
| 450 | `set_mempolicy_home_node` | `full_proc_sig` | `set_mempolicy_home_node_ns` | 200 ns | 525 ns | 811 ns | 1,093 ns | 0.38x | 0.25x |
| 451 | `cachestat` | `modern_vfs_mm` | `cachestat_4k_ns` | 214 ns | 203 ns | 337 ns | 756 ns | **1.05x** | 0.64x |
| 452 | `fchmodat2` | `full_vfs_net` | `fchmodat2_ns` | 760 ns | 700 ns | 829 ns | 2,169 ns | **1.09x** | 0.92x |
| 453 | `map_shadow_stack` | `full_compat_abi` | `map_shadow_stack_validate_ns` | 90 ns | 122 ns | 319 ns | 490 ns | 0.74x | 0.28x |
| 454 | `futex_wake` | `modern_vfs_mm` | `futex_wake_empty_v2_ns` | 153 ns | 130 ns | 279 ns | 670 ns | **1.18x** | 0.55x |
| 455 | `futex_wait` | `modern_vfs_mm` | `futex_wait_eagain_v2_ns` | 210 ns | 138 ns | 290 ns | 760 ns | **1.52x** | 0.72x |
| 456 | `futex_requeue` | `modern_vfs_mm` | `futex_requeue_empty_ns` | 285 ns | 170 ns | 309 ns | 693 ns | **1.68x** | 0.92x |
| 457 | `statmount` | `modern_vfs_mm` | `statmount_root_ns` | 448 ns | 375 ns | 515 ns | 948 ns | **1.19x** | 0.87x |
| 458 | `listmount` | `modern_vfs_mm` | `listmount_root_ns` | 453 ns | 268 ns | 387 ns | 725 ns | **1.69x** | **1.17x** |
| 459 | `lsm_get_self_attr` | `sec_uring` | `lsm_get_self_attr_ns` | 347 ns | 366 ns | 464 ns | 808 ns | 0.95x | 0.75x |
| 460 | `lsm_set_self_attr` | `full_compat_abi` | `lsm_set_self_attr_validate_ns` | 98 ns | 120 ns | 325 ns | 497 ns | 0.82x | 0.30x |
| 461 | `lsm_list_modules` | `sec_uring` | `lsm_list_modules_ns` | 318 ns | 206 ns | 358 ns | 639 ns | **1.54x** | 0.89x |
| 462 | `mseal` | `sec_uring` | `mseal_4k_ns` | 235 ns | 158 ns | 272 ns | 626 ns | **1.49x** | 0.86x |
| 463 | `setxattrat` | `xattr_notify` | `setxattrat_ns` | 1,242 ns | 645 ns | 708 ns | 1,330 ns | **1.93x** | **1.75x** |
| 464 | `getxattrat` | `xattr_notify` | `getxattrat_ns` | 676 ns | 690 ns | 780 ns | 1,405 ns | 0.98x | 0.87x |
| 465 | `listxattrat` | `xattr_notify` | `listxattrat_ns` | 597 ns | 594 ns | 694 ns | 1,250 ns | **1.01x** | 0.86x |
| 466 | `removexattrat` | `xattr_notify` | `set_removexattrat_ns` | 2,077 ns | 2,168 ns | 2,186 ns | 3,508 ns | 0.96x | 0.95x |
| 467 | `open_tree_attr` | `full_admin_ns` | `open_tree_attr_validate_ns` | 206 ns | 215 ns | 423 ns | 681 ns | 0.96x | 0.49x |
| 468 | `file_getattr` | `modern_vfs_mm` | `file_getattr_ns` | 471 ns | 407 ns | 516 ns | 967 ns | **1.16x** | 0.91x |
| 469 | `file_setattr` | `full_vfs_net` | `file_setattr_validate_ns` | 159 ns | 113 ns | 272 ns | 509 ns | **1.41x** | 0.58x |
| 470 | `listns` | `modern_vfs_mm` | `listns_ns` | 2,064 ns | 315 ns | 469 ns | 785 ns | **6.55x** | **4.40x** |
| 471 | `rseq_slice_yield` | `full_proc_sig` | `rseq_slice_yield_ns` | 103 ns | 99 ns | 272 ns | 483 ns | **1.04x** | 0.38x |
| 472 | `fchroot` | `full_admin_ns` | `fchroot_gate_ns` | 102 ns | 121 ns | 326 ns | 499 ns | 0.84x | 0.31x |
