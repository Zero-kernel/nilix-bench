# Nilix vs Host Linux — Comprehensive Syscall Benchmark Report

- **Generated at**: `2026-12-01T16:25:34Z`
- **Nilix commit**: `cc12437`
- **Host Linux**: `Linux 7.3.6-300.fc45.x86_64` on `11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz`
- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`
- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp,+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`
- **Metrics measured**: Host=`110`, Nilix HW=`110` (skipped=`0`), Nilix Std=`110` (skipped=`0`)

> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).

## Executive Highlights

- **Beating Host Linux (`>= 1.00x`)**: **1 / 110** benchmarks
- **Near Parity or Faster (`>= 0.80x`)**: **6 / 110** benchmarks
- **Linux x86-64 Syscall Coverage**: **198 / 386 (51.3%)** + **24** Nilix native syscalls

### Top 10 Nilix Wins vs Host Linux (`kvm_4vcpu_hw`)

| Suite | Benchmark | Nilix HW | Host Linux | Ratio (HW vs Host) |
|---|---|---:|---:|---:|
| `ipc` | `ctx_switch_pipe_ns` | 2,110 ns | 2,857 ns | **1.35x** |
| `net` | `tcp_loopback_64k_mbps` | 31,272 Mbps | 31,435 Mbps | 0.99x |
| `mm` | `mmap_munmap_4k_ns` | 1,771 ns | 1,742 ns | 0.98x |
| `net` | `socketpair_unix_close_ns` | 6,227 ns | 6,090 ns | 0.98x |
| `net` | `socket_close_inet_ns` | 3,809 ns | 3,374 ns | 0.89x |
| `vfs_io` | `memfd_rw_close_ns` | 6,096 ns | 5,010 ns | 0.82x |
| `net` | `unix_stream_64k_mbps` | 35,444 Mbps | 44,402 Mbps | 0.80x |
| `proc` | `fork_exit_wait4_ns` | 78,505 ns | 61,275 ns | 0.78x |
| `ipc` | `pipe_4k_bw_mbps` | 13,559 Mbps | 17,569 Mbps | 0.77x |
| `net` | `udp_loopback_1k_rtt_ns` | 4,384 ns | 3,208 ns | 0.73x |

### Top 15 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_hw`)

