# Nilix vs Host Linux — Comprehensive Syscall Benchmark Report

- **Generated at**: `2026-12-02T02:08:25Z`
- **Nilix commit**: `54829f9`
- **Host Linux**: `Linux 7.3.6-300.fc45.x86_64` on `11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz`
- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`
- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp,+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`
- **Metrics measured**: Host=`110`, Nilix HW=`110` (skipped=`0`), Nilix Std=`110` (skipped=`0`)

> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).

## Executive Highlights

- **Beating Host Linux (`>= 1.00x`)**: **8 / 110** benchmarks
- **Near Parity or Faster (`>= 0.80x`)**: **16 / 110** benchmarks
- **Linux x86-64 Syscall Coverage**: **222 / 386 (57.51%)** + **24** Nilix native syscalls

### Top 10 Nilix Wins vs Host Linux (`kvm_4vcpu_hw`)

| Suite | Benchmark | Nilix HW | Host Linux | Ratio (HW vs Host) |
|---|---|---:|---:|---:|
| `mm` | `mmap_munmap_4k_ns` | 912 ns | 1,742 ns | **1.91x** |
| `ipc` | `ctx_switch_pipe_ns` | 1,590 ns | 2,857 ns | **1.80x** |
| `net` | `socketpair_unix_close_ns` | 4,641 ns | 6,090 ns | **1.31x** |
| `net` | `unix_stream_64k_mbps` | 53,839 Mbps | 44,402 Mbps | **1.21x** |
| `mm` | `mmap_touch_munmap_ops_sec` | 306,139 ops/s | 257,433 ops/s | **1.19x** |
| `net` | `tcp_loopback_64k_mbps` | 36,294 Mbps | 31,435 Mbps | **1.15x** |
| `vfs_io` | `memfd_rw_close_ns` | 4,470 ns | 5,010 ns | **1.12x** |
| `net` | `socket_close_inet_ns` | 3,050 ns | 3,374 ns | **1.11x** |
| `ipc` | `pipe_4k_bw_mbps` | 17,243 Mbps | 17,569 Mbps | 0.98x |
| `proc` | `fork_exit_wait4_ns` | 66,450 ns | 61,275 ns | 0.92x |

### Top 15 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_hw`)

| Suite | Benchmark | Syscalls | Nilix HW | Host Linux | Ratio |
|---|---|---|---:|---:|---:|
| `vfs_meta` | `dup3_close_ns` | `dup3,close` | 983 ns | 301 ns | 0.31x |
| `ipc` | `signalfd4_read_ns` | `kill,signalfd4,read` | 2,209 ns | 679 ns | 0.31x |
| `proc` | `getpid_ns` | `getpid` | 354 ns | 110 ns | 0.31x |
| `ipc` | `pipe_1b_rtt_ns` | `write,read` | 1,635 ns | 512 ns | 0.31x |
| `proc` | `umask_ns` | `umask` | 358 ns | 114 ns | 0.32x |
| `ipc` | `eventfd2_rw_ns` | `eventfd2,write,read` | 1,136 ns | 367 ns | 0.32x |
| `vfs_meta` | `dup2_close_ns` | `dup2,close` | 945 ns | 308 ns | 0.33x |
| `vfs_meta` | `dup_close_ns` | `dup,close` | 944 ns | 316 ns | 0.33x |
| `vfs_meta` | `faccessat2_ns` | `faccessat2` | 1,520 ns | 520 ns | 0.34x |
| `vfs_io` | `write_4k_ramfs_ns` | `lseek,write` | 1,315 ns | 454 ns | 0.35x |
| `signal` | `sigaltstack_query_ns` | `sigaltstack` | 401 ns | 140 ns | 0.35x |
| `signal` | `rt_sigaction_query_ns` | `rt_sigaction` | 510 ns | 179 ns | 0.35x |
| `proc` | `gettid_ns` | `gettid` | 316 ns | 111 ns | 0.35x |
| `vfs_meta` | `access_ns` | `access` | 1,470 ns | 518 ns | 0.35x |
| `vfs_io` | `lseek_ns` | `lseek` | 361 ns | 128 ns | 0.35x |

## Full Suite Breakdown

