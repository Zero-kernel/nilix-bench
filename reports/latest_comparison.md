# Nilix vs Host Linux — Comprehensive Syscall Benchmark Report

- **Generated at**: `2026-12-01T14:44:27Z`
- **Nilix commit**: `8532e46`
- **Host Linux**: `Linux 7.3.6-300.fc45.x86_64` on `11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz`
- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`
- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp,+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`
- **Metrics measured**: Host=`110`, Nilix HW=`108` (skipped=`2`), Nilix Std=`108` (skipped=`2`)

> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).

## Executive Highlights

- **Beating Host Linux (`>= 1.00x`)**: **1 / 108** benchmarks
- **Near Parity or Faster (`>= 0.80x`)**: **3 / 108** benchmarks
- **Linux x86-64 Syscall Coverage**: **194 / 386 (50.26%)** + **24** Nilix native syscalls

### Top 10 Nilix Wins vs Host Linux (`kvm_4vcpu_hw`)

| Suite | Benchmark | Nilix HW | Host Linux | Ratio (HW vs Host) |
|---|---|---:|---:|---:|
| `ipc` | `ctx_switch_pipe_ns` | 2,436 ns | 2,857 ns | **1.17x** |
| `net` | `tcp_loopback_64k_mbps` | 29,820 Mbps | 31,435 Mbps | 0.95x |
| `net` | `socketpair_unix_close_ns` | 6,937 ns | 6,090 ns | 0.88x |
| `net` | `socket_close_inet_ns` | 4,248 ns | 3,374 ns | 0.79x |
| `mm` | `mmap_munmap_4k_ns` | 2,195 ns | 1,742 ns | 0.79x |
| `net` | `unix_stream_64k_mbps` | 33,828 Mbps | 44,402 Mbps | 0.76x |
| `vfs_io` | `memfd_rw_close_ns` | 6,814 ns | 5,010 ns | 0.74x |
| `ipc` | `pipe_4k_bw_mbps` | 11,806 Mbps | 17,569 Mbps | 0.67x |
| `mm` | `mmap_touch_munmap_ops_sec` | 167,955 ops/s | 257,433 ops/s | 0.65x |
| `proc` | `fork_exit_wait4_ns` | 94,130 ns | 61,275 ns | 0.65x |

### Top 15 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_hw`)

