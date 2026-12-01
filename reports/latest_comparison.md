# Nilix vs Host Linux — Comprehensive Syscall Benchmark Report

- **Generated at**: `2026-12-01T17:53:19Z`
- **Nilix commit**: `5c4c025`
- **Host Linux**: `Linux 7.3.6-300.fc45.x86_64` on `11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz`
- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`
- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp,+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`
- **Metrics measured**: Host=`110`, Nilix HW=`110` (skipped=`0`), Nilix Std=`110` (skipped=`0`)

> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).

## Executive Highlights

- **Beating Host Linux (`>= 1.00x`)**: **8 / 110** benchmarks
- **Near Parity or Faster (`>= 0.80x`)**: **15 / 110** benchmarks
- **Linux x86-64 Syscall Coverage**: **198 / 386 (51.3%)** + **24** Nilix native syscalls

### Top 10 Nilix Wins vs Host Linux (`kvm_4vcpu_hw`)

| Suite | Benchmark | Nilix HW | Host Linux | Ratio (HW vs Host) |
|---|---|---:|---:|---:|
| `ipc` | `ctx_switch_pipe_ns` | 1,334 ns | 2,857 ns | **2.14x** |
| `mm` | `mmap_munmap_4k_ns` | 998 ns | 1,742 ns | **1.75x** |
| `net` | `tcp_loopback_64k_mbps` | 39,765 Mbps | 31,435 Mbps | **1.26x** |
| `net` | `socketpair_unix_close_ns` | 5,252 ns | 6,090 ns | **1.16x** |
| `ipc` | `pipe_4k_bw_mbps` | 19,929 Mbps | 17,569 Mbps | **1.13x** |
| `net` | `socket_close_inet_ns` | 3,150 ns | 3,374 ns | **1.07x** |
| `vfs_io` | `memfd_rw_close_ns` | 4,678 ns | 5,010 ns | **1.07x** |
| `mm` | `mmap_touch_munmap_ops_sec` | 269,077 ops/s | 257,433 ops/s | **1.05x** |
| `net` | `unix_stream_64k_mbps` | 43,800 Mbps | 44,402 Mbps | 0.99x |
| `mm` | `mremap_4k_8k_ns` | 3,451 ns | 3,198 ns | 0.93x |

### Top 15 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_hw`)

