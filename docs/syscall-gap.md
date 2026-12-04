# Nilix vs Linux x86-64 Syscall Coverage & Gap Report

- **Generated at**: `2026-12-04T07:29:26Z`
- **Nilix commit**: `a169043` (`kernel/seccomp/syscall_table.rs`)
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

- **Per-Syscall Geomean (386 syscalls, raw)**: `kvm_4vcpu_host` = **1.04x**, `kvm_4vcpu_hw` = 0.72x, `kvm_4vcpu` = 0.40x
- **Adjusted Per-Syscall Geomean (377 comparable syscalls)**: `kvm_4vcpu_host` = 0.96x, `kvm_4vcpu_hw` = 0.67x, `kvm_4vcpu` = 0.37x
- **Per-Syscall Parity (`kvm_4vcpu_host`)**: `>= 1.00x`: **188 / 386**, `>= 0.90x`: **222 / 386**, `>= 0.80x`: **277 / 386**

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
