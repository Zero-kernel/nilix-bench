# Nilix vs Linux x86-64 Syscall Coverage & Gap Report

- **Generated at**: `2026-12-01T14:44:08Z`
- **Nilix commit**: `8532e46` (`kernel/seccomp/syscall_table.rs`)
- **Linux x86-64 reference**: `/usr/include/asm/unistd_64.h` (386 syscalls)

## Coverage Summary

| Category | Count | Share |
|---|---:|---:|
| **Implemented Linux ABI syscalls** | **194** | **50.26%** |
| Missing — **P0** (High-impact app/runtime/container) | 31 | 8.0% |
| Missing — **P1** (Common POSIX/middleware/SysV/inotify/xattr) | 56 | 14.5% |
| Missing — **P2** (Modern Linux 5.x/6.x: io_uring/bpf/landlock/new mount API) | 41 | 10.6% |
| Missing — **P3** (Legacy/NUMA/modules/deprecated ABI) | 64 | 16.6% |
| **Nilix native extension syscalls (500–524)** | **24** | — |

## P0 Missing Syscalls (Highest Practical Impact) (31)

| NR | Syscall | Subsystem | Notes |
|---:|---|---|---|
| `40` | `sendfile` | VFS Locking & Zero-Copy I/O | Zero-copy file-to-socket transfer (nginx/web servers) |
| `73` | `flock` | VFS Locking & Zero-Copy I/O | BSD advisory file locking (SQLite/pkg managers/daemons) |
| `101` | `ptrace` | Process, Debug & Scheduling | Debugger & tracer primitive (gdb/strace/rr) |
| `142` | `sched_setparam` | Process, Debug & Scheduling | POSIX scheduling priority parameter |
| `143` | `sched_getparam` | Process, Debug & Scheduling | Query POSIX scheduling parameter |
| `144` | `sched_setscheduler` | Process, Debug & Scheduling | POSIX scheduling policy control |
| `145` | `sched_getscheduler` | Process, Debug & Scheduling | Query POSIX scheduling policy |
| `146` | `sched_get_priority_max` | Process, Debug & Scheduling | POSIX policy max priority |
| `147` | `sched_get_priority_min` | Process, Debug & Scheduling | POSIX policy min priority |
| `148` | `sched_rr_get_interval` | Process, Debug & Scheduling | Query SCHED_RR quantum |
| `165` | `mount` | Mount & Container | Userspace filesystem & bind mounts (tmpfs/procfs/overlay) |
| `166` | `umount2` | Mount & Container | Userspace unmount with MNT_DETACH/MNT_FORCE |
| `275` | `splice` | VFS Locking & Zero-Copy I/O | Zero-copy pipe/socket/file data movement |
| `276` | `tee` | VFS Locking & Zero-Copy I/O | Zero-copy pipe-to-pipe duplication |
| `278` | `vmsplice` | VFS Locking & Zero-Copy I/O | Splice user pages into pipe |
| `285` | `fallocate` | VFS Locking & Zero-Copy I/O | Preallocate / punch holes in files (DBs/archives) |
| `295` | `preadv` | Vectored & Batch I/O | Positioned scatter-gather read |
| `296` | `pwritev` | Vectored & Batch I/O | Positioned scatter-gather write |
| `299` | `recvmmsg` | Vectored & Batch I/O | Batched UDP/socket receives |
| `307` | `sendmmsg` | Vectored & Batch I/O | Batched UDP/socket sends (DNS/QUIC/high-PPS) |
| `314` | `sched_setattr` | Process, Debug & Scheduling | Extended scheduler attributes (SCHED_DEADLINE/util clamp) |
| `315` | `sched_getattr` | Process, Debug & Scheduling | Query extended scheduler attributes |
| `322` | `execveat` | Process, Debug & Scheduling | Execute relative to dirfd / AT_EMPTY_PATH (fexecve) |
| `326` | `copy_file_range` | VFS Locking & Zero-Copy I/O | In-kernel file-to-file copy (coreutils/Rust std::fs::copy) |
| `327` | `preadv2` | Vectored & Batch I/O | Positioned scatter-gather read with RWF_* flags |
| `328` | `pwritev2` | Vectored & Batch I/O | Positioned scatter-gather write with RWF_* flags |
| `424` | `pidfd_send_signal` | Process, Debug & Scheduling | Race-free signal delivery via pidfd |
| `434` | `pidfd_open` | Process, Debug & Scheduling | Race-free PID file descriptor (runc/systemd/Rust) |
| `436` | `close_range` | Modern FD & Event | Bulk close / CLOEXEC FD range (musl/glibc/Rust/Python spawn) |
| `438` | `pidfd_getfd` | Process, Debug & Scheduling | Duplicate FD from target process via pidfd |
| `441` | `epoll_pwait2` | Modern FD & Event | Nanosecond-timeout epoll_pwait |

