# Nilix vs Host Linux — Comprehensive 386-Syscall Benchmark Report

- **Generated at**: `2026-12-04T14:59:32Z`
- **Nilix commit**: `unknown`
- **Host Linux**: `Linux 7.3.6-300.fc45.x86_64` on `11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz`
- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`
- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp,+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`
- **Nilix `kvm_4vcpu_host`**: `4 vCPU, 512M, host`
- **Metrics measured**: Host=`373` (skipped=`0`), Nilix Host-CPU=`373` (skipped=`0`), Nilix HW=`373` (skipped=`0`), Nilix Std=`373` (skipped=`0`)
- **Distinct Linux x86-64 syscalls benchmarked**: **386 / 386 (100.0%)** — see the complete 386-row per-syscall table in [`reports/all_386_syscalls.md`](all_386_syscalls.md)

> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).

## Executive Highlights

- **Overall Geomean across all 373 metrics (raw)**: `kvm_4vcpu_host` = **1.01x**, `kvm_4vcpu_hw` = 0.70x, `kvm_4vcpu` = 0.39x
- **Adjusted Geomean across 365 comparable metrics (excl. 8 semantic/env-divergent)**: `kvm_4vcpu_host` = 0.96x, `kvm_4vcpu_hw` = 0.67x, `kvm_4vcpu` = 0.37x
- **Beating Host Linux (`>= 1.00x`, `kvm_4vcpu_host`)**: **185 / 373** raw (**177 / 365** comparable; **188 / 386** distinct syscalls)
- **Near Parity or Faster (`>= 0.90x`, `kvm_4vcpu_host`)**: **217 / 373** raw (**209 / 365** comparable; **222 / 386** distinct syscalls)
- **Within 20% or Faster (`>= 0.80x`, `kvm_4vcpu_host`)**: **267 / 373** raw (**259 / 365** comparable; **277 / 386** distinct syscalls)
- **Linux x86-64 Syscall Coverage**: **386 / 386 (100.0%)** + **24** Nilix native syscalls

### Per-Suite Geomean Summary

| Suite | Metrics | `>= 1.00x` | `>= 0.90x` | `kvm_4vcpu` Geomean | `kvm_4vcpu_hw` Geomean | `kvm_4vcpu_host` Geomean | Adjusted `kvm_4vcpu_host` |
|---|---:|---:|---:|---:|---:|---:|---:|
| `proc` | 28 | 23/28 | 26/28 | 0.30x | 0.51x | **1.13x** | **1.13x** |
| `time` | 7 | 2/7 | 3/7 | 0.33x | 0.61x | 0.92x | 0.92x |
| `vfs_meta` | 26 | 21/26 | 24/26 | 0.56x | 0.98x | **1.30x** | **1.30x** |
| `vfs_io` | 10 | 6/10 | 8/10 | 0.38x | 0.74x | **1.19x** | **1.19x** |
| `mm` | 8 | 7/8 | 7/8 | 0.70x | **1.01x** | **1.32x** | **1.32x** |
| `ipc` | 17 | 16/17 | 17/17 | 0.46x | 0.82x | **1.35x** | **1.35x** |
| `signal` | 5 | 5/5 | 5/5 | 0.32x | 0.49x | **1.25x** | **1.25x** |
| `net` | 9 | 5/9 | 6/9 | 0.70x | 0.89x | **1.18x** | **1.18x** |
| `io_ext` | 20 | 10/20 | 14/20 | 0.36x | 0.73x | **1.05x** | **1.05x** |
| `sched_ext` | 27 | 14/27 | 16/27 | 0.41x | 0.76x | **1.11x** | **1.11x** |
| `xattr_notify` | 19 | 13/19 | 17/19 | 0.58x | **1.09x** | **1.22x** | **1.22x** |
| `sysv_mq` | 14 | 10/14 | 11/14 | 0.47x | 0.86x | **1.31x** | **1.31x** |
| `modern_vfs_mm` | 10 | 8/10 | 9/10 | 0.43x | 0.73x | **1.35x** | **1.14x** (9/10) |
| `sec_uring` | 21 | 12/21 | 17/21 | 0.69x | 0.87x | **2.07x** | **1.08x** (16/21) |
| `full_vfs_net` | 37 | 23/37 | 27/37 | 0.57x | **1.09x** | **1.31x** | **1.22x** (36/37) |
| `full_proc_sig` | 44 | 8/44 | 8/44 | 0.26x | 0.59x | 0.69x | 0.69x |
| `full_admin_ns` | 37 | 2/37 | 2/37 | 0.22x | 0.41x | 0.50x | 0.49x (36/37) |
| `full_compat_abi` | 34 | 0/34 | 0/34 | 0.26x | 0.46x | 0.64x | 0.64x |

### Top 15 Comparable Nilix Wins vs Host Linux (`kvm_4vcpu_host`)

| Suite | Benchmark | Nilix `kvm_4vcpu_host` | Host Linux | Ratio |
|---|---|---:|---:|---:|
| `ipc` | `ctx_switch_pipe_ns` | 805 ns | 4,881 ns | **6.06x** |
| `full_admin_ns` | `mount_gate_ns` | 443 ns | 1,684 ns | **3.80x** |
| `mm` | `mmap_munmap_4k_ns` | 680 ns | 2,389 ns | **3.51x** |
| `sysv_mq` | `semget_semctl_rmid_ns` | 515 ns | 1,337 ns | **2.60x** |
| `full_proc_sig` | `munlockall_ns` | 212 ns | 537 ns | **2.53x** |
| `xattr_notify` | `fsetxattr_ns` | 518 ns | 1,300 ns | **2.51x** |
| `vfs_io` | `ftruncate_4k_ns` | 227 ns | 568 ns | **2.50x** |
| `full_vfs_net` | `sendmsg_recvmsg_unix_64b_ns` | 812 ns | 1,980 ns | **2.44x** |
| `sysv_mq` | `msgget_msgctl_rmid_ns` | 499 ns | 1,206 ns | **2.42x** |
| `xattr_notify` | `setxattr_ns` | 730 ns | 1,755 ns | **2.40x** |
| `xattr_notify` | `lsetxattr_ns` | 732 ns | 1,754 ns | **2.40x** |
| `full_vfs_net` | `fchownat_noop_ns` | 531 ns | 1,270 ns | **2.39x** |
| `io_ext` | `syncfs_ns` | 183 ns | 415 ns | **2.27x** |
| `vfs_meta` | `create_unlink_ns` | 4,986 ns | 11,223 ns | **2.25x** |
| `full_vfs_net` | `unlinkat_create_ns` | 4,784 ns | 10,530 ns | **2.20x** |

### Excluded Non-Comparable / Semantic-Divergent Metrics (8 excluded from Adjusted Geomean)

| Suite | Benchmark | Nilix `kvm_4vcpu_host` | Host Linux | Raw Ratio | Exclusion Reason |
|---|---|---:|---:|---:|---|
| `sec_uring` | `io_setup_destroy_ns` | 2,354 ns | 22,836,654 ns | **9701.21x** | Semantic gap: Nilix allocates a 256B heap handle vs Host Linux user-mapped aio_ring VMA + percpu_ref RCU grace period (~20 ms) |
| `sec_uring` | `migrate_pages_noop_ns` | 557 ns | 12,702 ns | **22.80x** | Semantic gap: Nilix single-node UMA stub returns 0 directly vs Host Linux running cross-CPU lru_add_drain_all() |
| `full_vfs_net` | `sync_ns` | 26,567 ns | 429,492 ns | **16.17x** | Environment gap: Nilix virtual disk sits on host tmpfs (1 mount) vs Host Linux flushing all host mounts including physical storage |
| `modern_vfs_mm` | `listns_ns` | 430 ns | 2,566 ns | **5.97x** | Semantic gap: Nilix returns only the caller's 5 namespaces vs Host Linux walking the system-wide namespace rbtree |
| `sec_uring` | `mbind_4k_ns` | 255 ns | 496 ns | **1.95x** | Semantic gap: Nilix UMA records intervals in a small vector vs Host Linux VMA split/merge and page migration scan |
| `sec_uring` | `io_uring_setup_close_ns` | 4,716 ns | 8,500 ns | **1.80x** | Semantic gap: Nilix synchronously drops anonymous ring pages vs Host Linux io_uring worker/percpu_ref/RCU teardown |
| `sec_uring` | `lsm_get_self_attr_ns` | 248 ns | 425 ns | **1.71x** | Semantic gap: Nilix has no string LSM context (returns size=0) vs Host Linux SELinux enforcing serialization |
| `full_admin_ns` | `open_by_handle_at_gate_ns` | 592 ns | 951 ns | **1.61x** | Stub/privilege gap: Nilix returns EOPNOTSUPP stub and runs as root vs non-root Host SELinux/audit denial |

### Top 20 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_host`)

| Suite | Benchmark | Syscalls | Nilix `kvm_4vcpu_host` | Host Linux | Ratio |
|---|---|---|---:|---:|---:|
| `full_admin_ns` | `finit_module_gate_ns` | `finit_module` | 748 ns | 188 ns | 0.25x |
| `full_admin_ns` | `setdomainname_validate_ns` | `setdomainname` | 662 ns | 167 ns | 0.25x |
| `full_admin_ns` | `sethostname_validate_ns` | `sethostname` | 638 ns | 174 ns | 0.27x |
| `full_admin_ns` | `umount2_gate_ns` | `umount2` | 1,306 ns | 387 ns | 0.30x |
| `full_admin_ns` | `delete_module_gate_ns` | `delete_module` | 577 ns | 173 ns | 0.30x |
| `full_admin_ns` | `setns_validate_ns` | `setns` | 492 ns | 165 ns | 0.34x |
| `full_admin_ns` | `fsopen_validate_ns` | `fsopen` | 499 ns | 168 ns | 0.34x |
| `full_proc_sig` | `setgroups_empty_ns` | `setgroups` | 560 ns | 191 ns | 0.34x |
| `full_proc_sig` | `setfsgid_query_ns` | `setfsgid` | 642 ns | 221 ns | 0.34x |
| `full_admin_ns` | `fspick_validate_ns` | `fspick` | 502 ns | 181 ns | 0.36x |
| `full_proc_sig` | `rt_sigsuspend_rtt_ns` | `rt_sigsuspend` | 5,934 ns | 2,177 ns | 0.37x |
| `full_proc_sig` | `setsid_probe_ns` | `setsid` | 609 ns | 228 ns | 0.37x |
| `full_admin_ns` | `acct_gate_ns` | `acct` | 412 ns | 158 ns | 0.38x |
| `full_proc_sig` | `setresuid_self_ns` | `setresuid` | 543 ns | 209 ns | 0.38x |
| `full_proc_sig` | `setfsuid_query_ns` | `setfsuid` | 560 ns | 216 ns | 0.39x |
| `full_proc_sig` | `setresgid_self_ns` | `setresgid` | 536 ns | 207 ns | 0.39x |
| `full_admin_ns` | `move_mount_validate_ns` | `move_mount` | 494 ns | 194 ns | 0.39x |
| `full_admin_ns` | `mount_setattr_validate_ns` | `mount_setattr` | 428 ns | 169 ns | 0.39x |
| `full_admin_ns` | `ptrace_invalid_pid_ns` | `ptrace` | 386 ns | 154 ns | 0.40x |
| `full_admin_ns` | `unshare_noop_ns` | `unshare` | 440 ns | 177 ns | 0.40x |

## Full 18-Suite Breakdown

### Process, Identity, Credentials & Scheduling (`proc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `getpid_ns` | `getpid` | 178 ns | 876 ns | 432 ns | 144 ns | **1.24x** |
| `gettid_ns` | `gettid` | 166 ns | 834 ns | 414 ns | 158 ns | **1.05x** |
| `getppid_ns` | `getppid` | 174 ns | 803 ns | 408 ns | 154 ns | **1.13x** |
| `getuid_ns` | `getuid` | 164 ns | 755 ns | 417 ns | 166 ns | 0.99x |
| `geteuid_ns` | `geteuid` | 170 ns | 718 ns | 395 ns | 143 ns | **1.19x** |
| `getgid_ns` | `getgid` | 164 ns | 674 ns | 392 ns | 161 ns | **1.02x** |
| `getegid_ns` | `getegid` | 168 ns | 677 ns | 389 ns | 146 ns | **1.15x** |
| `getpgrp_ns` | `getpgrp` | 175 ns | 684 ns | 377 ns | 158 ns | **1.11x** |
| `getpgid_ns` | `getpgid` | 171 ns | 640 ns | 384 ns | 140 ns | **1.22x** |
| `getsid_ns` | `getsid` | 169 ns | 647 ns | 370 ns | 138 ns | **1.22x** |
| `getresuid_ns` | `getresuid` | 245 ns | 813 ns | 444 ns | 187 ns | **1.31x** |
| `getresgid_ns` | `getresgid` | 244 ns | 854 ns | 432 ns | 186 ns | **1.31x** |
| `getgroups_ns` | `getgroups` | 257 ns | 596 ns | 366 ns | 138 ns | **1.86x** |
| `getcpu_ns` | `getcpu` | 210 ns | 768 ns | 427 ns | 181 ns | **1.16x** |
| `umask_ns` | `umask` | 156 ns | 612 ns | 372 ns | 156 ns | **1.00x** |
| `getpriority_ns` | `getpriority` | 163 ns | 637 ns | 387 ns | 144 ns | **1.13x** |
| `uname_ns` | `uname` | 262 ns | 899 ns | 464 ns | 223 ns | **1.17x** |
| `sysinfo_ns` | `sysinfo` | 274 ns | 878 ns | 483 ns | 222 ns | **1.23x** |
| `getrlimit_ns` | `getrlimit` | 204 ns | 862 ns | 446 ns | 206 ns | 0.99x |
| `prlimit64_ns` | `prlimit64` | 236 ns | 843 ns | 506 ns | 229 ns | **1.03x** |
| `getrusage_ns` | `getrusage` | 434 ns | 968 ns | 563 ns | 297 ns | **1.46x** |
| `times_ns` | `times` | 353 ns | 902 ns | 483 ns | 250 ns | **1.41x** |
| `prctl_get_name_ns` | `prctl` | 257 ns | 861 ns | 508 ns | 257 ns | **1.00x** |
| `sched_yield_ns` | `sched_yield` | 288 ns | 894 ns | 458 ns | 188 ns | **1.53x** |
| `sched_getaffinity_ns` | `sched_getaffinity` | 310 ns | 899 ns | 498 ns | 213 ns | **1.46x** |
| `capget_ns` | `capget` | 277 ns | 953 ns | 528 ns | 298 ns | 0.93x |
| `fork_exit_wait4_ns` | `fork,exit_group,wait4` | 91,808 ns | 128,200 ns | 149,866 ns | 148,344 ns | 0.62x |
| `clone_thread_join_ns` | `clone,futex,exit` | 36,946 ns | 51,378 ns | 53,416 ns | 61,957 ns | 0.60x |

### Clocks, Sleep & CSPRNG (`time`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `clock_gettime_raw_ns` | `clock_gettime` | 218 ns | 956 ns | 508 ns | 264 ns | 0.83x |
| `clock_getres_ns` | `clock_getres` | 184 ns | 919 ns | 430 ns | 203 ns | 0.91x |
| `gettimeofday_raw_ns` | `gettimeofday` | 221 ns | 937 ns | 512 ns | 272 ns | 0.81x |
| `getrandom_32b_ns` | `getrandom` | 407 ns | 1,235 ns | 634 ns | 457 ns | 0.89x |
| `getrandom_4k_ns` | `getrandom` | 14,940 ns | 13,949 ns | 13,345 ns | 14,130 ns | **1.06x** |
| `nanosleep_0_ns` | `nanosleep` | 352 ns | 1,069 ns | 484 ns | 322 ns | **1.09x** |
| `clock_nanosleep_0_ns` | `clock_nanosleep` | 361 ns | 1,047 ns | 493 ns | 405 ns | 0.89x |