| Suite | Benchmark | Syscalls | Nilix HW | Host Linux | Ratio |
|---|---|---|---:|---:|---:|
| `proc` | `getpriority_ns` | `getpriority` | 894 ns | 114 ns | 0.13x |
| `vfs_meta` | `dup3_close_ns` | `dup3,close` | 2,252 ns | 301 ns | 0.13x |
| `signal` | `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 880 ns | 141 ns | 0.16x |
| `signal` | `sigaltstack_query_ns` | `sigaltstack` | 872 ns | 140 ns | 0.16x |
| `proc` | `getsid_ns` | `getsid` | 720 ns | 116 ns | 0.16x |
| `proc` | `getppid_ns` | `getppid` | 712 ns | 115 ns | 0.16x |
| `ipc` | `eventfd2_rw_ns` | `eventfd2,write,read` | 2,255 ns | 367 ns | 0.16x |
| `signal` | `rt_sigpending_ns` | `rt_sigpending` | 927 ns | 151 ns | 0.16x |
| `proc` | `getgid_ns` | `getgid` | 672 ns | 110 ns | 0.16x |
| `proc` | `getegid_ns` | `getegid` | 672 ns | 110 ns | 0.16x |
| `proc` | `getpgid_ns` | `getpgid` | 708 ns | 116 ns | 0.16x |
| `proc` | `getpgrp_ns` | `getpgrp` | 668 ns | 110 ns | 0.16x |
| `vfs_meta` | `dup2_close_ns` | `dup2,close` | 1,866 ns | 308 ns | 0.17x |
| `vfs_io` | `fsync_ramfs_ns` | `fsync` | 829 ns | 137 ns | 0.17x |
| `ipc` | `futex_wake_empty_ns` | `futex` | 897 ns | 149 ns | 0.17x |

## Full Suite Breakdown

### Process, Identity, Credentials & Scheduling (`proc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `getpid_ns` | `getpid` | 110 ns | 1,827 ns | 605 ns | 0.18x |
| `gettid_ns` | `gettid` | 111 ns | 1,917 ns | 592 ns | 0.19x |
| `getppid_ns` | `getppid` | 115 ns | 2,132 ns | 712 ns | 0.16x |
| `getuid_ns` | `getuid` | 110 ns | 2,093 ns | 658 ns | 0.17x |
| `geteuid_ns` | `geteuid` | 111 ns | 2,014 ns | 665 ns | 0.17x |
| `getgid_ns` | `getgid` | 110 ns | 1,998 ns | 672 ns | 0.16x |
| `getegid_ns` | `getegid` | 110 ns | 2,018 ns | 672 ns | 0.16x |
| `getpgrp_ns` | `getpgrp` | 110 ns | 1,996 ns | 668 ns | 0.16x |
| `getpgid_ns` | `getpgid` | 116 ns | 2,311 ns | 708 ns | 0.16x |
| `getsid_ns` | `getsid` | 116 ns | 2,256 ns | 720 ns | 0.16x |
| `getresuid_ns` | `getresuid` | 166 ns | 2,608 ns | 932 ns | 0.18x |
| `getresgid_ns` | `getresgid` | 171 ns | 2,609 ns | 946 ns | 0.18x |
| `getgroups_ns` | `getgroups` | 177 ns | 2,389 ns | 817 ns | 0.22x |
| `getcpu_ns` | `getcpu` | 146 ns | 2,319 ns | 768 ns | 0.19x |
| `umask_ns` | `umask` | 114 ns | 2,242 ns | 680 ns | 0.17x |
| `getpriority_ns` | `getpriority` | 114 ns | 2,480 ns | 894 ns | 0.13x |
| `uname_ns` | `uname` | 189 ns | 2,331 ns | 750 ns | 0.25x |
| `sysinfo_ns` | `sysinfo` | 198 ns | 2,926 ns | 1,051 ns | 0.19x |
| `getrlimit_ns` | `getrlimit` | 147 ns | 2,368 ns | 807 ns | 0.18x |
| `prlimit64_ns` | `prlimit64` | 162 ns | 2,517 ns | 945 ns | 0.17x |
| `getrusage_ns` | `getrusage` | 307 ns | 2,420 ns | 879 ns | 0.35x |
| `times_ns` | `times` | 254 ns | 2,383 ns | 845 ns | 0.30x |
| `prctl_get_name_ns` | `prctl` | 185 ns | 2,459 ns | 908 ns | 0.20x |
| `sched_yield_ns` | `sched_yield` | 209 ns | 2,227 ns | 743 ns | 0.28x |
| `sched_getaffinity_ns` | `sched_getaffinity` | 222 ns | 2,628 ns | 944 ns | 0.24x |
| `capget_ns` | `capget` | 210 ns | 2,583 ns | 903 ns | 0.23x |
| `fork_exit_wait4_ns` | `fork,exit_group,wait4` | 61,275 ns | 107,868 ns | 78,505 ns | 0.78x |
| `clone_thread_join_ns` | `clone,futex,exit` | 23,336 ns | 50,888 ns | 34,753 ns | 0.67x |

### Clocks, Sleep & CSPRNG (`time`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `clock_gettime_raw_ns` | `clock_gettime` | 162 ns | 2,317 ns | 758 ns | 0.21x |
| `clock_getres_ns` | `clock_getres` | 139 ns | 2,369 ns | 718 ns | 0.19x |
| `gettimeofday_raw_ns` | `gettimeofday` | 163 ns | 2,344 ns | 776 ns | 0.21x |
| `getrandom_32b_ns` | `getrandom` | 311 ns | 2,903 ns | 1,268 ns | 0.25x |
| `getrandom_4k_ns` | `getrandom` | 11,435 ns | 27,905 ns | 23,555 ns | 0.49x |
| `nanosleep_0_ns` | `nanosleep` | 275 ns | 2,355 ns | 738 ns | 0.37x |
| `clock_nanosleep_0_ns` | `clock_nanosleep` | 261 ns | 2,378 ns | 712 ns | 0.37x |

