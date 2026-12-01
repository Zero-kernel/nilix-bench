# Nilix vs Host Linux — Comprehensive Syscall Benchmark Report

- **Generated at**: `2026-12-01T21:28:18Z`
- **Nilix commit**: `6ceed62`
- **Host Linux**: `Linux 7.3.6-300.fc45.x86_64` on `11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz`
- **Nilix `kvm_4vcpu`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp`
- **Nilix `kvm_4vcpu_hw`**: `4 vCPU, 512M, qemu64,+smep,+smap,+umip,+rdrand,+rdtscp,+pcid,+invpcid,+ssse3,+sse4.1,+sha-ni,+erms,+fsrm`
- **Metrics measured**: Host=`110`, Nilix HW=`110` (skipped=`0`), Nilix Std=`110` (skipped=`0`)

> **Ratio convention**: `>= 1.00x` means **Nilix matches or beats Host Linux** (`host/nilix` for latency, `nilix/host` for throughput).

## Executive Highlights

- **Beating Host Linux (`>= 1.00x`)**: **4 / 110** benchmarks
- **Near Parity or Faster (`>= 0.80x`)**: **12 / 110** benchmarks
- **Linux x86-64 Syscall Coverage**: **207 / 386 (53.63%)** + **24** Nilix native syscalls

### Top 10 Nilix Wins vs Host Linux (`kvm_4vcpu_hw`)

| Suite | Benchmark | Nilix HW | Host Linux | Ratio (HW vs Host) |
|---|---|---:|---:|---:|
| `ipc` | `ctx_switch_pipe_ns` | 1,510 ns | 2,857 ns | **1.89x** |
| `mm` | `mmap_munmap_4k_ns` | 1,145 ns | 1,742 ns | **1.52x** |
| `net` | `socketpair_unix_close_ns` | 5,605 ns | 6,090 ns | **1.09x** |
| `net` | `socket_close_inet_ns` | 3,366 ns | 3,374 ns | **1.00x** |
| `ipc` | `pipe_4k_bw_mbps` | 17,220 Mbps | 17,569 Mbps | 0.98x |
| `vfs_io` | `memfd_rw_close_ns` | 5,131 ns | 5,010 ns | 0.98x |
| `mm` | `page_fault_anon_4k_ns` | 1,481 ns | 1,391 ns | 0.94x |
| `net` | `unix_stream_64k_mbps` | 41,464 Mbps | 44,402 Mbps | 0.93x |
| `net` | `tcp_loopback_64k_mbps` | 28,182 Mbps | 31,435 Mbps | 0.90x |
| `mm` | `mremap_4k_8k_ns` | 3,595 ns | 3,198 ns | 0.89x |

### Top 15 Largest Remaining Gaps (Optimization Targets, `kvm_4vcpu_hw`)

| Suite | Benchmark | Syscalls | Nilix HW | Host Linux | Ratio |
|---|---|---|---:|---:|---:|
| `ipc` | `signalfd4_read_ns` | `kill,signalfd4,read` | 3,332 ns | 679 ns | 0.20x |
| `vfs_meta` | `getdents64_ns` | `getdents64,lseek` | 2,695 ns | 579 ns | 0.21x |
| `vfs_meta` | `dup3_close_ns` | `dup3,close` | 1,266 ns | 301 ns | 0.24x |
| `vfs_io` | `fsync_ramfs_ns` | `fsync` | 567 ns | 137 ns | 0.24x |
| `vfs_meta` | `readlink_ns` | `readlink` | 2,436 ns | 602 ns | 0.25x |
| `vfs_meta` | `faccessat2_ns` | `faccessat2` | 2,031 ns | 520 ns | 0.26x |
| `vfs_meta` | `dup2_close_ns` | `dup2,close` | 1,187 ns | 308 ns | 0.26x |
| `vfs_meta` | `dup_close_ns` | `dup,close` | 1,204 ns | 316 ns | 0.26x |
| `ipc` | `futex_wake_empty_ns` | `futex` | 559 ns | 149 ns | 0.27x |
| `vfs_meta` | `access_ns` | `access` | 1,938 ns | 518 ns | 0.27x |
| `vfs_meta` | `link_unlink_ns` | `link,unlink` | 10,320 ns | 2,886 ns | 0.28x |
| `proc` | `umask_ns` | `umask` | 402 ns | 114 ns | 0.28x |
| `ipc` | `pipe_1b_rtt_ns` | `write,read` | 1,789 ns | 512 ns | 0.29x |
| `proc` | `getsid_ns` | `getsid` | 398 ns | 116 ns | 0.29x |
| `ipc` | `select_pipe_ready_ns` | `select` | 1,016 ns | 299 ns | 0.29x |

## Full Suite Breakdown

### Process, Identity, Credentials & Scheduling (`proc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `getpid_ns` | `getpid` | 110 ns | 795 ns | 331 ns | 0.33x |
| `gettid_ns` | `gettid` | 111 ns | 694 ns | 298 ns | 0.37x |
| `getppid_ns` | `getppid` | 115 ns | 630 ns | 301 ns | 0.38x |
| `getuid_ns` | `getuid` | 110 ns | 641 ns | 267 ns | 0.41x |
| `geteuid_ns` | `geteuid` | 111 ns | 662 ns | 270 ns | 0.41x |
| `getgid_ns` | `getgid` | 110 ns | 670 ns | 272 ns | 0.40x |
| `getegid_ns` | `getegid` | 110 ns | 693 ns | 269 ns | 0.41x |
| `getpgrp_ns` | `getpgrp` | 110 ns | 669 ns | 295 ns | 0.37x |
| `getpgid_ns` | `getpgid` | 116 ns | 687 ns | 305 ns | 0.38x |
| `getsid_ns` | `getsid` | 116 ns | 767 ns | 398 ns | 0.29x |
| `getresuid_ns` | `getresuid` | 166 ns | 831 ns | 385 ns | 0.43x |
| `getresgid_ns` | `getresgid` | 171 ns | 823 ns | 398 ns | 0.43x |
| `getgroups_ns` | `getgroups` | 177 ns | 888 ns | 546 ns | 0.32x |
| `getcpu_ns` | `getcpu` | 146 ns | 871 ns | 465 ns | 0.31x |
| `umask_ns` | `umask` | 114 ns | 748 ns | 402 ns | 0.28x |
| `getpriority_ns` | `getpriority` | 114 ns | 698 ns | 358 ns | 0.32x |
| `uname_ns` | `uname` | 189 ns | 807 ns | 453 ns | 0.42x |
| `sysinfo_ns` | `sysinfo` | 198 ns | 1,061 ns | 464 ns | 0.43x |
| `getrlimit_ns` | `getrlimit` | 147 ns | 789 ns | 392 ns | 0.38x |
| `prlimit64_ns` | `prlimit64` | 162 ns | 846 ns | 392 ns | 0.41x |
| `getrusage_ns` | `getrusage` | 307 ns | 890 ns | 454 ns | 0.68x |
| `times_ns` | `times` | 254 ns | 907 ns | 419 ns | 0.61x |
| `prctl_get_name_ns` | `prctl` | 185 ns | 930 ns | 461 ns | 0.40x |
| `sched_yield_ns` | `sched_yield` | 209 ns | 966 ns | 421 ns | 0.50x |
| `sched_getaffinity_ns` | `sched_getaffinity` | 222 ns | 886 ns | 396 ns | 0.56x |
| `capget_ns` | `capget` | 210 ns | 1,025 ns | 484 ns | 0.43x |
| `fork_exit_wait4_ns` | `fork,exit_group,wait4` | 61,275 ns | 47,729 ns | 102,565 ns | 0.60x |
| `clone_thread_join_ns` | `clone,futex,exit` | 23,336 ns | 37,670 ns | 28,669 ns | 0.81x |

