# Nilix vs Linux x86-64 Syscall Coverage & Gap Report

- **Generated at**: `2026-12-13T11:22:08Z`
- **Nilix commit**: `1a4297e1` (`kernel/seccomp/syscall_table.rs`)
- **Linux x86-64 reference**: `/usr/include/asm/unistd_64.h` (386 syscalls)

## Coverage Summary

| Category | Count | Share |
|---|---:|---:|
| **Implemented Linux ABI syscalls** | **386** | **100.0%** |
| Missing — **P0** (High-impact app/runtime/container) | 0 | 0.0% |
| Missing — **P1** (Common POSIX/middleware/SysV/inotify/xattr) | 0 | 0.0% |
| Missing — **P2** (Modern Linux 5.x/6.x: io_uring/bpf/landlock/new mount API) | 0 | 0.0% |
| Missing — **P3** (Legacy/NUMA/modules/deprecated ABI) | 0 | 0.0% |
| **Nilix native extension syscalls (500–524)** | **24** | — |

## P0 Missing Syscalls (Highest Practical Impact) (0)

| NR | Syscall | Subsystem | Notes |
|---:|---|---|---|

## P1 Missing Syscalls (Common Middleware & POSIX Compatibility) (0)

| NR | Syscall | Subsystem | Notes |
|---:|---|---|---|

## P2 Missing Syscalls (Modern Linux 5.x/6.x Features) (0)

| NR | Syscall | Subsystem | Notes |
|---:|---|---|---|

## P3 Missing Syscalls — Legacy / NUMA / Kernel Modules / Niche (0)



## Implemented Linux ABI Syscalls (386)

- **Per-Syscall Geomean (386 syscalls, raw)**: `kvm_4vcpu_host` = **1.11x**, `kvm_4vcpu_hw` = 0.64x, `kvm_4vcpu` = 0.37x
- **Adjusted Per-Syscall Geomean (377 comparable syscalls)**: `kvm_4vcpu_host` = **1.03x**, `kvm_4vcpu_hw` = 0.59x, `kvm_4vcpu` = 0.34x
- **Per-Syscall Parity (`kvm_4vcpu_host`)**: `>= 1.00x`: **195 / 386**, `>= 0.90x`: **241 / 386**, `>= 0.80x`: **304 / 386**