### Process, Identity, Credentials & Scheduling (`proc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `getpid_ns` | `getpid` | 110 ns | 716 ns | 354 ns | 0.31x |
| `gettid_ns` | `gettid` | 111 ns | 643 ns | 316 ns | 0.35x |
| `getppid_ns` | `getppid` | 115 ns | 626 ns | 311 ns | 0.37x |
| `getuid_ns` | `getuid` | 110 ns | 619 ns | 294 ns | 0.37x |
| `geteuid_ns` | `geteuid` | 111 ns | 620 ns | 294 ns | 0.38x |
| `getgid_ns` | `getgid` | 110 ns | 676 ns | 269 ns | 0.41x |
| `getegid_ns` | `getegid` | 110 ns | 663 ns | 281 ns | 0.39x |
| `getpgrp_ns` | `getpgrp` | 110 ns | 671 ns | 290 ns | 0.38x |
| `getpgid_ns` | `getpgid` | 116 ns | 640 ns | 285 ns | 0.41x |
| `getsid_ns` | `getsid` | 116 ns | 679 ns | 297 ns | 0.39x |
| `getresuid_ns` | `getresuid` | 166 ns | 789 ns | 356 ns | 0.47x |
| `getresgid_ns` | `getresgid` | 171 ns | 799 ns | 356 ns | 0.48x |
| `getgroups_ns` | `getgroups` | 177 ns | 776 ns | 437 ns | 0.41x |
| `getcpu_ns` | `getcpu` | 146 ns | 765 ns | 340 ns | 0.43x |
| `umask_ns` | `umask` | 114 ns | 704 ns | 358 ns | 0.32x |
| `getpriority_ns` | `getpriority` | 114 ns | 664 ns | 304 ns | 0.38x |
| `uname_ns` | `uname` | 189 ns | 763 ns | 386 ns | 0.49x |
| `sysinfo_ns` | `sysinfo` | 198 ns | 1,022 ns | 422 ns | 0.47x |
| `getrlimit_ns` | `getrlimit` | 147 ns | 772 ns | 360 ns | 0.41x |
| `prlimit64_ns` | `prlimit64` | 162 ns | 760 ns | 371 ns | 0.44x |
| `getrusage_ns` | `getrusage` | 307 ns | 844 ns | 445 ns | 0.69x |
| `times_ns` | `times` | 254 ns | 817 ns | 427 ns | 0.59x |
| `prctl_get_name_ns` | `prctl` | 185 ns | 904 ns | 468 ns | 0.40x |
| `sched_yield_ns` | `sched_yield` | 209 ns | 920 ns | 462 ns | 0.45x |
| `sched_getaffinity_ns` | `sched_getaffinity` | 222 ns | 819 ns | 426 ns | 0.52x |
| `capget_ns` | `capget` | 210 ns | 894 ns | 511 ns | 0.41x |
| `fork_exit_wait4_ns` | `fork,exit_group,wait4` | 61,275 ns | 43,185 ns | 66,450 ns | 0.92x |
| `clone_thread_join_ns` | `clone,futex,exit` | 23,336 ns | 34,384 ns | 31,355 ns | 0.74x |

### Clocks, Sleep & CSPRNG (`time`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `clock_gettime_raw_ns` | `clock_gettime` | 162 ns | 738 ns | 403 ns | 0.40x |
| `clock_getres_ns` | `clock_getres` | 139 ns | 683 ns | 352 ns | 0.39x |
| `gettimeofday_raw_ns` | `gettimeofday` | 163 ns | 716 ns | 395 ns | 0.41x |
| `getrandom_32b_ns` | `getrandom` | 311 ns | 1,038 ns | 708 ns | 0.44x |
| `getrandom_4k_ns` | `getrandom` | 11,435 ns | 23,011 ns | 20,729 ns | 0.55x |
| `nanosleep_0_ns` | `nanosleep` | 275 ns | 837 ns | 315 ns | 0.87x |
| `clock_nanosleep_0_ns` | `clock_nanosleep` | 261 ns | 781 ns | 315 ns | 0.83x |