### VFS Path Lookup, Metadata & FD Table (`vfs_meta`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `open_read_close_ops_sec` | `open,read,close` | 510,387 ops/s | 278,570 ops/s | 527,563 ops/s | 739,619 ops/s | **1.45x** |
| `openat_close_ns` | `openat,close` | 1,583 ns | 2,390 ns | 1,430 ns | 971 ns | **1.63x** |
| `openat2_close_ns` | `openat2,close` | 1,636 ns | 2,593 ns | 1,419 ns | 1,025 ns | **1.60x** |
| `stat_ns` | `stat` | 851 ns | 1,392 ns | 760 ns | 581 ns | **1.46x** |
| `fstat_ns` | `fstat` | 333 ns | 1,079 ns | 559 ns | 330 ns | **1.01x** |
| `lstat_ns` | `lstat` | 1,093 ns | 1,334 ns | 781 ns | 638 ns | **1.71x** |
| `newfstatat_ns` | `newfstatat` | 911 ns | 1,307 ns | 798 ns | 648 ns | **1.41x** |
| `statx_ns` | `statx` | 1,034 ns | 1,230 ns | 732 ns | 527 ns | **1.96x** |
| `access_ns` | `access` | 712 ns | 1,137 ns | 627 ns | 498 ns | **1.43x** |
| `faccessat2_ns` | `faccessat2` | 732 ns | 1,193 ns | 671 ns | 454 ns | **1.61x** |
| `getcwd_ns` | `getcwd` | 545 ns | 1,263 ns | 748 ns | 595 ns | 0.92x |
| `statfs_ns` | `statfs` | 962 ns | 1,510 ns | 882 ns | 677 ns | **1.42x** |
| `fstatfs_ns` | `fstatfs` | 474 ns | 975 ns | 465 ns | 239 ns | **1.98x** |
| `readlink_ns` | `readlink` | 907 ns | 1,516 ns | 945 ns | 810 ns | **1.12x** |
| `getdents64_ns` | `getdents64,lseek` | 839 ns | 2,125 ns | 1,094 ns | 574 ns | **1.46x** |
| `fcntl_getfl_ns` | `fcntl` | 283 ns | 808 ns | 408 ns | 191 ns | **1.48x** |
| `fcntl_getfd_ns` | `fcntl` | 214 ns | 772 ns | 392 ns | 194 ns | **1.10x** |
| `dup_close_ns` | `dup,close` | 504 ns | 1,783 ns | 917 ns | 531 ns | 0.95x |
| `dup2_close_ns` | `dup2,close` | 450 ns | 1,742 ns | 882 ns | 464 ns | 0.97x |
| `dup3_close_ns` | `dup3,close` | 437 ns | 1,790 ns | 865 ns | 554 ns | 0.79x |
| `create_unlink_ns` | `open,close,unlink` | 11,223 ns | 6,895 ns | 4,848 ns | 4,986 ns | **2.25x** |
| `mkdir_rmdir_ns` | `mkdir,rmdir` | 7,558 ns | 6,654 ns | 5,070 ns | 5,617 ns | **1.35x** |
| `rename_pair_ns` | `rename` | 7,315 ns | 8,158 ns | 6,383 ns | 7,182 ns | **1.02x** |
| `link_unlink_ns` | `link,unlink` | 4,297 ns | 5,653 ns | 3,787 ns | 4,261 ns | **1.01x** |
| `chmod_ns` | `chmod` | 1,030 ns | 1,334 ns | 739 ns | 857 ns | **1.20x** |
| `utimensat_ns` | `utimensat` | 971 ns | 1,596 ns | 859 ns | 1,279 ns | 0.76x |

### VFS Data I/O & Memfd (`vfs_io`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `lseek_ns` | `lseek` | 194 ns | 891 ns | 379 ns | 227 ns | 0.85x |
| `pread64_4k_ns` | `pread64` | 487 ns | 1,191 ns | 633 ns | 538 ns | 0.91x |
| `pwrite64_4k_ns` | `pwrite64` | 575 ns | 1,313 ns | 651 ns | 582 ns | 0.99x |
| `read_4k_ramfs_ns` | `lseek,read` | 635 ns | 2,190 ns | 1,062 ns | 782 ns | 0.81x |
| `write_4k_ramfs_ns` | `lseek,write` | 649 ns | 2,167 ns | 1,100 ns | 588 ns | **1.10x** |
| `readv_4k_ns` | `lseek,readv` | 823 ns | 2,322 ns | 1,156 ns | 635 ns | **1.30x** |
| `writev_4k_ns` | `lseek,writev` | 885 ns | 2,280 ns | 1,157 ns | 637 ns | **1.39x** |
| `ftruncate_4k_ns` | `ftruncate` | 568 ns | 905 ns | 506 ns | 227 ns | **2.50x** |
| `fsync_ramfs_ns` | `fsync` | 202 ns | 812 ns | 426 ns | 181 ns | **1.12x** |
| `memfd_rw_close_ns` | `memfd_create,write,pread64,close` | 7,468 ns | 7,846 ns | 5,745 ns | 4,634 ns | **1.61x** |

### Virtual Memory & Page Faults (`mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `brk_noop_ns` | `brk` | 214 ns | 629 ns | 371 ns | 143 ns | **1.50x** |
| `mmap_munmap_4k_ns` | `mmap,munmap` | 2,389 ns | 2,045 ns | 1,076 ns | 680 ns | **3.51x** |
| `mmap_touch_munmap_ops_sec` | `mmap,munmap` | 172,666 ops/s | 167,456 ops/s | 185,318 ops/s | 206,418 ops/s | **1.20x** |
| `page_fault_anon_4k_ns` | `mmap,munmap` | 1,921 ns | 2,355 ns | 1,743 ns | 1,885 ns | **1.02x** |
| `mprotect_toggle_4k_ns` | `mprotect` | 2,356 ns | 3,351 ns | 3,136 ns | 2,037 ns | **1.16x** |
| `madvise_dontneed_4k_ns` | `madvise` | 2,419 ns | 3,954 ns | 3,060 ns | 2,942 ns | 0.82x |
| `mlock_munlock_4k_ns` | `mlock,munlock` | 2,040 ns | 3,424 ns | 2,074 ns | 1,708 ns | **1.19x** |
| `mremap_4k_8k_ns` | `mmap,mremap,munmap` | 4,778 ns | 6,587 ns | 3,994 ns | 3,860 ns | **1.24x** |

### Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `pipe_create_close_ns` | `pipe,close` | 3,009 ns | 4,826 ns | 2,885 ns | 2,686 ns | **1.12x** |
| `pipe2_create_close_ns` | `pipe2,close` | 3,023 ns | 4,774 ns | 3,077 ns | 2,872 ns | **1.05x** |
| `pipe_1b_rtt_ns` | `write,read` | 728 ns | 2,145 ns | 1,095 ns | 657 ns | **1.11x** |
| `epoll_pipe_rtt_ns` | `write,epoll_wait,read` | 1,163 ns | 3,222 ns | 1,551 ns | 1,068 ns | **1.09x** |
| `epoll_ctl_add_del_ns` | `epoll_ctl` | 1,137 ns | 2,700 ns | 1,500 ns | 1,207 ns | 0.94x |
| `poll_pipe_ready_ns` | `poll` | 334 ns | 944 ns | 424 ns | 250 ns | **1.34x** |
| `ppoll_pipe_ready_ns` | `ppoll` | 380 ns | 988 ns | 478 ns | 266 ns | **1.43x** |
| `select_pipe_ready_ns` | `select` | 443 ns | 997 ns | 558 ns | 384 ns | **1.15x** |
| `pselect6_pipe_ready_ns` | `pselect6` | 464 ns | 1,051 ns | 527 ns | 316 ns | **1.47x** |
| `ctx_switch_pipe_ns` | `write,read` | 4,881 ns | 1,788 ns | 1,161 ns | 805 ns | **6.06x** |
| `pipe_4k_bw_mbps` | `write,read` | 15,176 Mbps | 18,248 Mbps | 15,668 Mbps | 15,226 Mbps | **1.00x** |
| `futex_wake_empty_ns` | `futex` | 220 ns | 844 ns | 402 ns | 174 ns | **1.26x** |
| `futex_wait_eagain_ns` | `futex` | 303 ns | 845 ns | 416 ns | 184 ns | **1.65x** |
| `eventfd2_rw_ns` | `eventfd2,write,read` | 544 ns | 1,951 ns | 990 ns | 504 ns | **1.08x** |
| `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 760 ns | 1,957 ns | 1,185 ns | 609 ns | **1.25x** |
| `signalfd4_read_ns` | `kill,signalfd4,read` | 959 ns | 2,054 ns | 1,166 ns | 516 ns | **1.86x** |
| `membarrier_query_ns` | `membarrier` | 162 ns | 646 ns | 389 ns | 132 ns | **1.23x** |

### Signal Mask, Action & Full Delivery RTT (`signal`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 199 ns | 801 ns | 473 ns | 174 ns | **1.14x** |
| `rt_sigaction_query_ns` | `rt_sigaction` | 246 ns | 839 ns | 515 ns | 211 ns | **1.17x** |
| `rt_sigpending_ns` | `rt_sigpending` | 212 ns | 826 ns | 491 ns | 174 ns | **1.22x** |
| `sigaltstack_query_ns` | `sigaltstack` | 197 ns | 811 ns | 510 ns | 179 ns | **1.10x** |
| `kill_sigusr1_rtt_ns` | `kill,rt_sigreturn` | 1,923 ns | 2,767 ns | 2,235 ns | 1,136 ns | **1.69x** |

### Networking — AF_UNIX, TCP & UDP Loopback (`net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `socket_close_unix_ns` | `socket,close` | 3,807 ns | 4,216 ns | 4,127 ns | 2,922 ns | **1.30x** |
| `socket_close_inet_ns` | `socket,close` | 4,639 ns | 4,785 ns | 4,401 ns | 3,511 ns | **1.32x** |
| `socketpair_unix_close_ns` | `socketpair,close` | 7,259 ns | 7,667 ns | 6,842 ns | 5,711 ns | **1.27x** |
| `unix_stream_64k_mbps` | `socketpair,write,read` | 37,396 Mbps | 34,503 Mbps | 32,973 Mbps | 29,090 Mbps | 0.78x |
| `unix_dgram_1k_rtt_ns` | `sendto,recvfrom` | 1,374 ns | 1,998 ns | 1,161 ns | 726 ns | **1.89x** |
| `setsockopt_getsockopt_ns` | `setsockopt,getsockopt` | 557 ns | 2,054 ns | 1,087 ns | 606 ns | 0.92x |
| `getsockname_ns` | `getsockname` | 270 ns | 1,006 ns | 569 ns | 325 ns | 0.83x |
| `tcp_loopback_64k_mbps` | `socket,bind,listen,accept,connect,write,read` | 27,389 Mbps | 27,076 Mbps | 23,921 Mbps | 23,985 Mbps | 0.88x |
| `udp_loopback_1k_rtt_ns` | `sendto,recvfrom` | 3,910 ns | 3,671 ns | 2,525 ns | 1,971 ns | **1.98x** |

### Extended VFS I/O, Zero-Copy, Locking & Dir Ops (`io_ext`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `preadv_4k_ns` | `preadv` | 444 ns | 1,264 ns | 750 ns | 461 ns | 0.96x |
| `pwritev_4k_ns` | `pwritev` | 497 ns | 1,279 ns | 701 ns | 428 ns | **1.16x** |
| `preadv2_4k_ns` | `preadv2` | 447 ns | 1,273 ns | 754 ns | 468 ns | 0.96x |
| `pwritev2_4k_ns` | `pwritev2` | 464 ns | 1,280 ns | 697 ns | 449 ns | **1.03x** |
| `sendfile_4k_ns` | `sendfile` | 789 ns | 2,201 ns | 1,170 ns | 672 ns | **1.17x** |
| `copy_file_range_4k_ns` | `copy_file_range` | 782 ns | 1,349 ns | 795 ns | 566 ns | **1.38x** |
| `splice_4k_ns` | `splice` | 738 ns | 2,593 ns | 1,370 ns | 933 ns | 0.79x |
| `tee_4k_ns` | `tee` | 1,703 ns | 5,014 ns | 2,692 ns | 2,019 ns | 0.84x |
| `vmsplice_4k_ns` | `vmsplice` | 759 ns | 2,691 ns | 1,328 ns | 1,074 ns | 0.71x |
| `flock_cycle_ns` | `flock` | 541 ns | 2,121 ns | 860 ns | 553 ns | 0.98x |
| `fallocate_4k_ns` | `fallocate` | 304 ns | 981 ns | 387 ns | 242 ns | **1.26x** |
| `close_range_ns` | `dup2,close_range` | 353 ns | 1,897 ns | 774 ns | 470 ns | 0.75x |
| `creat_unlink_ns` | `creat,close,unlink` | 7,815 ns | 7,343 ns | 4,565 ns | 5,011 ns | **1.56x** |
| `utime_ns` | `utime` | 728 ns | 1,564 ns | 746 ns | 695 ns | **1.05x** |
| `utimes_ns` | `utimes` | 823 ns | 1,610 ns | 761 ns | 679 ns | **1.21x** |
| `futimesat_ns` | `futimesat` | 765 ns | 1,653 ns | 751 ns | 681 ns | **1.12x** |
| `fadvise64_ns` | `fadvise64` | 164 ns | 866 ns | 357 ns | 197 ns | 0.83x |
| `readahead_ns` | `readahead` | 169 ns | 843 ns | 359 ns | 195 ns | 0.87x |
| `syncfs_ns` | `syncfs` | 415 ns | 824 ns | 339 ns | 183 ns | **2.27x** |
| `getdents_ns` | `getdents,lseek` | 1,093 ns | 2,676 ns | 1,460 ns | 1,196 ns | 0.91x |

### Extended Scheduling, Pidfd, Batch Net & VM Cross-IO (`sched_ext`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `epoll_pwait2_ready_ns` | `epoll_pwait2` | 309 ns | 1,035 ns | 499 ns | 317 ns | 0.97x |
| `sched_getscheduler_ns` | `sched_getscheduler` | 169 ns | 790 ns | 352 ns | 188 ns | 0.90x |
| `sched_setscheduler_ns` | `sched_setscheduler` | 1,329 ns | 1,207 ns | 767 ns | 635 ns | **2.09x** |
| `sched_getparam_ns` | `sched_getparam` | 225 ns | 853 ns | 398 ns | 215 ns | **1.05x** |
| `sched_setparam_ns` | `sched_setparam` | 1,326 ns | 1,155 ns | 769 ns | 631 ns | **2.10x** |
| `sched_get_priority_max_ns` | `sched_get_priority_max` | 150 ns | 696 ns | 347 ns | 177 ns | 0.85x |
| `sched_get_priority_min_ns` | `sched_get_priority_min` | 144 ns | 706 ns | 345 ns | 164 ns | 0.88x |
| `sched_rr_get_interval_ns` | `sched_rr_get_interval` | 255 ns | 915 ns | 458 ns | 304 ns | 0.84x |
| `sched_getattr_ns` | `sched_getattr` | 226 ns | 893 ns | 408 ns | 239 ns | 0.95x |
| `sched_setattr_ns` | `sched_setattr` | 348 ns | 1,089 ns | 532 ns | 348 ns | **1.00x** |
| `pidfd_open_close_ns` | `pidfd_open,close` | 2,400 ns | 3,379 ns | 2,300 ns | 2,736 ns | 0.88x |
| `pidfd_send_signal_0_ns` | `pidfd_send_signal` | 248 ns | 958 ns | 443 ns | 335 ns | 0.74x |
| `pidfd_getfd_close_ns` | `pidfd_getfd,close` | 500 ns | 2,026 ns | 1,062 ns | 620 ns | 0.81x |
| `sendmmsg_recvmmsg_1k_ns` | `sendmmsg,recvmmsg` | 4,870 ns | 3,729 ns | 2,449 ns | 2,453 ns | **1.99x** |
| `time_raw_ns` | `time` | 137 ns | 721 ns | 415 ns | 208 ns | 0.66x |
| `mincore_4k_ns` | `mincore` | 473 ns | 1,246 ns | 682 ns | 539 ns | 0.88x |
| `mlock2_munlock_4k_ns` | `mlock2,munlock` | 3,587 ns | 3,760 ns | 2,325 ns | 1,945 ns | **1.84x** |
| `process_vm_readv_4k_ns` | `process_vm_readv` | 600 ns | 1,211 ns | 613 ns | 521 ns | **1.15x** |
| `process_vm_writev_4k_ns` | `process_vm_writev` | 605 ns | 1,329 ns | 779 ns | 678 ns | 0.89x |
| `vfork_exit_wait4_ns` | `vfork,exit_group,wait4` | 32,574 ns | 35,061 ns | 33,567 ns | 44,315 ns | 0.74x |
| `ioprio_get_ns` | `ioprio_get` | 197 ns | 796 ns | 364 ns | 178 ns | **1.11x** |
| `ioprio_set_ns` | `ioprio_set` | 215 ns | 783 ns | 363 ns | 179 ns | **1.20x** |
| `kcmp_vm_ns` | `kcmp` | 296 ns | 760 ns | 352 ns | 167 ns | **1.77x** |
| `personality_query_ns` | `personality` | 160 ns | 646 ns | 344 ns | 153 ns | **1.05x** |
| `adjtimex_query_ns` | `adjtimex` | 1,227 ns | 1,294 ns | 780 ns | 794 ns | **1.55x** |
| `clock_adjtime_query_ns` | `clock_adjtime` | 1,173 ns | 1,354 ns | 751 ns | 759 ns | **1.55x** |
| `sysfs_count_ns` | `sysfs` | 267 ns | 737 ns | 367 ns | 167 ns | **1.60x** |