## P1 Missing Syscalls (Common Middleware & POSIX Compatibility) (56)

| NR | Syscall | Subsystem | Notes |
|---:|---|---|---|
| `27` | `mincore` | Memory & IPC Compat | Query resident pages in memory range |
| `29` | `shmget` | Memory & IPC Compat | SysV shared memory segment create/lookup |
| `30` | `shmat` | Memory & IPC Compat | Attach SysV shared memory |
| `31` | `shmctl` | Memory & IPC Compat | Control SysV shared memory |
| `34` | `pause` | System & Clock Compat | Sleep until signal delivered |
| `58` | `vfork` | System & Clock Compat | vfork: deliberate ENOSYS-by-invariant (sys_clone documents the fallback) |
| `64` | `semget` | Memory & IPC Compat | SysV semaphore set |
| `65` | `semop` | Memory & IPC Compat | SysV semaphore ops |
| `66` | `semctl` | Memory & IPC Compat | SysV semaphore control |
| `67` | `shmdt` | Memory & IPC Compat | Detach SysV shared memory |
| `68` | `msgget` | Memory & IPC Compat | SysV message queue |
| `69` | `msgsnd` | Memory & IPC Compat | SysV message send |
| `70` | `msgrcv` | Memory & IPC Compat | SysV message receive |
| `71` | `msgctl` | Memory & IPC Compat | SysV message queue control |
| `85` | `creat` | System & Clock Compat | Legacy open(O_CREAT|O_WRONLY|O_TRUNC) |
| `103` | `syslog` | System & Clock Compat | Kernel log ring buffer read/control (dmesg) |
| `132` | `utime` | System & Clock Compat | Legacy timestamp update |
| `164` | `settimeofday` | System & Clock Compat | Legacy wall clock setter |
| `169` | `reboot` | System & Clock Compat | System reboot / poweroff / kexec trigger |
| `170` | `sethostname` | System & Clock Compat | Set UTS namespace hostname |
| `171` | `setdomainname` | System & Clock Compat | Set UTS NIS domain name |
| `187` | `readahead` | Filesystem Watch & xattr | Initiate file readahead |
| `188` | `setxattr` | Filesystem Watch & xattr | Extended attributes (SELinux/capabilities/tar/cp) |
| `189` | `lsetxattr` | Filesystem Watch & xattr | Extended attributes (no-follow symlink) |
| `190` | `fsetxattr` | Filesystem Watch & xattr | Extended attributes by FD |
| `191` | `getxattr` | Filesystem Watch & xattr | Read extended attribute |
| `192` | `lgetxattr` | Filesystem Watch & xattr | Read extended attribute (no-follow) |
| `193` | `fgetxattr` | Filesystem Watch & xattr | Read extended attribute by FD |
| `194` | `listxattr` | Filesystem Watch & xattr | List extended attributes |
| `195` | `llistxattr` | Filesystem Watch & xattr | List extended attributes (no-follow) |
| `196` | `flistxattr` | Filesystem Watch & xattr | List extended attributes by FD |
| `197` | `removexattr` | Filesystem Watch & xattr | Remove extended attribute |
| `198` | `lremovexattr` | Filesystem Watch & xattr | Remove extended attribute (no-follow) |
| `199` | `fremovexattr` | Filesystem Watch & xattr | Remove extended attribute by FD |
| `201` | `time` | System & Clock Compat | Legacy epoch seconds query |
| `220` | `semtimedop` | Memory & IPC Compat | Timed SysV semaphore ops |
| `221` | `fadvise64` | Filesystem Watch & xattr | Page cache access-pattern hints |
| `227` | `clock_settime` | System & Clock Compat | Set system wall clock |
| `235` | `utimes` | System & Clock Compat | Microsecond timestamp update |
| `240` | `mq_open` | Memory & IPC Compat | POSIX message queue open |
| `241` | `mq_unlink` | Memory & IPC Compat | POSIX message queue unlink |
| `242` | `mq_timedsend` | Memory & IPC Compat | POSIX message queue timed send |
| `243` | `mq_timedreceive` | Memory & IPC Compat | POSIX message queue timed receive |
| `244` | `mq_notify` | Memory & IPC Compat | POSIX message queue notification |
| `245` | `mq_getsetattr` | Memory & IPC Compat | POSIX message queue attributes |
| `253` | `inotify_init` | Filesystem Watch & xattr | Legacy inotify instance creation |
| `254` | `inotify_add_watch` | Filesystem Watch & xattr | Register watched path & event mask |
| `255` | `inotify_rm_watch` | Filesystem Watch & xattr | Remove inotify watch |
| `261` | `futimesat` | System & Clock Compat | Legacy dirfd timestamp update |
| `294` | `inotify_init1` | Filesystem Watch & xattr | File/directory change notification (hot-reload/systemd) |
| `300` | `fanotify_init` | Filesystem Watch & xattr | Filesystem-wide access/security notification |
| `301` | `fanotify_mark` | Filesystem Watch & xattr | Attach fanotify mark |
| `306` | `syncfs` | Filesystem Watch & xattr | Sync single filesystem containing FD |
| `310` | `process_vm_readv` | Memory & IPC Compat | Cross-process memory read |
| `311` | `process_vm_writev` | Memory & IPC Compat | Cross-process memory write |
| `325` | `mlock2` | Memory & IPC Compat | mlock with MLOCK_ONFAULT |