### VFS Path Lookup, Metadata & FD Table (`vfs_meta`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `open_read_close_ops_sec` | `open,read,close` | 672,357 ops/s | 178,968 ops/s | 370,242 ops/s | 0.55x |
| `openat_close_ns` | `openat,close` | 1,175 ns | 4,067 ns | 1,951 ns | 0.60x |
| `openat2_close_ns` | `openat2,close` | 1,183 ns | 4,879 ns | 2,395 ns | 0.49x |
| `stat_ns` | `stat` | 605 ns | 2,007 ns | 1,165 ns | 0.52x |
| `fstat_ns` | `fstat` | 240 ns | 1,007 ns | 491 ns | 0.49x |
| `lstat_ns` | `lstat` | 609 ns | 1,946 ns | 1,176 ns | 0.52x |
| `newfstatat_ns` | `newfstatat` | 610 ns | 1,908 ns | 1,185 ns | 0.51x |
| `statx_ns` | `statx` | 615 ns | 1,852 ns | 1,137 ns | 0.54x |
| `access_ns` | `access` | 518 ns | 2,235 ns | 1,470 ns | 0.35x |
| `faccessat2_ns` | `faccessat2` | 520 ns | 2,305 ns | 1,520 ns | 0.34x |
| `getcwd_ns` | `getcwd` | 402 ns | 1,501 ns | 880 ns | 0.46x |
| `statfs_ns` | `statfs` | 664 ns | 1,810 ns | 1,048 ns | 0.63x |
| `fstatfs_ns` | `fstatfs` | 330 ns | 1,162 ns | 675 ns | 0.49x |
| `readlink_ns` | `readlink` | 602 ns | 2,030 ns | 1,277 ns | 0.47x |
| `getdents64_ns` | `getdents64,lseek` | 579 ns | 2,092 ns | 1,108 ns | 0.52x |
| `fcntl_getfl_ns` | `fcntl` | 151 ns | 753 ns | 359 ns | 0.42x |
| `fcntl_getfd_ns` | `fcntl` | 146 ns | 725 ns | 343 ns | 0.43x |
| `dup_close_ns` | `dup,close` | 316 ns | 1,797 ns | 944 ns | 0.33x |
| `dup2_close_ns` | `dup2,close` | 308 ns | 1,772 ns | 945 ns | 0.33x |
| `dup3_close_ns` | `dup3,close` | 301 ns | 1,884 ns | 983 ns | 0.31x |
| `create_unlink_ns` | `open,close,unlink` | 6,427 ns | 12,916 ns | 9,046 ns | 0.71x |
| `mkdir_rmdir_ns` | `mkdir,rmdir` | 4,859 ns | 9,732 ns | 7,558 ns | 0.64x |
| `rename_pair_ns` | `rename` | 4,760 ns | 14,277 ns | 11,249 ns | 0.42x |
| `link_unlink_ns` | `link,unlink` | 2,886 ns | 10,380 ns | 7,778 ns | 0.37x |
| `chmod_ns` | `chmod` | 688 ns | 3,412 ns | 1,463 ns | 0.47x |
| `utimensat_ns` | `utimensat` | 641 ns | 2,045 ns | 1,136 ns | 0.56x |

### VFS Data I/O & Memfd (`vfs_io`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `lseek_ns` | `lseek` | 128 ns | 841 ns | 361 ns | 0.35x |
| `pread64_4k_ns` | `pread64` | 303 ns | 1,301 ns | 814 ns | 0.37x |
| `pwrite64_4k_ns` | `pwrite64` | 390 ns | 1,564 ns | 996 ns | 0.39x |
| `read_4k_ramfs_ns` | `lseek,read` | 455 ns | 2,234 ns | 1,266 ns | 0.36x |
| `write_4k_ramfs_ns` | `lseek,write` | 454 ns | 2,340 ns | 1,315 ns | 0.35x |
| `readv_4k_ns` | `lseek,readv` | 567 ns | 2,637 ns | 1,468 ns | 0.39x |
| `writev_4k_ns` | `lseek,writev` | 597 ns | 2,631 ns | 1,478 ns | 0.40x |
| `ftruncate_4k_ns` | `ftruncate` | 400 ns | 1,082 ns | 660 ns | 0.61x |
| `fsync_ramfs_ns` | `fsync` | 137 ns | 769 ns | 320 ns | 0.43x |
| `memfd_rw_close_ns` | `memfd_create,write,pread64,close` | 5,010 ns | 7,718 ns | 4,470 ns | **1.12x** |

### Virtual Memory & Page Faults (`mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `brk_noop_ns` | `brk` | 148 ns | 748 ns | 387 ns | 0.38x |
| `mmap_munmap_4k_ns` | `mmap,munmap` | 1,742 ns | 1,908 ns | 912 ns | **1.91x** |
| `mmap_touch_munmap_ops_sec` | `mmap,munmap` | 257,433 ops/s | 202,848 ops/s | 306,139 ops/s | **1.19x** |
| `page_fault_anon_4k_ns` | `mmap,munmap` | 1,391 ns | 2,121 ns | 1,843 ns | 0.75x |
| `mprotect_toggle_4k_ns` | `mprotect` | 1,687 ns | 4,988 ns | 4,024 ns | 0.42x |
| `madvise_dontneed_4k_ns` | `madvise` | 1,778 ns | 4,256 ns | 3,121 ns | 0.57x |
| `mlock_munlock_4k_ns` | `mlock,munlock` | 1,390 ns | 2,384 ns | 1,519 ns | 0.92x |
| `mremap_4k_8k_ns` | `mmap,mremap,munmap` | 3,198 ns | 5,347 ns | 3,556 ns | 0.90x |

### Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `pipe_create_close_ns` | `pipe,close` | 2,163 ns | 7,587 ns | 3,767 ns | 0.57x |
| `pipe2_create_close_ns` | `pipe2,close` | 2,298 ns | 7,879 ns | 3,859 ns | 0.60x |
| `pipe_1b_rtt_ns` | `write,read` | 512 ns | 2,855 ns | 1,635 ns | 0.31x |
| `epoll_pipe_rtt_ns` | `write,epoll_wait,read` | 808 ns | 3,897 ns | 2,268 ns | 0.36x |
| `epoll_ctl_add_del_ns` | `epoll_ctl` | 793 ns | 3,277 ns | 2,111 ns | 0.38x |
| `poll_pipe_ready_ns` | `poll` | 230 ns | 1,152 ns | 576 ns | 0.40x |
| `ppoll_pipe_ready_ns` | `ppoll` | 263 ns | 1,188 ns | 628 ns | 0.42x |
| `select_pipe_ready_ns` | `select` | 299 ns | 1,237 ns | 669 ns | 0.45x |
| `pselect6_pipe_ready_ns` | `pselect6` | 314 ns | 1,245 ns | 701 ns | 0.45x |
| `ctx_switch_pipe_ns` | `write,read` | 2,857 ns | 1,961 ns | 1,590 ns | **1.80x** |
| `pipe_4k_bw_mbps` | `write,read` | 17,569 Mbps | 15,078 Mbps | 17,243 Mbps | 0.98x |
| `futex_wake_empty_ns` | `futex` | 149 ns | 799 ns | 387 ns | 0.39x |
| `futex_wait_eagain_ns` | `futex` | 205 ns | 808 ns | 391 ns | 0.52x |
| `eventfd2_rw_ns` | `eventfd2,write,read` | 367 ns | 2,056 ns | 1,136 ns | 0.32x |
| `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 515 ns | 1,924 ns | 1,180 ns | 0.44x |
| `signalfd4_read_ns` | `kill,signalfd4,read` | 679 ns | 3,936 ns | 2,209 ns | 0.31x |
| `membarrier_query_ns` | `membarrier` | 116 ns | 697 ns | 321 ns | 0.36x |

### Signal Mask, Action & Full Delivery RTT (`signal`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 141 ns | 792 ns | 386 ns | 0.37x |
| `rt_sigaction_query_ns` | `rt_sigaction` | 179 ns | 865 ns | 510 ns | 0.35x |
| `rt_sigpending_ns` | `rt_sigpending` | 151 ns | 743 ns | 384 ns | 0.39x |
| `sigaltstack_query_ns` | `sigaltstack` | 140 ns | 800 ns | 401 ns | 0.35x |
| `kill_sigusr1_rtt_ns` | `kill,rt_sigreturn` | 1,346 ns | 4,871 ns | 3,611 ns | 0.37x |

### Networking — AF_UNIX, TCP & UDP Loopback (`net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `socket_close_unix_ns` | `socket,close` | 2,766 ns | 5,268 ns | 3,219 ns | 0.86x |
| `socket_close_inet_ns` | `socket,close` | 3,374 ns | 5,258 ns | 3,050 ns | **1.11x** |
| `socketpair_unix_close_ns` | `socketpair,close` | 6,090 ns | 9,010 ns | 4,641 ns | **1.31x** |
| `unix_stream_64k_mbps` | `socketpair,write,read` | 44,402 Mbps | 45,227 Mbps | 53,839 Mbps | **1.21x** |
| `unix_dgram_1k_rtt_ns` | `sendto,recvfrom` | 1,016 ns | 4,205 ns | 2,605 ns | 0.39x |
| `setsockopt_getsockopt_ns` | `setsockopt,getsockopt` | 499 ns | 2,066 ns | 940 ns | 0.53x |
| `getsockname_ns` | `getsockname` | 237 ns | 1,075 ns | 515 ns | 0.46x |
| `tcp_loopback_64k_mbps` | `socket,bind,listen,accept,connect,write,read` | 31,435 Mbps | 38,434 Mbps | 36,294 Mbps | **1.15x** |
| `udp_loopback_1k_rtt_ns` | `sendto,recvfrom` | 3,208 ns | 4,976 ns | 3,706 ns | 0.87x |