### Clocks, Sleep & CSPRNG (`time`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `clock_gettime_raw_ns` | `clock_gettime` | 162 ns | 870 ns | 387 ns | 0.42x |
| `clock_getres_ns` | `clock_getres` | 139 ns | 846 ns | 345 ns | 0.40x |
| `gettimeofday_raw_ns` | `gettimeofday` | 163 ns | 865 ns | 405 ns | 0.40x |
| `getrandom_32b_ns` | `getrandom` | 311 ns | 1,219 ns | 756 ns | 0.41x |
| `getrandom_4k_ns` | `getrandom` | 11,435 ns | 25,812 ns | 24,338 ns | 0.47x |
| `nanosleep_0_ns` | `nanosleep` | 275 ns | 916 ns | 402 ns | 0.68x |
| `clock_nanosleep_0_ns` | `clock_nanosleep` | 261 ns | 891 ns | 407 ns | 0.64x |

### VFS Path Lookup, Metadata & FD Table (`vfs_meta`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `open_read_close_ops_sec` | `open,read,close` | 672,357 ops/s | 176,453 ops/s | 302,458 ops/s | 0.45x |
| `openat_close_ns` | `openat,close` | 1,175 ns | 4,285 ns | 2,523 ns | 0.47x |
| `openat2_close_ns` | `openat2,close` | 1,183 ns | 4,862 ns | 3,029 ns | 0.39x |
| `stat_ns` | `stat` | 605 ns | 1,955 ns | 1,503 ns | 0.40x |
| `fstat_ns` | `fstat` | 240 ns | 1,048 ns | 624 ns | 0.38x |
| `lstat_ns` | `lstat` | 609 ns | 1,940 ns | 1,447 ns | 0.42x |
| `newfstatat_ns` | `newfstatat` | 610 ns | 1,959 ns | 1,555 ns | 0.39x |
| `statx_ns` | `statx` | 615 ns | 1,934 ns | 1,391 ns | 0.44x |
| `access_ns` | `access` | 518 ns | 2,250 ns | 1,938 ns | 0.27x |
| `faccessat2_ns` | `faccessat2` | 520 ns | 2,304 ns | 2,031 ns | 0.26x |
| `getcwd_ns` | `getcwd` | 402 ns | 1,483 ns | 1,115 ns | 0.36x |
| `statfs_ns` | `statfs` | 664 ns | 1,960 ns | 1,547 ns | 0.43x |
| `fstatfs_ns` | `fstatfs` | 330 ns | 1,212 ns | 845 ns | 0.39x |
| `readlink_ns` | `readlink` | 602 ns | 2,759 ns | 2,436 ns | 0.25x |
| `getdents64_ns` | `getdents64,lseek` | 579 ns | 3,367 ns | 2,695 ns | 0.21x |
| `fcntl_getfl_ns` | `fcntl` | 151 ns | 796 ns | 432 ns | 0.35x |
| `fcntl_getfd_ns` | `fcntl` | 146 ns | 761 ns | 438 ns | 0.33x |
| `dup_close_ns` | `dup,close` | 316 ns | 1,938 ns | 1,204 ns | 0.26x |
| `dup2_close_ns` | `dup2,close` | 308 ns | 1,891 ns | 1,187 ns | 0.26x |
| `dup3_close_ns` | `dup3,close` | 301 ns | 1,972 ns | 1,266 ns | 0.24x |
| `create_unlink_ns` | `open,close,unlink` | 6,427 ns | 12,205 ns | 10,809 ns | 0.59x |
| `mkdir_rmdir_ns` | `mkdir,rmdir` | 4,859 ns | 9,316 ns | 9,052 ns | 0.54x |
| `rename_pair_ns` | `rename` | 4,760 ns | 14,397 ns | 14,236 ns | 0.33x |
| `link_unlink_ns` | `link,unlink` | 2,886 ns | 10,418 ns | 10,320 ns | 0.28x |
| `chmod_ns` | `chmod` | 688 ns | 3,553 ns | 1,951 ns | 0.35x |
| `utimensat_ns` | `utimensat` | 641 ns | 2,341 ns | 1,717 ns | 0.37x |