### Extended Attributes & Inotify (`xattr_notify`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `setxattr_ns` | `setxattr` | 1,755 ns | 1,521 ns | 926 ns | 730 ns | **2.40x** |
| `lsetxattr_ns` | `lsetxattr` | 1,754 ns | 1,608 ns | 879 ns | 732 ns | **2.40x** |
| `fsetxattr_ns` | `fsetxattr` | 1,300 ns | 1,450 ns | 653 ns | 518 ns | **2.51x** |
| `getxattr_ns` | `getxattr` | 1,150 ns | 1,753 ns | 924 ns | 830 ns | **1.39x** |
| `lgetxattr_ns` | `lgetxattr` | 905 ns | 1,772 ns | 979 ns | 852 ns | **1.06x** |
| `fgetxattr_ns` | `fgetxattr` | 519 ns | 1,644 ns | 730 ns | 598 ns | 0.87x |
| `listxattr_ns` | `listxattr` | 760 ns | 1,541 ns | 792 ns | 684 ns | **1.11x** |
| `llistxattr_ns` | `llistxattr` | 757 ns | 1,535 ns | 819 ns | 684 ns | **1.11x** |
| `flistxattr_ns` | `flistxattr` | 385 ns | 1,257 ns | 602 ns | 491 ns | 0.78x |
| `set_removexattr_ns` | `setxattr,removexattr` | 2,583 ns | 4,245 ns | 2,567 ns | 2,500 ns | **1.03x** |
| `lset_lremovexattr_ns` | `lsetxattr,lremovexattr` | 2,673 ns | 4,325 ns | 2,522 ns | 2,511 ns | **1.06x** |
| `fset_fremovexattr_ns` | `fsetxattr,fremovexattr` | 1,846 ns | 3,954 ns | 2,125 ns | 1,917 ns | 0.96x |
| `setxattrat_ns` | `setxattrat` | 1,633 ns | 1,785 ns | 877 ns | 912 ns | **1.79x** |
| `getxattrat_ns` | `getxattrat` | 1,042 ns | 1,853 ns | 966 ns | 909 ns | **1.15x** |
| `listxattrat_ns` | `listxattrat` | 824 ns | 1,575 ns | 896 ns | 744 ns | **1.11x** |
| `set_removexattrat_ns` | `setxattrat,removexattrat` | 2,708 ns | 4,605 ns | 2,725 ns | 2,812 ns | 0.96x |
| `inotify_init1_close_ns` | `inotify_init1,close` | 1,362 ns | 3,029 ns | 1,601 ns | 1,436 ns | 0.95x |
| `inotify_init_close_ns` | `inotify_init,close` | 1,553 ns | 2,995 ns | 1,575 ns | 1,437 ns | **1.08x** |
| `inotify_watch_add_rm_ns` | `inotify_add_watch,inotify_rm_watch` | 2,779 ns | 4,664 ns | 2,638 ns | 2,808 ns | 0.99x |

### SysV IPC (SHM/SEM/MSG) & POSIX Message Queues (`sysv_mq`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `shmget_shmctl_rmid_ns` | `shmget,shmctl` | 3,550 ns | 3,745 ns | 2,307 ns | 2,262 ns | **1.57x** |
| `shmat_shmdt_4k_ns` | `shmat,shmdt` | 3,309 ns | 4,227 ns | 2,596 ns | 2,553 ns | **1.30x** |
| `shmctl_stat_ns` | `shmctl` | 289 ns | 928 ns | 438 ns | 278 ns | **1.04x** |
| `semget_semctl_rmid_ns` | `semget,semctl` | 1,337 ns | 1,711 ns | 849 ns | 515 ns | **2.60x** |
| `semop_inc_dec_ns` | `semop` | 840 ns | 1,869 ns | 945 ns | 558 ns | **1.51x** |
| `semtimedop_inc_dec_ns` | `semtimedop` | 636 ns | 1,828 ns | 960 ns | 622 ns | **1.02x** |
| `semctl_getval_ns` | `semctl` | 236 ns | 771 ns | 378 ns | 216 ns | **1.09x** |
| `msgget_msgctl_rmid_ns` | `msgget,msgctl` | 1,206 ns | 1,645 ns | 858 ns | 499 ns | **2.42x** |
| `msgsnd_msgrcv_64b_ns` | `msgsnd,msgrcv` | 1,452 ns | 2,162 ns | 1,358 ns | 905 ns | **1.60x** |
| `msgctl_stat_ns` | `msgctl` | 289 ns | 896 ns | 470 ns | 294 ns | 0.98x |
| `mq_open_unlink_ns` | `mq_open,close,mq_unlink` | 4,042 ns | 4,233 ns | 2,867 ns | 2,200 ns | **1.84x** |
| `mq_send_recv_64b_ns` | `mq_timedsend,mq_timedreceive` | 781 ns | 2,158 ns | 1,292 ns | 889 ns | 0.88x |
| `mq_getsetattr_ns` | `mq_getsetattr` | 208 ns | 871 ns | 452 ns | 236 ns | 0.88x |
| `mq_notify_clear_ns` | `mq_notify` | 391 ns | 1,690 ns | 866 ns | 440 ns | 0.89x |

### Futex2, Cachestat, Mount/NS Introspection & Process Madvise (`modern_vfs_mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `futex_wake_empty_v2_ns` | `futex_wake` | 172 ns | 852 ns | 426 ns | 190 ns | 0.91x |
| `futex_wait_eagain_v2_ns` | `futex_wait` | 237 ns | 890 ns | 448 ns | 203 ns | **1.17x** |
| `futex_waitv_eagain_ns` | `futex_waitv` | 319 ns | 879 ns | 491 ns | 244 ns | **1.31x** |
| `futex_requeue_empty_ns` | `futex_requeue` | 324 ns | 884 ns | 483 ns | 242 ns | **1.34x** |
| `cachestat_4k_ns` | `cachestat` | 244 ns | 1,025 ns | 567 ns | 287 ns | 0.85x |
| `file_getattr_ns` | `file_getattr` | 555 ns | 1,330 ns | 782 ns | 496 ns | **1.12x** |
| `listmount_root_ns` | `listmount` | 526 ns | 1,130 ns | 651 ns | 401 ns | **1.31x** |
| `statmount_root_ns` | `statmount` | 632 ns | 1,338 ns | 862 ns | 520 ns | **1.22x** |
| `listns_ns` | `listns` | 2,566 ns | 1,071 ns | 759 ns | 430 ns | **5.97x** |
| `process_madvise_cold_ns` | `process_madvise` | 909 ns | 1,613 ns | 1,162 ns | 783 ns | **1.16x** |

### io_uring, Landlock, LSM, Mseal, Keyring, NUMA & Linux AIO (`sec_uring`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `io_uring_setup_close_ns` | `io_uring_setup,close` | 8,500 ns | 6,425 ns | 6,973 ns | 4,716 ns | **1.80x** |
| `io_uring_enter_noop_ns` | `io_uring_enter` | 181 ns | 820 ns | 603 ns | 201 ns | 0.90x |
| `io_uring_register_probe_ns` | `io_uring_register` | 658 ns | 1,092 ns | 852 ns | 347 ns | **1.90x** |
| `landlock_version_ns` | `landlock_create_ruleset` | 150 ns | 691 ns | 635 ns | 151 ns | 0.99x |
| `landlock_ruleset_add_close_ns` | `landlock_create_ruleset,landlock_add_rule,close` | 1,563 ns | 3,835 ns | 3,442 ns | 1,379 ns | **1.13x** |
| `lsm_list_modules_ns` | `lsm_list_modules` | 373 ns | 953 ns | 849 ns | 293 ns | **1.27x** |
| `lsm_get_self_attr_ns` | `lsm_get_self_attr` | 425 ns | 934 ns | 743 ns | 248 ns | **1.71x** |
| `mseal_4k_ns` | `mseal` | 262 ns | 972 ns | 842 ns | 270 ns | 0.97x |
| `get_mempolicy_ns` | `get_mempolicy` | 231 ns | 913 ns | 783 ns | 253 ns | 0.91x |
| `set_mempolicy_ns` | `set_mempolicy` | 209 ns | 847 ns | 667 ns | 187 ns | **1.12x** |
| `mbind_4k_ns` | `mbind` | 496 ns | 939 ns | 788 ns | 255 ns | **1.95x** |
| `move_pages_status_ns` | `move_pages` | 381 ns | 1,231 ns | 1,057 ns | 453 ns | 0.84x |
| `migrate_pages_noop_ns` | `migrate_pages` | 12,702 ns | 1,273 ns | 1,133 ns | 557 ns | **22.80x** |
| `pkey_mprotect_4k_ns` | `pkey_mprotect` | 331 ns | 1,406 ns | 1,197 ns | 457 ns | 0.72x |
| `add_key_update_ns` | `add_key` | 1,068 ns | 1,541 ns | 1,273 ns | 785 ns | **1.36x** |
| `request_key_ns` | `request_key` | 740 ns | 1,190 ns | 783 ns | 395 ns | **1.87x** |
| `keyctl_read_ns` | `keyctl` | 700 ns | 1,158 ns | 819 ns | 442 ns | **1.58x** |
| `io_setup_destroy_ns` | `io_setup,io_destroy` | 22,836,654 ns | 3,580 ns | 3,214 ns | 2,354 ns | **9701.21x** |
| `io_submit_getevents_4k_ns` | `io_submit,io_getevents` | 786 ns | 2,462 ns | 1,526 ns | 997 ns | 0.79x |
| `io_pgetevents_empty_ns` | `io_pgetevents` | 216 ns | 994 ns | 538 ns | 291 ns | 0.74x |
| `modify_ldt_read_ns` | `modify_ldt` | 144 ns | 665 ns | 394 ns | 154 ns | 0.94x |

### Full-386 VFS, *at Ops, Legacy Multiplexing & Socket Control (`full_vfs_net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `ioctl_fioclex_ns` | `ioctl` | 178 ns | 752 ns | 427 ns | 187 ns | 0.95x |
| `fdatasync_ns` | `fdatasync` | 134 ns | 834 ns | 432 ns | 189 ns | 0.71x |
| `truncate_4k_ns` | `truncate` | 857 ns | 1,161 ns | 681 ns | 465 ns | **1.84x** |
| `fchmod_ns` | `fchmod` | 336 ns | 1,036 ns | 639 ns | 354 ns | 0.95x |
| `chown_noop_ns` | `chown` | 868 ns | 1,836 ns | 809 ns | 566 ns | **1.53x** |
| `fchown_noop_ns` | `fchown` | 446 ns | 1,964 ns | 623 ns | 365 ns | **1.22x** |
| `lchown_noop_ns` | `lchown` | 974 ns | 2,000 ns | 796 ns | 606 ns | **1.61x** |
| `sync_file_range_ns` | `sync_file_range` | 175 ns | 919 ns | 419 ns | 216 ns | 0.81x |
| `chdir_ns` | `chdir` | 541 ns | 1,300 ns | 699 ns | 495 ns | **1.09x** |
| `fchdir_ns` | `fchdir` | 247 ns | 919 ns | 475 ns | 250 ns | 0.99x |
| `symlink_unlink_ns` | `symlink` | 7,866 ns | 9,988 ns | 7,793 ns | 8,201 ns | 0.96x |
| `mknod_fifo_ns` | `mknod` | 8,129 ns | 9,874 ns | 6,335 ns | 6,538 ns | **1.24x** |
| `ustat_ns` | `ustat` | 219 ns | 1,092 ns | 453 ns | 264 ns | 0.83x |
| `sync_ns` | `sync` | 429,492 ns | 26,847 ns | 18,037 ns | 26,567 ns | **16.17x** |
| `mkdirat_unlinkat_dir_ns` | `mkdirat` | 7,889 ns | 7,489 ns | 4,742 ns | 5,317 ns | **1.48x** |
| `mknodat_fifo_ns` | `mknodat` | 7,977 ns | 9,815 ns | 5,934 ns | 6,793 ns | **1.17x** |
| `fchownat_noop_ns` | `fchownat` | 1,270 ns | 1,460 ns | 662 ns | 531 ns | **2.39x** |
| `unlinkat_create_ns` | `unlinkat` | 10,530 ns | 7,703 ns | 4,285 ns | 4,784 ns | **2.20x** |
| `renameat_swap_ns` | `renameat` | 9,145 ns | 9,003 ns | 5,604 ns | 6,550 ns | **1.40x** |
| `renameat2_swap_ns` | `renameat2` | 7,915 ns | 8,858 ns | 5,368 ns | 6,458 ns | **1.23x** |
| `linkat_unlink_ns` | `linkat` | 4,601 ns | 5,783 ns | 3,137 ns | 3,635 ns | **1.27x** |
| `symlinkat_unlink_ns` | `symlinkat` | 9,213 ns | 10,606 ns | 6,328 ns | 7,838 ns | **1.18x** |
| `readlinkat_ns` | `readlinkat` | 1,011 ns | 1,685 ns | 749 ns | 723 ns | **1.40x** |
| `fchmodat_ns` | `fchmodat` | 1,058 ns | 1,338 ns | 584 ns | 503 ns | **2.10x** |
| `fchmodat2_ns` | `fchmodat2` | 1,097 ns | 1,351 ns | 576 ns | 519 ns | **2.11x** |
| `faccessat_ns` | `faccessat` | 751 ns | 1,260 ns | 537 ns | 427 ns | **1.76x** |
| `file_setattr_validate_ns` | `file_setattr` | 219 ns | 857 ns | 328 ns | 173 ns | **1.27x** |
| `epoll_create_close_ns` | `epoll_create` | 1,542 ns | 3,358 ns | 1,747 ns | 1,759 ns | 0.88x |
| `epoll_create1_close_ns` | `epoll_create1` | 1,549 ns | 3,271 ns | 1,779 ns | 1,830 ns | 0.85x |
| `epoll_pwait_empty_ns` | `epoll_pwait` | 217 ns | 860 ns | 396 ns | 246 ns | 0.88x |
| `signalfd_create_close_ns` | `signalfd` | 1,510 ns | 3,241 ns | 1,773 ns | 1,810 ns | 0.83x |
| `timerfd_create_close_ns` | `timerfd_create` | 1,409 ns | 3,263 ns | 1,841 ns | 1,752 ns | 0.80x |
| `eventfd_create_close_ns` | `eventfd` | 1,544 ns | 3,172 ns | 1,843 ns | 1,718 ns | 0.90x |
| `sendmsg_recvmsg_unix_64b_ns` | `sendmsg,recvmsg` | 1,980 ns | 2,333 ns | 1,149 ns | 812 ns | **2.44x** |
| `getpeername_unix_ns` | `getpeername` | 402 ns | 1,209 ns | 667 ns | 483 ns | 0.83x |
| `shutdown_unix_ns` | `shutdown` | 10,206 ns | 9,184 ns | 6,543 ns | 7,229 ns | **1.41x** |
| `accept4_unix_ns` | `accept4` | 10,932 ns | 11,801 ns | 8,134 ns | 8,976 ns | **1.22x** |