| # | Syscall | Suite | Benchmark | Host Linux | Nilix `kvm_4vcpu_host` | Nilix `kvm_4vcpu_hw` | Nilix `kvm_4vcpu` | Host-CPU Ratio | HW Ratio |
|---:|---|---|---|---:|---:|---:|---:|---:|---:|
| 0 | `read` | `vfs_io` | `read_4k_ramfs_ns` | 468 ns | 505 ns | 888 ns | 1,646 ns | 0.93x | 0.53x |
| 1 | `write` | `vfs_io` | `write_4k_ramfs_ns` | 478 ns | 541 ns | 914 ns | 1,730 ns | 0.88x | 0.52x |
| 2 | `open` | `vfs_meta` | `open_read_close_ops_sec` | 653,876 ops/s | 770,816 ops/s | 580,488 ops/s | 289,945 ops/s | **1.18x** | 0.89x |
| 3 | `close` | `io_ext` | `creat_unlink_ns` | 7,176 ns | 4,503 ns | 4,634 ns | 6,340 ns | **1.59x** | **1.55x** |
| 4 | `stat` | `vfs_meta` | `stat_ns` | 622 ns | 436 ns | 588 ns | 1,044 ns | **1.43x** | **1.06x** |
| 5 | `fstat` | `vfs_meta` | `fstat_ns` | 249 ns | 293 ns | 455 ns | 876 ns | 0.85x | 0.55x |
| 6 | `lstat` | `vfs_meta` | `lstat_ns` | 620 ns | 430 ns | 597 ns | 1,058 ns | **1.44x** | **1.04x** |
| 7 | `poll` | `ipc` | `poll_pipe_ready_ns` | 235 ns | 243 ns | 395 ns | 767 ns | 0.97x | 0.59x |
| 8 | `lseek` | `vfs_io` | `lseek_ns` | 137 ns | 150 ns | 330 ns | 729 ns | 0.91x | 0.42x |
| 9 | `mmap` | `mm` | `mmap_munmap_4k_ns` | 1,797 ns | 1,337 ns | 1,603 ns | 2,516 ns | **1.34x** | **1.12x** |
| 10 | `mprotect` | `mm` | `mprotect_toggle_4k_ns` | 1,805 ns | 1,743 ns | 2,450 ns | 2,940 ns | **1.04x** | 0.74x |
| 11 | `munmap` | `mm` | `mmap_munmap_4k_ns` | 1,797 ns | 1,337 ns | 1,603 ns | 2,516 ns | **1.34x** | **1.12x** |
| 12 | `brk` | `mm` | `brk_noop_ns` | 160 ns | 128 ns | 322 ns | 597 ns | **1.25x** | 0.50x |
| 13 | `rt_sigaction` | `signal` | `rt_sigaction_query_ns` | 177 ns | 218 ns | 455 ns | 750 ns | 0.81x | 0.39x |
| 14 | `rt_sigprocmask` | `signal` | `rt_sigprocmask_noop_ns` | 149 ns | 179 ns | 412 ns | 697 ns | 0.83x | 0.36x |
| 15 | `rt_sigreturn` | `signal` | `kill_sigusr1_rtt_ns` | 1,353 ns | 1,628 ns | 1,876 ns | 2,177 ns | 0.83x | 0.72x |
| 16 | `ioctl` | `full_vfs_net` | `ioctl_fioclex_ns` | 129 ns | 160 ns | 383 ns | 635 ns | 0.81x | 0.34x |
| 17 | `pread64` | `vfs_io` | `pread64_4k_ns` | 328 ns | 349 ns | 518 ns | 944 ns | 0.94x | 0.63x |
| 18 | `pwrite64` | `vfs_io` | `pwrite64_4k_ns` | 395 ns | 400 ns | 594 ns | 1,059 ns | 0.99x | 0.66x |
| 19 | `readv` | `vfs_io` | `readv_4k_ns` | 608 ns | 589 ns | 926 ns | 1,814 ns | **1.03x** | 0.66x |
| 20 | `writev` | `vfs_io` | `writev_4k_ns` | 632 ns | 618 ns | 945 ns | 1,846 ns | **1.02x** | 0.67x |
| 21 | `access` | `vfs_meta` | `access_ns` | 523 ns | 321 ns | 439 ns | 889 ns | **1.63x** | **1.19x** |
| 22 | `pipe` | `ipc` | `pipe_create_close_ns` | 2,253 ns | 1,516 ns | 2,155 ns | 6,079 ns | **1.49x** | **1.05x** |
| 23 | `select` | `ipc` | `select_pipe_ready_ns` | 314 ns | 306 ns | 455 ns | 830 ns | **1.03x** | 0.69x |
| 24 | `sched_yield` | `proc` | `sched_yield_ns` | 213 ns | 158 ns | 322 ns | 656 ns | **1.35x** | 0.66x |
| 25 | `mremap` | `mm` | `mremap_4k_8k_ns` | 3,668 ns | 2,992 ns | 3,503 ns | 5,389 ns | **1.23x** | **1.05x** |
| 26 | `msync` | `full_proc_sig` | `msync_4k_ns` | 226 ns | 158 ns | 417 ns | 724 ns | **1.43x** | 0.54x |
| 27 | `mincore` | `sched_ext` | `mincore_4k_ns` | 526 ns | 389 ns | 558 ns | 984 ns | **1.35x** | 0.94x |
| 28 | `madvise` | `mm` | `madvise_dontneed_4k_ns` | 1,879 ns | 3,149 ns | 3,240 ns | 3,942 ns | 0.60x | 0.58x |
| 29 | `shmget` | `sysv_mq` | `shmget_shmctl_rmid_ns` | 3,217 ns | 1,745 ns | 2,223 ns | 3,358 ns | **1.84x** | **1.45x** |
| 30 | `shmat` | `sysv_mq` | `shmat_shmdt_4k_ns` | 3,085 ns | 2,747 ns | 3,185 ns | 4,981 ns | **1.12x** | 0.97x |
| 31 | `shmctl` | `sysv_mq` | `shmctl_stat_ns` | 273 ns | 220 ns | 397 ns | 904 ns | **1.24x** | 0.69x |
| 32 | `dup` | `vfs_meta` | `dup_close_ns` | 326 ns | 432 ns | 817 ns | 1,509 ns | 0.75x | 0.40x |
| 33 | `dup2` | `vfs_meta` | `dup2_close_ns` | 314 ns | 432 ns | 773 ns | 1,580 ns | 0.73x | 0.41x |
| 34 | `pause` | `full_proc_sig` | `pause_signal_wake_ns` | 6,728 ns | 8,536 ns | 9,991 ns | 10,706 ns | 0.79x | 0.67x |
| 35 | `nanosleep` | `time` | `nanosleep_0_ns` | 258 ns | 198 ns | 352 ns | 718 ns | **1.30x** | 0.73x |
| 36 | `getitimer` | `full_proc_sig` | `getitimer_ns` | 289 ns | 196 ns | 463 ns | 774 ns | **1.47x** | 0.62x |
| 37 | `alarm` | `full_proc_sig` | `alarm_zero_ns` | 331 ns | 312 ns | 591 ns | 912 ns | **1.06x** | 0.56x |
| 38 | `setitimer` | `full_proc_sig` | `setitimer_zero_ns` | 214 ns | 211 ns | 463 ns | 757 ns | **1.01x** | 0.46x |
| 39 | `getpid` | `proc` | `getpid_ns` | 121 ns | 138 ns | 294 ns | 652 ns | 0.88x | 0.41x |
| 40 | `sendfile` | `io_ext` | `sendfile_4k_ns` | 758 ns | 614 ns | 1,002 ns | 1,731 ns | **1.23x** | 0.76x |
| 41 | `socket` | `net` | `socket_close_inet_ns` | 3,879 ns | 3,433 ns | 3,491 ns | 4,333 ns | **1.13x** | **1.11x** |
| 42 | `connect` | `net` | `tcp_loopback_64k_mbps` | 28,881 Mbps | 27,910 Mbps | 29,551 Mbps | 30,541 Mbps | 0.97x | **1.02x** |
| 43 | `accept` | `net` | `tcp_loopback_64k_mbps` | 28,881 Mbps | 27,910 Mbps | 29,551 Mbps | 30,541 Mbps | 0.97x | **1.02x** |
| 44 | `sendto` | `net` | `udp_loopback_1k_rtt_ns` | 3,538 ns | 1,979 ns | 2,446 ns | 3,470 ns | **1.79x** | **1.45x** |
| 45 | `recvfrom` | `net` | `udp_loopback_1k_rtt_ns` | 3,538 ns | 1,979 ns | 2,446 ns | 3,470 ns | **1.79x** | **1.45x** |
| 46 | `sendmsg` | `full_vfs_net` | `sendmsg_recvmsg_unix_64b_ns` | 1,730 ns | 699 ns | 1,234 ns | 2,077 ns | **2.47x** | **1.40x** |
| 47 | `recvmsg` | `full_vfs_net` | `sendmsg_recvmsg_unix_64b_ns` | 1,730 ns | 699 ns | 1,234 ns | 2,077 ns | **2.47x** | **1.40x** |
| 48 | `shutdown` | `full_vfs_net` | `shutdown_unix_ns` | 8,791 ns | 4,903 ns | 6,220 ns | 9,593 ns | **1.79x** | **1.41x** |
| 49 | `bind` | `net` | `tcp_loopback_64k_mbps` | 28,881 Mbps | 27,910 Mbps | 29,551 Mbps | 30,541 Mbps | 0.97x | **1.02x** |
| 50 | `listen` | `net` | `tcp_loopback_64k_mbps` | 28,881 Mbps | 27,910 Mbps | 29,551 Mbps | 30,541 Mbps | 0.97x | **1.02x** |
| 51 | `getsockname` | `net` | `getsockname_ns` | 247 ns | 295 ns | 477 ns | 920 ns | 0.84x | 0.52x |
| 52 | `getpeername` | `full_vfs_net` | `getpeername_unix_ns` | 348 ns | 356 ns | 635 ns | 941 ns | 0.98x | 0.55x |
| 53 | `socketpair` | `net` | `socketpair_unix_close_ns` | 6,595 ns | 4,939 ns | 4,755 ns | 6,827 ns | **1.34x** | **1.39x** |
| 54 | `setsockopt` | `net` | `setsockopt_getsockopt_ns` | 509 ns | 534 ns | 925 ns | 1,889 ns | 0.95x | 0.55x |
| 55 | `getsockopt` | `net` | `setsockopt_getsockopt_ns` | 509 ns | 534 ns | 925 ns | 1,889 ns | 0.95x | 0.55x |
| 56 | `clone` | `proc` | `clone_thread_join_ns` | 26,555 ns | 58,343 ns | 45,163 ns | 47,607 ns | 0.46x | 0.59x |
| 57 | `fork` | `proc` | `fork_exit_wait4_ns` | 75,172 ns | 132,039 ns | 106,373 ns | 109,114 ns | 0.57x | 0.71x |
| 58 | `vfork` | `sched_ext` | `vfork_exit_wait4_ns` | 38,569 ns | 41,823 ns | 37,018 ns | 32,452 ns | 0.92x | **1.04x** |
| 59 | `execve` | `full_proc_sig` | `execve_noop_ns` | 214,686 ns | 248,716 ns | 312,463 ns | 275,860 ns | 0.86x | 0.69x |
| 60 | `exit` | `proc` | `clone_thread_join_ns` | 26,555 ns | 58,343 ns | 45,163 ns | 47,607 ns | 0.46x | 0.59x |
| 61 | `wait4` | `proc` | `fork_exit_wait4_ns` | 75,172 ns | 132,039 ns | 106,373 ns | 109,114 ns | 0.57x | 0.71x |
| 62 | `kill` | `signal` | `kill_sigusr1_rtt_ns` | 1,353 ns | 1,628 ns | 1,876 ns | 2,177 ns | 0.83x | 0.72x |
| 63 | `uname` | `proc` | `uname_ns` | 187 ns | 201 ns | 343 ns | 797 ns | 0.93x | 0.55x |
| 64 | `semget` | `sysv_mq` | `semget_semctl_rmid_ns` | 1,113 ns | 372 ns | 770 ns | 1,597 ns | **2.99x** | **1.45x** |
| 65 | `semop` | `sysv_mq` | `semop_inc_dec_ns` | 595 ns | 483 ns | 946 ns | 1,843 ns | **1.23x** | 0.63x |
| 66 | `semctl` | `sysv_mq` | `semctl_getval_ns` | 226 ns | 162 ns | 393 ns | 704 ns | **1.40x** | 0.58x |
| 67 | `shmdt` | `sysv_mq` | `shmat_shmdt_4k_ns` | 3,085 ns | 2,747 ns | 3,185 ns | 4,981 ns | **1.12x** | 0.97x |
| 68 | `msgget` | `sysv_mq` | `msgget_msgctl_rmid_ns` | 1,120 ns | 391 ns | 833 ns | 1,417 ns | **2.86x** | **1.34x** |
| 69 | `msgsnd` | `sysv_mq` | `msgsnd_msgrcv_64b_ns` | 1,276 ns | 682 ns | 1,276 ns | 1,902 ns | **1.87x** | **1.00x** |
| 70 | `msgrcv` | `sysv_mq` | `msgsnd_msgrcv_64b_ns` | 1,276 ns | 682 ns | 1,276 ns | 1,902 ns | **1.87x** | **1.00x** |
| 71 | `msgctl` | `sysv_mq` | `msgctl_stat_ns` | 285 ns | 208 ns | 463 ns | 790 ns | **1.37x** | 0.62x |
| 72 | `fcntl` | `vfs_meta` | `fcntl_getfd_ns` | 148 ns | 157 ns | 358 ns | 585 ns | 0.94x | 0.41x |
| 73 | `flock` | `io_ext` | `flock_cycle_ns` | 490 ns | 456 ns | 789 ns | 1,529 ns | **1.07x** | 0.62x |
| 74 | `fsync` | `vfs_io` | `fsync_ramfs_ns` | 138 ns | 151 ns | 347 ns | 673 ns | 0.91x | 0.40x |
| 75 | `fdatasync` | `full_vfs_net` | `fdatasync_ns` | 105 ns | 158 ns | 384 ns | 672 ns | 0.66x | 0.27x |
| 76 | `truncate` | `full_vfs_net` | `truncate_4k_ns` | 628 ns | 417 ns | 671 ns | 1,104 ns | **1.51x** | 0.94x |
| 77 | `ftruncate` | `vfs_io` | `ftruncate_4k_ns` | 421 ns | 212 ns | 404 ns | 858 ns | **1.99x** | **1.04x** |
| 78 | `getdents` | `io_ext` | `getdents_ns` | 922 ns | 1,025 ns | 1,376 ns | 2,011 ns | 0.90x | 0.67x |
| 79 | `getcwd` | `vfs_meta` | `getcwd_ns` | 358 ns | 505 ns | 661 ns | 1,030 ns | 0.71x | 0.54x |
| 80 | `chdir` | `full_vfs_net` | `chdir_ns` | 416 ns | 338 ns | 572 ns | 1,043 ns | **1.23x** | 0.73x |
| 81 | `fchdir` | `full_vfs_net` | `fchdir_ns` | 184 ns | 183 ns | 413 ns | 793 ns | **1.01x** | 0.45x |
| 82 | `rename` | `vfs_meta` | `rename_pair_ns` | 4,943 ns | 6,653 ns | 6,061 ns | 7,483 ns | 0.74x | 0.82x |
| 83 | `mkdir` | `vfs_meta` | `mkdir_rmdir_ns` | 5,648 ns | 6,971 ns | 6,703 ns | 8,455 ns | 0.81x | 0.84x |
| 84 | `rmdir` | `vfs_meta` | `mkdir_rmdir_ns` | 5,648 ns | 6,971 ns | 6,703 ns | 8,455 ns | 0.81x | 0.84x |
| 85 | `creat` | `io_ext` | `creat_unlink_ns` | 7,176 ns | 4,503 ns | 4,634 ns | 6,340 ns | **1.59x** | **1.55x** |
| 86 | `link` | `vfs_meta` | `link_unlink_ns` | 3,293 ns | 3,916 ns | 3,862 ns | 5,478 ns | 0.84x | 0.85x |
| 87 | `unlink` | `io_ext` | `creat_unlink_ns` | 7,176 ns | 4,503 ns | 4,634 ns | 6,340 ns | **1.59x** | **1.55x** |
| 88 | `symlink` | `full_vfs_net` | `symlink_unlink_ns` | 5,794 ns | 6,322 ns | 7,372 ns | 9,029 ns | 0.92x | 0.79x |
| 89 | `readlink` | `vfs_meta` | `readlink_ns` | 619 ns | 622 ns | 810 ns | 1,207 ns | 1.00x | 0.76x |
| 90 | `chmod` | `vfs_meta` | `chmod_ns` | 738 ns | 446 ns | 601 ns | 2,366 ns | **1.65x** | **1.23x** |
| 91 | `fchmod` | `full_vfs_net` | `fchmod_ns` | 287 ns | 555 ns | 806 ns | 1,560 ns | 0.52x | 0.36x |
| 92 | `chown` | `full_vfs_net` | `chown_noop_ns` | 679 ns | 813 ns | 1,117 ns | 2,634 ns | 0.84x | 0.61x |
| 93 | `fchown` | `full_vfs_net` | `fchown_noop_ns` | 354 ns | 705 ns | 1,000 ns | 2,475 ns | 0.50x | 0.35x |
| 94 | `lchown` | `full_vfs_net` | `lchown_noop_ns` | 723 ns | 749 ns | 1,033 ns | 2,611 ns | 0.97x | 0.70x |
| 95 | `umask` | `proc` | `umask_ns` | 117 ns | 175 ns | 315 ns | 700 ns | 0.67x | 0.37x |
| 96 | `gettimeofday` | `time` | `gettimeofday_raw_ns` | 165 ns | 203 ns | 373 ns | 664 ns | 0.81x | 0.44x |
| 97 | `getrlimit` | `proc` | `getrlimit_ns` | 147 ns | 229 ns | 328 ns | 718 ns | 0.64x | 0.45x |
| 98 | `getrusage` | `proc` | `getrusage_ns` | 312 ns | 366 ns | 401 ns | 761 ns | 0.85x | 0.78x |
| 99 | `sysinfo` | `proc` | `sysinfo_ns` | 197 ns | 242 ns | 355 ns | 811 ns | 0.81x | 0.55x |
| 100 | `times` | `proc` | `times_ns` | 260 ns | 199 ns | 345 ns | 719 ns | **1.31x** | 0.75x |
| 101 | `ptrace` | `full_admin_ns` | `ptrace_invalid_pid_ns` | 139 ns | 234 ns | 434 ns | 820 ns | 0.59x | 0.32x |
| 102 | `getuid` | `proc` | `getuid_ns` | 118 ns | 129 ns | 274 ns | 631 ns | 0.91x | 0.43x |
| 103 | `syslog` | `full_admin_ns` | `syslog_size_buf_ns` | 147 ns | 130 ns | 359 ns | 640 ns | **1.13x** | 0.41x |
| 104 | `getgid` | `proc` | `getgid_ns` | 111 ns | 138 ns | 269 ns | 592 ns | 0.80x | 0.41x |
| 105 | `setuid` | `full_proc_sig` | `setuid_self_ns` | 525 ns | 557 ns | 1,035 ns | 2,087 ns | 0.94x | 0.51x |
| 106 | `setgid` | `full_proc_sig` | `setgid_self_ns` | 500 ns | 502 ns | 864 ns | 1,806 ns | 1.00x | 0.58x |
| 107 | `geteuid` | `proc` | `geteuid_ns` | 111 ns | 133 ns | 273 ns | 607 ns | 0.83x | 0.41x |
| 108 | `getegid` | `proc` | `getegid_ns` | 112 ns | 124 ns | 259 ns | 599 ns | 0.90x | 0.43x |
| 109 | `setpgid` | `full_proc_sig` | `setpgid_self_ns` | 246 ns | 532 ns | 940 ns | 2,016 ns | 0.46x | 0.26x |
| 110 | `getppid` | `proc` | `getppid_ns` | 120 ns | 128 ns | 285 ns | 624 ns | 0.94x | 0.42x |
| 111 | `getpgrp` | `proc` | `getpgrp_ns` | 115 ns | 131 ns | 267 ns | 614 ns | 0.88x | 0.43x |
| 112 | `setsid` | `full_proc_sig` | `setsid_probe_ns` | 182 ns | 498 ns | 861 ns | 1,785 ns | 0.37x | 0.21x |
| 113 | `setreuid` | `full_proc_sig` | `setreuid_self_ns` | 1,275 ns | 484 ns | 868 ns | 1,773 ns | **2.63x** | **1.47x** |
| 114 | `setregid` | `full_proc_sig` | `setregid_self_ns` | 508 ns | 510 ns | 854 ns | 1,795 ns | 1.00x | 0.59x |
| 115 | `getgroups` | `proc` | `getgroups_ns` | 172 ns | 131 ns | 267 ns | 635 ns | **1.31x** | 0.64x |
| 116 | `setgroups` | `full_proc_sig` | `setgroups_empty_ns` | 161 ns | 494 ns | 853 ns | 1,828 ns | 0.33x | 0.19x |
| 117 | `setresuid` | `full_proc_sig` | `setresuid_self_ns` | 180 ns | 487 ns | 936 ns | 1,800 ns | 0.37x | 0.19x |
| 118 | `getresuid` | `proc` | `getresuid_ns` | 165 ns | 171 ns | 303 ns | 916 ns | 0.96x | 0.54x |
| 119 | `setresgid` | `full_proc_sig` | `setresgid_self_ns` | 178 ns | 500 ns | 860 ns | 1,794 ns | 0.36x | 0.21x |
| 120 | `getresgid` | `proc` | `getresgid_ns` | 165 ns | 184 ns | 311 ns | 843 ns | 0.90x | 0.53x |
| 121 | `getpgid` | `proc` | `getpgid_ns` | 114 ns | 132 ns | 260 ns | 656 ns | 0.86x | 0.44x |
| 122 | `setfsuid` | `full_proc_sig` | `setfsuid_query_ns` | 594 ns | 552 ns | 968 ns | 1,981 ns | **1.08x** | 0.61x |
| 123 | `setfsgid` | `full_proc_sig` | `setfsgid_query_ns` | 165 ns | 624 ns | 1,058 ns | 2,223 ns | 0.26x | 0.16x |
| 124 | `getsid` | `proc` | `getsid_ns` | 114 ns | 146 ns | 270 ns | 690 ns | 0.78x | 0.42x |
| 125 | `capget` | `proc` | `capget_ns` | 215 ns | 256 ns | 387 ns | 688 ns | 0.84x | 0.56x |
| 126 | `capset` | `full_proc_sig` | `capset_self_ns` | 661 ns | 1,026 ns | 1,197 ns | 2,188 ns | 0.64x | 0.55x |
| 127 | `rt_sigpending` | `signal` | `rt_sigpending_ns` | 154 ns | 190 ns | 422 ns | 670 ns | 0.81x | 0.36x |
| 128 | `rt_sigtimedwait` | `full_proc_sig` | `rt_sigtimedwait_poll_ns` | 255 ns | 196 ns | 462 ns | 782 ns | **1.30x** | 0.55x |
| 129 | `rt_sigqueueinfo` | `full_proc_sig` | `rt_sigqueueinfo_0_ns` | 294 ns | 612 ns | 934 ns | 2,223 ns | 0.48x | 0.31x |
| 130 | `rt_sigsuspend` | `full_proc_sig` | `rt_sigsuspend_rtt_ns` | 1,955 ns | 2,777 ns | 4,080 ns | 6,254 ns | 0.70x | 0.48x |
| 131 | `sigaltstack` | `signal` | `sigaltstack_query_ns` | 142 ns | 185 ns | 420 ns | 694 ns | 0.77x | 0.34x |
| 132 | `utime` | `io_ext` | `utime_ns` | 662 ns | 414 ns | 579 ns | 1,025 ns | **1.60x** | **1.14x** |
| 133 | `mknod` | `full_vfs_net` | `mknod_fifo_ns` | 6,111 ns | 5,620 ns | 6,259 ns | 10,350 ns | **1.09x** | 0.98x |
| 134 | `uselib` | `full_compat_abi` | `uselib_stub_ns` | 118 ns | 137 ns | 386 ns | 533 ns | 0.86x | 0.31x |
| 135 | `personality` | `sched_ext` | `personality_query_ns` | 159 ns | 127 ns | 338 ns | 521 ns | **1.25x** | 0.47x |
| 136 | `ustat` | `full_vfs_net` | `ustat_ns` | 150 ns | 189 ns | 396 ns | 915 ns | 0.79x | 0.38x |
| 137 | `statfs` | `vfs_meta` | `statfs_ns` | 692 ns | 342 ns | 517 ns | 986 ns | **2.02x** | **1.34x** |
| 138 | `fstatfs` | `vfs_meta` | `fstatfs_ns` | 337 ns | 214 ns | 419 ns | 807 ns | **1.57x** | 0.80x |
| 139 | `sysfs` | `sched_ext` | `sysfs_count_ns` | 257 ns | 137 ns | 351 ns | 588 ns | **1.88x** | 0.73x |
| 140 | `getpriority` | `proc` | `getpriority_ns` | 114 ns | 148 ns | 275 ns | 570 ns | 0.77x | 0.41x |
| 141 | `setpriority` | `full_proc_sig` | `setpriority_self_ns` | 208 ns | 673 ns | 866 ns | 1,982 ns | 0.31x | 0.24x |
| 142 | `sched_setparam` | `sched_ext` | `sched_setparam_ns` | 1,124 ns | 550 ns | 1,090 ns | 2,382 ns | **2.04x** | **1.03x** |
| 143 | `sched_getparam` | `sched_ext` | `sched_getparam_ns` | 182 ns | 184 ns | 369 ns | 792 ns | 0.99x | 0.49x |
| 144 | `sched_setscheduler` | `sched_ext` | `sched_setscheduler_ns` | 1,095 ns | 584 ns | 1,056 ns | 1,255 ns | **1.88x** | **1.04x** |
| 145 | `sched_getscheduler` | `sched_ext` | `sched_getscheduler_ns` | 151 ns | 144 ns | 356 ns | 612 ns | **1.05x** | 0.42x |
| 146 | `sched_get_priority_max` | `sched_ext` | `sched_get_priority_max_ns` | 127 ns | 135 ns | 313 ns | 656 ns | 0.94x | 0.41x |
| 147 | `sched_get_priority_min` | `sched_ext` | `sched_get_priority_min_ns` | 124 ns | 138 ns | 316 ns | 691 ns | 0.90x | 0.39x |
| 148 | `sched_rr_get_interval` | `sched_ext` | `sched_rr_get_interval_ns` | 217 ns | 261 ns | 423 ns | 891 ns | 0.83x | 0.51x |
| 149 | `mlock` | `mm` | `mlock_munlock_4k_ns` | 1,539 ns | 1,152 ns | 1,529 ns | 2,789 ns | **1.34x** | **1.01x** |
| 150 | `munlock` | `sched_ext` | `mlock2_munlock_4k_ns` | 4,182 ns | 1,420 ns | 1,886 ns | 2,956 ns | **2.95x** | **2.22x** |
| 151 | `mlockall` | `full_proc_sig` | `mlockall_validate_ns` | 184 ns | 111 ns | 343 ns | 575 ns | **1.66x** | 0.54x |
| 152 | `munlockall` | `full_proc_sig` | `munlockall_ns` | 473 ns | 167 ns | 415 ns | 737 ns | **2.83x** | **1.14x** |
| 153 | `vhangup` | `full_admin_ns` | `vhangup_gate_ns` | 139 ns | 143 ns | 372 ns | 702 ns | 0.97x | 0.37x |
| 154 | `modify_ldt` | `sec_uring` | `modify_ldt_read_ns` | 105 ns | 136 ns | 348 ns | 558 ns | 0.77x | 0.30x |
| 155 | `pivot_root` | `full_admin_ns` | `pivot_root_gate_ns` | 228 ns | 266 ns | 529 ns | 960 ns | 0.86x | 0.43x |
| 156 | `_sysctl` | `full_compat_abi` | `sysctl_stub_ns` | 109 ns | 140 ns | 376 ns | 539 ns | 0.78x | 0.29x |
| 157 | `prctl` | `proc` | `prctl_get_name_ns` | 190 ns | 187 ns | 347 ns | 680 ns | **1.02x** | 0.55x |
| 158 | `arch_prctl` | `full_proc_sig` | `arch_prctl_get_fs_ns` | 194 ns | 183 ns | 428 ns | 766 ns | **1.06x** | 0.45x |
| 159 | `adjtimex` | `sched_ext` | `adjtimex_query_ns` | 1,148 ns | 525 ns | 773 ns | 1,178 ns | **2.19x** | **1.49x** |
| 160 | `setrlimit` | `full_proc_sig` | `setrlimit_nofile_ns` | 224 ns | 704 ns | 1,091 ns | 2,077 ns | 0.32x | 0.21x |
| 161 | `chroot` | `full_admin_ns` | `chroot_gate_ns` | 225 ns | 441 ns | 498 ns | 1,678 ns | 0.51x | 0.45x |
| 162 | `sync` | `full_vfs_net` | `sync_ns` | 408,296 ns | 21,936 ns | 23,480 ns | 17,743 ns | **18.61x** | **17.39x** |
| 163 | `acct` | `full_admin_ns` | `acct_gate_ns` | 133 ns | 197 ns | 457 ns | 899 ns | 0.68x | 0.29x |
| 164 | `settimeofday` | `full_admin_ns` | `settimeofday_validate_ns` | 157 ns | 204 ns | 456 ns | 898 ns | 0.77x | 0.34x |
| 165 | `mount` | `full_admin_ns` | `mount_gate_ns` | 1,264 ns | 206 ns | 477 ns | 858 ns | **6.14x** | **2.65x** |
| 166 | `umount2` | `full_admin_ns` | `umount2_gate_ns` | 304 ns | 819 ns | 1,095 ns | 1,608 ns | 0.37x | 0.28x |
| 167 | `swapon` | `full_admin_ns` | `swapon_gate_ns` | 122 ns | 847 ns | 1,126 ns | 1,600 ns | 0.14x | 0.11x |
| 168 | `swapoff` | `full_admin_ns` | `swapoff_gate_ns` | 124 ns | 822 ns | 1,060 ns | 1,547 ns | 0.15x | 0.12x |
| 169 | `reboot` | `full_admin_ns` | `reboot_gate_ns` | 135 ns | 194 ns | 401 ns | 1,413 ns | 0.70x | 0.34x |
| 170 | `sethostname` | `full_admin_ns` | `sethostname_validate_ns` | 129 ns | 420 ns | 409 ns | 2,021 ns | 0.31x | 0.32x |
| 171 | `setdomainname` | `full_admin_ns` | `setdomainname_validate_ns` | 127 ns | 412 ns | 694 ns | 2,523 ns | 0.31x | 0.18x |
| 172 | `iopl` | `full_admin_ns` | `iopl_validate_ns` | 115 ns | 145 ns | 345 ns | 615 ns | 0.79x | 0.33x |
| 173 | `ioperm` | `full_admin_ns` | `ioperm_validate_ns` | 114 ns | 143 ns | 347 ns | 592 ns | 0.80x | 0.33x |
| 174 | `create_module` | `full_compat_abi` | `create_module_stub_ns` | 113 ns | 137 ns | 393 ns | 562 ns | 0.82x | 0.29x |
| 175 | `init_module` | `full_admin_ns` | `init_module_gate_ns` | 123 ns | 229 ns | 870 ns | 2,469 ns | 0.54x | 0.14x |
| 176 | `delete_module` | `full_admin_ns` | `delete_module_gate_ns` | 124 ns | 421 ns | 873 ns | 2,389 ns | 0.29x | 0.14x |
| 177 | `get_kernel_syms` | `full_compat_abi` | `get_kernel_syms_stub_ns` | 113 ns | 139 ns | 377 ns | 557 ns | 0.81x | 0.30x |
| 178 | `query_module` | `full_compat_abi` | `query_module_stub_ns` | 112 ns | 138 ns | 357 ns | 573 ns | 0.81x | 0.31x |
| 179 | `quotactl` | `full_admin_ns` | `quotactl_gate_ns` | 117 ns | 158 ns | 351 ns | 724 ns | 0.74x | 0.33x |
| 180 | `nfsservctl` | `full_compat_abi` | `nfsservctl_stub_ns` | 113 ns | 141 ns | 372 ns | 577 ns | 0.80x | 0.30x |
| 181 | `getpmsg` | `full_compat_abi` | `getpmsg_stub_ns` | 115 ns | 142 ns | 360 ns | 582 ns | 0.81x | 0.32x |
| 182 | `putpmsg` | `full_compat_abi` | `putpmsg_stub_ns` | 112 ns | 147 ns | 365 ns | 583 ns | 0.76x | 0.31x |
| 183 | `afs_syscall` | `full_compat_abi` | `afs_syscall_stub_ns` | 117 ns | 145 ns | 373 ns | 578 ns | 0.81x | 0.31x |
| 184 | `tuxcall` | `full_compat_abi` | `tuxcall_stub_ns` | 113 ns | 143 ns | 357 ns | 589 ns | 0.79x | 0.32x |
| 185 | `security` | `full_compat_abi` | `security_stub_ns` | 117 ns | 150 ns | 377 ns | 578 ns | 0.78x | 0.31x |
| 186 | `gettid` | `proc` | `gettid_ns` | 118 ns | 131 ns | 289 ns | 629 ns | 0.90x | 0.41x |
| 187 | `readahead` | `io_ext` | `readahead_ns` | 140 ns | 170 ns | 353 ns | 671 ns | 0.82x | 0.40x |
| 188 | `setxattr` | `xattr_notify` | `setxattr_ns` | 1,718 ns | 557 ns | 843 ns | 1,396 ns | **3.08x** | **2.04x** |
| 189 | `lsetxattr` | `xattr_notify` | `lsetxattr_ns` | 1,752 ns | 557 ns | 850 ns | 1,439 ns | **3.15x** | **2.06x** |
| 190 | `fsetxattr` | `xattr_notify` | `fsetxattr_ns` | 1,396 ns | 397 ns | 741 ns | 1,275 ns | **3.52x** | **1.88x** |
| 191 | `getxattr` | `xattr_notify` | `getxattr_ns` | 1,195 ns | 659 ns | 1,049 ns | 1,383 ns | **1.81x** | **1.14x** |
| 192 | `lgetxattr` | `xattr_notify` | `lgetxattr_ns` | 1,079 ns | 620 ns | 869 ns | 1,417 ns | **1.74x** | **1.24x** |
| 193 | `fgetxattr` | `xattr_notify` | `fgetxattr_ns` | 608 ns | 499 ns | 724 ns | 1,243 ns | **1.22x** | 0.84x |
| 194 | `listxattr` | `xattr_notify` | `listxattr_ns` | 921 ns | 505 ns | 761 ns | 1,249 ns | **1.82x** | **1.21x** |
| 195 | `llistxattr` | `xattr_notify` | `llistxattr_ns` | 937 ns | 502 ns | 754 ns | 1,285 ns | **1.87x** | **1.24x** |
| 196 | `flistxattr` | `xattr_notify` | `flistxattr_ns` | 480 ns | 377 ns | 633 ns | 1,092 ns | **1.27x** | 0.76x |
| 197 | `removexattr` | `xattr_notify` | `set_removexattr_ns` | 3,091 ns | 1,903 ns | 2,512 ns | 3,781 ns | **1.62x** | **1.23x** |
| 198 | `lremovexattr` | `xattr_notify` | `lset_lremovexattr_ns` | 3,082 ns | 1,781 ns | 2,406 ns | 3,704 ns | **1.73x** | **1.28x** |
| 199 | `fremovexattr` | `xattr_notify` | `fset_fremovexattr_ns` | 2,758 ns | 1,457 ns | 2,057 ns | 3,557 ns | **1.89x** | **1.34x** |
| 200 | `tkill` | `full_proc_sig` | `tkill_0_ns` | 270 ns | 752 ns | 909 ns | 2,221 ns | 0.36x | 0.30x |
| 201 | `time` | `sched_ext` | `time_raw_ns` | 149 ns | 170 ns | 345 ns | 575 ns | 0.88x | 0.43x |
| 202 | `futex` | `ipc` | `futex_wait_eagain_ns` | 215 ns | 192 ns | 385 ns | 742 ns | **1.12x** | 0.56x |
| 203 | `sched_setaffinity` | `full_proc_sig` | `sched_setaffinity_ns` | 560 ns | 197 ns | 438 ns | 721 ns | **2.84x** | **1.28x** |
| 204 | `sched_getaffinity` | `proc` | `sched_getaffinity_ns` | 231 ns | 194 ns | 333 ns | 673 ns | **1.19x** | 0.69x |
| 205 | `set_thread_area` | `full_compat_abi` | `set_thread_area_stub_ns` | 118 ns | 143 ns | 373 ns | 557 ns | 0.83x | 0.32x |
| 206 | `io_setup` | `sec_uring` | `io_setup_destroy_ns` | 21,858,332 ns | 2,267 ns | 2,485 ns | 3,410 ns | **9641.96x** | **8796.11x** |
| 207 | `io_destroy` | `sec_uring` | `io_setup_destroy_ns` | 21,858,332 ns | 2,267 ns | 2,485 ns | 3,410 ns | **9641.96x** | **8796.11x** |
| 208 | `io_getevents` | `sec_uring` | `io_submit_getevents_4k_ns` | 624 ns | 874 ns | 1,306 ns | 2,355 ns | 0.71x | 0.48x |
| 209 | `io_submit` | `sec_uring` | `io_submit_getevents_4k_ns` | 624 ns | 874 ns | 1,306 ns | 2,355 ns | 0.71x | 0.48x |
| 210 | `io_cancel` | `full_compat_abi` | `io_cancel_validate_ns` | 180 ns | 225 ns | 503 ns | 910 ns | 0.80x | 0.36x |
| 211 | `get_thread_area` | `full_compat_abi` | `get_thread_area_stub_ns` | 118 ns | 139 ns | 385 ns | 543 ns | 0.85x | 0.31x |
| 212 | `lookup_dcookie` | `full_compat_abi` | `lookup_dcookie_stub_ns` | 116 ns | 147 ns | 381 ns | 548 ns | 0.79x | 0.30x |
| 213 | `epoll_create` | `full_vfs_net` | `epoll_create_close_ns` | 1,378 ns | 973 ns | 1,612 ns | 3,312 ns | **1.42x** | 0.85x |
| 214 | `epoll_ctl_old` | `full_compat_abi` | `epoll_ctl_old_stub_ns` | 119 ns | 150 ns | 376 ns | 525 ns | 0.79x | 0.32x |
| 215 | `epoll_wait_old` | `full_compat_abi` | `epoll_wait_old_stub_ns` | 116 ns | 153 ns | 376 ns | 537 ns | 0.76x | 0.31x |
| 216 | `remap_file_pages` | `full_compat_abi` | `remap_file_pages_validate_ns` | 119 ns | 138 ns | 390 ns | 550 ns | 0.86x | 0.31x |
| 217 | `getdents64` | `vfs_meta` | `getdents64_ns` | 606 ns | 501 ns | 909 ns | 1,570 ns | **1.21x** | 0.67x |
| 218 | `set_tid_address` | `full_proc_sig` | `set_tid_address_ns` | 167 ns | 154 ns | 385 ns | 608 ns | **1.08x** | 0.43x |
| 219 | `restart_syscall` | `full_compat_abi` | `restart_syscall_ns` | 109 ns | 139 ns | 404 ns | 544 ns | 0.78x | 0.27x |
| 220 | `semtimedop` | `sysv_mq` | `semtimedop_inc_dec_ns` | 609 ns | 468 ns | 996 ns | 1,723 ns | **1.30x** | 0.61x |
| 221 | `fadvise64` | `io_ext` | `fadvise64_ns` | 140 ns | 185 ns | 352 ns | 700 ns | 0.76x | 0.40x |
| 222 | `timer_create` | `full_proc_sig` | `timer_create_delete_ns` | 860 ns | 618 ns | 1,167 ns | 1,706 ns | **1.39x** | 0.74x |
| 223 | `timer_settime` | `full_proc_sig` | `timer_settime_disarm_ns` | 274 ns | 204 ns | 472 ns | 803 ns | **1.34x** | 0.58x |
| 224 | `timer_gettime` | `full_proc_sig` | `timer_gettime_ns` | 265 ns | 172 ns | 455 ns | 731 ns | **1.54x** | 0.58x |
| 225 | `timer_getoverrun` | `full_proc_sig` | `timer_getoverrun_ns` | 186 ns | 138 ns | 370 ns | 620 ns | **1.35x** | 0.50x |
| 226 | `timer_delete` | `full_proc_sig` | `timer_create_delete_ns` | 860 ns | 618 ns | 1,167 ns | 1,706 ns | **1.39x** | 0.74x |
| 227 | `clock_settime` | `full_admin_ns` | `clock_settime_validate_ns` | 156 ns | 206 ns | 437 ns | 890 ns | 0.76x | 0.36x |
| 228 | `clock_gettime` | `time` | `clock_gettime_raw_ns` | 162 ns | 197 ns | 372 ns | 698 ns | 0.82x | 0.44x |
| 229 | `clock_getres` | `time` | `clock_getres_ns` | 141 ns | 163 ns | 306 ns | 652 ns | 0.87x | 0.46x |
| 230 | `clock_nanosleep` | `time` | `clock_nanosleep_0_ns` | 260 ns | 203 ns | 357 ns | 744 ns | **1.28x** | 0.73x |
| 231 | `exit_group` | `proc` | `fork_exit_wait4_ns` | 75,172 ns | 132,039 ns | 106,373 ns | 109,114 ns | 0.57x | 0.71x |
| 232 | `epoll_wait` | `ipc` | `epoll_pipe_rtt_ns` | 873 ns | 944 ns | 1,366 ns | 2,780 ns | 0.92x | 0.64x |
| 233 | `epoll_ctl` | `ipc` | `epoll_ctl_add_del_ns` | 815 ns | 1,133 ns | 1,284 ns | 2,334 ns | 0.72x | 0.63x |
| 234 | `tgkill` | `full_proc_sig` | `tgkill_0_ns` | 277 ns | 572 ns | 933 ns | 2,159 ns | 0.48x | 0.30x |
| 235 | `utimes` | `io_ext` | `utimes_ns` | 640 ns | 453 ns | 589 ns | 1,106 ns | **1.41x** | **1.09x** |
| 236 | `vserver` | `full_compat_abi` | `vserver_stub_ns` | 118 ns | 156 ns | 370 ns | 544 ns | 0.76x | 0.32x |
| 237 | `mbind` | `sec_uring` | `mbind_4k_ns` | 494 ns | 233 ns | 405 ns | 749 ns | **2.12x** | **1.22x** |
| 238 | `set_mempolicy` | `sec_uring` | `set_mempolicy_ns` | 212 ns | 157 ns | 353 ns | 674 ns | **1.35x** | 0.60x |
| 239 | `get_mempolicy` | `sec_uring` | `get_mempolicy_ns` | 241 ns | 290 ns | 492 ns | 798 ns | 0.83x | 0.49x |
| 240 | `mq_open` | `sysv_mq` | `mq_open_unlink_ns` | 4,053 ns | 1,815 ns | 2,899 ns | 3,900 ns | **2.23x** | **1.40x** |
| 241 | `mq_unlink` | `sysv_mq` | `mq_open_unlink_ns` | 4,053 ns | 1,815 ns | 2,899 ns | 3,900 ns | **2.23x** | **1.40x** |
| 242 | `mq_timedsend` | `sysv_mq` | `mq_send_recv_64b_ns` | 855 ns | 647 ns | 1,261 ns | 1,924 ns | **1.32x** | 0.68x |
| 243 | `mq_timedreceive` | `sysv_mq` | `mq_send_recv_64b_ns` | 855 ns | 647 ns | 1,261 ns | 1,924 ns | **1.32x** | 0.68x |
| 244 | `mq_notify` | `sysv_mq` | `mq_notify_clear_ns` | 451 ns | 337 ns | 832 ns | 1,441 ns | **1.34x** | 0.54x |
| 245 | `mq_getsetattr` | `sysv_mq` | `mq_getsetattr_ns` | 214 ns | 192 ns | 434 ns | 784 ns | **1.11x** | 0.49x |
| 246 | `kexec_load` | `full_admin_ns` | `kexec_load_gate_ns` | 122 ns | 147 ns | 343 ns | 636 ns | 0.83x | 0.36x |
| 247 | `waitid` | `full_proc_sig` | `waitid_nochild_ns` | 291 ns | 200 ns | 445 ns | 672 ns | **1.46x** | 0.65x |
| 248 | `add_key` | `sec_uring` | `add_key_update_ns` | 861 ns | 688 ns | 901 ns | 1,274 ns | **1.25x** | 0.96x |
| 249 | `request_key` | `sec_uring` | `request_key_ns` | 601 ns | 354 ns | 540 ns | 1,015 ns | **1.70x** | **1.11x** |
| 250 | `keyctl` | `sec_uring` | `keyctl_read_ns` | 551 ns | 390 ns | 589 ns | 1,018 ns | **1.41x** | 0.94x |
| 251 | `ioprio_set` | `sched_ext` | `ioprio_set_ns` | 233 ns | 152 ns | 347 ns | 645 ns | **1.53x** | 0.67x |
| 252 | `ioprio_get` | `sched_ext` | `ioprio_get_ns` | 230 ns | 161 ns | 342 ns | 668 ns | **1.43x** | 0.67x |
| 253 | `inotify_init` | `xattr_notify` | `inotify_init_close_ns` | 1,357 ns | 1,083 ns | 1,630 ns | 2,594 ns | **1.25x** | 0.83x |
| 254 | `inotify_add_watch` | `xattr_notify` | `inotify_watch_add_rm_ns` | 2,602 ns | 2,549 ns | 3,120 ns | 4,757 ns | **1.02x** | 0.83x |
| 255 | `inotify_rm_watch` | `xattr_notify` | `inotify_watch_add_rm_ns` | 2,602 ns | 2,549 ns | 3,120 ns | 4,757 ns | **1.02x** | 0.83x |
| 256 | `migrate_pages` | `sec_uring` | `migrate_pages_noop_ns` | 10,945 ns | 513 ns | 693 ns | 1,215 ns | **21.34x** | **15.79x** |
| 257 | `openat` | `vfs_meta` | `openat_close_ns` | 1,198 ns | 952 ns | 1,278 ns | 2,449 ns | **1.26x** | 0.94x |
| 258 | `mkdirat` | `full_vfs_net` | `mkdirat_unlinkat_dir_ns` | 5,966 ns | 5,527 ns | 6,468 ns | 8,996 ns | **1.08x** | 0.92x |
| 259 | `mknodat` | `full_vfs_net` | `mknodat_fifo_ns` | 6,180 ns | 5,512 ns | 6,315 ns | 10,353 ns | **1.12x** | 0.98x |
| 260 | `fchownat` | `full_vfs_net` | `fchownat_noop_ns` | 937 ns | 705 ns | 960 ns | 2,728 ns | **1.33x** | 0.98x |
| 261 | `futimesat` | `io_ext` | `futimesat_ns` | 641 ns | 478 ns | 597 ns | 1,075 ns | **1.34x** | **1.07x** |
| 262 | `newfstatat` | `vfs_meta` | `newfstatat_ns` | 621 ns | 452 ns | 592 ns | 1,086 ns | **1.37x** | **1.05x** |
| 263 | `unlinkat` | `full_vfs_net` | `unlinkat_create_ns` | 8,145 ns | 3,866 ns | 4,789 ns | 6,900 ns | **2.11x** | **1.70x** |
| 264 | `renameat` | `full_vfs_net` | `renameat_swap_ns` | 5,142 ns | 5,182 ns | 6,078 ns | 7,958 ns | 0.99x | 0.85x |
| 265 | `linkat` | `full_vfs_net` | `linkat_unlink_ns` | 3,875 ns | 3,025 ns | 3,693 ns | 5,353 ns | **1.28x** | **1.05x** |
| 266 | `symlinkat` | `full_vfs_net` | `symlinkat_unlink_ns` | 7,729 ns | 6,563 ns | 7,534 ns | 9,744 ns | **1.18x** | **1.03x** |
| 267 | `readlinkat` | `full_vfs_net` | `readlinkat_ns` | 818 ns | 553 ns | 1,145 ns | 1,372 ns | **1.48x** | 0.71x |
| 268 | `fchmodat` | `full_vfs_net` | `fchmodat_ns` | 980 ns | 768 ns | 1,452 ns | 2,576 ns | **1.28x** | 0.67x |
| 269 | `faccessat` | `full_vfs_net` | `faccessat_ns` | 702 ns | 261 ns | 535 ns | 1,012 ns | **2.69x** | **1.31x** |
| 270 | `pselect6` | `ipc` | `pselect6_pipe_ready_ns` | 334 ns | 357 ns | 490 ns | 919 ns | 0.94x | 0.68x |
| 271 | `ppoll` | `ipc` | `ppoll_pipe_ready_ns` | 269 ns | 285 ns | 437 ns | 826 ns | 0.94x | 0.62x |
| 272 | `unshare` | `full_admin_ns` | `unshare_noop_ns` | 126 ns | 196 ns | 775 ns | 1,996 ns | 0.64x | 0.16x |
| 273 | `set_robust_list` | `full_proc_sig` | `set_robust_list_ns` | 153 ns | 153 ns | 408 ns | 655 ns | **1.00x** | 0.38x |
| 274 | `get_robust_list` | `full_proc_sig` | `get_robust_list_ns` | 278 ns | 284 ns | 530 ns | 782 ns | 0.98x | 0.52x |
| 275 | `splice` | `io_ext` | `splice_4k_ns` | 667 ns | 814 ns | 1,190 ns | 2,051 ns | 0.82x | 0.56x |
| 276 | `tee` | `io_ext` | `tee_4k_ns` | 1,564 ns | 1,625 ns | 2,269 ns | 3,838 ns | 0.96x | 0.69x |
| 277 | `sync_file_range` | `full_vfs_net` | `sync_file_range_ns` | 135 ns | 138 ns | 356 ns | 693 ns | 0.98x | 0.38x |
| 278 | `vmsplice` | `io_ext` | `vmsplice_4k_ns` | 707 ns | 865 ns | 1,175 ns | 2,039 ns | 0.82x | 0.60x |
| 279 | `move_pages` | `sec_uring` | `move_pages_status_ns` | 396 ns | 373 ns | 603 ns | 1,001 ns | **1.06x** | 0.66x |
| 280 | `utimensat` | `vfs_meta` | `utimensat_ns` | 684 ns | 434 ns | 614 ns | 1,071 ns | **1.58x** | **1.11x** |
| 281 | `epoll_pwait` | `full_vfs_net` | `epoll_pwait_empty_ns` | 225 ns | 211 ns | 459 ns | 738 ns | **1.07x** | 0.49x |
| 282 | `signalfd` | `full_vfs_net` | `signalfd_create_close_ns` | 1,205 ns | 948 ns | 1,507 ns | 3,437 ns | **1.27x** | 0.80x |
| 283 | `timerfd_create` | `full_vfs_net` | `timerfd_create_close_ns` | 1,278 ns | 988 ns | 1,501 ns | 3,394 ns | **1.29x** | 0.85x |
| 284 | `eventfd` | `full_vfs_net` | `eventfd_create_close_ns` | 1,380 ns | 916 ns | 1,447 ns | 3,352 ns | **1.51x** | 0.95x |
| 285 | `fallocate` | `io_ext` | `fallocate_4k_ns` | 288 ns | 187 ns | 362 ns | 768 ns | **1.54x** | 0.80x |
| 286 | `timerfd_settime` | `ipc` | `timerfd_set_get_ns` | 542 ns | 629 ns | 1,059 ns | 1,722 ns | 0.86x | 0.51x |
| 287 | `timerfd_gettime` | `ipc` | `timerfd_set_get_ns` | 542 ns | 629 ns | 1,059 ns | 1,722 ns | 0.86x | 0.51x |
| 288 | `accept4` | `full_vfs_net` | `accept4_unix_ns` | 10,440 ns | 7,062 ns | 9,524 ns | 14,204 ns | **1.48x** | **1.10x** |
| 289 | `signalfd4` | `ipc` | `signalfd4_read_ns` | 730 ns | 697 ns | 982 ns | 1,760 ns | **1.05x** | 0.74x |
| 290 | `eventfd2` | `ipc` | `eventfd2_rw_ns` | 402 ns | 598 ns | 955 ns | 1,801 ns | 0.67x | 0.42x |
| 291 | `epoll_create1` | `full_vfs_net` | `epoll_create1_close_ns` | 1,388 ns | 896 ns | 1,561 ns | 3,345 ns | **1.55x** | 0.89x |
| 292 | `dup3` | `vfs_meta` | `dup3_close_ns` | 322 ns | 415 ns | 809 ns | 1,568 ns | 0.78x | 0.40x |
| 293 | `pipe2` | `ipc` | `pipe2_create_close_ns` | 2,248 ns | 2,239 ns | 2,412 ns | 6,143 ns | **1.00x** | 0.93x |
| 294 | `inotify_init1` | `xattr_notify` | `inotify_init1_close_ns` | 1,662 ns | 1,130 ns | 1,636 ns | 2,634 ns | **1.47x** | **1.02x** |
| 295 | `preadv` | `io_ext` | `preadv_4k_ns` | 398 ns | 417 ns | 618 ns | 1,088 ns | 0.95x | 0.64x |
| 296 | `pwritev` | `io_ext` | `pwritev_4k_ns` | 452 ns | 409 ns | 597 ns | 1,093 ns | **1.11x** | 0.76x |
| 297 | `rt_tgsigqueueinfo` | `full_proc_sig` | `rt_tgsigqueueinfo_0_ns` | 287 ns | 592 ns | 915 ns | 2,303 ns | 0.48x | 0.31x |
| 298 | `perf_event_open` | `full_compat_abi` | `perf_event_open_validate_ns` | 124 ns | 137 ns | 373 ns | 516 ns | 0.91x | 0.33x |
| 299 | `recvmmsg` | `sched_ext` | `sendmmsg_recvmmsg_1k_ns` | 5,124 ns | 2,071 ns | 2,138 ns | 3,088 ns | **2.47x** | **2.40x** |
| 300 | `fanotify_init` | `full_compat_abi` | `fanotify_init_validate_ns` | 118 ns | 141 ns | 369 ns | 527 ns | 0.84x | 0.32x |
| 301 | `fanotify_mark` | `full_compat_abi` | `fanotify_mark_validate_ns` | 115 ns | 140 ns | 373 ns | 534 ns | 0.82x | 0.31x |
| 302 | `prlimit64` | `proc` | `prlimit64_ns` | 164 ns | 238 ns | 323 ns | 706 ns | 0.69x | 0.51x |
| 303 | `name_to_handle_at` | `full_admin_ns` | `name_to_handle_at_validate_ns` | 216 ns | 157 ns | 383 ns | 640 ns | **1.38x** | 0.56x |
| 304 | `open_by_handle_at` | `full_admin_ns` | `open_by_handle_at_gate_ns` | 737 ns | 266 ns | 520 ns | 731 ns | **2.77x** | **1.42x** |
| 305 | `clock_adjtime` | `sched_ext` | `clock_adjtime_query_ns` | 1,104 ns | 495 ns | 783 ns | 1,206 ns | **2.23x** | **1.41x** |
| 306 | `syncfs` | `io_ext` | `syncfs_ns` | 351 ns | 171 ns | 324 ns | 634 ns | **2.05x** | **1.08x** |
| 307 | `sendmmsg` | `sched_ext` | `sendmmsg_recvmmsg_1k_ns` | 5,124 ns | 2,071 ns | 2,138 ns | 3,088 ns | **2.47x** | **2.40x** |
| 308 | `setns` | `full_admin_ns` | `setns_validate_ns` | 114 ns | 426 ns | 792 ns | 2,335 ns | 0.27x | 0.14x |
| 309 | `getcpu` | `proc` | `getcpu_ns` | 149 ns | 180 ns | 319 ns | 790 ns | 0.83x | 0.47x |
| 310 | `process_vm_readv` | `sched_ext` | `process_vm_readv_4k_ns` | 666 ns | 421 ns | 588 ns | 1,005 ns | **1.58x** | **1.13x** |
| 311 | `process_vm_writev` | `sched_ext` | `process_vm_writev_4k_ns` | 678 ns | 556 ns | 753 ns | 1,075 ns | **1.22x** | 0.90x |
| 312 | `kcmp` | `sched_ext` | `kcmp_vm_ns` | 322 ns | 133 ns | 343 ns | 592 ns | **2.42x** | 0.94x |
| 313 | `finit_module` | `full_admin_ns` | `finit_module_gate_ns` | 118 ns | 405 ns | 847 ns | 2,527 ns | 0.29x | 0.14x |
| 314 | `sched_setattr` | `sched_ext` | `sched_setattr_ns` | 296 ns | 397 ns | 900 ns | 2,554 ns | 0.75x | 0.33x |
| 315 | `sched_getattr` | `sched_ext` | `sched_getattr_ns` | 192 ns | 191 ns | 382 ns | 818 ns | **1.01x** | 0.50x |
| 316 | `renameat2` | `full_vfs_net` | `renameat2_swap_ns` | 5,842 ns | 5,201 ns | 6,242 ns | 7,995 ns | **1.12x** | 0.94x |
| 317 | `seccomp` | `full_proc_sig` | `seccomp_validate_ns` | 144 ns | 217 ns | 405 ns | 798 ns | 0.66x | 0.36x |
| 318 | `getrandom` | `time` | `getrandom_32b_ns` | 319 ns | 372 ns | 492 ns | 887 ns | 0.86x | 0.65x |
| 319 | `memfd_create` | `vfs_io` | `memfd_rw_close_ns` | 4,707 ns | 4,346 ns | 4,550 ns | 8,332 ns | **1.08x** | **1.03x** |
| 320 | `kexec_file_load` | `full_admin_ns` | `kexec_file_load_gate_ns` | 123 ns | 133 ns | 342 ns | 569 ns | 0.92x | 0.36x |
| 321 | `bpf` | `full_compat_abi` | `bpf_validate_ns` | 167 ns | 255 ns | 920 ns | 2,130 ns | 0.65x | 0.18x |
| 322 | `execveat` | `full_proc_sig` | `execveat_noop_ns` | 201,292 ns | 255,742 ns | 307,064 ns | 268,567 ns | 0.79x | 0.66x |
| 323 | `userfaultfd` | `full_compat_abi` | `userfaultfd_validate_ns` | 107 ns | 141 ns | 373 ns | 554 ns | 0.76x | 0.29x |
| 324 | `membarrier` | `ipc` | `membarrier_query_ns` | 120 ns | 163 ns | 363 ns | 507 ns | 0.74x | 0.33x |
| 325 | `mlock2` | `sched_ext` | `mlock2_munlock_4k_ns` | 4,182 ns | 1,420 ns | 1,886 ns | 2,956 ns | **2.95x** | **2.22x** |
| 326 | `copy_file_range` | `io_ext` | `copy_file_range_4k_ns` | 694 ns | 559 ns | 717 ns | 1,178 ns | **1.24x** | 0.97x |
| 327 | `preadv2` | `io_ext` | `preadv2_4k_ns` | 414 ns | 402 ns | 653 ns | 1,058 ns | **1.03x** | 0.63x |
| 328 | `pwritev2` | `io_ext` | `pwritev2_4k_ns` | 428 ns | 402 ns | 587 ns | 1,047 ns | **1.06x** | 0.73x |
| 329 | `pkey_mprotect` | `sec_uring` | `pkey_mprotect_4k_ns` | 283 ns | 392 ns | 832 ns | 1,232 ns | 0.72x | 0.34x |
| 330 | `pkey_alloc` | `full_compat_abi` | `pkey_alloc_validate_ns` | 115 ns | 136 ns | 394 ns | 516 ns | 0.85x | 0.29x |
| 331 | `pkey_free` | `full_compat_abi` | `pkey_free_validate_ns` | 129 ns | 137 ns | 386 ns | 523 ns | 0.94x | 0.33x |
| 332 | `statx` | `vfs_meta` | `statx_ns` | 655 ns | 377 ns | 715 ns | 1,012 ns | **1.74x** | 0.92x |
| 333 | `io_pgetevents` | `sec_uring` | `io_pgetevents_empty_ns` | 166 ns | 254 ns | 452 ns | 830 ns | 0.65x | 0.37x |
| 334 | `rseq` | `full_proc_sig` | `rseq_validate_ns` | 138 ns | 124 ns | 332 ns | 573 ns | **1.11x** | 0.42x |
| 335 | `uretprobe` | `full_compat_abi` | `uretprobe_child_ns` | 109,813 ns | 97,963 ns | 104,927 ns | 85,692 ns | **1.12x** | **1.05x** |
| 336 | `uprobe` | `full_compat_abi` | `uprobe_stub_ns` | 139 ns | 147 ns | 365 ns | 515 ns | 0.95x | 0.38x |
| 424 | `pidfd_send_signal` | `sched_ext` | `pidfd_send_signal_0_ns` | 267 ns | 224 ns | 707 ns | 2,242 ns | **1.19x** | 0.38x |
| 425 | `io_uring_setup` | `sec_uring` | `io_uring_setup_close_ns` | 9,311 ns | 4,923 ns | 5,752 ns | 6,175 ns | **1.89x** | **1.62x** |
| 426 | `io_uring_enter` | `sec_uring` | `io_uring_enter_noop_ns` | 184 ns | 165 ns | 404 ns | 709 ns | **1.12x** | 0.46x |
| 427 | `io_uring_register` | `sec_uring` | `io_uring_register_probe_ns` | 449 ns | 302 ns | 530 ns | 932 ns | **1.49x** | 0.85x |
| 428 | `open_tree` | `full_admin_ns` | `open_tree_validate_ns` | 270 ns | 261 ns | 457 ns | 899 ns | **1.03x** | 0.59x |
| 429 | `move_mount` | `full_admin_ns` | `move_mount_validate_ns` | 133 ns | 187 ns | 383 ns | 762 ns | 0.71x | 0.35x |
| 430 | `fsopen` | `full_admin_ns` | `fsopen_validate_ns` | 124 ns | 200 ns | 400 ns | 759 ns | 0.62x | 0.31x |
| 431 | `fsconfig` | `full_admin_ns` | `fsconfig_validate_ns` | 122 ns | 143 ns | 387 ns | 553 ns | 0.85x | 0.32x |
| 432 | `fsmount` | `full_admin_ns` | `fsmount_validate_ns` | 137 ns | 149 ns | 363 ns | 586 ns | 0.92x | 0.38x |
| 433 | `fspick` | `full_admin_ns` | `fspick_validate_ns` | 130 ns | 200 ns | 442 ns | 726 ns | 0.65x | 0.29x |
| 434 | `pidfd_open` | `sched_ext` | `pidfd_open_close_ns` | 1,981 ns | 1,076 ns | 1,566 ns | 3,766 ns | **1.84x** | **1.27x** |
| 435 | `clone3` | `full_proc_sig` | `clone3_exit_wait4_ns` | 100,276 ns | 64,486 ns | 75,553 ns | 61,001 ns | **1.56x** | **1.33x** |
| 436 | `close_range` | `io_ext` | `close_range_ns` | 313 ns | 409 ns | 731 ns | 1,455 ns | 0.77x | 0.43x |
| 437 | `openat2` | `vfs_meta` | `openat2_close_ns` | 1,204 ns | 1,024 ns | 1,359 ns | 3,815 ns | **1.18x** | 0.89x |
| 438 | `pidfd_getfd` | `sched_ext` | `pidfd_getfd_close_ns` | 535 ns | 510 ns | 1,447 ns | 3,269 ns | **1.05x** | 0.37x |
| 439 | `faccessat2` | `vfs_meta` | `faccessat2_ns` | 522 ns | 314 ns | 461 ns | 889 ns | **1.66x** | **1.13x** |
| 440 | `process_madvise` | `modern_vfs_mm` | `process_madvise_cold_ns` | 950 ns | 798 ns | 1,066 ns | 1,447 ns | **1.19x** | 0.89x |
| 441 | `epoll_pwait2` | `sched_ext` | `epoll_pwait2_ready_ns` | 272 ns | 292 ns | 478 ns | 865 ns | 0.93x | 0.57x |
| 442 | `mount_setattr` | `full_admin_ns` | `mount_setattr_validate_ns` | 127 ns | 142 ns | 379 ns | 563 ns | 0.89x | 0.34x |
| 443 | `quotactl_fd` | `full_admin_ns` | `quotactl_fd_gate_ns` | 119 ns | 139 ns | 326 ns | 590 ns | 0.86x | 0.37x |
| 444 | `landlock_create_ruleset` | `sec_uring` | `landlock_version_ns` | 155 ns | 131 ns | 357 ns | 538 ns | **1.18x** | 0.43x |
| 445 | `landlock_add_rule` | `sec_uring` | `landlock_ruleset_add_close_ns` | 1,612 ns | 1,295 ns | 2,388 ns | 3,225 ns | **1.24x** | 0.68x |
| 446 | `landlock_restrict_self` | `full_compat_abi` | `landlock_restrict_self_validate_ns` | 116 ns | 141 ns | 361 ns | 539 ns | 0.82x | 0.32x |
| 447 | `memfd_secret` | `full_compat_abi` | `memfd_secret_validate_ns` | 123 ns | 137 ns | 382 ns | 562 ns | 0.90x | 0.32x |
| 448 | `process_mrelease` | `full_compat_abi` | `process_mrelease_validate_ns` | 117 ns | 140 ns | 400 ns | 554 ns | 0.84x | 0.29x |
| 449 | `futex_waitv` | `modern_vfs_mm` | `futex_waitv_eagain_ns` | 365 ns | 211 ns | 450 ns | 765 ns | **1.73x** | 0.81x |
| 450 | `set_mempolicy_home_node` | `full_proc_sig` | `set_mempolicy_home_node_ns` | 273 ns | 236 ns | 482 ns | 820 ns | **1.16x** | 0.57x |
| 451 | `cachestat` | `modern_vfs_mm` | `cachestat_4k_ns` | 257 ns | 255 ns | 501 ns | 890 ns | **1.01x** | 0.51x |
| 452 | `fchmodat2` | `full_vfs_net` | `fchmodat2_ns` | 980 ns | 734 ns | 1,240 ns | 2,600 ns | **1.34x** | 0.79x |
| 453 | `map_shadow_stack` | `full_compat_abi` | `map_shadow_stack_validate_ns` | 113 ns | 136 ns | 375 ns | 531 ns | 0.83x | 0.30x |
| 454 | `futex_wake` | `modern_vfs_mm` | `futex_wake_empty_v2_ns` | 187 ns | 163 ns | 407 ns | 696 ns | **1.15x** | 0.46x |
| 455 | `futex_wait` | `modern_vfs_mm` | `futex_wait_eagain_v2_ns` | 265 ns | 180 ns | 432 ns | 696 ns | **1.47x** | 0.61x |
| 456 | `futex_requeue` | `modern_vfs_mm` | `futex_requeue_empty_ns` | 387 ns | 213 ns | 457 ns | 743 ns | **1.82x** | 0.85x |
| 457 | `statmount` | `modern_vfs_mm` | `statmount_root_ns` | 717 ns | 469 ns | 768 ns | 1,102 ns | **1.53x** | 0.93x |
| 458 | `listmount` | `modern_vfs_mm` | `listmount_root_ns` | 622 ns | 344 ns | 581 ns | 902 ns | **1.81x** | **1.07x** |
| 459 | `lsm_get_self_attr` | `sec_uring` | `lsm_get_self_attr_ns` | 444 ns | 455 ns | 652 ns | 984 ns | 0.98x | 0.68x |
| 460 | `lsm_set_self_attr` | `full_compat_abi` | `lsm_set_self_attr_validate_ns` | 119 ns | 138 ns | 368 ns | 534 ns | 0.86x | 0.32x |
| 461 | `lsm_list_modules` | `sec_uring` | `lsm_list_modules_ns` | 389 ns | 255 ns | 517 ns | 775 ns | **1.53x** | 0.75x |
| 462 | `mseal` | `sec_uring` | `mseal_4k_ns` | 274 ns | 198 ns | 394 ns | 790 ns | **1.38x** | 0.70x |
| 463 | `setxattrat` | `xattr_notify` | `setxattrat_ns` | 1,905 ns | 561 ns | 806 ns | 1,559 ns | **3.40x** | **2.36x** |
| 464 | `getxattrat` | `xattr_notify` | `getxattrat_ns` | 1,015 ns | 658 ns | 871 ns | 1,628 ns | **1.54x** | **1.17x** |
| 465 | `listxattrat` | `xattr_notify` | `listxattrat_ns` | 842 ns | 521 ns | 776 ns | 1,390 ns | **1.62x** | **1.09x** |
| 466 | `removexattrat` | `xattr_notify` | `set_removexattrat_ns` | 2,649 ns | 1,974 ns | 2,573 ns | 4,122 ns | **1.34x** | **1.03x** |
| 467 | `open_tree_attr` | `full_admin_ns` | `open_tree_attr_validate_ns` | 264 ns | 270 ns | 474 ns | 916 ns | 0.98x | 0.56x |
| 468 | `file_getattr` | `modern_vfs_mm` | `file_getattr_ns` | 572 ns | 427 ns | 681 ns | 1,119 ns | **1.34x** | 0.84x |
| 469 | `file_setattr` | `full_vfs_net` | `file_setattr_validate_ns` | 196 ns | 134 ns | 373 ns | 677 ns | **1.46x** | 0.53x |
| 470 | `listns` | `modern_vfs_mm` | `listns_ns` | 2,570 ns | 435 ns | 688 ns | 999 ns | **5.91x** | **3.74x** |
| 471 | `rseq_slice_yield` | `full_proc_sig` | `rseq_slice_yield_ns` | 133 ns | 126 ns | 325 ns | 581 ns | **1.06x** | 0.41x |
| 472 | `fchroot` | `full_admin_ns` | `fchroot_gate_ns` | 126 ns | 148 ns | 361 ns | 629 ns | 0.85x | 0.35x |