### VFS Data I/O & Memfd (`vfs_io`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `lseek_ns` | `lseek` | 128 ns | 878 ns | 421 ns | 0.30x |
| `pread64_4k_ns` | `pread64` | 303 ns | 1,386 ns | 1,005 ns | 0.30x |
| `pwrite64_4k_ns` | `pwrite64` | 390 ns | 1,624 ns | 1,143 ns | 0.34x |
| `read_4k_ramfs_ns` | `lseek,read` | 455 ns | 2,367 ns | 1,474 ns | 0.31x |
| `write_4k_ramfs_ns` | `lseek,write` | 454 ns | 2,272 ns | 1,489 ns | 0.30x |
| `readv_4k_ns` | `lseek,readv` | 567 ns | 2,553 ns | 1,775 ns | 0.32x |
| `writev_4k_ns` | `lseek,writev` | 597 ns | 2,581 ns | 1,786 ns | 0.33x |
| `ftruncate_4k_ns` | `ftruncate` | 400 ns | 1,030 ns | 744 ns | 0.54x |
| `fsync_ramfs_ns` | `fsync` | 137 ns | 824 ns | 567 ns | 0.24x |
| `memfd_rw_close_ns` | `memfd_create,write,pread64,close` | 5,010 ns | 7,397 ns | 5,131 ns | 0.98x |

### Virtual Memory & Page Faults (`mm`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `brk_noop_ns` | `brk` | 148 ns | 733 ns | 425 ns | 0.35x |
| `mmap_munmap_4k_ns` | `mmap,munmap` | 1,742 ns | 1,854 ns | 1,145 ns | **1.52x** |
| `mmap_touch_munmap_ops_sec` | `mmap,munmap` | 257,433 ops/s | 156,538 ops/s | 202,523 ops/s | 0.79x |
| `page_fault_anon_4k_ns` | `mmap,munmap` | 1,391 ns | 2,454 ns | 1,481 ns | 0.94x |
| `mprotect_toggle_4k_ns` | `mprotect` | 1,687 ns | 5,691 ns | 5,533 ns | 0.30x |
| `madvise_dontneed_4k_ns` | `madvise` | 1,778 ns | 4,444 ns | 3,923 ns | 0.45x |
| `mlock_munlock_4k_ns` | `mlock,munlock` | 1,390 ns | 2,526 ns | 1,771 ns | 0.78x |
| `mremap_4k_8k_ns` | `mmap,mremap,munmap` | 3,198 ns | 5,198 ns | 3,595 ns | 0.89x |