| Suite | Benchmark | Syscalls | Nilix HW | Host Linux | Ratio |
|---|---|---|---:|---:|---:|
| `vfs_meta` | `dup3_close_ns` | `dup3,close` | 1,539 ns | 301 ns | 0.20x |
| `ipc` | `signalfd4_read_ns` | `kill,signalfd4,read` | 3,292 ns | 679 ns | 0.21x |
| `proc` | `getpriority_ns` | `getpriority` | 551 ns | 114 ns | 0.21x |
| `vfs_meta` | `getdents64_ns` | `getdents64,lseek` | 2,487 ns | 579 ns | 0.23x |
| `ipc` | `eventfd2_rw_ns` | `eventfd2,write,read` | 1,562 ns | 367 ns | 0.23x |
| `vfs_meta` | `fstat_ns` | `fstat` | 1,009 ns | 240 ns | 0.24x |
| `ipc` | `pselect6_pipe_ready_ns` | `pselect6` | 1,256 ns | 314 ns | 0.25x |
| `vfs_meta` | `readlink_ns` | `readlink` | 2,404 ns | 602 ns | 0.25x |
| `ipc` | `select_pipe_ready_ns` | `select` | 1,193 ns | 299 ns | 0.25x |
| `signal` | `rt_sigpending_ns` | `rt_sigpending` | 600 ns | 151 ns | 0.25x |
| `vfs_meta` | `faccessat2_ns` | `faccessat2` | 2,019 ns | 520 ns | 0.26x |
| `signal` | `sigaltstack_query_ns` | `sigaltstack` | 534 ns | 140 ns | 0.26x |
| `proc` | `getppid_ns` | `getppid` | 434 ns | 115 ns | 0.26x |
| `signal` | `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 532 ns | 141 ns | 0.27x |
| `vfs_meta` | `dup2_close_ns` | `dup2,close` | 1,138 ns | 308 ns | 0.27x |

## Full Suite Breakdown

### Process, Identity, Credentials & Scheduling (`proc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `getpid_ns` | `getpid` | 110 ns | 691 ns | 308 ns | 0.36x |
| `gettid_ns` | `gettid` | 111 ns | 608 ns | 299 ns | 0.37x |
| `getppid_ns` | `getppid` | 115 ns | 717 ns | 434 ns | 0.26x |
| `getuid_ns` | `getuid` | 110 ns | 660 ns | 379 ns | 0.29x |
| `geteuid_ns` | `geteuid` | 111 ns | 656 ns | 369 ns | 0.30x |
| `getgid_ns` | `getgid` | 110 ns | 655 ns | 355 ns | 0.31x |
| `getegid_ns` | `getegid` | 110 ns | 679 ns | 378 ns | 0.29x |
| `getpgrp_ns` | `getpgrp` | 110 ns | 664 ns | 374 ns | 0.29x |
| `getpgid_ns` | `getpgid` | 116 ns | 707 ns | 377 ns | 0.31x |
| `getsid_ns` | `getsid` | 116 ns | 672 ns | 378 ns | 0.31x |
| `getresuid_ns` | `getresuid` | 166 ns | 934 ns | 579 ns | 0.29x |
| `getresgid_ns` | `getresgid` | 171 ns | 976 ns | 611 ns | 0.28x |
| `getgroups_ns` | `getgroups` | 177 ns | 794 ns | 464 ns | 0.38x |
| `getcpu_ns` | `getcpu` | 146 ns | 810 ns | 443 ns | 0.33x |
| `umask_ns` | `umask` | 114 ns | 673 ns | 347 ns | 0.33x |
| `getpriority_ns` | `getpriority` | 114 ns | 881 ns | 551 ns | 0.21x |
| `uname_ns` | `uname` | 189 ns | 750 ns | 390 ns | 0.48x |
| `sysinfo_ns` | `sysinfo` | 198 ns | 1,201 ns | 669 ns | 0.30x |
| `getrlimit_ns` | `getrlimit` | 147 ns | 778 ns | 425 ns | 0.35x |
| `prlimit64_ns` | `prlimit64` | 162 ns | 904 ns | 588 ns | 0.28x |
| `getrusage_ns` | `getrusage` | 307 ns | 831 ns | 522 ns | 0.59x |
| `times_ns` | `times` | 254 ns | 812 ns | 487 ns | 0.52x |
| `prctl_get_name_ns` | `prctl` | 185 ns | 947 ns | 551 ns | 0.34x |
| `sched_yield_ns` | `sched_yield` | 209 ns | 1,167 ns | 699 ns | 0.30x |
| `sched_getaffinity_ns` | `sched_getaffinity` | 222 ns | 972 ns | 596 ns | 0.37x |
| `capget_ns` | `capget` | 210 ns | 906 ns | 573 ns | 0.37x |
| `fork_exit_wait4_ns` | `fork,exit_group,wait4` | 61,275 ns | 40,368 ns | 68,059 ns | 0.90x |
| `clone_thread_join_ns` | `clone,futex,exit` | 23,336 ns | 33,048 ns | 27,665 ns | 0.84x |

### Clocks, Sleep & CSPRNG (`time`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `clock_gettime_raw_ns` | `clock_gettime` | 162 ns | 807 ns | 439 ns | 0.37x |
| `clock_getres_ns` | `clock_getres` | 139 ns | 774 ns | 387 ns | 0.36x |
| `gettimeofday_raw_ns` | `gettimeofday` | 163 ns | 818 ns | 427 ns | 0.38x |
| `getrandom_32b_ns` | `getrandom` | 311 ns | 1,340 ns | 926 ns | 0.34x |
| `getrandom_4k_ns` | `getrandom` | 11,435 ns | 25,995 ns | 23,281 ns | 0.49x |
| `nanosleep_0_ns` | `nanosleep` | 275 ns | 932 ns | 382 ns | 0.72x |
| `clock_nanosleep_0_ns` | `clock_nanosleep` | 261 ns | 889 ns | 407 ns | 0.64x |