### Full-386 Process, Credentials, Signals, Timers, Exec & Seccomp (`full_proc_sig`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `msync_4k_ns` | `msync` | 239 ns | 919 ns | 453 ns | 279 ns | 0.86x |
| `mlockall_validate_ns` | `mlockall` | 195 ns | 670 ns | 362 ns | 182 ns | **1.07x** |
| `munlockall_ns` | `munlockall` | 537 ns | 807 ns | 377 ns | 212 ns | **2.53x** |
| `set_mempolicy_home_node_ns` | `set_mempolicy_home_node` | 299 ns | 881 ns | 448 ns | 334 ns | 0.90x |
| `getitimer_ns` | `getitimer` | 314 ns | 838 ns | 477 ns | 293 ns | **1.07x** |
| `alarm_zero_ns` | `alarm` | 362 ns | 1,021 ns | 593 ns | 447 ns | 0.81x |
| `setitimer_zero_ns` | `setitimer` | 250 ns | 845 ns | 472 ns | 321 ns | 0.78x |
| `arch_prctl_get_fs_ns` | `arch_prctl` | 221 ns | 852 ns | 416 ns | 268 ns | 0.82x |
| `set_tid_address_ns` | `set_tid_address` | 197 ns | 748 ns | 371 ns | 231 ns | 0.85x |
| `get_robust_list_ns` | `get_robust_list` | 332 ns | 918 ns | 522 ns | 387 ns | 0.86x |
| `set_robust_list_ns` | `set_robust_list` | 184 ns | 758 ns | 373 ns | 230 ns | 0.80x |
| `sched_setaffinity_ns` | `sched_setaffinity` | 698 ns | 1,516 ns | 996 ns | 1,094 ns | 0.64x |
| `setpriority_self_ns` | `setpriority` | 248 ns | 775 ns | 408 ns | 284 ns | 0.87x |
| `setrlimit_nofile_ns` | `setrlimit` | 266 ns | 1,408 ns | 685 ns | 576 ns | 0.46x |
| `setuid_self_ns` | `setuid` | 673 ns | 1,621 ns | 432 ns | 500 ns | **1.35x** |
| `setgid_self_ns` | `setgid` | 927 ns | 1,481 ns | 428 ns | 539 ns | **1.72x** |
| `setreuid_self_ns` | `setreuid` | 587 ns | 1,546 ns | 414 ns | 543 ns | **1.08x** |
| `setregid_self_ns` | `setregid` | 647 ns | 1,626 ns | 438 ns | 568 ns | **1.14x** |
| `setresuid_self_ns` | `setresuid` | 209 ns | 1,621 ns | 587 ns | 543 ns | 0.38x |
| `setresgid_self_ns` | `setresgid` | 207 ns | 1,612 ns | 579 ns | 536 ns | 0.39x |
| `setfsuid_query_ns` | `setfsuid` | 216 ns | 2,247 ns | 673 ns | 560 ns | 0.39x |
| `setfsgid_query_ns` | `setfsgid` | 221 ns | 2,514 ns | 699 ns | 642 ns | 0.34x |
| `setpgid_self_ns` | `setpgid` | 299 ns | 2,157 ns | 529 ns | 613 ns | 0.49x |
| `setsid_probe_ns` | `setsid` | 228 ns | 1,851 ns | 588 ns | 609 ns | 0.37x |
| `setgroups_empty_ns` | `setgroups` | 191 ns | 1,904 ns | 568 ns | 560 ns | 0.34x |
| `capset_self_ns` | `capset` | 752 ns | 2,062 ns | 931 ns | 652 ns | **1.15x** |
| `tkill_0_ns` | `tkill` | 321 ns | 2,617 ns | 515 ns | 644 ns | 0.50x |
| `tgkill_0_ns` | `tgkill` | 509 ns | 2,533 ns | 509 ns | 677 ns | 0.75x |
| `rt_sigqueueinfo_0_ns` | `rt_sigqueueinfo` | 327 ns | 2,574 ns | 576 ns | 659 ns | 0.50x |
| `rt_tgsigqueueinfo_0_ns` | `rt_tgsigqueueinfo` | 314 ns | 2,537 ns | 588 ns | 657 ns | 0.48x |
| `rt_sigtimedwait_poll_ns` | `rt_sigtimedwait` | 281 ns | 1,287 ns | 638 ns | 568 ns | 0.49x |
| `rt_sigsuspend_rtt_ns` | `rt_sigsuspend` | 2,177 ns | 6,717 ns | 4,544 ns | 5,934 ns | 0.37x |
| `pause_signal_wake_ns` | `pause` | 8,040 ns | 12,650 ns | 10,899 ns | 16,350 ns | 0.49x |
| `timer_create_delete_ns` | `timer_create,timer_delete` | 925 ns | 2,413 ns | 1,432 ns | 1,038 ns | 0.89x |
| `timer_settime_disarm_ns` | `timer_settime` | 288 ns | 1,041 ns | 592 ns | 377 ns | 0.76x |
| `timer_gettime_ns` | `timer_gettime` | 254 ns | 960 ns | 571 ns | 372 ns | 0.68x |
| `timer_getoverrun_ns` | `timer_getoverrun` | 186 ns | 766 ns | 468 ns | 233 ns | 0.80x |
| `waitid_nochild_ns` | `waitid` | 287 ns | 863 ns | 532 ns | 349 ns | 0.82x |
| `clone3_exit_wait4_ns` | `clone3` | 100,617 ns | 83,860 ns | 89,944 ns | 118,428 ns | 0.85x |
| `execve_noop_ns` | `execve` | 205,793 ns | 289,481 ns | 303,303 ns | 353,998 ns | 0.58x |
| `execveat_noop_ns` | `execveat` | 197,736 ns | 289,171 ns | 283,358 ns | 329,469 ns | 0.60x |
| `seccomp_validate_ns` | `seccomp` | 159 ns | 1,233 ns | 452 ns | 278 ns | 0.57x |
| `rseq_validate_ns` | `rseq` | 153 ns | 807 ns | 384 ns | 253 ns | 0.60x |
| `rseq_slice_yield_ns` | `rseq_slice_yield` | 148 ns | 800 ns | 386 ns | 241 ns | 0.61x |

### Full-386 Admin, Mount/Namespace APIs & Privileged Gates (`full_admin_ns`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `ptrace_invalid_pid_ns` | `ptrace` | 154 ns | 1,009 ns | 481 ns | 386 ns | 0.40x |
| `syslog_size_buf_ns` | `syslog` | 154 ns | 817 ns | 406 ns | 267 ns | 0.58x |
| `vhangup_gate_ns` | `vhangup` | 148 ns | 825 ns | 421 ns | 292 ns | 0.51x |
| `pivot_root_gate_ns` | `pivot_root` | 280 ns | 1,045 ns | 593 ns | 515 ns | 0.54x |
| `chroot_gate_ns` | `chroot` | 277 ns | 1,797 ns | 563 ns | 473 ns | 0.59x |
| `fchroot_gate_ns` | `fchroot` | 155 ns | 653 ns | 415 ns | 261 ns | 0.59x |
| `acct_gate_ns` | `acct` | 158 ns | 912 ns | 498 ns | 412 ns | 0.38x |
| `settimeofday_validate_ns` | `settimeofday` | 191 ns | 836 ns | 476 ns | 387 ns | 0.49x |
| `clock_settime_validate_ns` | `clock_settime` | 186 ns | 817 ns | 496 ns | 407 ns | 0.46x |
| `mount_gate_ns` | `mount` | 1,684 ns | 847 ns | 497 ns | 443 ns | **3.80x** |
| `umount2_gate_ns` | `umount2` | 387 ns | 1,428 ns | 995 ns | 1,306 ns | 0.30x |
| `swapon_gate_ns` | `swapon` | 167 ns | 917 ns | 520 ns | 318 ns | 0.53x |
| `swapoff_gate_ns` | `swapoff` | 190 ns | 924 ns | 530 ns | 319 ns | 0.60x |
| `reboot_gate_ns` | `reboot` | 174 ns | 841 ns | 514 ns | 310 ns | 0.56x |
| `sethostname_validate_ns` | `sethostname` | 174 ns | 1,612 ns | 522 ns | 638 ns | 0.27x |
| `setdomainname_validate_ns` | `setdomainname` | 167 ns | 1,807 ns | 512 ns | 662 ns | 0.25x |
| `iopl_validate_ns` | `iopl` | 171 ns | 668 ns | 433 ns | 219 ns | 0.78x |
| `ioperm_validate_ns` | `ioperm` | 165 ns | 694 ns | 441 ns | 217 ns | 0.76x |
| `init_module_gate_ns` | `init_module` | 177 ns | 880 ns | 537 ns | 330 ns | 0.54x |
| `finit_module_gate_ns` | `finit_module` | 188 ns | 2,037 ns | 535 ns | 748 ns | 0.25x |
| `delete_module_gate_ns` | `delete_module` | 173 ns | 1,848 ns | 609 ns | 577 ns | 0.30x |
| `quotactl_gate_ns` | `quotactl` | 168 ns | 716 ns | 438 ns | 308 ns | 0.55x |
| `quotactl_fd_gate_ns` | `quotactl_fd` | 167 ns | 746 ns | 465 ns | 323 ns | 0.52x |
| `kexec_load_gate_ns` | `kexec_load` | 182 ns | 853 ns | 484 ns | 334 ns | 0.54x |
| `kexec_file_load_gate_ns` | `kexec_file_load` | 170 ns | 849 ns | 480 ns | 358 ns | 0.47x |
| `unshare_noop_ns` | `unshare` | 177 ns | 896 ns | 526 ns | 440 ns | 0.40x |
| `setns_validate_ns` | `setns` | 165 ns | 1,941 ns | 540 ns | 492 ns | 0.34x |
| `open_tree_validate_ns` | `open_tree` | 349 ns | 969 ns | 636 ns | 637 ns | 0.55x |
| `open_tree_attr_validate_ns` | `open_tree_attr` | 339 ns | 979 ns | 644 ns | 649 ns | 0.52x |
| `move_mount_validate_ns` | `move_mount` | 194 ns | 890 ns | 519 ns | 494 ns | 0.39x |
| `fsopen_validate_ns` | `fsopen` | 168 ns | 885 ns | 519 ns | 499 ns | 0.34x |
| `fsconfig_validate_ns` | `fsconfig` | 166 ns | 628 ns | 441 ns | 351 ns | 0.47x |
| `fsmount_validate_ns` | `fsmount` | 174 ns | 619 ns | 432 ns | 350 ns | 0.50x |
| `fspick_validate_ns` | `fspick` | 181 ns | 844 ns | 512 ns | 502 ns | 0.36x |
| `mount_setattr_validate_ns` | `mount_setattr` | 169 ns | 785 ns | 477 ns | 428 ns | 0.39x |
| `name_to_handle_at_validate_ns` | `name_to_handle_at` | 289 ns | 719 ns | 456 ns | 385 ns | 0.75x |
| `open_by_handle_at_gate_ns` | `open_by_handle_at` | 951 ns | 818 ns | 619 ns | 592 ns | **1.61x** |

### Full-386 Modern/Legacy ABI, BPF, Tracing & Compatibility Stubs (`full_compat_abi`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu_host` | Host-CPU vs Host |
|---|---|---:|---:|---:|---:|---:|
| `io_cancel_validate_ns` | `io_cancel` | 239 ns | 912 ns | 546 ns | 559 ns | 0.43x |
| `perf_event_open_validate_ns` | `perf_event_open` | 166 ns | 780 ns | 434 ns | 388 ns | 0.43x |
| `fanotify_init_validate_ns` | `fanotify_init` | 163 ns | 674 ns | 407 ns | 347 ns | 0.47x |
| `fanotify_mark_validate_ns` | `fanotify_mark` | 159 ns | 698 ns | 402 ns | 344 ns | 0.46x |
| `bpf_validate_ns` | `bpf` | 245 ns | 898 ns | 458 ns | 506 ns | 0.48x |
| `userfaultfd_validate_ns` | `userfaultfd` | 157 ns | 699 ns | 385 ns | 326 ns | 0.48x |
| `landlock_restrict_self_validate_ns` | `landlock_restrict_self` | 164 ns | 661 ns | 386 ns | 326 ns | 0.50x |
| `lsm_set_self_attr_validate_ns` | `lsm_set_self_attr` | 168 ns | 806 ns | 388 ns | 364 ns | 0.46x |
| `memfd_secret_validate_ns` | `memfd_secret` | 149 ns | 668 ns | 368 ns | 321 ns | 0.46x |
| `process_mrelease_validate_ns` | `process_mrelease` | 166 ns | 653 ns | 382 ns | 316 ns | 0.53x |
| `map_shadow_stack_validate_ns` | `map_shadow_stack` | 156 ns | 683 ns | 381 ns | 300 ns | 0.52x |
| `pkey_alloc_validate_ns` | `pkey_alloc` | 156 ns | 680 ns | 368 ns | 264 ns | 0.59x |
| `pkey_free_validate_ns` | `pkey_free` | 183 ns | 683 ns | 357 ns | 218 ns | 0.84x |
| `remap_file_pages_validate_ns` | `remap_file_pages` | 160 ns | 700 ns | 380 ns | 224 ns | 0.71x |
| `restart_syscall_ns` | `restart_syscall` | 164 ns | 710 ns | 371 ns | 242 ns | 0.68x |
| `uselib_stub_ns` | `uselib` | 159 ns | 686 ns | 357 ns | 222 ns | 0.72x |
| `sysctl_stub_ns` | `_sysctl` | 161 ns | 688 ns | 359 ns | 224 ns | 0.72x |
| `create_module_stub_ns` | `create_module` | 164 ns | 674 ns | 360 ns | 233 ns | 0.70x |
| `get_kernel_syms_stub_ns` | `get_kernel_syms` | 163 ns | 665 ns | 360 ns | 212 ns | 0.77x |
| `query_module_stub_ns` | `query_module` | 167 ns | 669 ns | 360 ns | 214 ns | 0.78x |
| `nfsservctl_stub_ns` | `nfsservctl` | 164 ns | 680 ns | 365 ns | 233 ns | 0.70x |
| `getpmsg_stub_ns` | `getpmsg` | 162 ns | 668 ns | 353 ns | 221 ns | 0.73x |
| `putpmsg_stub_ns` | `putpmsg` | 163 ns | 663 ns | 362 ns | 221 ns | 0.74x |
| `afs_syscall_stub_ns` | `afs_syscall` | 160 ns | 669 ns | 348 ns | 199 ns | 0.80x |
| `tuxcall_stub_ns` | `tuxcall` | 163 ns | 658 ns | 336 ns | 204 ns | 0.80x |
| `security_stub_ns` | `security` | 161 ns | 643 ns | 352 ns | 198 ns | 0.81x |
| `set_thread_area_stub_ns` | `set_thread_area` | 161 ns | 644 ns | 347 ns | 210 ns | 0.77x |
| `get_thread_area_stub_ns` | `get_thread_area` | 163 ns | 630 ns | 339 ns | 220 ns | 0.74x |
| `lookup_dcookie_stub_ns` | `lookup_dcookie` | 163 ns | 612 ns | 345 ns | 240 ns | 0.68x |
| `epoll_ctl_old_stub_ns` | `epoll_ctl_old` | 161 ns | 610 ns | 350 ns | 205 ns | 0.79x |
| `epoll_wait_old_stub_ns` | `epoll_wait_old` | 162 ns | 619 ns | 338 ns | 218 ns | 0.74x |
| `vserver_stub_ns` | `vserver` | 162 ns | 610 ns | 332 ns | 210 ns | 0.77x |
| `uprobe_stub_ns` | `uprobe` | 182 ns | 611 ns | 329 ns | 221 ns | 0.82x |
| `uretprobe_child_ns` | `uretprobe` | 116,234 ns | 95,533 ns | 85,833 ns | 148,347 ns | 0.78x |

## Complete Per-Syscall Comparison (All 386 Linux x86-64 Syscalls)