### Pipes, Futex, Epoll/Poll/Select & Event/Timer/Signal FDs (`ipc`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `pipe_create_close_ns` | `pipe,close` | 2,163 ns | 7,336 ns | 4,211 ns | 0.51x |
| `pipe2_create_close_ns` | `pipe2,close` | 2,298 ns | 7,659 ns | 4,405 ns | 0.52x |
| `pipe_1b_rtt_ns` | `write,read` | 512 ns | 2,773 ns | 1,789 ns | 0.29x |
| `epoll_pipe_rtt_ns` | `write,epoll_wait,read` | 808 ns | 3,773 ns | 2,494 ns | 0.32x |
| `epoll_ctl_add_del_ns` | `epoll_ctl` | 793 ns | 3,178 ns | 2,630 ns | 0.30x |
| `poll_pipe_ready_ns` | `poll` | 230 ns | 1,046 ns | 664 ns | 0.35x |
| `ppoll_pipe_ready_ns` | `ppoll` | 263 ns | 1,189 ns | 881 ns | 0.30x |
| `select_pipe_ready_ns` | `select` | 299 ns | 1,365 ns | 1,016 ns | 0.29x |
| `pselect6_pipe_ready_ns` | `pselect6` | 314 ns | 1,410 ns | 1,031 ns | 0.30x |
| `ctx_switch_pipe_ns` | `write,read` | 2,857 ns | 1,839 ns | 1,510 ns | **1.89x** |
| `pipe_4k_bw_mbps` | `write,read` | 17,569 Mbps | 15,553 Mbps | 17,220 Mbps | 0.98x |
| `futex_wake_empty_ns` | `futex` | 149 ns | 991 ns | 559 ns | 0.27x |
| `futex_wait_eagain_ns` | `futex` | 205 ns | 808 ns | 391 ns | 0.52x |
| `eventfd2_rw_ns` | `eventfd2,write,read` | 367 ns | 2,169 ns | 1,225 ns | 0.30x |
| `timerfd_set_get_ns` | `timerfd_settime,timerfd_gettime` | 515 ns | 1,888 ns | 1,221 ns | 0.42x |
| `signalfd4_read_ns` | `kill,signalfd4,read` | 679 ns | 4,617 ns | 3,332 ns | 0.20x |
| `membarrier_query_ns` | `membarrier` | 116 ns | 710 ns | 328 ns | 0.35x |

### Signal Mask, Action & Full Delivery RTT (`signal`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `rt_sigprocmask_noop_ns` | `rt_sigprocmask` | 141 ns | 824 ns | 377 ns | 0.37x |
| `rt_sigaction_query_ns` | `rt_sigaction` | 179 ns | 898 ns | 487 ns | 0.37x |
| `rt_sigpending_ns` | `rt_sigpending` | 151 ns | 801 ns | 391 ns | 0.39x |
| `sigaltstack_query_ns` | `sigaltstack` | 140 ns | 823 ns | 431 ns | 0.32x |
| `kill_sigusr1_rtt_ns` | `kill,rt_sigreturn` | 1,346 ns | 5,922 ns | 4,491 ns | 0.30x |

### Networking — AF_UNIX, TCP & UDP Loopback (`net`)

| Benchmark | Syscalls | Host Linux | Nilix `kvm_4vcpu` | Nilix `kvm_4vcpu_hw` | HW vs Host |
|---|---|---:|---:|---:|---:|
| `socket_close_unix_ns` | `socket,close` | 2,766 ns | 5,279 ns | 3,426 ns | 0.81x |
| `socket_close_inet_ns` | `socket,close` | 3,374 ns | 5,342 ns | 3,366 ns | **1.00x** |
| `socketpair_unix_close_ns` | `socketpair,close` | 6,090 ns | 9,123 ns | 5,605 ns | **1.09x** |
| `unix_stream_64k_mbps` | `socketpair,write,read` | 44,402 Mbps | 41,931 Mbps | 41,464 Mbps | 0.93x |
| `unix_dgram_1k_rtt_ns` | `sendto,recvfrom` | 1,016 ns | 4,147 ns | 3,152 ns | 0.32x |
| `setsockopt_getsockopt_ns` | `setsockopt,getsockopt` | 499 ns | 2,146 ns | 1,168 ns | 0.43x |
| `getsockname_ns` | `getsockname` | 237 ns | 1,042 ns | 648 ns | 0.37x |
| `tcp_loopback_64k_mbps` | `socket,bind,listen,accept,connect,write,read` | 31,435 Mbps | 44,053 Mbps | 28,182 Mbps | 0.90x |
| `udp_loopback_1k_rtt_ns` | `sendto,recvfrom` | 3,208 ns | 4,806 ns | 4,088 ns | 0.78x |