### VFS Path Lookup, Metadata & FD Table (`vfs_meta`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `open_read_close_ops_sec` | `open,read,close` | 672,357 ops/s | 160,370 ops/s | 328,288 ops/s | 0.49x |
| `openat_close_ns` | `openat,close` | 1,175 ns | 4,745 ns | 2,319 ns | 0.51x |
| `openat2_close_ns` | `openat2,close` | 1,183 ns | 5,265 ns | 2,909 ns | 0.41x |
| `stat_ns` | `stat` | 605 ns | 2,481 ns | 1,746 ns | 0.35x |
| `fstat_ns` | `fstat` | 240 ns | 1,550 ns | 1,009 ns | 0.24x |
| `lstat_ns` | `lstat` | 609 ns | 2,473 ns | 1,735 ns | 0.35x |
| `newfstatat_ns` | `newfstatat` | 610 ns | 2,388 ns | 1,736 ns | 0.35x |
| `statx_ns` | `statx` | 615 ns | 2,278 ns | 1,577 ns | 0.39x |
| `access_ns` | `access` | 518 ns | 2,555 ns | 1,869 ns | 0.28x |
| `faccessat2_ns` | `faccessat2` | 520 ns | 2,721 ns | 2,019 ns | 0.26x |
| `getcwd_ns` | `getcwd` | 402 ns | 1,597 ns | 1,064 ns | 0.38x |
| `statfs_ns` | `statfs` | 664 ns | 2,128 ns | 1,439 ns | 0.46x |
| `fstatfs_ns` | `fstatfs` | 330 ns | 1,272 ns | 744 ns | 0.44x |
| `readlink_ns` | `readlink` | 602 ns | 3,038 ns | 2,404 ns | 0.25x |
| `getdents64_ns` | `getdents64,lseek` | 579 ns | 3,549 ns | 2,487 ns | 0.23x |
| `fcntl_getfl_ns` | `fcntl` | 151 ns | 781 ns | 386 ns | 0.39x |
| `fcntl_getfd_ns` | `fcntl` | 146 ns | 782 ns | 380 ns | 0.38x |
| `dup_close_ns` | `dup,close` | 316 ns | 1,921 ns | 1,119 ns | 0.28x |
| `dup2_close_ns` | `dup2,close` | 308 ns | 1,961 ns | 1,138 ns | 0.27x |
| `dup3_close_ns` | `dup3,close` | 301 ns | 2,372 ns | 1,539 ns | 0.20x |
| `create_unlink_ns` | `open,close,unlink` | 6,427 ns | 12,607 ns | 10,684 ns | 0.60x |
| `mkdir_rmdir_ns` | `mkdir,rmdir` | 4,859 ns | 10,361 ns | 8,876 ns | 0.55x |
| `rename_pair_ns` | `rename` | 4,760 ns | 14,914 ns | 13,992 ns | 0.34x |
| `link_unlink_ns` | `link,unlink` | 2,886 ns | 10,784 ns | 9,795 ns | 0.29x |
| `chmod_ns` | `chmod` | 688 ns | 3,617 ns | 2,010 ns | 0.34x |
| `utimensat_ns` | `utimensat` | 641 ns | 2,359 ns | 1,819 ns | 0.35x |

### VFS Data I/O & Memfd (`vfs_io`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `lseek_ns` | `lseek` | 128 ns | 856 ns | 436 ns | 0.29x |
| `pread64_4k_ns` | `pread64` | 303 ns | 1,422 ns | 953 ns | 0.32x |
| `pwrite64_4k_ns` | `pwrite64` | 390 ns | 1,638 ns | 1,164 ns | 0.34x |
| `read_4k_ramfs_ns` | `lseek,read` | 455 ns | 2,243 ns | 1,347 ns | 0.34x |
| `write_4k_ramfs_ns` | `lseek,write` | 454 ns | 2,243 ns | 1,380 ns | 0.33x |
| `readv_4k_ns` | `lseek,readv` | 567 ns | 2,695 ns | 1,689 ns | 0.34x |
| `writev_4k_ns` | `lseek,writev` | 597 ns | 2,729 ns | 1,736 ns | 0.34x |
| `ftruncate_4k_ns` | `ftruncate` | 400 ns | 1,101 ns | 691 ns | 0.58x |
| `fsync_ramfs_ns` | `fsync` | 137 ns | 892 ns | 493 ns | 0.28x |
| `memfd_rw_close_ns` | `memfd_create,write,pread64,close` | 5,010 ns | 7,948 ns | 4,678 ns | **1.07x** |

### Virtual Memory & Page Faults (`mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `brk_noop_ns` | `brk` | 148 ns | 842 ns | 401 ns | 0.37x |
| `mmap_munmap_4k_ns` | `mmap,munmap` | 1,742 ns | 2,090 ns | 998 ns | **1.75x** |
| `mmap_touch_munmap_ops_sec` | `mmap,munmap` | 257,433 ops/s | 182,733 ops/s | 269,077 ops/s | **1.05x** |
| `page_fault_anon_4k_ns` | `mmap,munmap` | 1,391 ns | 2,399 ns | 1,756 ns | 0.79x |
| `mprotect_toggle_4k_ns` | `mprotect` | 1,687 ns | 5,243 ns | 4,234 ns | 0.40x |
| `madvise_dontneed_4k_ns` | `madvise` | 1,778 ns | 4,325 ns | 3,335 ns | 0.53x |
| `mlock_munlock_4k_ns` | `mlock,munlock` | 1,390 ns | 2,536 ns | 1,678 ns | 0.83x |
| `mremap_4k_8k_ns` | `mmap,mremap,munmap` | 3,198 ns | 5,324 ns | 3,451 ns | 0.93x |

### Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `pipe_create_close_ns` | `pipe,close` | 2,163 ns | 7,868 ns | 4,087 ns | 0.53x |
| `pipe2_create_close_ns` | `pipe2,close` | 2,298 ns | 8,533 ns | 4,680 ns | 0.49x |
| `pipe_1b_rtt_ns` | `write,read` | 512 ns | 2,820 ns | 1,557 ns | 0.33x |
| `epoll_pipe_rtt_ns` | `write,epoll_wait,read` | 808 ns | 3,909 ns | 2,236 ns | 0.36x |
| `epoll_ctl_add_del_ns` | `epoll_ctl` | 793 ns | 3,302 ns | 2,444 ns | 0.32x |
| `poll_pipe_ready_ns` | `poll` | 230 ns | 1,198 ns | 657 ns | 0.35x |
| `ppoll_pipe_ready_ns` | `ppoll` | 263 ns | 1,335 ns | 823 ns | 0.32x |
| `select_pipe_ready_ns` | `select` | 299 ns | 1,764 ns | 1,193 ns | 0.25x |
| `pselect6_pipe_ready_ns` | `pselect6` | 314 ns | 1,852 ns | 1,256 ns | 0.25x |
| `ctx_switch_pipe_ns` | `write,read` | 2,857 ns | 2,041 ns | 1,334 ns | **2.14x** |
| `pipe_4k_bw_mbps` | `write,read` | 17,569 Mbps | 14,547 Mbps | 19,929 Mbps | **1.13x** |
| `futex_wake_empty_ns` | `futex` | 149 ns | 1,063 ns | 542 ns | 0.27x |
| `futex_wait_eagain_ns` | `futex` | 205 ns | 1,393 ns | 647 ns | 0.32x |
| `eventfd2_rw_ns` | `eventfd2,write,read` | 367 ns | 3,944 ns | 1,562 ns | 0.23x |
| `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 515 ns | 3,200 ns | 1,124 ns | 0.46x |
| `signalfd4_read_ns` | `kill,signalfd4,read` | 679 ns | 9,619 ns | 3,292 ns | 0.21x |
| `membarrier_query_ns` | `membarrier` | 116 ns | 896 ns | 322 ns | 0.36x |

### Signal Mask, Action & Full Delivery RTT (`signal`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 141 ns | 1,197 ns | 532 ns | 0.27x |
| `rt_sigaction_query_ns` | `rt_sigaction` | 179 ns | 1,221 ns | 645 ns | 0.28x |
| `rt_sigpending_ns` | `rt_sigpending` | 151 ns | 1,139 ns | 600 ns | 0.25x |
| `sigaltstack_query_ns` | `sigaltstack` | 140 ns | 977 ns | 534 ns | 0.26x |
| `kill_sigusr1_rtt_ns` | `kill,rt_sigreturn` | 1,346 ns | 5,878 ns | 4,199 ns | 0.32x |

### Networking — AF_UNIX, TCP & UDP Loopback (`net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `socket_close_unix_ns` | `socket,close` | 2,766 ns | 5,237 ns | 3,254 ns | 0.85x |
| `socket_close_inet_ns` | `socket,close` | 3,374 ns | 5,194 ns | 3,150 ns | **1.07x** |
| `socketpair_unix_close_ns` | `socketpair,close` | 6,090 ns | 8,699 ns | 5,252 ns | **1.16x** |
| `unix_stream_64k_mbps` | `socketpair,write,read` | 44,402 Mbps | 36,618 Mbps | 43,800 Mbps | 0.99x |
| `unix_dgram_1k_rtt_ns` | `sendto,recvfrom` | 1,016 ns | 4,128 ns | 2,940 ns | 0.35x |
| `setsockopt_getsockopt_ns` | `setsockopt,getsockopt` | 499 ns | 2,610 ns | 1,676 ns | 0.30x |
| `getsockname_ns` | `getsockname` | 237 ns | 1,313 ns | 855 ns | 0.28x |
| `tcp_loopback_64k_mbps` | `socket,bind,listen,accept,connect,write,read` | 31,435 Mbps | 34,863 Mbps | 39,765 Mbps | **1.26x** |
| `udp_loopback_1k_rtt_ns` | `sendto,recvfrom` | 3,208 ns | 4,842 ns | 3,837 ns | 0.84x |