| Suite | Benchmark | Syscalls | Nilix HW | Host Linux | Ratio |
|---|---|---|---:|---:|---:|
| `proc` | `getpriority_ns` | `getpriority` | 1,304 ns | 114 ns | 0.09x |
| `proc` | `clone_thread_join_ns` | `clone,futex,exit` | 236,884 ns | 23,336 ns | 0.10x |
| `proc` | `umask_ns` | `umask` | 980 ns | 114 ns | 0.12x |
| `vfs_meta` | `dup3_close_ns` | `dup3,close` | 2,505 ns | 301 ns | 0.12x |
| `vfs_io` | `pwrite64_4k_ns` | `pwrite64` | 3,125 ns | 390 ns | 0.12x |
| `proc` | `getppid_ns` | `getppid` | 850 ns | 115 ns | 0.14x |
| `vfs_meta` | `fstat_ns` | `fstat` | 1,762 ns | 240 ns | 0.14x |
| `proc` | `getcpu_ns` | `getcpu` | 1,057 ns | 146 ns | 0.14x |
| `signal` | `sigaltstack_query_ns` | `sigaltstack` | 984 ns | 140 ns | 0.14x |
| `signal` | `rt_sigpending_ns` | `rt_sigpending` | 1,058 ns | 151 ns | 0.14x |
| `proc` | `getsid_ns` | `getsid` | 811 ns | 116 ns | 0.14x |
| `vfs_io` | `fsync_ramfs_ns` | `fsync` | 955 ns | 137 ns | 0.14x |
| `signal` | `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 982 ns | 141 ns | 0.14x |
| `proc` | `getpid_ns` | `getpid` | 765 ns | 110 ns | 0.14x |
| `proc` | `getpgrp_ns` | `getpgrp` | 765 ns | 110 ns | 0.14x |

## Full Suite Breakdown

### Process, Identity, Credentials & Scheduling (`proc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `getpid_ns` | `getpid` | 110 ns | 2,685 ns | 765 ns | 0.14x |
| `gettid_ns` | `gettid` | 111 ns | 2,036 ns | 663 ns | 0.17x |
| `getppid_ns` | `getppid` | 115 ns | 2,270 ns | 850 ns | 0.14x |
| `getuid_ns` | `getuid` | 110 ns | 2,383 ns | 761 ns | 0.14x |
| `geteuid_ns` | `geteuid` | 111 ns | 2,255 ns | 754 ns | 0.15x |
| `getgid_ns` | `getgid` | 110 ns | 2,196 ns | 762 ns | 0.14x |
| `getegid_ns` | `getegid` | 110 ns | 2,152 ns | 760 ns | 0.14x |
| `getpgrp_ns` | `getpgrp` | 110 ns | 2,024 ns | 765 ns | 0.14x |
| `getpgid_ns` | `getpgid` | 116 ns | 2,477 ns | 802 ns | 0.14x |
| `getsid_ns` | `getsid` | 116 ns | 2,428 ns | 811 ns | 0.14x |
| `getresuid_ns` | `getresuid` | 166 ns | 2,757 ns | 1,072 ns | 0.15x |
| `getresgid_ns` | `getresgid` | 171 ns | 2,715 ns | 1,102 ns | 0.16x |
| `getgroups_ns` | `getgroups` | 177 ns | 2,558 ns | 1,057 ns | 0.17x |
| `getcpu_ns` | `getcpu` | 146 ns | 2,589 ns | 1,057 ns | 0.14x |
| `umask_ns` | `umask` | 114 ns | 2,449 ns | 980 ns | 0.12x |
| `getpriority_ns` | `getpriority` | 114 ns | 2,728 ns | 1,304 ns | 0.09x |
| `uname_ns` | `uname` | 189 ns | 2,448 ns | 967 ns | 0.20x |
| `sysinfo_ns` | `sysinfo` | 198 ns | 3,013 ns | 1,251 ns | 0.16x |
| `getrlimit_ns` | `getrlimit` | 147 ns | 2,560 ns | 911 ns | 0.16x |
| `prlimit64_ns` | `prlimit64` | 162 ns | 2,869 ns | 1,048 ns | 0.15x |
| `getrusage_ns` | `getrusage` | 307 ns | 2,766 ns | 941 ns | 0.33x |
| `times_ns` | `times` | 254 ns | 2,680 ns | 927 ns | 0.27x |
| `prctl_get_name_ns` | `prctl` | 185 ns | — | — | — |
| `sched_yield_ns` | `sched_yield` | 209 ns | 2,276 ns | 1,136 ns | 0.18x |
| `sched_getaffinity_ns` | `sched_getaffinity` | 222 ns | 2,757 ns | 1,047 ns | 0.21x |
| `capget_ns` | `capget` | 210 ns | 2,768 ns | 1,010 ns | 0.21x |
| `fork_exit_wait4_ns` | `fork,exit_group,wait4` | 61,275 ns | 114,448 ns | 94,130 ns | 0.65x |
| `clone_thread_join_ns` | `clone,futex,exit` | 23,336 ns | 219,027 ns | 236,884 ns | 0.10x |

### Clocks, Sleep & CSPRNG (`time`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `clock_gettime_raw_ns` | `clock_gettime` | 162 ns | 2,105 ns | 932 ns | 0.17x |
| `clock_getres_ns` | `clock_getres` | 139 ns | 1,978 ns | 955 ns | 0.15x |
| `gettimeofday_raw_ns` | `gettimeofday` | 163 ns | 2,208 ns | 1,049 ns | 0.16x |
| `getrandom_32b_ns` | `getrandom` | 311 ns | 4,180 ns | 1,868 ns | 0.17x |
| `getrandom_4k_ns` | `getrandom` | 11,435 ns | 34,852 ns | 32,679 ns | 0.35x |
| `nanosleep_0_ns` | `nanosleep` | 275 ns | 2,427 ns | 913 ns | 0.30x |
| `clock_nanosleep_0_ns` | `clock_nanosleep` | 261 ns | 2,602 ns | 865 ns | 0.30x |

