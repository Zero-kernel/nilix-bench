# Nilix vs Host Linux — Comprehensive Syscall Benchmark Report

- **Generated at**: `2026-12-01T09:41:34Z`
- **Nilix commit**: `0ada475`
- **Host Linux**: `Linux 7.3.6-300.fc45.x86_64` on `11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz`
- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`
- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp,+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`
- **Metrics measured**: Host=`110`, Nilix HW=`108` (skipped=`2`), Nilix Std=`108` (skipped=`2`)

> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).

## Executive Highlights

- **Beating Host Linux (`>= 1.00x`)**: **1 / 108** benchmarks
- **Near Parity or Faster (`>= 0.80x`)**: **5 / 108** benchmarks
- **Linux x86-64 Syscall Coverage**: **194 / 386 (50.26%)** + **24** Nilix native syscalls

### Top 10 Nilix Wins vs Host Linux (`kvm_4vcpu_hw`)

| Suite | Benchmark | Nilix HW | Host Linux | Ratio (HW vs Host) |
|---|---|---:|---:|---:|
| `ipc` | `ctx_switch_pipe_ns` | 2,126 ns | 2,857 ns | **1.34x** |
| `net` | `socketpair_unix_close_ns` | 6,631 ns | 6,090 ns | 0.92x |
| `net` | `tcp_loopback_64k_mbps` | 27,916 Mbps | 31,435 Mbps | 0.89x |
| `net` | `socket_close_inet_ns` | 4,077 ns | 3,374 ns | 0.83x |
| `mm` | `mmap_munmap_4k_ns` | 2,162 ns | 1,742 ns | 0.81x |
| `vfs_io` | `memfd_rw_close_ns` | 6,634 ns | 5,010 ns | 0.76x |
| `net` | `unix_stream_64k_mbps` | 32,367 Mbps | 44,402 Mbps | 0.73x |
| `mm` | `mmap_touch_munmap_ops_sec` | 183,430 ops/s | 257,433 ops/s | 0.71x |
| `net` | `socket_close_unix_ns` | 4,074 ns | 2,766 ns | 0.68x |
| `mm` | `mremap_4k_8k_ns` | 4,996 ns | 3,198 ns | 0.64x |

### Top 15 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_hw`)