## P2 Missing Syscalls (Modern Linux 5.x/6.x Features) (41)

| NR | Syscall | Subsystem | Notes |
|---:|---|---|---|
| `298` | `perf_event_open` | Modern Linux 5.x/6.x Async & Security | Hardware/software PMU counters |
| `321` | `bpf` | Modern Linux 5.x/6.x Async & Security | eBPF programs & maps |
| `323` | `userfaultfd` | Modern Linux 5.x/6.x Async & Security | Userspace page-fault handling (live migration/GC) |
| `425` | `io_uring_setup` | Modern Linux 5.x/6.x Async & Security | io_uring submission/completion ring setup |
| `426` | `io_uring_enter` | Modern Linux 5.x/6.x Async & Security | io_uring submit & wait |
| `427` | `io_uring_register` | Modern Linux 5.x/6.x Async & Security | io_uring fixed buffers/files registration |
| `428` | `open_tree` | Modern Linux 5.x/6.x Async & Security | New mount API: clone/open mount tree |
| `429` | `move_mount` | Modern Linux 5.x/6.x Async & Security | New mount API: attach mount |
| `430` | `fsopen` | Modern Linux 5.x/6.x Async & Security | New mount API: open fs context |
| `431` | `fsconfig` | Modern Linux 5.x/6.x Async & Security | New mount API: configure fs context |
| `432` | `fsmount` | Modern Linux 5.x/6.x Async & Security | New mount API: create mount fd |
| `433` | `fspick` | Modern Linux 5.x/6.x Async & Security | New mount API: reconfigure existing mount |
| `440` | `process_madvise` | Modern Linux 5.x/6.x Async & Security | Remote process memory advice |
| `442` | `mount_setattr` | Modern Linux 5.x/6.x Async & Security | ID-mapped / recursive mount attributes |
| `444` | `landlock_create_ruleset` | Modern Linux 5.x/6.x Async & Security | Unprivileged Landlock sandboxing |
| `445` | `landlock_add_rule` | Modern Linux 5.x/6.x Async & Security | Add Landlock rule |
| `446` | `landlock_restrict_self` | Modern Linux 5.x/6.x Async & Security | Enforce Landlock ruleset |
| `447` | `memfd_secret` | Modern Linux 5.x/6.x Async & Security | Direct-map-unmapped secret memory |
| `448` | `process_mrelease` | Modern Linux 5.x/6.x Async & Security | Reap dying process memory via pidfd |
| `449` | `futex_waitv` | Modern Linux 5.x/6.x Async & Security | Wait on multiple futexes simultaneously |
| `451` | `cachestat` | Modern Linux 5.x/6.x Async & Security | Query page cache residency stats |
| `453` | `map_shadow_stack` | Modern Linux 5.x/6.x Async & Security | Intel CET shadow stack mapping |
| `454` | `futex_wake` | Modern Linux 5.x/6.x Async & Security | Modern futex2 wake |
| `455` | `futex_wait` | Modern Linux 5.x/6.x Async & Security | Modern futex2 wait |
| `456` | `futex_requeue` | Modern Linux 5.x/6.x Async & Security | Modern futex2 requeue |
| `457` | `statmount` | Modern Linux 5.x/6.x Async & Security | Structured mount metadata query |
| `458` | `listmount` | Modern Linux 5.x/6.x Async & Security | Enumerate mounts in namespace |
| `459` | `lsm_get_self_attr` | Modern Linux 5.x/6.x Async & Security | Structured LSM self attributes |
| `460` | `lsm_set_self_attr` | Modern Linux 5.x/6.x Async & Security | Modify LSM self attributes |
| `461` | `lsm_list_modules` | Modern Linux 5.x/6.x Async & Security | List active LSM modules |
| `462` | `mseal` | Modern Linux 5.x/6.x Async & Security | Memory mapping sealing (Chrome/glibc) |
| `463` | `setxattrat` | Modern Linux 5.x/6.x Async & Security | Linux 6.13 dirfd xattr set |
| `464` | `getxattrat` | Modern Linux 5.x/6.x Async & Security | Linux 6.13 dirfd xattr get |
| `465` | `listxattrat` | Modern Linux 5.x/6.x Async & Security | Linux 6.13 dirfd xattr list |
| `466` | `removexattrat` | Modern Linux 5.x/6.x Async & Security | Linux 6.13 dirfd xattr remove |
| `467` | `open_tree_attr` | Modern Linux 5.x/6.x Async & Security | Linux 6.15 open_tree + mount_setattr |
| `468` | `file_getattr` | Modern Linux 5.x/6.x Async & Security | Linux 6.17 extended fsxattr get |
| `469` | `file_setattr` | Modern Linux 5.x/6.x Async & Security | Linux 6.17 extended fsxattr set |
| `470` | `listns` | Modern Linux 5.x/6.x Async & Security | Linux 6.18 namespace enumeration |
| `471` | `rseq_slice_yield` | Modern Linux 5.x/6.x Async & Security | Linux 6.19 rseq time-slice extension yield |
| `472` | `fchroot` | Modern Linux 5.x/6.x Async & Security | Change root via directory FD |