### VFS Path Lookup, Metadata & FD Table (`vfs_meta`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `open_read_close_ops_sec` | `open,read,close` | 672,357 ops/s | 94,908 ops/s | 248,248 ops/s | 0.37x |
| `openat_close_ns` | `openat,close` | 1,175 ns | 7,697 ns | 2,943 ns | 0.40x |
| `openat2_close_ns` | `openat2,close` | 1,183 ns | 8,243 ns | 3,486 ns | 0.34x |
| `stat_ns` | `stat` | 605 ns | 4,082 ns | 2,059 ns | 0.29x |
| `fstat_ns` | `fstat` | 240 ns | 3,004 ns | 1,345 ns | 0.18x |
| `lstat_ns` | `lstat` | 609 ns | 4,116 ns | 2,017 ns | 0.30x |
| `newfstatat_ns` | `newfstatat` | 610 ns | 3,943 ns | 2,005 ns | 0.30x |
| `statx_ns` | `statx` | 615 ns | 3,870 ns | 1,935 ns | 0.32x |
| `access_ns` | `access` | 518 ns | 4,062 ns | 2,180 ns | 0.24x |
| `faccessat2_ns` | `faccessat2` | 520 ns | 4,295 ns | 2,327 ns | 0.22x |
| `getcwd_ns` | `getcwd` | 402 ns | 3,044 ns | 1,380 ns | 0.29x |
| `statfs_ns` | `statfs` | 664 ns | 3,649 ns | 1,713 ns | 0.39x |
| `fstatfs_ns` | `fstatfs` | 330 ns | 2,751 ns | 1,090 ns | 0.30x |
| `readlink_ns` | `readlink` | 602 ns | 4,663 ns | 2,828 ns | 0.21x |
| `getdents64_ns` | `getdents64,lseek` | 579 ns | 6,755 ns | 3,213 ns | 0.18x |
| `fcntl_getfl_ns` | `fcntl` | 151 ns | 2,235 ns | 748 ns | 0.20x |
| `fcntl_getfd_ns` | `fcntl` | 146 ns | 2,244 ns | 750 ns | 0.19x |
| `dup_close_ns` | `dup,close` | 316 ns | 5,316 ns | 1,815 ns | 0.17x |
| `dup2_close_ns` | `dup2,close` | 308 ns | 5,547 ns | 1,866 ns | 0.17x |
| `dup3_close_ns` | `dup3,close` | 301 ns | 6,250 ns | 2,252 ns | 0.13x |
| `create_unlink_ns` | `open,close,unlink` | 6,427 ns | 18,592 ns | 11,076 ns | 0.58x |
| `mkdir_rmdir_ns` | `mkdir,rmdir` | 4,859 ns | 13,425 ns | 8,959 ns | 0.54x |
| `rename_pair_ns` | `rename` | 4,760 ns | 18,198 ns | 13,108 ns | 0.36x |
| `link_unlink_ns` | `link,unlink` | 2,886 ns | 14,313 ns | 9,568 ns | 0.30x |
| `chmod_ns` | `chmod` | 688 ns | 3,780 ns | 1,750 ns | 0.39x |
| `utimensat_ns` | `utimensat` | 641 ns | 3,925 ns | 2,020 ns | 0.32x |

### VFS Data I/O & Memfd (`vfs_io`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `lseek_ns` | `lseek` | 128 ns | 2,358 ns | 739 ns | 0.17x |
| `pread64_4k_ns` | `pread64` | 303 ns | 2,902 ns | 1,226 ns | 0.25x |
| `pwrite64_4k_ns` | `pwrite64` | 390 ns | 3,147 ns | 1,390 ns | 0.28x |
| `read_4k_ramfs_ns` | `lseek,read` | 455 ns | 5,239 ns | 1,974 ns | 0.23x |
| `write_4k_ramfs_ns` | `lseek,write` | 454 ns | 5,324 ns | 2,001 ns | 0.23x |
| `readv_4k_ns` | `lseek,readv` | 567 ns | 5,912 ns | 2,378 ns | 0.24x |
| `writev_4k_ns` | `lseek,writev` | 597 ns | 5,837 ns | 2,353 ns | 0.25x |
| `ftruncate_4k_ns` | `ftruncate` | 400 ns | 2,609 ns | 1,029 ns | 0.39x |
| `fsync_ramfs_ns` | `fsync` | 137 ns | 2,338 ns | 829 ns | 0.17x |
| `memfd_rw_close_ns` | `memfd_create,write,pread64,close` | 5,010 ns | 13,909 ns | 6,096 ns | 0.82x |

### Virtual Memory & Page Faults (`mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `brk_noop_ns` | `brk` | 148 ns | 2,254 ns | 755 ns | 0.20x |
| `mmap_munmap_4k_ns` | `mmap,munmap` | 1,742 ns | 4,852 ns | 1,771 ns | 0.98x |
| `mmap_touch_munmap_ops_sec` | `mmap,munmap` | 257,433 ops/s | 120,268 ops/s | 176,024 ops/s | 0.68x |
| `page_fault_anon_4k_ns` | `mmap,munmap` | 1,391 ns | 1,785 ns | 2,040 ns | 0.68x |
| `mprotect_toggle_4k_ns` | `mprotect` | 1,687 ns | 8,121 ns | 5,570 ns | 0.30x |
| `madvise_dontneed_4k_ns` | `madvise` | 1,778 ns | 6,130 ns | 3,894 ns | 0.46x |
| `mlock_munlock_4k_ns` | `mlock,munlock` | 1,390 ns | 5,513 ns | 2,292 ns | 0.61x |
| `mremap_4k_8k_ns` | `mmap,mremap,munmap` | 3,198 ns | 9,720 ns | 4,495 ns | 0.71x |

### Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `pipe_create_close_ns` | `pipe,close` | 2,163 ns | 12,147 ns | 5,071 ns | 0.43x |
| `pipe2_create_close_ns` | `pipe2,close` | 2,298 ns | 13,151 ns | 5,658 ns | 0.41x |
| `pipe_1b_rtt_ns` | `write,read` | 512 ns | 5,754 ns | 2,288 ns | 0.22x |
| `epoll_pipe_rtt_ns` | `write,epoll_wait,read` | 808 ns | 8,151 ns | 3,293 ns | 0.25x |
| `epoll_ctl_add_del_ns` | `epoll_ctl` | 793 ns | 6,348 ns | 3,624 ns | 0.22x |
| `poll_pipe_ready_ns` | `poll` | 230 ns | 2,617 ns | 1,022 ns | 0.23x |
| `ppoll_pipe_ready_ns` | `ppoll` | 263 ns | 2,797 ns | 1,172 ns | 0.22x |
| `select_pipe_ready_ns` | `select` | 299 ns | 3,242 ns | 1,613 ns | 0.19x |
| `pselect6_pipe_ready_ns` | `pselect6` | 314 ns | 3,320 ns | 1,578 ns | 0.20x |
| `ctx_switch_pipe_ns` | `write,read` | 2,857 ns | 4,972 ns | 2,110 ns | **1.35x** |
| `pipe_4k_bw_mbps` | `write,read` | 17,569 Mbps | 6,447 Mbps | 13,559 Mbps | 0.77x |
| `futex_wake_empty_ns` | `futex` | 149 ns | 2,519 ns | 897 ns | 0.17x |
| `futex_wait_eagain_ns` | `futex` | 205 ns | 2,550 ns | 986 ns | 0.21x |
| `eventfd2_rw_ns` | `eventfd2,write,read` | 367 ns | 5,896 ns | 2,255 ns | 0.16x |
| `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 515 ns | 5,124 ns | 1,870 ns | 0.28x |
| `signalfd4_read_ns` | `kill,signalfd4,read` | 679 ns | 7,018 ns | 3,587 ns | 0.19x |
| `membarrier_query_ns` | `membarrier` | 116 ns | 2,164 ns | 642 ns | 0.18x |

### Signal Mask, Action & Full Delivery RTT (`signal`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 141 ns | 2,440 ns | 880 ns | 0.16x |
| `rt_sigaction_query_ns` | `rt_sigaction` | 179 ns | 2,496 ns | 984 ns | 0.18x |
| `rt_sigpending_ns` | `rt_sigpending` | 151 ns | 2,471 ns | 927 ns | 0.16x |
| `sigaltstack_query_ns` | `sigaltstack` | 140 ns | 2,425 ns | 872 ns | 0.16x |
| `kill_sigusr1_rtt_ns` | `kill,rt_sigreturn` | 1,346 ns | 7,644 ns | 4,539 ns | 0.30x |

### Networking — AF_UNIX, TCP & UDP Loopback (`net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `socket_close_unix_ns` | `socket,close` | 2,766 ns | 8,301 ns | 3,890 ns | 0.71x |
| `socket_close_inet_ns` | `socket,close` | 3,374 ns | 8,250 ns | 3,809 ns | 0.89x |
| `socketpair_unix_close_ns` | `socketpair,close` | 6,090 ns | 13,595 ns | 6,227 ns | 0.98x |
| `unix_stream_64k_mbps` | `socketpair,write,read` | 44,402 Mbps | 29,805 Mbps | 35,444 Mbps | 0.80x |
| `unix_dgram_1k_rtt_ns` | `sendto,recvfrom` | 1,016 ns | 7,731 ns | 3,576 ns | 0.28x |
| `setsockopt_getsockopt_ns` | `setsockopt,getsockopt` | 499 ns | 6,131 ns | 2,327 ns | 0.21x |
| `getsockname_ns` | `getsockname` | 237 ns | 3,186 ns | 1,200 ns | 0.20x |
| `tcp_loopback_64k_mbps` | `socket,bind,listen,accept,connect,write,read` | 31,435 Mbps | 23,283 Mbps | 31,272 Mbps | 0.99x |
| `udp_loopback_1k_rtt_ns` | `sendto,recvfrom` | 3,208 ns | 10,818 ns | 4,384 ns | 0.73x |