| Suite | Benchmark | Syscalls | Nilix HW | Host Linux | Ratio |
|---|---|---|---:|---:|---:|
| `time` | `clock_nanosleep_0_ns` | `clock_nanosleep` | 9,713 ns | 261 ns | 0.03x |
| `time` | `gettimeofday_raw_ns` | `gettimeofday` | 4,963 ns | 163 ns | 0.03x |
| `time` | `clock_gettime_raw_ns` | `clock_gettime` | 4,928 ns | 162 ns | 0.03x |
| `ipc` | `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 13,326 ns | 515 ns | 0.04x |
| `vfs_meta` | `utimensat_ns` | `utimensat` | 7,142 ns | 641 ns | 0.09x |
| `proc` | `clone_thread_join_ns` | `clone,futex,exit` | 228,634 ns | 23,336 ns | 0.10x |
| `proc` | `getpriority_ns` | `getpriority` | 1,112 ns | 114 ns | 0.10x |
| `vfs_io` | `writev_4k_ns` | `lseek,writev` | 5,801 ns | 597 ns | 0.10x |
| `vfs_io` | `lseek_ns` | `lseek` | 1,130 ns | 128 ns | 0.11x |
| `vfs_io` | `fsync_ramfs_ns` | `fsync` | 1,196 ns | 137 ns | 0.11x |
| `vfs_meta` | `dup3_close_ns` | `dup3,close` | 2,615 ns | 301 ns | 0.12x |
| `vfs_io` | `pwrite64_4k_ns` | `pwrite64` | 3,151 ns | 390 ns | 0.12x |
| `proc` | `umask_ns` | `umask` | 839 ns | 114 ns | 0.14x |
| `signal` | `sigaltstack_query_ns` | `sigaltstack` | 1,013 ns | 140 ns | 0.14x |
| `vfs_meta` | `dup2_close_ns` | `dup2,close` | 2,216 ns | 308 ns | 0.14x |

## Full Suite Breakdown

### Process, Identity, Credentials & Scheduling (`proc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `getpid_ns` | `getpid` | 110 ns | 1,691 ns | 710 ns | 0.15x |
| `gettid_ns` | `gettid` | 111 ns | 1,616 ns | 657 ns | 0.17x |
| `getppid_ns` | `getppid` | 115 ns | 1,790 ns | 780 ns | 0.15x |
| `getuid_ns` | `getuid` | 110 ns | 1,755 ns | 721 ns | 0.15x |
| `geteuid_ns` | `geteuid` | 111 ns | 1,752 ns | 738 ns | 0.15x |
| `getgid_ns` | `getgid` | 110 ns | 1,773 ns | 732 ns | 0.15x |
| `getegid_ns` | `getegid` | 110 ns | 1,751 ns | 725 ns | 0.15x |
| `getpgrp_ns` | `getpgrp` | 110 ns | 1,670 ns | 733 ns | 0.15x |
| `getpgid_ns` | `getpgid` | 116 ns | 1,970 ns | 785 ns | 0.15x |
| `getsid_ns` | `getsid` | 116 ns | 1,971 ns | 789 ns | 0.15x |
| `getresuid_ns` | `getresuid` | 166 ns | 2,408 ns | 1,136 ns | 0.15x |
| `getresgid_ns` | `getresgid` | 171 ns | 2,413 ns | 1,110 ns | 0.15x |
| `getgroups_ns` | `getgroups` | 177 ns | 2,196 ns | 990 ns | 0.18x |
| `getcpu_ns` | `getcpu` | 146 ns | 2,148 ns | 949 ns | 0.15x |
| `umask_ns` | `umask` | 114 ns | 2,033 ns | 839 ns | 0.14x |
| `getpriority_ns` | `getpriority` | 114 ns | 2,250 ns | 1,112 ns | 0.10x |
| `uname_ns` | `uname` | 189 ns | 2,097 ns | 912 ns | 0.21x |
| `sysinfo_ns` | `sysinfo` | 198 ns | 2,610 ns | 1,264 ns | 0.16x |
| `getrlimit_ns` | `getrlimit` | 147 ns | 2,159 ns | 987 ns | 0.15x |
| `prlimit64_ns` | `prlimit64` | 162 ns | 2,325 ns | 1,141 ns | 0.14x |
| `getrusage_ns` | `getrusage` | 307 ns | 2,203 ns | 1,054 ns | 0.29x |
| `times_ns` | `times` | 254 ns | 2,214 ns | 1,046 ns | 0.24x |
| `prctl_get_name_ns` | `prctl` | 185 ns | — | — | — |
| `sched_yield_ns` | `sched_yield` | 209 ns | 1,860 ns | 816 ns | 0.26x |
| `sched_getaffinity_ns` | `sched_getaffinity` | 222 ns | 2,351 ns | 1,139 ns | 0.19x |
| `capget_ns` | `capget` | 210 ns | 2,344 ns | 1,092 ns | 0.19x |
| `fork_exit_wait4_ns` | `fork,exit_group,wait4` | 61,275 ns | 57,632 ns | 114,537 ns | 0.53x |
| `clone_thread_join_ns` | `clone,futex,exit` | 23,336 ns | 326,157 ns | 228,634 ns | 0.10x |

### Clocks, Sleep & CSPRNG (`time`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `clock_gettime_raw_ns` | `clock_gettime` | 162 ns | 5,851 ns | 4,928 ns | 0.03x |
| `clock_getres_ns` | `clock_getres` | 139 ns | 2,087 ns | 832 ns | 0.17x |
| `gettimeofday_raw_ns` | `gettimeofday` | 163 ns | 5,849 ns | 4,963 ns | 0.03x |
| `getrandom_32b_ns` | `getrandom` | 311 ns | 2,611 ns | 1,543 ns | 0.20x |
| `getrandom_4k_ns` | `getrandom` | 11,435 ns | 24,752 ns | 27,909 ns | 0.41x |
| `nanosleep_0_ns` | `nanosleep` | 275 ns | 2,167 ns | 966 ns | 0.28x |
| `clock_nanosleep_0_ns` | `clock_nanosleep` | 261 ns | 9,582 ns | 9,713 ns | 0.03x |