## P3 Missing Syscalls — Legacy / NUMA / Kernel Modules / Niche (64)

`getdents(78)`, `uselib(134)`, `personality(135)`, `ustat(136)`, `sysfs(139)`, `vhangup(153)`, `modify_ldt(154)`, `_sysctl(156)`, `adjtimex(159)`, `acct(163)`, `swapon(167)`, `swapoff(168)`, `iopl(172)`, `ioperm(173)`, `create_module(174)`, `init_module(175)`, `delete_module(176)`, `get_kernel_syms(177)`, `query_module(178)`, `quotactl(179)`, `nfsservctl(180)`, `getpmsg(181)`, `putpmsg(182)`, `afs_syscall(183)`, `tuxcall(184)`, `security(185)`, `set_thread_area(205)`, `io_setup(206)`, `io_destroy(207)`, `io_getevents(208)`, `io_submit(209)`, `io_cancel(210)`, `get_thread_area(211)`, `lookup_dcookie(212)`, `epoll_ctl_old(214)`, `epoll_wait_old(215)`, `remap_file_pages(216)`, `restart_syscall(219)`, `vserver(236)`, `mbind(237)`, `set_mempolicy(238)`, `get_mempolicy(239)`, `kexec_load(246)`, `add_key(248)`, `request_key(249)`, `keyctl(250)`, `ioprio_set(251)`, `ioprio_get(252)`, `migrate_pages(256)`, `move_pages(279)`, `name_to_handle_at(303)`, `open_by_handle_at(304)`, `clock_adjtime(305)`, `kcmp(312)`, `finit_module(313)`, `kexec_file_load(320)`, `pkey_mprotect(329)`, `pkey_alloc(330)`, `pkey_free(331)`, `io_pgetevents(333)`, `uretprobe(335)`, `uprobe(336)`, `quotactl_fd(443)`, `set_mempolicy_home_node(450)`

## Implemented Linux ABI Syscalls (194)

