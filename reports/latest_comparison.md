# Nilix vs Host Linux — Comprehensive Syscall Benchmark Report

- **Generated at**: `2026-12-01T12:25:40Z`
- **Nilix commit**: `1202fb4`
- **Host Linux**: `Linux 7.3.6-300.fc45.x86_64` on `11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz`
- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`
- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp,+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`
- **Metrics measured**: Host=`110`, Nilix HW=`108` (skipped=`2`), Nilix Std=`108` (skipped=`2`)

> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).

## Executive Highlights

- **Beating Host Linux (`>= 1.00x`)**: **2 / 108** benchmarks
- **Near Parity or Faster (`>= 0.80x`)**: **4 / 108** benchmarks
- **Linux x86-64 Syscall Coverage**: **194 / 386 (50.26%)** + **24** Nilix native syscalls

### Top 10 Nilix Wins vs Host Linux (`kvm_4vcpu_hw`)

| Suite | Benchmark | Nilix HW | Host Linux | Ratio (HW vs Host) |
|---|---|---:|---:|---:|
| `ipc` | `ctx_switch_pipe_ns` | 2,264 ns | 2,857 ns | **1.26x** |
| `net` | `tcp_loopback_64k_mbps` | 35,971 Mbps | 31,435 Mbps | **1.14x** |
| `net` | `socketpair_unix_close_ns` | 6,457 ns | 6,090 ns | 0.94x |
| `net` | `socket_close_inet_ns` | 4,039 ns | 3,374 ns | 0.84x |
| `net` | `unix_stream_64k_mbps` | 34,772 Mbps | 44,402 Mbps | 0.78x |
| `mm` | `mmap_munmap_4k_ns` | 2,348 ns | 1,742 ns | 0.74x |
| `vfs_io` | `memfd_rw_close_ns` | 6,917 ns | 5,010 ns | 0.72x |
| `net` | `udp_loopback_1k_rtt_ns` | 4,674 ns | 3,208 ns | 0.69x |
| `net` | `socket_close_unix_ns` | 4,115 ns | 2,766 ns | 0.67x |
| `mm` | `mmap_touch_munmap_ops_sec` | 160,490 ops/s | 257,433 ops/s | 0.62x |

### Top 15 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_hw`)

| Suite | Benchmark | Syscalls | Nilix HW | Host Linux | Ratio |
|---|---|---|---:|---:|---:|
| `proc` | `clone_thread_join_ns` | `clone,futex,exit` | 282,186 ns | 23,336 ns | 0.08x |
| `vfs_io` | `pwrite64_4k_ns` | `pwrite64` | 4,063 ns | 390 ns | 0.10x |
| `vfs_io` | `writev_4k_ns` | `lseek,writev` | 6,000 ns | 597 ns | 0.10x |
| `vfs_io` | `lseek_ns` | `lseek` | 1,220 ns | 128 ns | 0.10x |
| `vfs_io` | `fsync_ramfs_ns` | `fsync` | 1,167 ns | 137 ns | 0.12x |
| `proc` | `getpriority_ns` | `getpriority` | 945 ns | 114 ns | 0.12x |
| `vfs_io` | `read_4k_ramfs_ns` | `lseek,read` | 3,744 ns | 455 ns | 0.12x |
| `vfs_meta` | `dup3_close_ns` | `dup3,close` | 2,428 ns | 301 ns | 0.12x |
| `vfs_io` | `write_4k_ramfs_ns` | `lseek,write` | 3,332 ns | 454 ns | 0.14x |
| `signal` | `sigaltstack_query_ns` | `sigaltstack` | 1,011 ns | 140 ns | 0.14x |
| `ipc` | `futex_wake_empty_ns` | `futex` | 1,068 ns | 149 ns | 0.14x |
| `vfs_io` | `readv_4k_ns` | `lseek,readv` | 4,024 ns | 567 ns | 0.14x |
| `ipc` | `ppoll_pipe_ready_ns` | `ppoll` | 1,861 ns | 263 ns | 0.14x |
| `vfs_meta` | `dup2_close_ns` | `dup2,close` | 2,085 ns | 308 ns | 0.15x |
| `ipc` | `poll_pipe_ready_ns` | `poll` | 1,556 ns | 230 ns | 0.15x |

## Full Suite Breakdown