## Nilix Native Extension Syscalls (24)

| NR | Name | Variant | Pledge Policy |
|---:|---|---|---|
| `500` | `cgroup_create` | `CgroupCreate` | `PledgePolicy::Unpledged` |
| `501` | `cgroup_destroy` | `CgroupDestroy` | `PledgePolicy::Unpledged` |
| `502` | `cgroup_attach` | `CgroupAttach` | `PledgePolicy::Unpledged` |
| `503` | `cgroup_set_limit` | `CgroupSetLimit` | `PledgePolicy::Unpledged` |
| `504` | `cgroup_get_stats` | `CgroupGetStats` | `PledgePolicy::Unpledged` |
| `505` | `compliance_status` | `ComplianceStatus` | `PledgePolicy::Unpledged` |
| `506` | `fips_enable` | `FipsEnable` | `PledgePolicy::Unpledged` |
| `507` | `compliance_query` | `ComplianceQuery` | `PledgePolicy::Unpledged` |
| `508` | `audit_export` | `AuditExport` | `PledgePolicy::Unpledged` |
| `509` | `kpatch_load` | `KpatchLoad` | `PledgePolicy::Unpledged` |
| `510` | `kpatch_enable` | `KpatchEnable` | `PledgePolicy::Unpledged` |
| `511` | `kpatch_disable` | `KpatchDisable` | `PledgePolicy::Unpledged` |
| `512` | `kpatch_unload` | `KpatchUnload` | `PledgePolicy::Unpledged` |
| `513` | `cgroup_delegate` | `CgroupDelegate` | `PledgePolicy::Unpledged` |
| `514` | `kpatch_enable_all` | `KpatchEnableAll` | `PledgePolicy::Unpledged` |
| `515` | `kpatch_disable_all` | `KpatchDisableAll` | `PledgePolicy::Unpledged` |
| `516` | `cgroup_get_stats2` | `CgroupGetStats2` | `PledgePolicy::Unpledged` |
| `517` | `spawn_image` | `SpawnImage` | `PledgePolicy::PrivateNeverPledged` |
| `518` | `move_net_device` | `MoveNetDevice` | `PledgePolicy::Unpledged` |
| `520` | `kcov_init` | `KcovInit` | `PledgePolicy::Unpledged` |
| `521` | `kcov_enable` | `KcovEnable` | `PledgePolicy::Unpledged` |
| `522` | `kcov_disable` | `KcovDisable` | `PledgePolicy::Unpledged` |
| `523` | `kcov_dump` | `KcovDump` | `PledgePolicy::Unpledged` |
| `524` | `kcov_reset` | `KcovReset` | `PledgePolicy::Unpledged` |