### VFS Path Lookup, Metadata & FD Table (`vfs_meta`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `open_read_close_ops_sec` | `open,read,close` | 672,357 ops/s | 84,956 ops/s | 208,743 ops/s | 0.31x |
| `openat_close_ns` | `openat,close` | 1,175 ns | 7,980 ns | 3,496 ns | 0.34x |
| `openat2_close_ns` | `openat2,close` | 1,183 ns | 8,611 ns | 4,076 ns | 0.29x |
| `stat_ns` | `stat` | 605 ns | 3,975 ns | 2,409 ns | 0.25x |
| `fstat_ns` | `fstat` | 240 ns | 2,975 ns | 1,762 ns | 0.14x |
| `lstat_ns` | `lstat` | 609 ns | 4,036 ns | 2,536 ns | 0.24x |
| `newfstatat_ns` | `newfstatat` | 610 ns | 4,441 ns | 2,420 ns | 0.25x |
| `statx_ns` | `statx` | 615 ns | 4,533 ns | 2,157 ns | 0.29x |
| `access_ns` | `access` | 518 ns | 4,870 ns | 2,545 ns | 0.20x |
| `faccessat2_ns` | `faccessat2` | 520 ns | 4,945 ns | 2,645 ns | 0.20x |
| `getcwd_ns` | `getcwd` | 402 ns | 3,700 ns | 1,557 ns | 0.26x |
| `statfs_ns` | `statfs` | 664 ns | 4,644 ns | 1,970 ns | 0.34x |
| `fstatfs_ns` | `fstatfs` | 330 ns | 3,276 ns | 1,265 ns | 0.26x |
| `readlink_ns` | `readlink` | 602 ns | 5,715 ns | 3,077 ns | 0.20x |
| `getdents64_ns` | `getdents64,lseek` | 579 ns | — | — | — |
| `fcntl_getfl_ns` | `fcntl` | 151 ns | 2,426 ns | 838 ns | 0.18x |
| `fcntl_getfd_ns` | `fcntl` | 146 ns | 2,178 ns | 876 ns | 0.17x |
| `dup_close_ns` | `dup,close` | 316 ns | 4,582 ns | 2,081 ns | 0.15x |
| `dup2_close_ns` | `dup2,close` | 308 ns | 4,648 ns | 2,088 ns | 0.15x |
| `dup3_close_ns` | `dup3,close` | 301 ns | 5,094 ns | 2,505 ns | 0.12x |
| `create_unlink_ns` | `open,close,unlink` | 6,427 ns | 17,378 ns | 12,340 ns | 0.52x |
| `mkdir_rmdir_ns` | `mkdir,rmdir` | 4,859 ns | 12,772 ns | 10,148 ns | 0.48x |
| `rename_pair_ns` | `rename` | 4,760 ns | 17,372 ns | 15,176 ns | 0.31x |
| `link_unlink_ns` | `link,unlink` | 2,886 ns | 12,285 ns | 11,107 ns | 0.26x |
| `chmod_ns` | `chmod` | 688 ns | 3,274 ns | 2,113 ns | 0.33x |
| `utimensat_ns` | `utimensat` | 641 ns | 3,460 ns | 2,300 ns | 0.28x |

### VFS Data I/O & Memfd (`vfs_io`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `lseek_ns` | `lseek` | 128 ns | 1,982 ns | 862 ns | 0.15x |
| `pread64_4k_ns` | `pread64` | 303 ns | 2,694 ns | 1,377 ns | 0.22x |
| `pwrite64_4k_ns` | `pwrite64` | 390 ns | 6,510 ns | 3,125 ns | 0.12x |
| `read_4k_ramfs_ns` | `lseek,read` | 455 ns | 4,667 ns | 2,250 ns | 0.20x |
| `write_4k_ramfs_ns` | `lseek,write` | 454 ns | 4,608 ns | 2,287 ns | 0.20x |
| `readv_4k_ns` | `lseek,readv` | 567 ns | 5,493 ns | 2,693 ns | 0.21x |
| `writev_4k_ns` | `lseek,writev` | 597 ns | 5,150 ns | 2,711 ns | 0.22x |
| `ftruncate_4k_ns` | `ftruncate` | 400 ns | 2,345 ns | 1,183 ns | 0.34x |
| `fsync_ramfs_ns` | `fsync` | 137 ns | 2,132 ns | 955 ns | 0.14x |
| `memfd_rw_close_ns` | `memfd_create,write,pread64,close` | 5,010 ns | 12,347 ns | 6,814 ns | 0.74x |

### Virtual Memory & Page Faults (`mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `brk_noop_ns` | `brk` | 148 ns | 2,027 ns | 850 ns | 0.17x |
| `mmap_munmap_4k_ns` | `mmap,munmap` | 1,742 ns | 4,802 ns | 2,195 ns | 0.79x |
| `mmap_touch_munmap_ops_sec` | `mmap,munmap` | 257,433 ops/s | 126,942 ops/s | 167,955 ops/s | 0.65x |
| `page_fault_anon_4k_ns` | `mmap,munmap` | 1,391 ns | 2,537 ns | 2,137 ns | 0.65x |
| `mprotect_toggle_4k_ns` | `mprotect` | 1,687 ns | 7,518 ns | 6,269 ns | 0.27x |
| `madvise_dontneed_4k_ns` | `madvise` | 1,778 ns | 5,645 ns | 4,548 ns | 0.39x |
| `mlock_munlock_4k_ns` | `mlock,munlock` | 1,390 ns | 5,023 ns | 2,632 ns | 0.53x |
| `mremap_4k_8k_ns` | `mmap,mremap,munmap` | 3,198 ns | 9,243 ns | 5,507 ns | 0.58x |

### Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `pipe_create_close_ns` | `pipe,close` | 2,163 ns | 11,463 ns | 5,844 ns | 0.37x |
| `pipe2_create_close_ns` | `pipe2,close` | 2,298 ns | 11,890 ns | 6,370 ns | 0.36x |
| `pipe_1b_rtt_ns` | `write,read` | 512 ns | 5,222 ns | 2,605 ns | 0.20x |
| `epoll_pipe_rtt_ns` | `write,epoll_wait,read` | 808 ns | 7,572 ns | 3,731 ns | 0.22x |
| `epoll_ctl_add_del_ns` | `epoll_ctl` | 793 ns | 5,807 ns | 3,387 ns | 0.23x |
| `poll_pipe_ready_ns` | `poll` | 230 ns | 2,435 ns | 1,145 ns | 0.20x |
| `ppoll_pipe_ready_ns` | `ppoll` | 263 ns | 2,621 ns | 1,311 ns | 0.20x |
| `select_pipe_ready_ns` | `select` | 299 ns | 3,005 ns | 1,721 ns | 0.17x |
| `pselect6_pipe_ready_ns` | `pselect6` | 314 ns | 3,048 ns | 1,816 ns | 0.17x |
| `ctx_switch_pipe_ns` | `write,read` | 2,857 ns | 4,776 ns | 2,436 ns | **1.17x** |
| `pipe_4k_bw_mbps` | `write,read` | 17,569 Mbps | 6,657 Mbps | 11,806 Mbps | 0.67x |
| `futex_wake_empty_ns` | `futex` | 149 ns | 2,240 ns | 1,026 ns | 0.15x |
| `futex_wait_eagain_ns` | `futex` | 205 ns | 2,290 ns | 1,090 ns | 0.19x |
| `eventfd2_rw_ns` | `eventfd2,write,read` | 367 ns | 5,195 ns | 2,510 ns | 0.15x |
| `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 515 ns | 4,500 ns | 2,046 ns | 0.25x |
| `signalfd4_read_ns` | `kill,signalfd4,read` | 679 ns | 6,149 ns | 4,037 ns | 0.17x |
| `membarrier_query_ns` | `membarrier` | 116 ns | 1,886 ns | 740 ns | 0.16x |

### Signal Mask, Action & Full Delivery RTT (`signal`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 141 ns | 2,152 ns | 982 ns | 0.14x |
| `rt_sigaction_query_ns` | `rt_sigaction` | 179 ns | 2,270 ns | 1,066 ns | 0.17x |
| `rt_sigpending_ns` | `rt_sigpending` | 151 ns | 2,225 ns | 1,058 ns | 0.14x |
| `sigaltstack_query_ns` | `sigaltstack` | 140 ns | 2,172 ns | 984 ns | 0.14x |
| `kill_sigusr1_rtt_ns` | `kill,rt_sigreturn` | 1,346 ns | 6,873 ns | 5,051 ns | 0.27x |

### Networking — AF_UNIX, TCP & UDP Loopback (`net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `socket_close_unix_ns` | `socket,close` | 2,766 ns | 7,613 ns | 4,283 ns | 0.65x |
| `socket_close_inet_ns` | `socket,close` | 3,374 ns | 7,566 ns | 4,248 ns | 0.79x |
| `socketpair_unix_close_ns` | `socketpair,close` | 6,090 ns | 12,355 ns | 6,937 ns | 0.88x |
| `unix_stream_64k_mbps` | `socketpair,write,read` | 44,402 Mbps | 35,772 Mbps | 33,828 Mbps | 0.76x |
| `unix_dgram_1k_rtt_ns` | `sendto,recvfrom` | 1,016 ns | 6,449 ns | 3,912 ns | 0.26x |
| `setsockopt_getsockopt_ns` | `setsockopt,getsockopt` | 499 ns | 4,944 ns | 2,602 ns | 0.19x |
| `getsockname_ns` | `getsockname` | 237 ns | 2,563 ns | 1,396 ns | 0.17x |
| `tcp_loopback_64k_mbps` | `socket,bind,listen,accept,connect,write,read` | 31,435 Mbps | 33,338 Mbps | 29,820 Mbps | 0.95x |
| `udp_loopback_1k_rtt_ns` | `sendto,recvfrom` | 3,208 ns | 7,357 ns | 5,003 ns | 0.64x |

## Skipped Benchmarks on Nilix (`kvm_4vcpu_hw`)

- `proc/prctl_get_name_ns` (errno=22)
- `vfs_meta/getdents64_ns` (errno=22)