`read(0)`, `write(1)`, `open(2)`, `close(3)`, `stat(4)`, `fstat(5)`, `lstat(6)`, `poll(7)`, `lseek(8)`, `mmap(9)`, `mprotect(10)`, `munmap(11)`, `brk(12)`, `rt_sigaction(13)`, `rt_sigprocmask(14)`, `rt_sigreturn(15)`, `ioctl(16)`, `pread64(17)`, `pwrite64(18)`, `readv(19)`, `writev(20)`, `access(21)`, `pipe(22)`, `select(23)`, `sched_yield(24)`, `mremap(25)`, `msync(26)`, `madvise(28)`, `dup(32)`, `dup2(33)`, `nanosleep(35)`, `getitimer(36)`, `alarm(37)`, `setitimer(38)`, `getpid(39)`, `socket(41)`, `connect(42)`, `accept(43)`, `sendto(44)`, `recvfrom(45)`, `sendmsg(46)`, `recvmsg(47)`, `shutdown(48)`, `bind(49)`, `listen(50)`, `getsockname(51)`, `getpeername(52)`, `socketpair(53)`, `setsockopt(54)`, `getsockopt(55)`, `clone(56)`, `fork(57)`, `execve(59)`, `exit(60)`, `wait4(61)`, `kill(62)`, `uname(63)`, `fcntl(72)`, `fsync(74)`, `fdatasync(75)`, `truncate(76)`, `ftruncate(77)`, `getcwd(79)`, `chdir(80)`, `fchdir(81)`, `rename(82)`, `mkdir(83)`, `rmdir(84)`, `link(86)`, `unlink(87)`, `symlink(88)`, `readlink(89)`, `chmod(90)`, `fchmod(91)`, `chown(92)`, `fchown(93)`, `lchown(94)`, `umask(95)`, `gettimeofday(96)`, `getrlimit(97)`, `getrusage(98)`, `sysinfo(99)`, `times(100)`, `getuid(102)`, `getgid(104)`, `setuid(105)`, `setgid(106)`, `geteuid(107)`, `getegid(108)`, `setpgid(109)`, `getppid(110)`, `getpgrp(111)`, `setsid(112)`, `setreuid(113)`, `setregid(114)`, `getgroups(115)`, `setgroups(116)`, `setresuid(117)`, `getresuid(118)`, `setresgid(119)`, `getresgid(120)`, `getpgid(121)`, `setfsuid(122)`, `setfsgid(123)`, `getsid(124)`, `capget(125)`, `capset(126)`, `rt_sigpending(127)`, `rt_sigtimedwait(128)`, `rt_sigqueueinfo(129)`, `rt_sigsuspend(130)`, `sigaltstack(131)`, `mknod(133)`, `statfs(137)`, `fstatfs(138)`, `getpriority(140)`, `setpriority(141)`, `mlock(149)`, `munlock(150)`, `mlockall(151)`, `munlockall(152)`, `pivot_root(155)`, `prctl(157)`, `arch_prctl(158)`, `setrlimit(160)`, `chroot(161)`, `sync(162)`, `gettid(186)`, `tkill(200)`, `futex(202)`, `sched_setaffinity(203)`, `sched_getaffinity(204)`, `epoll_create(213)`, `getdents64(217)`, `set_tid_address(218)`, `timer_create(222)`, `timer_settime(223)`, `timer_gettime(224)`, `timer_getoverrun(225)`, `timer_delete(226)`, `clock_gettime(228)`, `clock_getres(229)`, `clock_nanosleep(230)`, `exit_group(231)`, `epoll_wait(232)`, `epoll_ctl(233)`, `tgkill(234)`, `waitid(247)`, `openat(257)`, `mkdirat(258)`, `mknodat(259)`, `fchownat(260)`, `newfstatat(262)`, `unlinkat(263)`, `renameat(264)`, `linkat(265)`, `symlinkat(266)`, `readlinkat(267)`, `fchmodat(268)`, `faccessat(269)`, `pselect6(270)`, `ppoll(271)`, `unshare(272)`, `set_robust_list(273)`, `get_robust_list(274)`, `sync_file_range(277)`, `utimensat(280)`, `epoll_pwait(281)`, `signalfd(282)`, `timerfd_create(283)`, `eventfd(284)`, `timerfd_settime(286)`, `timerfd_gettime(287)`, `accept4(288)`, `signalfd4(289)`, `eventfd2(290)`, `epoll_create1(291)`, `dup3(292)`, `pipe2(293)`, `rt_tgsigqueueinfo(297)`, `prlimit64(302)`, `setns(308)`, `getcpu(309)`, `renameat2(316)`, `seccomp(317)`, `getrandom(318)`, `memfd_create(319)`, `membarrier(324)`, `statx(332)`, `rseq(334)`, `clone3(435)`, `openat2(437)`, `faccessat2(439)`, `fchmodat2(452)`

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