### Process, Identity, Credentials & Scheduling (`proc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `getpid_ns` | `getpid` | 110 ns | 2,567 ns | 655 ns | 0.17x |
| `gettid_ns` | `gettid` | 111 ns | 2,378 ns | 595 ns | 0.19x |
| `getppid_ns` | `getppid` | 115 ns | 2,688 ns | 719 ns | 0.16x |
| `getuid_ns` | `getuid` | 110 ns | 2,586 ns | 637 ns | 0.17x |
| `geteuid_ns` | `geteuid` | 111 ns | 2,427 ns | 662 ns | 0.17x |
| `getgid_ns` | `getgid` | 110 ns | 2,480 ns | 668 ns | 0.16x |
| `getegid_ns` | `getegid` | 110 ns | 2,498 ns | 665 ns | 0.17x |
| `getpgrp_ns` | `getpgrp` | 110 ns | 2,462 ns | 654 ns | 0.17x |
| `getpgid_ns` | `getpgid` | 116 ns | 2,760 ns | 708 ns | 0.16x |
| `getsid_ns` | `getsid` | 116 ns | 2,793 ns | 710 ns | 0.16x |
| `getresuid_ns` | `getresuid` | 166 ns | 3,325 ns | 1,012 ns | 0.16x |
| `getresgid_ns` | `getresgid` | 171 ns | 3,390 ns | 1,010 ns | 0.17x |
| `getgroups_ns` | `getgroups` | 177 ns | 4,057 ns | 871 ns | 0.20x |
| `getcpu_ns` | `getcpu` | 146 ns | 4,278 ns | 832 ns | 0.18x |
| `umask_ns` | `umask` | 114 ns | 2,735 ns | 732 ns | 0.16x |
| `getpriority_ns` | `getpriority` | 114 ns | 2,733 ns | 945 ns | 0.12x |
| `uname_ns` | `uname` | 189 ns | 2,459 ns | 807 ns | 0.23x |
| `sysinfo_ns` | `sysinfo` | 198 ns | 3,090 ns | 1,099 ns | 0.18x |
| `getrlimit_ns` | `getrlimit` | 147 ns | 2,611 ns | 855 ns | 0.17x |
| `prlimit64_ns` | `prlimit64` | 162 ns | 2,759 ns | 999 ns | 0.16x |
| `getrusage_ns` | `getrusage` | 307 ns | 2,674 ns | 913 ns | 0.34x |
| `times_ns` | `times` | 254 ns | 2,695 ns | 921 ns | 0.28x |
| `prctl_get_name_ns` | `prctl` | 185 ns | — | — | — |
| `sched_yield_ns` | `sched_yield` | 209 ns | 2,167 ns | 1,004 ns | 0.21x |
| `sched_getaffinity_ns` | `sched_getaffinity` | 222 ns | 2,748 ns | 1,007 ns | 0.22x |
| `capget_ns` | `capget` | 210 ns | 2,735 ns | 977 ns | 0.21x |
| `fork_exit_wait4_ns` | `fork,exit_group,wait4` | 61,275 ns | 101,797 ns | 103,551 ns | 0.59x |
| `clone_thread_join_ns` | `clone,futex,exit` | 23,336 ns | 210,555 ns | 282,186 ns | 0.08x |

### Clocks, Sleep & CSPRNG (`time`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `clock_gettime_raw_ns` | `clock_gettime` | 162 ns | 2,193 ns | 785 ns | 0.21x |
| `clock_getres_ns` | `clock_getres` | 139 ns | 2,410 ns | 788 ns | 0.18x |
| `gettimeofday_raw_ns` | `gettimeofday` | 163 ns | 2,484 ns | 851 ns | 0.19x |
| `getrandom_32b_ns` | `getrandom` | 311 ns | 3,216 ns | 1,611 ns | 0.19x |
| `getrandom_4k_ns` | `getrandom` | 11,435 ns | 30,869 ns | 26,586 ns | 0.43x |
| `nanosleep_0_ns` | `nanosleep` | 275 ns | 2,325 ns | 978 ns | 0.28x |
| `clock_nanosleep_0_ns` | `clock_nanosleep` | 261 ns | 2,234 ns | 1,043 ns | 0.25x |