### VFS Path Lookup, Metadata & FD Table (`vfs_meta`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `open_read_close_ops_sec` | `open,read,close` | 672,357 ops/s | 110,355 ops/s | 212,192 ops/s | 0.32x |
| `openat_close_ns` | `openat,close` | 1,175 ns | 6,747 ns | 3,555 ns | 0.33x |
| `openat2_close_ns` | `openat2,close` | 1,183 ns | 7,287 ns | 4,186 ns | 0.28x |
| `stat_ns` | `stat` | 605 ns | 3,572 ns | 2,513 ns | 0.24x |
| `fstat_ns` | `fstat` | 240 ns | 2,634 ns | 1,566 ns | 0.15x |
| `lstat_ns` | `lstat` | 609 ns | 3,552 ns | 2,451 ns | 0.25x |
| `newfstatat_ns` | `newfstatat` | 610 ns | 3,507 ns | 2,490 ns | 0.24x |
| `statx_ns` | `statx` | 615 ns | 3,451 ns | 2,372 ns | 0.26x |
| `access_ns` | `access` | 518 ns | 3,728 ns | 2,650 ns | 0.20x |
| `faccessat2_ns` | `faccessat2` | 520 ns | 3,822 ns | 2,830 ns | 0.18x |
| `getcwd_ns` | `getcwd` | 402 ns | 2,876 ns | 1,716 ns | 0.23x |
| `statfs_ns` | `statfs` | 664 ns | 3,458 ns | 2,196 ns | 0.30x |
| `fstatfs_ns` | `fstatfs` | 330 ns | 2,585 ns | 1,399 ns | 0.24x |
| `readlink_ns` | `readlink` | 602 ns | 4,363 ns | 3,675 ns | 0.16x |
| `getdents64_ns` | `getdents64,lseek` | 579 ns | — | — | — |
| `fcntl_getfl_ns` | `fcntl` | 151 ns | 2,081 ns | 886 ns | 0.17x |
| `fcntl_getfd_ns` | `fcntl` | 146 ns | 2,033 ns | 897 ns | 0.16x |
| `dup_close_ns` | `dup,close` | 316 ns | 4,604 ns | 2,169 ns | 0.15x |
| `dup2_close_ns` | `dup2,close` | 308 ns | 4,568 ns | 2,216 ns | 0.14x |
| `dup3_close_ns` | `dup3,close` | 301 ns | 4,992 ns | 2,615 ns | 0.12x |
| `create_unlink_ns` | `open,close,unlink` | 6,427 ns | 16,504 ns | 13,349 ns | 0.48x |
| `mkdir_rmdir_ns` | `mkdir,rmdir` | 4,859 ns | 12,372 ns | 11,271 ns | 0.43x |
| `rename_pair_ns` | `rename` | 4,760 ns | 16,698 ns | 16,930 ns | 0.28x |
| `link_unlink_ns` | `link,unlink` | 2,886 ns | 13,126 ns | 12,229 ns | 0.24x |
| `chmod_ns` | `chmod` | 688 ns | 3,551 ns | 2,401 ns | 0.29x |
| `utimensat_ns` | `utimensat` | 641 ns | 7,802 ns | 7,142 ns | 0.09x |

### VFS Data I/O & Memfd (`vfs_io`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `lseek_ns` | `lseek` | 128 ns | 2,345 ns | 1,130 ns | 0.11x |
| `pread64_4k_ns` | `pread64` | 303 ns | 3,081 ns | 1,630 ns | 0.19x |
| `pwrite64_4k_ns` | `pwrite64` | 390 ns | 7,194 ns | 3,151 ns | 0.12x |
| `read_4k_ramfs_ns` | `lseek,read` | 455 ns | 5,488 ns | 2,667 ns | 0.17x |
| `write_4k_ramfs_ns` | `lseek,write` | 454 ns | 5,612 ns | 2,843 ns | 0.16x |
| `readv_4k_ns` | `lseek,readv` | 567 ns | 6,515 ns | 3,733 ns | 0.15x |
| `writev_4k_ns` | `lseek,writev` | 597 ns | 8,464 ns | 5,801 ns | 0.10x |
| `ftruncate_4k_ns` | `ftruncate` | 400 ns | 2,541 ns | 1,193 ns | 0.34x |
| `fsync_ramfs_ns` | `fsync` | 137 ns | 2,469 ns | 1,196 ns | 0.11x |
| `memfd_rw_close_ns` | `memfd_create,write,pread64,close` | 5,010 ns | 12,847 ns | 6,634 ns | 0.76x |

### Virtual Memory & Page Faults (`mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `brk_noop_ns` | `brk` | 148 ns | 2,038 ns | 808 ns | 0.18x |
| `mmap_munmap_4k_ns` | `mmap,munmap` | 1,742 ns | 4,676 ns | 2,162 ns | 0.81x |
| `mmap_touch_munmap_ops_sec` | `mmap,munmap` | 257,433 ops/s | 127,346 ops/s | 183,430 ops/s | 0.71x |
| `page_fault_anon_4k_ns` | `mmap,munmap` | 1,391 ns | 1,680 ns | 2,414 ns | 0.58x |
| `mprotect_toggle_4k_ns` | `mprotect` | 1,687 ns | 7,310 ns | 6,181 ns | 0.27x |
| `madvise_dontneed_4k_ns` | `madvise` | 1,778 ns | 5,534 ns | 4,242 ns | 0.42x |
| `mlock_munlock_4k_ns` | `mlock,munlock` | 1,390 ns | 7,654 ns | 2,595 ns | 0.54x |
| `mremap_4k_8k_ns` | `mmap,mremap,munmap` | 3,198 ns | 14,301 ns | 4,996 ns | 0.64x |

### Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `pipe_create_close_ns` | `pipe,close` | 2,163 ns | 13,455 ns | 5,377 ns | 0.40x |
| `pipe2_create_close_ns` | `pipe2,close` | 2,298 ns | 12,151 ns | 5,949 ns | 0.39x |
| `pipe_1b_rtt_ns` | `write,read` | 512 ns | 5,142 ns | 2,352 ns | 0.22x |
| `epoll_pipe_rtt_ns` | `write,epoll_wait,read` | 808 ns | 7,508 ns | 3,390 ns | 0.24x |
| `epoll_ctl_add_del_ns` | `epoll_ctl` | 793 ns | 5,860 ns | 3,190 ns | 0.25x |
| `poll_pipe_ready_ns` | `poll` | 230 ns | 2,866 ns | 1,590 ns | 0.14x |
| `ppoll_pipe_ready_ns` | `ppoll` | 263 ns | 3,082 ns | 1,827 ns | 0.14x |
| `select_pipe_ready_ns` | `select` | 299 ns | 2,914 ns | 1,660 ns | 0.18x |
| `pselect6_pipe_ready_ns` | `pselect6` | 314 ns | 3,083 ns | 1,818 ns | 0.17x |
| `ctx_switch_pipe_ns` | `write,read` | 2,857 ns | 4,563 ns | 2,126 ns | **1.34x** |
| `pipe_4k_bw_mbps` | `write,read` | 17,569 Mbps | 5,379 Mbps | 9,869 Mbps | 0.56x |
| `futex_wake_empty_ns` | `futex` | 149 ns | 2,349 ns | 1,061 ns | 0.14x |
| `futex_wait_eagain_ns` | `futex` | 205 ns | 2,478 ns | 1,147 ns | 0.18x |
| `eventfd2_rw_ns` | `eventfd2,write,read` | 367 ns | 5,430 ns | 2,327 ns | 0.16x |
| `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 515 ns | 16,989 ns | 13,326 ns | 0.04x |
| `signalfd4_read_ns` | `kill,signalfd4,read` | 679 ns | 6,802 ns | 3,680 ns | 0.18x |
| `membarrier_query_ns` | `membarrier` | 116 ns | 2,129 ns | 775 ns | 0.15x |

### Signal Mask, Action & Full Delivery RTT (`signal`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 141 ns | 2,305 ns | 933 ns | 0.15x |
| `rt_sigaction_query_ns` | `rt_sigaction` | 179 ns | 2,429 ns | 1,040 ns | 0.17x |
| `rt_sigpending_ns` | `rt_sigpending` | 151 ns | 2,358 ns | 1,004 ns | 0.15x |
| `sigaltstack_query_ns` | `sigaltstack` | 140 ns | 2,384 ns | 1,013 ns | 0.14x |
| `kill_sigusr1_rtt_ns` | `kill,rt_sigreturn` | 1,346 ns | 7,338 ns | 4,824 ns | 0.28x |

### Networking — AF_UNIX, TCP & UDP Loopback (`net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `socket_close_unix_ns` | `socket,close` | 2,766 ns | 8,182 ns | 4,074 ns | 0.68x |
| `socket_close_inet_ns` | `socket,close` | 3,374 ns | 7,893 ns | 4,077 ns | 0.83x |
| `socketpair_unix_close_ns` | `socketpair,close` | 6,090 ns | 12,965 ns | 6,631 ns | 0.92x |
| `unix_stream_64k_mbps` | `socketpair,write,read` | 44,402 Mbps | 34,712 Mbps | 32,367 Mbps | 0.73x |
| `unix_dgram_1k_rtt_ns` | `sendto,recvfrom` | 1,016 ns | 6,652 ns | 4,122 ns | 0.25x |
| `setsockopt_getsockopt_ns` | `setsockopt,getsockopt` | 499 ns | 5,122 ns | 2,975 ns | 0.17x |
| `getsockname_ns` | `getsockname` | 237 ns | 2,648 ns | 1,470 ns | 0.16x |
| `tcp_loopback_64k_mbps` | `socket,bind,listen,accept,connect,write,read` | 31,435 Mbps | 28,815 Mbps | 27,916 Mbps | 0.89x |
| `udp_loopback_1k_rtt_ns` | `sendto,recvfrom` | 3,208 ns | 7,784 ns | 5,175 ns | 0.62x |

## Skipped Benchmarks on Nilix (`kvm_4vcpu_hw`)

- `proc/prctl_get_name_ns` (errno=22)
- `vfs_meta/getdents64_ns` (errno=22)