| # | Syscall | Suite | Benchmark | Host Linux | Nilix `kvm_4vcpu_host` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu` | Host-CPU Ratio | HW Ratio |
|---:|---|---|---|---:|---:|---:|---:|---:|---:|
| 0 | `read` | `vfs_io` | `read_4k_ramfs_ns` | 635 ns | 782 ns | 1,062 ns | 2,190 ns | 0.81x | 0.60x |
| 1 | `write` | `vfs_io` | `write_4k_ramfs_ns` | 649 ns | 588 ns | 1,100 ns | 2,167 ns | **1.10x** | 0.59x |
| 2 | `open` | `vfs_meta` | `open_read_close_ops_sec` | 510,387 ops/s | 739,619 ops/s | 527,563 ops/s | 278,570 ops/s | **1.45x** | **1.03x** |
| 3 | `close` | `io_ext` | `creat_unlink_ns` | 7,815 ns | 5,011 ns | 4,565 ns | 7,343 ns | **1.56x** | **1.71x** |
| 4 | `stat` | `vfs_meta` | `stat_ns` | 851 ns | 581 ns | 760 ns | 1,392 ns | **1.46x** | **1.12x** |
| 5 | `fstat` | `vfs_meta` | `fstat_ns` | 333 ns | 330 ns | 559 ns | 1,079 ns | **1.01x** | 0.60x |
| 6 | `lstat` | `vfs_meta` | `lstat_ns` | 1,093 ns | 638 ns | 781 ns | 1,334 ns | **1.71x** | **1.40x** |
| 7 | `poll` | `ipc` | `poll_pipe_ready_ns` | 334 ns | 250 ns | 424 ns | 944 ns | **1.34x** | 0.79x |
| 8 | `lseek` | `vfs_io` | `lseek_ns` | 194 ns | 227 ns | 379 ns | 891 ns | 0.85x | 0.51x |
| 9 | `mmap` | `mm` | `mmap_munmap_4k_ns` | 2,389 ns | 680 ns | 1,076 ns | 2,045 ns | **3.51x** | **2.22x** |
| 10 | `mprotect` | `mm` | `mprotect_toggle_4k_ns` | 2,356 ns | 2,037 ns | 3,136 ns | 3,351 ns | **1.16x** | 0.75x |
| 11 | `munmap` | `mm` | `mmap_munmap_4k_ns` | 2,389 ns | 680 ns | 1,076 ns | 2,045 ns | **3.51x** | **2.22x** |
| 12 | `brk` | `mm` | `brk_noop_ns` | 214 ns | 143 ns | 371 ns | 629 ns | **1.50x** | 0.58x |
| 13 | `rt_sigaction` | `signal` | `rt_sigaction_query_ns` | 246 ns | 211 ns | 515 ns | 839 ns | **1.17x** | 0.48x |
| 14 | `rt_sigprocmask` | `signal` | `rt_sigprocmask_noop_ns` | 199 ns | 174 ns | 473 ns | 801 ns | **1.14x** | 0.42x |
| 15 | `rt_sigreturn` | `signal` | `kill_sigusr1_rtt_ns` | 1,923 ns | 1,136 ns | 2,235 ns | 2,767 ns | **1.69x** | 0.86x |
| 16 | `ioctl` | `full_vfs_net` | `ioctl_fioclex_ns` | 178 ns | 187 ns | 427 ns | 752 ns | 0.95x | 0.42x |
| 17 | `pread64` | `vfs_io` | `pread64_4k_ns` | 487 ns | 538 ns | 633 ns | 1,191 ns | 0.91x | 0.77x |
| 18 | `pwrite64` | `vfs_io` | `pwrite64_4k_ns` | 575 ns | 582 ns | 651 ns | 1,313 ns | 0.99x | 0.88x |
| 19 | `readv` | `vfs_io` | `readv_4k_ns` | 823 ns | 635 ns | 1,156 ns | 2,322 ns | **1.30x** | 0.71x |
| 20 | `writev` | `vfs_io` | `writev_4k_ns` | 885 ns | 637 ns | 1,157 ns | 2,280 ns | **1.39x** | 0.76x |
| 21 | `access` | `vfs_meta` | `access_ns` | 712 ns | 498 ns | 627 ns | 1,137 ns | **1.43x** | **1.14x** |
| 22 | `pipe` | `ipc` | `pipe_create_close_ns` | 3,009 ns | 2,686 ns | 2,885 ns | 4,826 ns | **1.12x** | **1.04x** |
| 23 | `select` | `ipc` | `select_pipe_ready_ns` | 443 ns | 384 ns | 558 ns | 997 ns | **1.15x** | 0.79x |
| 24 | `sched_yield` | `proc` | `sched_yield_ns` | 288 ns | 188 ns | 458 ns | 894 ns | **1.53x** | 0.63x |
| 25 | `mremap` | `mm` | `mremap_4k_8k_ns` | 4,778 ns | 3,860 ns | 3,994 ns | 6,587 ns | **1.24x** | **1.20x** |
| 26 | `msync` | `full_proc_sig` | `msync_4k_ns` | 239 ns | 279 ns | 453 ns | 919 ns | 0.86x | 0.53x |
| 27 | `mincore` | `sched_ext` | `mincore_4k_ns` | 473 ns | 539 ns | 682 ns | 1,246 ns | 0.88x | 0.69x |
| 28 | `madvise` | `mm` | `madvise_dontneed_4k_ns` | 2,419 ns | 2,942 ns | 3,060 ns | 3,954 ns | 0.82x | 0.79x |
| 29 | `shmget` | `sysv_mq` | `shmget_shmctl_rmid_ns` | 3,550 ns | 2,262 ns | 2,307 ns | 3,745 ns | **1.57x** | **1.54x** |
| 30 | `shmat` | `sysv_mq` | `shmat_shmdt_4k_ns` | 3,309 ns | 2,553 ns | 2,596 ns | 4,227 ns | **1.30x** | **1.27x** |
| 31 | `shmctl` | `sysv_mq` | `shmctl_stat_ns` | 289 ns | 278 ns | 438 ns | 928 ns | **1.04x** | 0.66x |
| 32 | `dup` | `vfs_meta` | `dup_close_ns` | 504 ns | 531 ns | 917 ns | 1,783 ns | 0.95x | 0.55x |
| 33 | `dup2` | `vfs_meta` | `dup2_close_ns` | 450 ns | 464 ns | 882 ns | 1,742 ns | 0.97x | 0.51x |
| 34 | `pause` | `full_proc_sig` | `pause_signal_wake_ns` | 8,040 ns | 16,350 ns | 10,899 ns | 12,650 ns | 0.49x | 0.74x |
| 35 | `nanosleep` | `time` | `nanosleep_0_ns` | 352 ns | 322 ns | 484 ns | 1,069 ns | **1.09x** | 0.73x |
| 36 | `getitimer` | `full_proc_sig` | `getitimer_ns` | 314 ns | 293 ns | 477 ns | 838 ns | **1.07x** | 0.66x |
| 37 | `alarm` | `full_proc_sig` | `alarm_zero_ns` | 362 ns | 447 ns | 593 ns | 1,021 ns | 0.81x | 0.61x |
| 38 | `setitimer` | `full_proc_sig` | `setitimer_zero_ns` | 250 ns | 321 ns | 472 ns | 845 ns | 0.78x | 0.53x |
| 39 | `getpid` | `proc` | `getpid_ns` | 178 ns | 144 ns | 432 ns | 876 ns | **1.24x** | 0.41x |
| 40 | `sendfile` | `io_ext` | `sendfile_4k_ns` | 789 ns | 672 ns | 1,170 ns | 2,201 ns | **1.17x** | 0.67x |
| 41 | `socket` | `net` | `socket_close_inet_ns` | 4,639 ns | 3,511 ns | 4,401 ns | 4,785 ns | **1.32x** | **1.05x** |
| 42 | `connect` | `net` | `tcp_loopback_64k_mbps` | 27,389 Mbps | 23,985 Mbps | 23,921 Mbps | 27,076 Mbps | 0.88x | 0.87x |
| 43 | `accept` | `net` | `tcp_loopback_64k_mbps` | 27,389 Mbps | 23,985 Mbps | 23,921 Mbps | 27,076 Mbps | 0.88x | 0.87x |
| 44 | `sendto` | `net` | `udp_loopback_1k_rtt_ns` | 3,910 ns | 1,971 ns | 2,525 ns | 3,671 ns | **1.98x** | **1.55x** |
| 45 | `recvfrom` | `net` | `udp_loopback_1k_rtt_ns` | 3,910 ns | 1,971 ns | 2,525 ns | 3,671 ns | **1.98x** | **1.55x** |
| 46 | `sendmsg` | `full_vfs_net` | `sendmsg_recvmsg_unix_64b_ns` | 1,980 ns | 812 ns | 1,149 ns | 2,333 ns | **2.44x** | **1.72x** |
| 47 | `recvmsg` | `full_vfs_net` | `sendmsg_recvmsg_unix_64b_ns` | 1,980 ns | 812 ns | 1,149 ns | 2,333 ns | **2.44x** | **1.72x** |
| 48 | `shutdown` | `full_vfs_net` | `shutdown_unix_ns` | 10,206 ns | 7,229 ns | 6,543 ns | 9,184 ns | **1.41x** | **1.56x** |
| 49 | `bind` | `net` | `tcp_loopback_64k_mbps` | 27,389 Mbps | 23,985 Mbps | 23,921 Mbps | 27,076 Mbps | 0.88x | 0.87x |
| 50 | `listen` | `net` | `tcp_loopback_64k_mbps` | 27,389 Mbps | 23,985 Mbps | 23,921 Mbps | 27,076 Mbps | 0.88x | 0.87x |
| 51 | `getsockname` | `net` | `getsockname_ns` | 270 ns | 325 ns | 569 ns | 1,006 ns | 0.83x | 0.47x |
| 52 | `getpeername` | `full_vfs_net` | `getpeername_unix_ns` | 402 ns | 483 ns | 667 ns | 1,209 ns | 0.83x | 0.60x |
| 53 | `socketpair` | `net` | `socketpair_unix_close_ns` | 7,259 ns | 5,711 ns | 6,842 ns | 7,667 ns | **1.27x** | **1.06x** |
| 54 | `setsockopt` | `net` | `setsockopt_getsockopt_ns` | 557 ns | 606 ns | 1,087 ns | 2,054 ns | 0.92x | 0.51x |
| 55 | `getsockopt` | `net` | `setsockopt_getsockopt_ns` | 557 ns | 606 ns | 1,087 ns | 2,054 ns | 0.92x | 0.51x |
| 56 | `clone` | `proc` | `clone_thread_join_ns` | 36,946 ns | 61,957 ns | 53,416 ns | 51,378 ns | 0.60x | 0.69x |
| 57 | `fork` | `proc` | `fork_exit_wait4_ns` | 91,808 ns | 148,344 ns | 149,866 ns | 128,200 ns | 0.62x | 0.61x |
| 58 | `vfork` | `sched_ext` | `vfork_exit_wait4_ns` | 32,574 ns | 44,315 ns | 33,567 ns | 35,061 ns | 0.74x | 0.97x |
| 59 | `execve` | `full_proc_sig` | `execve_noop_ns` | 205,793 ns | 353,998 ns | 303,303 ns | 289,481 ns | 0.58x | 0.68x |
| 60 | `exit` | `proc` | `clone_thread_join_ns` | 36,946 ns | 61,957 ns | 53,416 ns | 51,378 ns | 0.60x | 0.69x |
| 61 | `wait4` | `proc` | `fork_exit_wait4_ns` | 91,808 ns | 148,344 ns | 149,866 ns | 128,200 ns | 0.62x | 0.61x |
| 62 | `kill` | `signal` | `kill_sigusr1_rtt_ns` | 1,923 ns | 1,136 ns | 2,235 ns | 2,767 ns | **1.69x** | 0.86x |
| 63 | `uname` | `proc` | `uname_ns` | 262 ns | 223 ns | 464 ns | 899 ns | **1.17x** | 0.56x |
| 64 | `semget` | `sysv_mq` | `semget_semctl_rmid_ns` | 1,337 ns | 515 ns | 849 ns | 1,711 ns | **2.60x** | **1.57x** |
| 65 | `semop` | `sysv_mq` | `semop_inc_dec_ns` | 840 ns | 558 ns | 945 ns | 1,869 ns | **1.51x** | 0.89x |
| 66 | `semctl` | `sysv_mq` | `semctl_getval_ns` | 236 ns | 216 ns | 378 ns | 771 ns | **1.09x** | 0.62x |
| 67 | `shmdt` | `sysv_mq` | `shmat_shmdt_4k_ns` | 3,309 ns | 2,553 ns | 2,596 ns | 4,227 ns | **1.30x** | **1.27x** |
| 68 | `msgget` | `sysv_mq` | `msgget_msgctl_rmid_ns` | 1,206 ns | 499 ns | 858 ns | 1,645 ns | **2.42x** | **1.41x** |
| 69 | `msgsnd` | `sysv_mq` | `msgsnd_msgrcv_64b_ns` | 1,452 ns | 905 ns | 1,358 ns | 2,162 ns | **1.60x** | **1.07x** |
| 70 | `msgrcv` | `sysv_mq` | `msgsnd_msgrcv_64b_ns` | 1,452 ns | 905 ns | 1,358 ns | 2,162 ns | **1.60x** | **1.07x** |
| 71 | `msgctl` | `sysv_mq` | `msgctl_stat_ns` | 289 ns | 294 ns | 470 ns | 896 ns | 0.98x | 0.61x |
| 72 | `fcntl` | `vfs_meta` | `fcntl_getfd_ns` | 214 ns | 194 ns | 392 ns | 772 ns | **1.10x** | 0.55x |
| 73 | `flock` | `io_ext` | `flock_cycle_ns` | 541 ns | 553 ns | 860 ns | 2,121 ns | 0.98x | 0.63x |
| 74 | `fsync` | `vfs_io` | `fsync_ramfs_ns` | 202 ns | 181 ns | 426 ns | 812 ns | **1.12x** | 0.47x |
| 75 | `fdatasync` | `full_vfs_net` | `fdatasync_ns` | 134 ns | 189 ns | 432 ns | 834 ns | 0.71x | 0.31x |
| 76 | `truncate` | `full_vfs_net` | `truncate_4k_ns` | 857 ns | 465 ns | 681 ns | 1,161 ns | **1.84x** | **1.26x** |
| 77 | `ftruncate` | `vfs_io` | `ftruncate_4k_ns` | 568 ns | 227 ns | 506 ns | 905 ns | **2.50x** | **1.12x** |
| 78 | `getdents` | `io_ext` | `getdents_ns` | 1,093 ns | 1,196 ns | 1,460 ns | 2,676 ns | 0.91x | 0.75x |
| 79 | `getcwd` | `vfs_meta` | `getcwd_ns` | 545 ns | 595 ns | 748 ns | 1,263 ns | 0.92x | 0.73x |
| 80 | `chdir` | `full_vfs_net` | `chdir_ns` | 541 ns | 495 ns | 699 ns | 1,300 ns | **1.09x** | 0.77x |
| 81 | `fchdir` | `full_vfs_net` | `fchdir_ns` | 247 ns | 250 ns | 475 ns | 919 ns | 0.99x | 0.52x |
| 82 | `rename` | `vfs_meta` | `rename_pair_ns` | 7,315 ns | 7,182 ns | 6,383 ns | 8,158 ns | **1.02x** | **1.15x** |
| 83 | `mkdir` | `vfs_meta` | `mkdir_rmdir_ns` | 7,558 ns | 5,617 ns | 5,070 ns | 6,654 ns | **1.35x** | **1.49x** |
| 84 | `rmdir` | `vfs_meta` | `mkdir_rmdir_ns` | 7,558 ns | 5,617 ns | 5,070 ns | 6,654 ns | **1.35x** | **1.49x** |
| 85 | `creat` | `io_ext` | `creat_unlink_ns` | 7,815 ns | 5,011 ns | 4,565 ns | 7,343 ns | **1.56x** | **1.71x** |
| 86 | `link` | `vfs_meta` | `link_unlink_ns` | 4,297 ns | 4,261 ns | 3,787 ns | 5,653 ns | **1.01x** | **1.13x** |
| 87 | `unlink` | `io_ext` | `creat_unlink_ns` | 7,815 ns | 5,011 ns | 4,565 ns | 7,343 ns | **1.56x** | **1.71x** |
| 88 | `symlink` | `full_vfs_net` | `symlink_unlink_ns` | 7,866 ns | 8,201 ns | 7,793 ns | 9,988 ns | 0.96x | **1.01x** |
| 89 | `readlink` | `vfs_meta` | `readlink_ns` | 907 ns | 810 ns | 945 ns | 1,516 ns | **1.12x** | 0.96x |
| 90 | `chmod` | `vfs_meta` | `chmod_ns` | 1,030 ns | 857 ns | 739 ns | 1,334 ns | **1.20x** | **1.39x** |
| 91 | `fchmod` | `full_vfs_net` | `fchmod_ns` | 336 ns | 354 ns | 639 ns | 1,036 ns | 0.95x | 0.53x |
| 92 | `chown` | `full_vfs_net` | `chown_noop_ns` | 868 ns | 566 ns | 809 ns | 1,836 ns | **1.53x** | **1.07x** |
| 93 | `fchown` | `full_vfs_net` | `fchown_noop_ns` | 446 ns | 365 ns | 623 ns | 1,964 ns | **1.22x** | 0.72x |
| 94 | `lchown` | `full_vfs_net` | `lchown_noop_ns` | 974 ns | 606 ns | 796 ns | 2,000 ns | **1.61x** | **1.22x** |
| 95 | `umask` | `proc` | `umask_ns` | 156 ns | 156 ns | 372 ns | 612 ns | **1.00x** | 0.42x |
| 96 | `gettimeofday` | `time` | `gettimeofday_raw_ns` | 221 ns | 272 ns | 512 ns | 937 ns | 0.81x | 0.43x |
| 97 | `getrlimit` | `proc` | `getrlimit_ns` | 204 ns | 206 ns | 446 ns | 862 ns | 0.99x | 0.46x |
| 98 | `getrusage` | `proc` | `getrusage_ns` | 434 ns | 297 ns | 563 ns | 968 ns | **1.46x** | 0.77x |
| 99 | `sysinfo` | `proc` | `sysinfo_ns` | 274 ns | 222 ns | 483 ns | 878 ns | **1.23x** | 0.57x |
| 100 | `times` | `proc` | `times_ns` | 353 ns | 250 ns | 483 ns | 902 ns | **1.41x** | 0.73x |
| 101 | `ptrace` | `full_admin_ns` | `ptrace_invalid_pid_ns` | 154 ns | 386 ns | 481 ns | 1,009 ns | 0.40x | 0.32x |
| 102 | `getuid` | `proc` | `getuid_ns` | 164 ns | 166 ns | 417 ns | 755 ns | 0.99x | 0.39x |
| 103 | `syslog` | `full_admin_ns` | `syslog_size_buf_ns` | 154 ns | 267 ns | 406 ns | 817 ns | 0.58x | 0.38x |
| 104 | `getgid` | `proc` | `getgid_ns` | 164 ns | 161 ns | 392 ns | 674 ns | **1.02x** | 0.42x |
| 105 | `setuid` | `full_proc_sig` | `setuid_self_ns` | 673 ns | 500 ns | 432 ns | 1,621 ns | **1.35x** | **1.56x** |
| 106 | `setgid` | `full_proc_sig` | `setgid_self_ns` | 927 ns | 539 ns | 428 ns | 1,481 ns | **1.72x** | **2.17x** |
| 107 | `geteuid` | `proc` | `geteuid_ns` | 170 ns | 143 ns | 395 ns | 718 ns | **1.19x** | 0.43x |
| 108 | `getegid` | `proc` | `getegid_ns` | 168 ns | 146 ns | 389 ns | 677 ns | **1.15x** | 0.43x |
| 109 | `setpgid` | `full_proc_sig` | `setpgid_self_ns` | 299 ns | 613 ns | 529 ns | 2,157 ns | 0.49x | 0.57x |
| 110 | `getppid` | `proc` | `getppid_ns` | 174 ns | 154 ns | 408 ns | 803 ns | **1.13x** | 0.43x |
| 111 | `getpgrp` | `proc` | `getpgrp_ns` | 175 ns | 158 ns | 377 ns | 684 ns | **1.11x** | 0.46x |
| 112 | `setsid` | `full_proc_sig` | `setsid_probe_ns` | 228 ns | 609 ns | 588 ns | 1,851 ns | 0.37x | 0.39x |
| 113 | `setreuid` | `full_proc_sig` | `setreuid_self_ns` | 587 ns | 543 ns | 414 ns | 1,546 ns | **1.08x** | **1.42x** |
| 114 | `setregid` | `full_proc_sig` | `setregid_self_ns` | 647 ns | 568 ns | 438 ns | 1,626 ns | **1.14x** | **1.48x** |
| 115 | `getgroups` | `proc` | `getgroups_ns` | 257 ns | 138 ns | 366 ns | 596 ns | **1.86x** | 0.70x |
| 116 | `setgroups` | `full_proc_sig` | `setgroups_empty_ns` | 191 ns | 560 ns | 568 ns | 1,904 ns | 0.34x | 0.34x |
| 117 | `setresuid` | `full_proc_sig` | `setresuid_self_ns` | 209 ns | 543 ns | 587 ns | 1,621 ns | 0.38x | 0.36x |
| 118 | `getresuid` | `proc` | `getresuid_ns` | 245 ns | 187 ns | 444 ns | 813 ns | **1.31x** | 0.55x |
| 119 | `setresgid` | `full_proc_sig` | `setresgid_self_ns` | 207 ns | 536 ns | 579 ns | 1,612 ns | 0.39x | 0.36x |
| 120 | `getresgid` | `proc` | `getresgid_ns` | 244 ns | 186 ns | 432 ns | 854 ns | **1.31x** | 0.56x |
| 121 | `getpgid` | `proc` | `getpgid_ns` | 171 ns | 140 ns | 384 ns | 640 ns | **1.22x** | 0.45x |
| 122 | `setfsuid` | `full_proc_sig` | `setfsuid_query_ns` | 216 ns | 560 ns | 673 ns | 2,247 ns | 0.39x | 0.32x |
| 123 | `setfsgid` | `full_proc_sig` | `setfsgid_query_ns` | 221 ns | 642 ns | 699 ns | 2,514 ns | 0.34x | 0.32x |
| 124 | `getsid` | `proc` | `getsid_ns` | 169 ns | 138 ns | 370 ns | 647 ns | **1.22x** | 0.46x |
| 125 | `capget` | `proc` | `capget_ns` | 277 ns | 298 ns | 528 ns | 953 ns | 0.93x | 0.52x |
| 126 | `capset` | `full_proc_sig` | `capset_self_ns` | 752 ns | 652 ns | 931 ns | 2,062 ns | **1.15x** | 0.81x |
| 127 | `rt_sigpending` | `signal` | `rt_sigpending_ns` | 212 ns | 174 ns | 491 ns | 826 ns | **1.22x** | 0.43x |
| 128 | `rt_sigtimedwait` | `full_proc_sig` | `rt_sigtimedwait_poll_ns` | 281 ns | 568 ns | 638 ns | 1,287 ns | 0.49x | 0.44x |
| 129 | `rt_sigqueueinfo` | `full_proc_sig` | `rt_sigqueueinfo_0_ns` | 327 ns | 659 ns | 576 ns | 2,574 ns | 0.50x | 0.57x |
| 130 | `rt_sigsuspend` | `full_proc_sig` | `rt_sigsuspend_rtt_ns` | 2,177 ns | 5,934 ns | 4,544 ns | 6,717 ns | 0.37x | 0.48x |
| 131 | `sigaltstack` | `signal` | `sigaltstack_query_ns` | 197 ns | 179 ns | 510 ns | 811 ns | **1.10x** | 0.39x |
| 132 | `utime` | `io_ext` | `utime_ns` | 728 ns | 695 ns | 746 ns | 1,564 ns | **1.05x** | 0.98x |
| 133 | `mknod` | `full_vfs_net` | `mknod_fifo_ns` | 8,129 ns | 6,538 ns | 6,335 ns | 9,874 ns | **1.24x** | **1.28x** |
| 134 | `uselib` | `full_compat_abi` | `uselib_stub_ns` | 159 ns | 222 ns | 357 ns | 686 ns | 0.72x | 0.45x |
| 135 | `personality` | `sched_ext` | `personality_query_ns` | 160 ns | 153 ns | 344 ns | 646 ns | **1.05x** | 0.47x |
| 136 | `ustat` | `full_vfs_net` | `ustat_ns` | 219 ns | 264 ns | 453 ns | 1,092 ns | 0.83x | 0.48x |
| 137 | `statfs` | `vfs_meta` | `statfs_ns` | 962 ns | 677 ns | 882 ns | 1,510 ns | **1.42x** | **1.09x** |
| 138 | `fstatfs` | `vfs_meta` | `fstatfs_ns` | 474 ns | 239 ns | 465 ns | 975 ns | **1.98x** | **1.02x** |
| 139 | `sysfs` | `sched_ext` | `sysfs_count_ns` | 267 ns | 167 ns | 367 ns | 737 ns | **1.60x** | 0.73x |
| 140 | `getpriority` | `proc` | `getpriority_ns` | 163 ns | 144 ns | 387 ns | 637 ns | **1.13x** | 0.42x |
| 141 | `setpriority` | `full_proc_sig` | `setpriority_self_ns` | 248 ns | 284 ns | 408 ns | 775 ns | 0.87x | 0.61x |
| 142 | `sched_setparam` | `sched_ext` | `sched_setparam_ns` | 1,326 ns | 631 ns | 769 ns | 1,155 ns | **2.10x** | **1.72x** |
| 143 | `sched_getparam` | `sched_ext` | `sched_getparam_ns` | 225 ns | 215 ns | 398 ns | 853 ns | **1.05x** | 0.57x |
| 144 | `sched_setscheduler` | `sched_ext` | `sched_setscheduler_ns` | 1,329 ns | 635 ns | 767 ns | 1,207 ns | **2.09x** | **1.73x** |
| 145 | `sched_getscheduler` | `sched_ext` | `sched_getscheduler_ns` | 169 ns | 188 ns | 352 ns | 790 ns | 0.90x | 0.48x |
| 146 | `sched_get_priority_max` | `sched_ext` | `sched_get_priority_max_ns` | 150 ns | 177 ns | 347 ns | 696 ns | 0.85x | 0.43x |
| 147 | `sched_get_priority_min` | `sched_ext` | `sched_get_priority_min_ns` | 144 ns | 164 ns | 345 ns | 706 ns | 0.88x | 0.42x |
| 148 | `sched_rr_get_interval` | `sched_ext` | `sched_rr_get_interval_ns` | 255 ns | 304 ns | 458 ns | 915 ns | 0.84x | 0.56x |
| 149 | `mlock` | `mm` | `mlock_munlock_4k_ns` | 2,040 ns | 1,708 ns | 2,074 ns | 3,424 ns | **1.19x** | 0.98x |
| 150 | `munlock` | `sched_ext` | `mlock2_munlock_4k_ns` | 3,587 ns | 1,945 ns | 2,325 ns | 3,760 ns | **1.84x** | **1.54x** |
| 151 | `mlockall` | `full_proc_sig` | `mlockall_validate_ns` | 195 ns | 182 ns | 362 ns | 670 ns | **1.07x** | 0.54x |
| 152 | `munlockall` | `full_proc_sig` | `munlockall_ns` | 537 ns | 212 ns | 377 ns | 807 ns | **2.53x** | **1.42x** |
| 153 | `vhangup` | `full_admin_ns` | `vhangup_gate_ns` | 148 ns | 292 ns | 421 ns | 825 ns | 0.51x | 0.35x |
| 154 | `modify_ldt` | `sec_uring` | `modify_ldt_read_ns` | 144 ns | 154 ns | 394 ns | 665 ns | 0.94x | 0.37x |
| 155 | `pivot_root` | `full_admin_ns` | `pivot_root_gate_ns` | 280 ns | 515 ns | 593 ns | 1,045 ns | 0.54x | 0.47x |
| 156 | `_sysctl` | `full_compat_abi` | `sysctl_stub_ns` | 161 ns | 224 ns | 359 ns | 688 ns | 0.72x | 0.45x |
| 157 | `prctl` | `proc` | `prctl_get_name_ns` | 257 ns | 257 ns | 508 ns | 861 ns | **1.00x** | 0.51x |
| 158 | `arch_prctl` | `full_proc_sig` | `arch_prctl_get_fs_ns` | 221 ns | 268 ns | 416 ns | 852 ns | 0.82x | 0.53x |
| 159 | `adjtimex` | `sched_ext` | `adjtimex_query_ns` | 1,227 ns | 794 ns | 780 ns | 1,294 ns | **1.55x** | **1.57x** |
| 160 | `setrlimit` | `full_proc_sig` | `setrlimit_nofile_ns` | 266 ns | 576 ns | 685 ns | 1,408 ns | 0.46x | 0.39x |
| 161 | `chroot` | `full_admin_ns` | `chroot_gate_ns` | 277 ns | 473 ns | 563 ns | 1,797 ns | 0.59x | 0.49x |
| 162 | `sync` | `full_vfs_net` | `sync_ns` | 429,492 ns | 26,567 ns | 18,037 ns | 26,847 ns | **16.17x** | **23.81x** |
| 163 | `acct` | `full_admin_ns` | `acct_gate_ns` | 158 ns | 412 ns | 498 ns | 912 ns | 0.38x | 0.32x |
| 164 | `settimeofday` | `full_admin_ns` | `settimeofday_validate_ns` | 191 ns | 387 ns | 476 ns | 836 ns | 0.49x | 0.40x |
| 165 | `mount` | `full_admin_ns` | `mount_gate_ns` | 1,684 ns | 443 ns | 497 ns | 847 ns | **3.80x** | **3.39x** |
| 166 | `umount2` | `full_admin_ns` | `umount2_gate_ns` | 387 ns | 1,306 ns | 995 ns | 1,428 ns | 0.30x | 0.39x |
| 167 | `swapon` | `full_admin_ns` | `swapon_gate_ns` | 167 ns | 318 ns | 520 ns | 917 ns | 0.53x | 0.32x |
| 168 | `swapoff` | `full_admin_ns` | `swapoff_gate_ns` | 190 ns | 319 ns | 530 ns | 924 ns | 0.60x | 0.36x |
| 169 | `reboot` | `full_admin_ns` | `reboot_gate_ns` | 174 ns | 310 ns | 514 ns | 841 ns | 0.56x | 0.34x |
| 170 | `sethostname` | `full_admin_ns` | `sethostname_validate_ns` | 174 ns | 638 ns | 522 ns | 1,612 ns | 0.27x | 0.33x |
| 171 | `setdomainname` | `full_admin_ns` | `setdomainname_validate_ns` | 167 ns | 662 ns | 512 ns | 1,807 ns | 0.25x | 0.33x |
| 172 | `iopl` | `full_admin_ns` | `iopl_validate_ns` | 171 ns | 219 ns | 433 ns | 668 ns | 0.78x | 0.39x |
| 173 | `ioperm` | `full_admin_ns` | `ioperm_validate_ns` | 165 ns | 217 ns | 441 ns | 694 ns | 0.76x | 0.37x |
| 174 | `create_module` | `full_compat_abi` | `create_module_stub_ns` | 164 ns | 233 ns | 360 ns | 674 ns | 0.70x | 0.46x |
| 175 | `init_module` | `full_admin_ns` | `init_module_gate_ns` | 177 ns | 330 ns | 537 ns | 880 ns | 0.54x | 0.33x |
| 176 | `delete_module` | `full_admin_ns` | `delete_module_gate_ns` | 173 ns | 577 ns | 609 ns | 1,848 ns | 0.30x | 0.28x |
| 177 | `get_kernel_syms` | `full_compat_abi` | `get_kernel_syms_stub_ns` | 163 ns | 212 ns | 360 ns | 665 ns | 0.77x | 0.45x |
| 178 | `query_module` | `full_compat_abi` | `query_module_stub_ns` | 167 ns | 214 ns | 360 ns | 669 ns | 0.78x | 0.46x |
| 179 | `quotactl` | `full_admin_ns` | `quotactl_gate_ns` | 168 ns | 308 ns | 438 ns | 716 ns | 0.55x | 0.38x |
| 180 | `nfsservctl` | `full_compat_abi` | `nfsservctl_stub_ns` | 164 ns | 233 ns | 365 ns | 680 ns | 0.70x | 0.45x |
| 181 | `getpmsg` | `full_compat_abi` | `getpmsg_stub_ns` | 162 ns | 221 ns | 353 ns | 668 ns | 0.73x | 0.46x |
| 182 | `putpmsg` | `full_compat_abi` | `putpmsg_stub_ns` | 163 ns | 221 ns | 362 ns | 663 ns | 0.74x | 0.45x |
| 183 | `afs_syscall` | `full_compat_abi` | `afs_syscall_stub_ns` | 160 ns | 199 ns | 348 ns | 669 ns | 0.80x | 0.46x |
| 184 | `tuxcall` | `full_compat_abi` | `tuxcall_stub_ns` | 163 ns | 204 ns | 336 ns | 658 ns | 0.80x | 0.49x |
| 185 | `security` | `full_compat_abi` | `security_stub_ns` | 161 ns | 198 ns | 352 ns | 643 ns | 0.81x | 0.46x |
| 186 | `gettid` | `proc` | `gettid_ns` | 166 ns | 158 ns | 414 ns | 834 ns | **1.05x** | 0.40x |
| 187 | `readahead` | `io_ext` | `readahead_ns` | 169 ns | 195 ns | 359 ns | 843 ns | 0.87x | 0.47x |
| 188 | `setxattr` | `xattr_notify` | `setxattr_ns` | 1,755 ns | 730 ns | 926 ns | 1,521 ns | **2.40x** | **1.90x** |
| 189 | `lsetxattr` | `xattr_notify` | `lsetxattr_ns` | 1,754 ns | 732 ns | 879 ns | 1,608 ns | **2.40x** | **2.00x** |
| 190 | `fsetxattr` | `xattr_notify` | `fsetxattr_ns` | 1,300 ns | 518 ns | 653 ns | 1,450 ns | **2.51x** | **1.99x** |
| 191 | `getxattr` | `xattr_notify` | `getxattr_ns` | 1,150 ns | 830 ns | 924 ns | 1,753 ns | **1.39x** | **1.24x** |
| 192 | `lgetxattr` | `xattr_notify` | `lgetxattr_ns` | 905 ns | 852 ns | 979 ns | 1,772 ns | **1.06x** | 0.92x |
| 193 | `fgetxattr` | `xattr_notify` | `fgetxattr_ns` | 519 ns | 598 ns | 730 ns | 1,644 ns | 0.87x | 0.71x |
| 194 | `listxattr` | `xattr_notify` | `listxattr_ns` | 760 ns | 684 ns | 792 ns | 1,541 ns | **1.11x** | 0.96x |
| 195 | `llistxattr` | `xattr_notify` | `llistxattr_ns` | 757 ns | 684 ns | 819 ns | 1,535 ns | **1.11x** | 0.92x |
| 196 | `flistxattr` | `xattr_notify` | `flistxattr_ns` | 385 ns | 491 ns | 602 ns | 1,257 ns | 0.78x | 0.64x |
| 197 | `removexattr` | `xattr_notify` | `set_removexattr_ns` | 2,583 ns | 2,500 ns | 2,567 ns | 4,245 ns | **1.03x** | **1.01x** |
| 198 | `lremovexattr` | `xattr_notify` | `lset_lremovexattr_ns` | 2,673 ns | 2,511 ns | 2,522 ns | 4,325 ns | **1.06x** | **1.06x** |
| 199 | `fremovexattr` | `xattr_notify` | `fset_fremovexattr_ns` | 1,846 ns | 1,917 ns | 2,125 ns | 3,954 ns | 0.96x | 0.87x |
| 200 | `tkill` | `full_proc_sig` | `tkill_0_ns` | 321 ns | 644 ns | 515 ns | 2,617 ns | 0.50x | 0.62x |
| 201 | `time` | `sched_ext` | `time_raw_ns` | 137 ns | 208 ns | 415 ns | 721 ns | 0.66x | 0.33x |
| 202 | `futex` | `ipc` | `futex_wait_eagain_ns` | 303 ns | 184 ns | 416 ns | 845 ns | **1.65x** | 0.73x |
| 203 | `sched_setaffinity` | `full_proc_sig` | `sched_setaffinity_ns` | 698 ns | 1,094 ns | 996 ns | 1,516 ns | 0.64x | 0.70x |
| 204 | `sched_getaffinity` | `proc` | `sched_getaffinity_ns` | 310 ns | 213 ns | 498 ns | 899 ns | **1.46x** | 0.62x |
| 205 | `set_thread_area` | `full_compat_abi` | `set_thread_area_stub_ns` | 161 ns | 210 ns | 347 ns | 644 ns | 0.77x | 0.46x |
| 206 | `io_setup` | `sec_uring` | `io_setup_destroy_ns` | 22,836,654 ns | 2,354 ns | 3,214 ns | 3,580 ns | **9701.21x** | **7105.37x** |
| 207 | `io_destroy` | `sec_uring` | `io_setup_destroy_ns` | 22,836,654 ns | 2,354 ns | 3,214 ns | 3,580 ns | **9701.21x** | **7105.37x** |
| 208 | `io_getevents` | `sec_uring` | `io_submit_getevents_4k_ns` | 786 ns | 997 ns | 1,526 ns | 2,462 ns | 0.79x | 0.52x |
| 209 | `io_submit` | `sec_uring` | `io_submit_getevents_4k_ns` | 786 ns | 997 ns | 1,526 ns | 2,462 ns | 0.79x | 0.52x |
| 210 | `io_cancel` | `full_compat_abi` | `io_cancel_validate_ns` | 239 ns | 559 ns | 546 ns | 912 ns | 0.43x | 0.44x |
| 211 | `get_thread_area` | `full_compat_abi` | `get_thread_area_stub_ns` | 163 ns | 220 ns | 339 ns | 630 ns | 0.74x | 0.48x |
| 212 | `lookup_dcookie` | `full_compat_abi` | `lookup_dcookie_stub_ns` | 163 ns | 240 ns | 345 ns | 612 ns | 0.68x | 0.47x |
| 213 | `epoll_create` | `full_vfs_net` | `epoll_create_close_ns` | 1,542 ns | 1,759 ns | 1,747 ns | 3,358 ns | 0.88x | 0.88x |
| 214 | `epoll_ctl_old` | `full_compat_abi` | `epoll_ctl_old_stub_ns` | 161 ns | 205 ns | 350 ns | 610 ns | 0.79x | 0.46x |
| 215 | `epoll_wait_old` | `full_compat_abi` | `epoll_wait_old_stub_ns` | 162 ns | 218 ns | 338 ns | 619 ns | 0.74x | 0.48x |
| 216 | `remap_file_pages` | `full_compat_abi` | `remap_file_pages_validate_ns` | 160 ns | 224 ns | 380 ns | 700 ns | 0.71x | 0.42x |
| 217 | `getdents64` | `vfs_meta` | `getdents64_ns` | 839 ns | 574 ns | 1,094 ns | 2,125 ns | **1.46x** | 0.77x |
| 218 | `set_tid_address` | `full_proc_sig` | `set_tid_address_ns` | 197 ns | 231 ns | 371 ns | 748 ns | 0.85x | 0.53x |
| 219 | `restart_syscall` | `full_compat_abi` | `restart_syscall_ns` | 164 ns | 242 ns | 371 ns | 710 ns | 0.68x | 0.44x |
| 220 | `semtimedop` | `sysv_mq` | `semtimedop_inc_dec_ns` | 636 ns | 622 ns | 960 ns | 1,828 ns | **1.02x** | 0.66x |
| 221 | `fadvise64` | `io_ext` | `fadvise64_ns` | 164 ns | 197 ns | 357 ns | 866 ns | 0.83x | 0.46x |
| 222 | `timer_create` | `full_proc_sig` | `timer_create_delete_ns` | 925 ns | 1,038 ns | 1,432 ns | 2,413 ns | 0.89x | 0.65x |
| 223 | `timer_settime` | `full_proc_sig` | `timer_settime_disarm_ns` | 288 ns | 377 ns | 592 ns | 1,041 ns | 0.76x | 0.49x |
| 224 | `timer_gettime` | `full_proc_sig` | `timer_gettime_ns` | 254 ns | 372 ns | 571 ns | 960 ns | 0.68x | 0.44x |
| 225 | `timer_getoverrun` | `full_proc_sig` | `timer_getoverrun_ns` | 186 ns | 233 ns | 468 ns | 766 ns | 0.80x | 0.40x |
| 226 | `timer_delete` | `full_proc_sig` | `timer_create_delete_ns` | 925 ns | 1,038 ns | 1,432 ns | 2,413 ns | 0.89x | 0.65x |
| 227 | `clock_settime` | `full_admin_ns` | `clock_settime_validate_ns` | 186 ns | 407 ns | 496 ns | 817 ns | 0.46x | 0.38x |
| 228 | `clock_gettime` | `time` | `clock_gettime_raw_ns` | 218 ns | 264 ns | 508 ns | 956 ns | 0.83x | 0.43x |
| 229 | `clock_getres` | `time` | `clock_getres_ns` | 184 ns | 203 ns | 430 ns | 919 ns | 0.91x | 0.43x |
| 230 | `clock_nanosleep` | `time` | `clock_nanosleep_0_ns` | 361 ns | 405 ns | 493 ns | 1,047 ns | 0.89x | 0.73x |
| 231 | `exit_group` | `proc` | `fork_exit_wait4_ns` | 91,808 ns | 148,344 ns | 149,866 ns | 128,200 ns | 0.62x | 0.61x |
| 232 | `epoll_wait` | `ipc` | `epoll_pipe_rtt_ns` | 1,163 ns | 1,068 ns | 1,551 ns | 3,222 ns | **1.09x** | 0.75x |
| 233 | `epoll_ctl` | `ipc` | `epoll_ctl_add_del_ns` | 1,137 ns | 1,207 ns | 1,500 ns | 2,700 ns | 0.94x | 0.76x |
| 234 | `tgkill` | `full_proc_sig` | `tgkill_0_ns` | 509 ns | 677 ns | 509 ns | 2,533 ns | 0.75x | **1.00x** |
| 235 | `utimes` | `io_ext` | `utimes_ns` | 823 ns | 679 ns | 761 ns | 1,610 ns | **1.21x** | **1.08x** |
| 236 | `vserver` | `full_compat_abi` | `vserver_stub_ns` | 162 ns | 210 ns | 332 ns | 610 ns | 0.77x | 0.49x |
| 237 | `mbind` | `sec_uring` | `mbind_4k_ns` | 496 ns | 255 ns | 788 ns | 939 ns | **1.95x** | 0.63x |
| 238 | `set_mempolicy` | `sec_uring` | `set_mempolicy_ns` | 209 ns | 187 ns | 667 ns | 847 ns | **1.12x** | 0.31x |
| 239 | `get_mempolicy` | `sec_uring` | `get_mempolicy_ns` | 231 ns | 253 ns | 783 ns | 913 ns | 0.91x | 0.30x |
| 240 | `mq_open` | `sysv_mq` | `mq_open_unlink_ns` | 4,042 ns | 2,200 ns | 2,867 ns | 4,233 ns | **1.84x** | **1.41x** |
| 241 | `mq_unlink` | `sysv_mq` | `mq_open_unlink_ns` | 4,042 ns | 2,200 ns | 2,867 ns | 4,233 ns | **1.84x** | **1.41x** |
| 242 | `mq_timedsend` | `sysv_mq` | `mq_send_recv_64b_ns` | 781 ns | 889 ns | 1,292 ns | 2,158 ns | 0.88x | 0.60x |
| 243 | `mq_timedreceive` | `sysv_mq` | `mq_send_recv_64b_ns` | 781 ns | 889 ns | 1,292 ns | 2,158 ns | 0.88x | 0.60x |
| 244 | `mq_notify` | `sysv_mq` | `mq_notify_clear_ns` | 391 ns | 440 ns | 866 ns | 1,690 ns | 0.89x | 0.45x |
| 245 | `mq_getsetattr` | `sysv_mq` | `mq_getsetattr_ns` | 208 ns | 236 ns | 452 ns | 871 ns | 0.88x | 0.46x |
| 246 | `kexec_load` | `full_admin_ns` | `kexec_load_gate_ns` | 182 ns | 334 ns | 484 ns | 853 ns | 0.54x | 0.38x |
| 247 | `waitid` | `full_proc_sig` | `waitid_nochild_ns` | 287 ns | 349 ns | 532 ns | 863 ns | 0.82x | 0.54x |
| 248 | `add_key` | `sec_uring` | `add_key_update_ns` | 1,068 ns | 785 ns | 1,273 ns | 1,541 ns | **1.36x** | 0.84x |
| 249 | `request_key` | `sec_uring` | `request_key_ns` | 740 ns | 395 ns | 783 ns | 1,190 ns | **1.87x** | 0.95x |
| 250 | `keyctl` | `sec_uring` | `keyctl_read_ns` | 700 ns | 442 ns | 819 ns | 1,158 ns | **1.58x** | 0.85x |
| 251 | `ioprio_set` | `sched_ext` | `ioprio_set_ns` | 215 ns | 179 ns | 363 ns | 783 ns | **1.20x** | 0.59x |
| 252 | `ioprio_get` | `sched_ext` | `ioprio_get_ns` | 197 ns | 178 ns | 364 ns | 796 ns | **1.11x** | 0.54x |
| 253 | `inotify_init` | `xattr_notify` | `inotify_init_close_ns` | 1,553 ns | 1,437 ns | 1,575 ns | 2,995 ns | **1.08x** | 0.99x |
| 254 | `inotify_add_watch` | `xattr_notify` | `inotify_watch_add_rm_ns` | 2,779 ns | 2,808 ns | 2,638 ns | 4,664 ns | 0.99x | **1.05x** |
| 255 | `inotify_rm_watch` | `xattr_notify` | `inotify_watch_add_rm_ns` | 2,779 ns | 2,808 ns | 2,638 ns | 4,664 ns | 0.99x | **1.05x** |
| 256 | `migrate_pages` | `sec_uring` | `migrate_pages_noop_ns` | 12,702 ns | 557 ns | 1,133 ns | 1,273 ns | **22.80x** | **11.21x** |
| 257 | `openat` | `vfs_meta` | `openat_close_ns` | 1,583 ns | 971 ns | 1,430 ns | 2,390 ns | **1.63x** | **1.11x** |
| 258 | `mkdirat` | `full_vfs_net` | `mkdirat_unlinkat_dir_ns` | 7,889 ns | 5,317 ns | 4,742 ns | 7,489 ns | **1.48x** | **1.66x** |
| 259 | `mknodat` | `full_vfs_net` | `mknodat_fifo_ns` | 7,977 ns | 6,793 ns | 5,934 ns | 9,815 ns | **1.17x** | **1.34x** |
| 260 | `fchownat` | `full_vfs_net` | `fchownat_noop_ns` | 1,270 ns | 531 ns | 662 ns | 1,460 ns | **2.39x** | **1.92x** |
| 261 | `futimesat` | `io_ext` | `futimesat_ns` | 765 ns | 681 ns | 751 ns | 1,653 ns | **1.12x** | **1.02x** |
| 262 | `newfstatat` | `vfs_meta` | `newfstatat_ns` | 911 ns | 648 ns | 798 ns | 1,307 ns | **1.41x** | **1.14x** |
| 263 | `unlinkat` | `full_vfs_net` | `unlinkat_create_ns` | 10,530 ns | 4,784 ns | 4,285 ns | 7,703 ns | **2.20x** | **2.46x** |
| 264 | `renameat` | `full_vfs_net` | `renameat_swap_ns` | 9,145 ns | 6,550 ns | 5,604 ns | 9,003 ns | **1.40x** | **1.63x** |
| 265 | `linkat` | `full_vfs_net` | `linkat_unlink_ns` | 4,601 ns | 3,635 ns | 3,137 ns | 5,783 ns | **1.27x** | **1.47x** |
| 266 | `symlinkat` | `full_vfs_net` | `symlinkat_unlink_ns` | 9,213 ns | 7,838 ns | 6,328 ns | 10,606 ns | **1.18x** | **1.46x** |
| 267 | `readlinkat` | `full_vfs_net` | `readlinkat_ns` | 1,011 ns | 723 ns | 749 ns | 1,685 ns | **1.40x** | **1.35x** |
| 268 | `fchmodat` | `full_vfs_net` | `fchmodat_ns` | 1,058 ns | 503 ns | 584 ns | 1,338 ns | **2.10x** | **1.81x** |
| 269 | `faccessat` | `full_vfs_net` | `faccessat_ns` | 751 ns | 427 ns | 537 ns | 1,260 ns | **1.76x** | **1.40x** |
| 270 | `pselect6` | `ipc` | `pselect6_pipe_ready_ns` | 464 ns | 316 ns | 527 ns | 1,051 ns | **1.47x** | 0.88x |
| 271 | `ppoll` | `ipc` | `ppoll_pipe_ready_ns` | 380 ns | 266 ns | 478 ns | 988 ns | **1.43x** | 0.79x |
| 272 | `unshare` | `full_admin_ns` | `unshare_noop_ns` | 177 ns | 440 ns | 526 ns | 896 ns | 0.40x | 0.34x |
| 273 | `set_robust_list` | `full_proc_sig` | `set_robust_list_ns` | 184 ns | 230 ns | 373 ns | 758 ns | 0.80x | 0.49x |
| 274 | `get_robust_list` | `full_proc_sig` | `get_robust_list_ns` | 332 ns | 387 ns | 522 ns | 918 ns | 0.86x | 0.64x |
| 275 | `splice` | `io_ext` | `splice_4k_ns` | 738 ns | 933 ns | 1,370 ns | 2,593 ns | 0.79x | 0.54x |
| 276 | `tee` | `io_ext` | `tee_4k_ns` | 1,703 ns | 2,019 ns | 2,692 ns | 5,014 ns | 0.84x | 0.63x |
| 277 | `sync_file_range` | `full_vfs_net` | `sync_file_range_ns` | 175 ns | 216 ns | 419 ns | 919 ns | 0.81x | 0.42x |
| 278 | `vmsplice` | `io_ext` | `vmsplice_4k_ns` | 759 ns | 1,074 ns | 1,328 ns | 2,691 ns | 0.71x | 0.57x |
| 279 | `move_pages` | `sec_uring` | `move_pages_status_ns` | 381 ns | 453 ns | 1,057 ns | 1,231 ns | 0.84x | 0.36x |
| 280 | `utimensat` | `vfs_meta` | `utimensat_ns` | 971 ns | 1,279 ns | 859 ns | 1,596 ns | 0.76x | **1.13x** |
| 281 | `epoll_pwait` | `full_vfs_net` | `epoll_pwait_empty_ns` | 217 ns | 246 ns | 396 ns | 860 ns | 0.88x | 0.55x |
| 282 | `signalfd` | `full_vfs_net` | `signalfd_create_close_ns` | 1,510 ns | 1,810 ns | 1,773 ns | 3,241 ns | 0.83x | 0.85x |
| 283 | `timerfd_create` | `full_vfs_net` | `timerfd_create_close_ns` | 1,409 ns | 1,752 ns | 1,841 ns | 3,263 ns | 0.80x | 0.77x |
| 284 | `eventfd` | `full_vfs_net` | `eventfd_create_close_ns` | 1,544 ns | 1,718 ns | 1,843 ns | 3,172 ns | 0.90x | 0.84x |
| 285 | `fallocate` | `io_ext` | `fallocate_4k_ns` | 304 ns | 242 ns | 387 ns | 981 ns | **1.26x** | 0.79x |
| 286 | `timerfd_settime` | `ipc` | `timerfd_set_get_ns` | 760 ns | 609 ns | 1,185 ns | 1,957 ns | **1.25x** | 0.64x |
| 287 | `timerfd_gettime` | `ipc` | `timerfd_set_get_ns` | 760 ns | 609 ns | 1,185 ns | 1,957 ns | **1.25x** | 0.64x |
| 288 | `accept4` | `full_vfs_net` | `accept4_unix_ns` | 10,932 ns | 8,976 ns | 8,134 ns | 11,801 ns | **1.22x** | **1.34x** |
| 289 | `signalfd4` | `ipc` | `signalfd4_read_ns` | 959 ns | 516 ns | 1,166 ns | 2,054 ns | **1.86x** | 0.82x |
| 290 | `eventfd2` | `ipc` | `eventfd2_rw_ns` | 544 ns | 504 ns | 990 ns | 1,951 ns | **1.08x** | 0.55x |
| 291 | `epoll_create1` | `full_vfs_net` | `epoll_create1_close_ns` | 1,549 ns | 1,830 ns | 1,779 ns | 3,271 ns | 0.85x | 0.87x |
| 292 | `dup3` | `vfs_meta` | `dup3_close_ns` | 437 ns | 554 ns | 865 ns | 1,790 ns | 0.79x | 0.51x |
| 293 | `pipe2` | `ipc` | `pipe2_create_close_ns` | 3,023 ns | 2,872 ns | 3,077 ns | 4,774 ns | **1.05x** | 0.98x |
| 294 | `inotify_init1` | `xattr_notify` | `inotify_init1_close_ns` | 1,362 ns | 1,436 ns | 1,601 ns | 3,029 ns | 0.95x | 0.85x |
| 295 | `preadv` | `io_ext` | `preadv_4k_ns` | 444 ns | 461 ns | 750 ns | 1,264 ns | 0.96x | 0.59x |
| 296 | `pwritev` | `io_ext` | `pwritev_4k_ns` | 497 ns | 428 ns | 701 ns | 1,279 ns | **1.16x** | 0.71x |
| 297 | `rt_tgsigqueueinfo` | `full_proc_sig` | `rt_tgsigqueueinfo_0_ns` | 314 ns | 657 ns | 588 ns | 2,537 ns | 0.48x | 0.53x |
| 298 | `perf_event_open` | `full_compat_abi` | `perf_event_open_validate_ns` | 166 ns | 388 ns | 434 ns | 780 ns | 0.43x | 0.38x |
| 299 | `recvmmsg` | `sched_ext` | `sendmmsg_recvmmsg_1k_ns` | 4,870 ns | 2,453 ns | 2,449 ns | 3,729 ns | **1.99x** | **1.99x** |
| 300 | `fanotify_init` | `full_compat_abi` | `fanotify_init_validate_ns` | 163 ns | 347 ns | 407 ns | 674 ns | 0.47x | 0.40x |
| 301 | `fanotify_mark` | `full_compat_abi` | `fanotify_mark_validate_ns` | 159 ns | 344 ns | 402 ns | 698 ns | 0.46x | 0.40x |
| 302 | `prlimit64` | `proc` | `prlimit64_ns` | 236 ns | 229 ns | 506 ns | 843 ns | **1.03x** | 0.47x |
| 303 | `name_to_handle_at` | `full_admin_ns` | `name_to_handle_at_validate_ns` | 289 ns | 385 ns | 456 ns | 719 ns | 0.75x | 0.63x |
| 304 | `open_by_handle_at` | `full_admin_ns` | `open_by_handle_at_gate_ns` | 951 ns | 592 ns | 619 ns | 818 ns | **1.61x** | **1.54x** |
| 305 | `clock_adjtime` | `sched_ext` | `clock_adjtime_query_ns` | 1,173 ns | 759 ns | 751 ns | 1,354 ns | **1.55x** | **1.56x** |
| 306 | `syncfs` | `io_ext` | `syncfs_ns` | 415 ns | 183 ns | 339 ns | 824 ns | **2.27x** | **1.22x** |
| 307 | `sendmmsg` | `sched_ext` | `sendmmsg_recvmmsg_1k_ns` | 4,870 ns | 2,453 ns | 2,449 ns | 3,729 ns | **1.99x** | **1.99x** |
| 308 | `setns` | `full_admin_ns` | `setns_validate_ns` | 165 ns | 492 ns | 540 ns | 1,941 ns | 0.34x | 0.31x |
| 309 | `getcpu` | `proc` | `getcpu_ns` | 210 ns | 181 ns | 427 ns | 768 ns | **1.16x** | 0.49x |
| 310 | `process_vm_readv` | `sched_ext` | `process_vm_readv_4k_ns` | 600 ns | 521 ns | 613 ns | 1,211 ns | **1.15x** | 0.98x |
| 311 | `process_vm_writev` | `sched_ext` | `process_vm_writev_4k_ns` | 605 ns | 678 ns | 779 ns | 1,329 ns | 0.89x | 0.78x |
| 312 | `kcmp` | `sched_ext` | `kcmp_vm_ns` | 296 ns | 167 ns | 352 ns | 760 ns | **1.77x** | 0.84x |
| 313 | `finit_module` | `full_admin_ns` | `finit_module_gate_ns` | 188 ns | 748 ns | 535 ns | 2,037 ns | 0.25x | 0.35x |
| 314 | `sched_setattr` | `sched_ext` | `sched_setattr_ns` | 348 ns | 348 ns | 532 ns | 1,089 ns | **1.00x** | 0.65x |
| 315 | `sched_getattr` | `sched_ext` | `sched_getattr_ns` | 226 ns | 239 ns | 408 ns | 893 ns | 0.95x | 0.55x |
| 316 | `renameat2` | `full_vfs_net` | `renameat2_swap_ns` | 7,915 ns | 6,458 ns | 5,368 ns | 8,858 ns | **1.23x** | **1.47x** |
| 317 | `seccomp` | `full_proc_sig` | `seccomp_validate_ns` | 159 ns | 278 ns | 452 ns | 1,233 ns | 0.57x | 0.35x |
| 318 | `getrandom` | `time` | `getrandom_32b_ns` | 407 ns | 457 ns | 634 ns | 1,235 ns | 0.89x | 0.64x |
| 319 | `memfd_create` | `vfs_io` | `memfd_rw_close_ns` | 7,468 ns | 4,634 ns | 5,745 ns | 7,846 ns | **1.61x** | **1.30x** |
| 320 | `kexec_file_load` | `full_admin_ns` | `kexec_file_load_gate_ns` | 170 ns | 358 ns | 480 ns | 849 ns | 0.47x | 0.35x |
| 321 | `bpf` | `full_compat_abi` | `bpf_validate_ns` | 245 ns | 506 ns | 458 ns | 898 ns | 0.48x | 0.53x |
| 322 | `execveat` | `full_proc_sig` | `execveat_noop_ns` | 197,736 ns | 329,469 ns | 283,358 ns | 289,171 ns | 0.60x | 0.70x |
| 323 | `userfaultfd` | `full_compat_abi` | `userfaultfd_validate_ns` | 157 ns | 326 ns | 385 ns | 699 ns | 0.48x | 0.41x |
| 324 | `membarrier` | `ipc` | `membarrier_query_ns` | 162 ns | 132 ns | 389 ns | 646 ns | **1.23x** | 0.42x |
| 325 | `mlock2` | `sched_ext` | `mlock2_munlock_4k_ns` | 3,587 ns | 1,945 ns | 2,325 ns | 3,760 ns | **1.84x** | **1.54x** |
| 326 | `copy_file_range` | `io_ext` | `copy_file_range_4k_ns` | 782 ns | 566 ns | 795 ns | 1,349 ns | **1.38x** | 0.98x |
| 327 | `preadv2` | `io_ext` | `preadv2_4k_ns` | 447 ns | 468 ns | 754 ns | 1,273 ns | 0.96x | 0.59x |
| 328 | `pwritev2` | `io_ext` | `pwritev2_4k_ns` | 464 ns | 449 ns | 697 ns | 1,280 ns | **1.03x** | 0.67x |
| 329 | `pkey_mprotect` | `sec_uring` | `pkey_mprotect_4k_ns` | 331 ns | 457 ns | 1,197 ns | 1,406 ns | 0.72x | 0.28x |
| 330 | `pkey_alloc` | `full_compat_abi` | `pkey_alloc_validate_ns` | 156 ns | 264 ns | 368 ns | 680 ns | 0.59x | 0.42x |
| 331 | `pkey_free` | `full_compat_abi` | `pkey_free_validate_ns` | 183 ns | 218 ns | 357 ns | 683 ns | 0.84x | 0.51x |
| 332 | `statx` | `vfs_meta` | `statx_ns` | 1,034 ns | 527 ns | 732 ns | 1,230 ns | **1.96x** | **1.41x** |
| 333 | `io_pgetevents` | `sec_uring` | `io_pgetevents_empty_ns` | 216 ns | 291 ns | 538 ns | 994 ns | 0.74x | 0.40x |
| 334 | `rseq` | `full_proc_sig` | `rseq_validate_ns` | 153 ns | 253 ns | 384 ns | 807 ns | 0.60x | 0.40x |
| 335 | `uretprobe` | `full_compat_abi` | `uretprobe_child_ns` | 116,234 ns | 148,347 ns | 85,833 ns | 95,533 ns | 0.78x | **1.35x** |
| 336 | `uprobe` | `full_compat_abi` | `uprobe_stub_ns` | 182 ns | 221 ns | 329 ns | 611 ns | 0.82x | 0.55x |
| 424 | `pidfd_send_signal` | `sched_ext` | `pidfd_send_signal_0_ns` | 248 ns | 335 ns | 443 ns | 958 ns | 0.74x | 0.56x |
| 425 | `io_uring_setup` | `sec_uring` | `io_uring_setup_close_ns` | 8,500 ns | 4,716 ns | 6,973 ns | 6,425 ns | **1.80x** | **1.22x** |
| 426 | `io_uring_enter` | `sec_uring` | `io_uring_enter_noop_ns` | 181 ns | 201 ns | 603 ns | 820 ns | 0.90x | 0.30x |
| 427 | `io_uring_register` | `sec_uring` | `io_uring_register_probe_ns` | 658 ns | 347 ns | 852 ns | 1,092 ns | **1.90x** | 0.77x |
| 428 | `open_tree` | `full_admin_ns` | `open_tree_validate_ns` | 349 ns | 637 ns | 636 ns | 969 ns | 0.55x | 0.55x |
| 429 | `move_mount` | `full_admin_ns` | `move_mount_validate_ns` | 194 ns | 494 ns | 519 ns | 890 ns | 0.39x | 0.37x |
| 430 | `fsopen` | `full_admin_ns` | `fsopen_validate_ns` | 168 ns | 499 ns | 519 ns | 885 ns | 0.34x | 0.32x |
| 431 | `fsconfig` | `full_admin_ns` | `fsconfig_validate_ns` | 166 ns | 351 ns | 441 ns | 628 ns | 0.47x | 0.38x |
| 432 | `fsmount` | `full_admin_ns` | `fsmount_validate_ns` | 174 ns | 350 ns | 432 ns | 619 ns | 0.50x | 0.40x |
| 433 | `fspick` | `full_admin_ns` | `fspick_validate_ns` | 181 ns | 502 ns | 512 ns | 844 ns | 0.36x | 0.35x |
| 434 | `pidfd_open` | `sched_ext` | `pidfd_open_close_ns` | 2,400 ns | 2,736 ns | 2,300 ns | 3,379 ns | 0.88x | **1.04x** |
| 435 | `clone3` | `full_proc_sig` | `clone3_exit_wait4_ns` | 100,617 ns | 118,428 ns | 89,944 ns | 83,860 ns | 0.85x | **1.12x** |
| 436 | `close_range` | `io_ext` | `close_range_ns` | 353 ns | 470 ns | 774 ns | 1,897 ns | 0.75x | 0.46x |
| 437 | `openat2` | `vfs_meta` | `openat2_close_ns` | 1,636 ns | 1,025 ns | 1,419 ns | 2,593 ns | **1.60x** | **1.15x** |
| 438 | `pidfd_getfd` | `sched_ext` | `pidfd_getfd_close_ns` | 500 ns | 620 ns | 1,062 ns | 2,026 ns | 0.81x | 0.47x |
| 439 | `faccessat2` | `vfs_meta` | `faccessat2_ns` | 732 ns | 454 ns | 671 ns | 1,193 ns | **1.61x** | **1.09x** |
| 440 | `process_madvise` | `modern_vfs_mm` | `process_madvise_cold_ns` | 909 ns | 783 ns | 1,162 ns | 1,613 ns | **1.16x** | 0.78x |
| 441 | `epoll_pwait2` | `sched_ext` | `epoll_pwait2_ready_ns` | 309 ns | 317 ns | 499 ns | 1,035 ns | 0.97x | 0.62x |
| 442 | `mount_setattr` | `full_admin_ns` | `mount_setattr_validate_ns` | 169 ns | 428 ns | 477 ns | 785 ns | 0.39x | 0.35x |
| 443 | `quotactl_fd` | `full_admin_ns` | `quotactl_fd_gate_ns` | 167 ns | 323 ns | 465 ns | 746 ns | 0.52x | 0.36x |
| 444 | `landlock_create_ruleset` | `sec_uring` | `landlock_version_ns` | 150 ns | 151 ns | 635 ns | 691 ns | 0.99x | 0.24x |
| 445 | `landlock_add_rule` | `sec_uring` | `landlock_ruleset_add_close_ns` | 1,563 ns | 1,379 ns | 3,442 ns | 3,835 ns | **1.13x** | 0.45x |
| 446 | `landlock_restrict_self` | `full_compat_abi` | `landlock_restrict_self_validate_ns` | 164 ns | 326 ns | 386 ns | 661 ns | 0.50x | 0.42x |
| 447 | `memfd_secret` | `full_compat_abi` | `memfd_secret_validate_ns` | 149 ns | 321 ns | 368 ns | 668 ns | 0.46x | 0.40x |
| 448 | `process_mrelease` | `full_compat_abi` | `process_mrelease_validate_ns` | 166 ns | 316 ns | 382 ns | 653 ns | 0.53x | 0.43x |
| 449 | `futex_waitv` | `modern_vfs_mm` | `futex_waitv_eagain_ns` | 319 ns | 244 ns | 491 ns | 879 ns | **1.31x** | 0.65x |
| 450 | `set_mempolicy_home_node` | `full_proc_sig` | `set_mempolicy_home_node_ns` | 299 ns | 334 ns | 448 ns | 881 ns | 0.90x | 0.67x |
| 451 | `cachestat` | `modern_vfs_mm` | `cachestat_4k_ns` | 244 ns | 287 ns | 567 ns | 1,025 ns | 0.85x | 0.43x |
| 452 | `fchmodat2` | `full_vfs_net` | `fchmodat2_ns` | 1,097 ns | 519 ns | 576 ns | 1,351 ns | **2.11x** | **1.90x** |
| 453 | `map_shadow_stack` | `full_compat_abi` | `map_shadow_stack_validate_ns` | 156 ns | 300 ns | 381 ns | 683 ns | 0.52x | 0.41x |
| 454 | `futex_wake` | `modern_vfs_mm` | `futex_wake_empty_v2_ns` | 172 ns | 190 ns | 426 ns | 852 ns | 0.91x | 0.40x |
| 455 | `futex_wait` | `modern_vfs_mm` | `futex_wait_eagain_v2_ns` | 237 ns | 203 ns | 448 ns | 890 ns | **1.17x** | 0.53x |
| 456 | `futex_requeue` | `modern_vfs_mm` | `futex_requeue_empty_ns` | 324 ns | 242 ns | 483 ns | 884 ns | **1.34x** | 0.67x |
| 457 | `statmount` | `modern_vfs_mm` | `statmount_root_ns` | 632 ns | 520 ns | 862 ns | 1,338 ns | **1.22x** | 0.73x |
| 458 | `listmount` | `modern_vfs_mm` | `listmount_root_ns` | 526 ns | 401 ns | 651 ns | 1,130 ns | **1.31x** | 0.81x |
| 459 | `lsm_get_self_attr` | `sec_uring` | `lsm_get_self_attr_ns` | 425 ns | 248 ns | 743 ns | 934 ns | **1.71x** | 0.57x |
| 460 | `lsm_set_self_attr` | `full_compat_abi` | `lsm_set_self_attr_validate_ns` | 168 ns | 364 ns | 388 ns | 806 ns | 0.46x | 0.43x |
| 461 | `lsm_list_modules` | `sec_uring` | `lsm_list_modules_ns` | 373 ns | 293 ns | 849 ns | 953 ns | **1.27x** | 0.44x |
| 462 | `mseal` | `sec_uring` | `mseal_4k_ns` | 262 ns | 270 ns | 842 ns | 972 ns | 0.97x | 0.31x |
| 463 | `setxattrat` | `xattr_notify` | `setxattrat_ns` | 1,633 ns | 912 ns | 877 ns | 1,785 ns | **1.79x** | **1.86x** |
| 464 | `getxattrat` | `xattr_notify` | `getxattrat_ns` | 1,042 ns | 909 ns | 966 ns | 1,853 ns | **1.15x** | **1.08x** |
| 465 | `listxattrat` | `xattr_notify` | `listxattrat_ns` | 824 ns | 744 ns | 896 ns | 1,575 ns | **1.11x** | 0.92x |
| 466 | `removexattrat` | `xattr_notify` | `set_removexattrat_ns` | 2,708 ns | 2,812 ns | 2,725 ns | 4,605 ns | 0.96x | 0.99x |
| 467 | `open_tree_attr` | `full_admin_ns` | `open_tree_attr_validate_ns` | 339 ns | 649 ns | 644 ns | 979 ns | 0.52x | 0.53x |
| 468 | `file_getattr` | `modern_vfs_mm` | `file_getattr_ns` | 555 ns | 496 ns | 782 ns | 1,330 ns | **1.12x** | 0.71x |
| 469 | `file_setattr` | `full_vfs_net` | `file_setattr_validate_ns` | 219 ns | 173 ns | 328 ns | 857 ns | **1.27x** | 0.67x |
| 470 | `listns` | `modern_vfs_mm` | `listns_ns` | 2,566 ns | 430 ns | 759 ns | 1,071 ns | **5.97x** | **3.38x** |
| 471 | `rseq_slice_yield` | `full_proc_sig` | `rseq_slice_yield_ns` | 148 ns | 241 ns | 386 ns | 800 ns | 0.61x | 0.38x |
| 472 | `fchroot` | `full_admin_ns` | `fchroot_gate_ns` | 155 ns | 261 ns | 415 ns | 653 ns | 0.59x | 0.37x |