### VFS Path Lookup, Metadata & FD Table (`vfs_meta`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `open_read_close_ops_sec` | `open,read,close` | 672,357 ops/s | 99,431 ops/s | 213,914 ops/s | 0.32x |
| `openat_close_ns` | `openat,close` | 1,175 ns | 7,752 ns | 3,462 ns | 0.34x |
| `openat2_close_ns` | `openat2,close` | 1,183 ns | 8,463 ns | 4,179 ns | 0.28x |
| `stat_ns` | `stat` | 605 ns | 4,149 ns | 2,330 ns | 0.26x |
| `fstat_ns` | `fstat` | 240 ns | 3,085 ns | 1,500 ns | 0.16x |
| `lstat_ns` | `lstat` | 609 ns | 4,125 ns | 2,322 ns | 0.26x |
| `newfstatat_ns` | `newfstatat` | 610 ns | 4,005 ns | 2,377 ns | 0.26x |
| `statx_ns` | `statx` | 615 ns | 4,025 ns | 2,207 ns | 0.28x |
| `access_ns` | `access` | 518 ns | 4,342 ns | 2,458 ns | 0.21x |
| `faccessat2_ns` | `faccessat2` | 520 ns | 4,667 ns | 2,622 ns | 0.20x |
| `getcwd_ns` | `getcwd` | 402 ns | 3,446 ns | 1,605 ns | 0.25x |
| `statfs_ns` | `statfs` | 664 ns | 3,912 ns | 2,111 ns | 0.31x |
| `fstatfs_ns` | `fstatfs` | 330 ns | 2,737 ns | 1,646 ns | 0.20x |
| `readlink_ns` | `readlink` | 602 ns | 4,694 ns | 3,232 ns | 0.19x |
| `getdents64_ns` | `getdents64,lseek` | 579 ns | — | — | — |
| `fcntl_getfl_ns` | `fcntl` | 151 ns | 2,198 ns | 896 ns | 0.17x |
| `fcntl_getfd_ns` | `fcntl` | 146 ns | 2,167 ns | 880 ns | 0.17x |
| `dup_close_ns` | `dup,close` | 316 ns | 4,839 ns | 2,043 ns | 0.15x |
| `dup2_close_ns` | `dup2,close` | 308 ns | 4,920 ns | 2,085 ns | 0.15x |
| `dup3_close_ns` | `dup3,close` | 301 ns | 5,406 ns | 2,428 ns | 0.12x |
| `create_unlink_ns` | `open,close,unlink` | 6,427 ns | 17,692 ns | 12,285 ns | 0.52x |
| `mkdir_rmdir_ns` | `mkdir,rmdir` | 4,859 ns | 13,421 ns | 10,248 ns | 0.47x |
| `rename_pair_ns` | `rename` | 4,760 ns | 18,440 ns | 15,115 ns | 0.31x |
| `link_unlink_ns` | `link,unlink` | 2,886 ns | 13,846 ns | 10,702 ns | 0.27x |
| `chmod_ns` | `chmod` | 688 ns | 3,639 ns | 2,487 ns | 0.28x |
| `utimensat_ns` | `utimensat` | 641 ns | 3,740 ns | 2,556 ns | 0.25x |

### VFS Data I/O & Memfd (`vfs_io`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `lseek_ns` | `lseek` | 128 ns | 2,495 ns | 1,220 ns | 0.10x |
| `pread64_4k_ns` | `pread64` | 303 ns | 3,526 ns | 1,843 ns | 0.16x |
| `pwrite64_4k_ns` | `pwrite64` | 390 ns | 7,751 ns | 4,063 ns | 0.10x |
| `read_4k_ramfs_ns` | `lseek,read` | 455 ns | 5,975 ns | 3,744 ns | 0.12x |
| `write_4k_ramfs_ns` | `lseek,write` | 454 ns | 6,091 ns | 3,332 ns | 0.14x |
| `readv_4k_ns` | `lseek,readv` | 567 ns | 6,924 ns | 4,024 ns | 0.14x |
| `writev_4k_ns` | `lseek,writev` | 597 ns | 8,742 ns | 6,000 ns | 0.10x |
| `ftruncate_4k_ns` | `ftruncate` | 400 ns | 2,665 ns | 1,181 ns | 0.34x |
| `fsync_ramfs_ns` | `fsync` | 137 ns | 2,645 ns | 1,167 ns | 0.12x |
| `memfd_rw_close_ns` | `memfd_create,write,pread64,close` | 5,010 ns | 14,224 ns | 6,917 ns | 0.72x |

### Virtual Memory & Page Faults (`mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `brk_noop_ns` | `brk` | 148 ns | 2,195 ns | 821 ns | 0.18x |
| `mmap_munmap_4k_ns` | `mmap,munmap` | 1,742 ns | 5,174 ns | 2,348 ns | 0.74x |
| `mmap_touch_munmap_ops_sec` | `mmap,munmap` | 257,433 ops/s | 116,419 ops/s | 160,490 ops/s | 0.62x |
| `page_fault_anon_4k_ns` | `mmap,munmap` | 1,391 ns | 1,777 ns | 2,695 ns | 0.52x |
| `mprotect_toggle_4k_ns` | `mprotect` | 1,687 ns | 7,875 ns | 6,202 ns | 0.27x |
| `madvise_dontneed_4k_ns` | `madvise` | 1,778 ns | 5,959 ns | 4,696 ns | 0.38x |
| `mlock_munlock_4k_ns` | `mlock,munlock` | 1,390 ns | 5,537 ns | 2,768 ns | 0.50x |
| `mremap_4k_8k_ns` | `mmap,mremap,munmap` | 3,198 ns | 9,895 ns | 5,574 ns | 0.57x |

### Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `pipe_create_close_ns` | `pipe,close` | 2,163 ns | 12,219 ns | 5,675 ns | 0.38x |
| `pipe2_create_close_ns` | `pipe2,close` | 2,298 ns | 12,646 ns | 5,965 ns | 0.39x |
| `pipe_1b_rtt_ns` | `write,read` | 512 ns | 5,644 ns | 2,346 ns | 0.22x |
| `epoll_pipe_rtt_ns` | `write,epoll_wait,read` | 808 ns | 8,063 ns | 3,425 ns | 0.24x |
| `epoll_ctl_add_del_ns` | `epoll_ctl` | 793 ns | 6,038 ns | 3,155 ns | 0.25x |
| `poll_pipe_ready_ns` | `poll` | 230 ns | 3,088 ns | 1,556 ns | 0.15x |
| `ppoll_pipe_ready_ns` | `ppoll` | 263 ns | 3,382 ns | 1,861 ns | 0.14x |
| `select_pipe_ready_ns` | `select` | 299 ns | 3,186 ns | 1,609 ns | 0.19x |
| `pselect6_pipe_ready_ns` | `pselect6` | 314 ns | 3,365 ns | 1,873 ns | 0.17x |
| `ctx_switch_pipe_ns` | `write,read` | 2,857 ns | 4,801 ns | 2,264 ns | **1.26x** |
| `pipe_4k_bw_mbps` | `write,read` | 17,569 Mbps | 5,595 Mbps | 8,391 Mbps | 0.48x |
| `futex_wake_empty_ns` | `futex` | 149 ns | 2,466 ns | 1,068 ns | 0.14x |
| `futex_wait_eagain_ns` | `futex` | 205 ns | 2,565 ns | 1,125 ns | 0.18x |
| `eventfd2_rw_ns` | `eventfd2,write,read` | 367 ns | 5,539 ns | 2,320 ns | 0.16x |
| `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 515 ns | 4,886 ns | 1,922 ns | 0.27x |
| `signalfd4_read_ns` | `kill,signalfd4,read` | 679 ns | 6,636 ns | 3,746 ns | 0.18x |
| `membarrier_query_ns` | `membarrier` | 116 ns | 2,138 ns | 752 ns | 0.15x |

### Signal Mask, Action & Full Delivery RTT (`signal`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 141 ns | 2,359 ns | 910 ns | 0.15x |
| `rt_sigaction_query_ns` | `rt_sigaction` | 179 ns | 2,507 ns | 1,043 ns | 0.17x |
| `rt_sigpending_ns` | `rt_sigpending` | 151 ns | 2,393 ns | 1,015 ns | 0.15x |
| `sigaltstack_query_ns` | `sigaltstack` | 140 ns | 2,438 ns | 1,011 ns | 0.14x |
| `kill_sigusr1_rtt_ns` | `kill,rt_sigreturn` | 1,346 ns | 7,550 ns | 4,814 ns | 0.28x |

### Networking — AF_UNIX, TCP & UDP Loopback (`net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `socket_close_unix_ns` | `socket,close` | 2,766 ns | 8,186 ns | 4,115 ns | 0.67x |
| `socket_close_inet_ns` | `socket,close` | 3,374 ns | 8,151 ns | 4,039 ns | 0.84x |
| `socketpair_unix_close_ns` | `socketpair,close` | 6,090 ns | 13,062 ns | 6,457 ns | 0.94x |
| `unix_stream_64k_mbps` | `socketpair,write,read` | 44,402 Mbps | 31,943 Mbps | 34,772 Mbps | 0.78x |
| `unix_dgram_1k_rtt_ns` | `sendto,recvfrom` | 1,016 ns | 6,812 ns | 3,778 ns | 0.27x |
| `setsockopt_getsockopt_ns` | `setsockopt,getsockopt` | 499 ns | 5,359 ns | 2,448 ns | 0.20x |
| `getsockname_ns` | `getsockname` | 237 ns | 2,718 ns | 1,206 ns | 0.20x |
| `tcp_loopback_64k_mbps` | `socket,bind,listen,accept,connect,write,read` | 31,435 Mbps | 28,397 Mbps | 35,971 Mbps | **1.14x** |
| `udp_loopback_1k_rtt_ns` | `sendto,recvfrom` | 3,208 ns | 8,098 ns | 4,674 ns | 0.69x |

## Skipped Benchmarks on Nilix (`kvm_4vcpu_hw`)

- `proc/prctl_get_name_ns` (errno=22)
- `vfs_meta/getdents64_ns` (errno=22)
