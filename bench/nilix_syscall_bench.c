#define _GNU_SOURCE
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#define FUTEX_WAIT_PRIVATE 128
#define FUTEX_WAKE_PRIVATE 129
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <sys/file.h>
#include <sys/inotify.h>
#include <sys/ipc.h>
#include <sys/mman.h>
#include <sys/msg.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/select.h>
#include <sys/sem.h>
#include <sys/sendfile.h>
#include <sys/shm.h>
#include <sys/signalfd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <sys/syscall.h>
#include <sys/sysinfo.h>
#include <sys/time.h>
#include <sys/timerfd.h>
#include <sys/times.h>
#include <sys/timex.h>
#include <sys/uio.h>
#include <sys/un.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <sys/xattr.h>
#include <time.h>
#include <unistd.h>
#include <utime.h>

/*
 * nilix-bench: Comprehensive syscall & subsystem microbenchmark suite.
 *
 * Compiles as a single static musl ELF binary and runs identically on both
 * Host Linux and Nilix OS (KVM / TCG) for apples-to-apples performance
 * tracking across all major Linux x86-64 syscall categories.
 *
 * Output protocol:
 *   BENCH-METRIC suite=<suite> name=<name> value=<u64> unit=<unit> direction=<lower|higher> syscalls=<csv>
 *   BENCH-SKIP suite=<suite> name=<name> errno=<int>
 *   NILIX-BENCH-OK suites=<n> metrics=<m> skipped=<k>
 */

#ifndef SYS_openat2
#define SYS_openat2 437
#endif
#ifndef SYS_faccessat2
#define SYS_faccessat2 439
#endif
#ifndef SYS_statx
#define SYS_statx 332
#endif
#ifndef SYS_memfd_create
#define SYS_memfd_create 319
#endif
#ifndef SYS_membarrier
#define SYS_membarrier 324
#endif
#ifndef SYS_getrandom
#define SYS_getrandom 318
#endif
#ifndef SYS_getcpu
#define SYS_getcpu 309
#endif
#ifndef SYS_prlimit64
#define SYS_prlimit64 302
#endif
#ifndef SYS_preadv
#define SYS_preadv 295
#endif
#ifndef SYS_pwritev
#define SYS_pwritev 296
#endif
#ifndef SYS_preadv2
#define SYS_preadv2 327
#endif
#ifndef SYS_pwritev2
#define SYS_pwritev2 328
#endif
#ifndef SYS_copy_file_range
#define SYS_copy_file_range 326
#endif
#ifndef SYS_close_range
#define SYS_close_range 436
#endif
#ifndef SYS_epoll_pwait2
#define SYS_epoll_pwait2 441
#endif
#ifndef SYS_sched_setattr
#define SYS_sched_setattr 314
#endif
#ifndef SYS_sched_getattr
#define SYS_sched_getattr 315
#endif
#ifndef SYS_pidfd_send_signal
#define SYS_pidfd_send_signal 424
#endif
#ifndef SYS_pidfd_open
#define SYS_pidfd_open 434
#endif
#ifndef SYS_pidfd_getfd
#define SYS_pidfd_getfd 438
#endif
#ifndef SYS_mlock2
#define SYS_mlock2 325
#endif
#ifndef SYS_process_vm_readv
#define SYS_process_vm_readv 310
#endif
#ifndef SYS_process_vm_writev
#define SYS_process_vm_writev 311
#endif
#ifndef SYS_kcmp
#define SYS_kcmp 312
#endif
#ifndef SYS_name_to_handle_at
#define SYS_name_to_handle_at 303
#endif
#ifndef SYS_setxattrat
#define SYS_setxattrat 463
#endif
#ifndef SYS_getxattrat
#define SYS_getxattrat 464
#endif
#ifndef SYS_listxattrat
#define SYS_listxattrat 465
#endif
#ifndef SYS_removexattrat
#define SYS_removexattrat 466
#endif
#ifndef SYS_process_madvise
#define SYS_process_madvise 440
#endif
#ifndef SYS_futex_waitv
#define SYS_futex_waitv 449
#endif
#ifndef SYS_cachestat
#define SYS_cachestat 451
#endif
#ifndef SYS_futex_wake
#define SYS_futex_wake 454
#endif
#ifndef SYS_futex_wait
#define SYS_futex_wait 455
#endif
#ifndef SYS_futex_requeue
#define SYS_futex_requeue 456
#endif
#ifndef SYS_statmount
#define SYS_statmount 457
#endif
#ifndef SYS_listmount
#define SYS_listmount 458
#endif
#ifndef SYS_lsm_get_self_attr
#define SYS_lsm_get_self_attr 459
#endif
#ifndef SYS_lsm_list_modules
#define SYS_lsm_list_modules 461
#endif
#ifndef SYS_mseal
#define SYS_mseal 462
#endif
#ifndef SYS_file_getattr
#define SYS_file_getattr 468
#endif
#ifndef SYS_listns
#define SYS_listns 470
#endif
#ifndef SYS_io_uring_setup
#define SYS_io_uring_setup 425
#endif
#ifndef SYS_io_uring_enter
#define SYS_io_uring_enter 426
#endif
#ifndef SYS_io_uring_register
#define SYS_io_uring_register 427
#endif
#ifndef SYS_landlock_create_ruleset
#define SYS_landlock_create_ruleset 444
#endif
#ifndef SYS_landlock_add_rule
#define SYS_landlock_add_rule 445
#endif
#ifndef SYS_pkey_mprotect
#define SYS_pkey_mprotect 329
#endif
#ifndef SYS_io_pgetevents
#define SYS_io_pgetevents 333
#endif
#ifndef SYS_renameat2
#define SYS_renameat2 316
#endif
#ifndef SYS_fchmodat2
#define SYS_fchmodat2 452
#endif
#ifndef SYS_file_setattr
#define SYS_file_setattr 469
#endif
#ifndef SYS_set_mempolicy_home_node
#define SYS_set_mempolicy_home_node 450
#endif
#ifndef SYS_clone3
#define SYS_clone3 435
#endif
#ifndef SYS_execveat
#define SYS_execveat 322
#endif
#ifndef SYS_rseq
#define SYS_rseq 334
#endif
#ifndef SYS_rseq_slice_yield
#define SYS_rseq_slice_yield 471
#endif
#ifndef SYS_fchroot
#define SYS_fchroot 472
#endif
#ifndef SYS_quotactl_fd
#define SYS_quotactl_fd 443
#endif
#ifndef SYS_open_tree
#define SYS_open_tree 428
#endif
#ifndef SYS_move_mount
#define SYS_move_mount 429
#endif
#ifndef SYS_fsopen
#define SYS_fsopen 430
#endif
#ifndef SYS_fsconfig
#define SYS_fsconfig 431
#endif
#ifndef SYS_fsmount
#define SYS_fsmount 432
#endif
#ifndef SYS_fspick
#define SYS_fspick 433
#endif
#ifndef SYS_mount_setattr
#define SYS_mount_setattr 442
#endif
#ifndef SYS_open_tree_attr
#define SYS_open_tree_attr 467
#endif
#ifndef SYS_landlock_restrict_self
#define SYS_landlock_restrict_self 446
#endif
#ifndef SYS_memfd_secret
#define SYS_memfd_secret 447
#endif
#ifndef SYS_process_mrelease
#define SYS_process_mrelease 448
#endif
#ifndef SYS_map_shadow_stack
#define SYS_map_shadow_stack 453
#endif
#ifndef SYS_lsm_set_self_attr
#define SYS_lsm_set_self_attr 460
#endif
#ifndef SYS_pkey_alloc
#define SYS_pkey_alloc 330
#endif
#ifndef SYS_pkey_free
#define SYS_pkey_free 331
#endif
#ifndef SYS_seccomp
#define SYS_seccomp 317
#endif
#ifndef SYS_kexec_file_load
#define SYS_kexec_file_load 320
#endif
#ifndef SYS_bpf
#define SYS_bpf 321
#endif
#ifndef SYS_userfaultfd
#define SYS_userfaultfd 323
#endif
#ifndef SYS_finit_module
#define SYS_finit_module 313
#endif
#ifndef SYS_open_by_handle_at
#define SYS_open_by_handle_at 304
#endif
#ifndef SYS_uretprobe
#define SYS_uretprobe 335
#endif
#ifndef SYS_uprobe
#define SYS_uprobe 336
#endif

static const char *g_self_exe = NULL;

struct open_how_compat {
    uint64_t flags;
    uint64_t mode;
    uint64_t resolve;
};

struct cap_header_compat {
    uint32_t version;
    int pid;
};

struct cap_data_compat {
    uint32_t effective;
    uint32_t permitted;
    uint32_t inheritable;
};

static int g_metrics_emitted = 0;
static int g_metrics_skipped = 0;

static uint64_t now_ns(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        return 0;
    }
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static uint64_t median3(uint64_t a, uint64_t b, uint64_t c) {
    if (a > b) { uint64_t t = a; a = b; b = t; }
    if (b > c) { uint64_t t = b; b = c; c = t; }
    if (a > b) { uint64_t t = a; a = b; b = t; }
    return b;
}

static void emit_metric(const char *suite, const char *name, uint64_t value,
                        const char *unit, const char *direction, const char *syscalls) {
    printf("BENCH-METRIC suite=%s name=%s value=%llu unit=%s direction=%s syscalls=%s\n",
           suite, name, (unsigned long long)value, unit, direction, syscalls);
    fflush(stdout);
    g_metrics_emitted++;
}

static void emit_skip(const char *suite, const char *name, int err) {
    printf("BENCH-SKIP suite=%s name=%s errno=%d\n", suite, name, err);
    fflush(stdout);
    g_metrics_skipped++;
}

static int write_all(int fd, const uint8_t *buf, size_t len) {
    size_t off = 0;
    while (off < len) {
        ssize_t n = write(fd, buf + off, len - off);
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (n == 0) return -1;
        off += (size_t)n;
    }
    return 0;
}

static int read_all(int fd, uint8_t *buf, size_t len) {
    size_t off = 0;
    while (off < len) {
        ssize_t n = read(fd, buf + off, len - off);
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (n == 0) return -1;
        off += (size_t)n;
    }
    return 0;
}

/* Measure latency (ns/op) of a single-expression body across 3 median samples */
#define BENCH_NS(SUITE, NAME, SYSCALLS, WARMUP, ITERS, PROBE, ...) do {        \
    errno = 0;                                                                 \
    if (!(PROBE)) {                                                            \
        emit_skip(SUITE, NAME, errno ? errno : ENOSYS);                        \
    } else {                                                                   \
        for (uint64_t _w = 0; _w < (WARMUP); _w++) { __VA_ARGS__; }            \
        uint64_t _s[3];                                                        \
        for (int _k = 0; _k < 3; _k++) {                                       \
            uint64_t _t0 = now_ns();                                           \
            for (uint64_t _i = 0; _i < (ITERS); _i++) { __VA_ARGS__; }         \
            uint64_t _el = now_ns() - _t0;                                     \
            if (_el == 0) _el = 1;                                             \
            uint64_t _ns = _el / (ITERS);                                      \
            _s[_k] = _ns ? _ns : 1;                                            \
        }                                                                      \
        emit_metric(SUITE, NAME, median3(_s[0], _s[1], _s[2]),                 \
                    "ns", "lower", SYSCALLS);                                  \
    }                                                                          \
} while (0)

/* ============================================================================
 * Suite 1: proc (Process, Identity, Credentials, Resources & Scheduling)
 * ============================================================================ */

static void *noop_thread(void *arg) {
    return arg;
}

static void run_suite_proc(void) {
    const char *S = "proc";
    volatile long sink = 0;

    BENCH_NS(S, "getpid_ns", "getpid", 500, 10000,
             syscall(SYS_getpid) > 0,
             sink = syscall(SYS_getpid));

    BENCH_NS(S, "gettid_ns", "gettid", 500, 10000,
             syscall(SYS_gettid) > 0,
             sink = syscall(SYS_gettid));

    BENCH_NS(S, "getppid_ns", "getppid", 500, 10000,
             syscall(SYS_getppid) >= 0,
             sink = syscall(SYS_getppid));

    BENCH_NS(S, "getuid_ns", "getuid", 500, 10000,
             syscall(SYS_getuid) >= 0,
             sink = syscall(SYS_getuid));

    BENCH_NS(S, "geteuid_ns", "geteuid", 500, 10000,
             syscall(SYS_geteuid) >= 0,
             sink = syscall(SYS_geteuid));

    BENCH_NS(S, "getgid_ns", "getgid", 500, 10000,
             syscall(SYS_getgid) >= 0,
             sink = syscall(SYS_getgid));

    BENCH_NS(S, "getegid_ns", "getegid", 500, 10000,
             syscall(SYS_getegid) >= 0,
             sink = syscall(SYS_getegid));

    BENCH_NS(S, "getpgrp_ns", "getpgrp", 500, 10000,
             syscall(SYS_getpgrp) >= 0,
             sink = syscall(SYS_getpgrp));

    BENCH_NS(S, "getpgid_ns", "getpgid", 500, 10000,
             syscall(SYS_getpgid, 0) >= 0,
             sink = syscall(SYS_getpgid, 0));

    BENCH_NS(S, "getsid_ns", "getsid", 500, 10000,
             syscall(SYS_getsid, 0) >= 0,
             sink = syscall(SYS_getsid, 0));

    uid_t ruid = 0, euid = 0, suid = 0;
    BENCH_NS(S, "getresuid_ns", "getresuid", 200, 5000,
             syscall(SYS_getresuid, &ruid, &euid, &suid) == 0,
             sink = syscall(SYS_getresuid, &ruid, &euid, &suid));

    gid_t rgid = 0, egid = 0, sgid = 0;
    BENCH_NS(S, "getresgid_ns", "getresgid", 200, 5000,
             syscall(SYS_getresgid, &rgid, &egid, &sgid) == 0,
             sink = syscall(SYS_getresgid, &rgid, &egid, &sgid));

    gid_t gbuf[16];
    BENCH_NS(S, "getgroups_ns", "getgroups", 200, 5000,
             syscall(SYS_getgroups, 16, gbuf) >= 0,
             sink = syscall(SYS_getgroups, 16, gbuf));

    unsigned cpu = 0, node = 0;
    BENCH_NS(S, "getcpu_ns", "getcpu", 200, 5000,
             syscall(SYS_getcpu, &cpu, &node, NULL) == 0,
             sink = syscall(SYS_getcpu, &cpu, &node, NULL));

    mode_t old_mask = umask(0022);
    umask(old_mask);
    BENCH_NS(S, "umask_ns", "umask", 200, 5000,
             1,
             sink = syscall(SYS_umask, old_mask));

    BENCH_NS(S, "getpriority_ns", "getpriority", 200, 5000,
             syscall(SYS_getpriority, PRIO_PROCESS, 0) >= 0,
             sink = syscall(SYS_getpriority, PRIO_PROCESS, 0));

    struct utsname uts;
    BENCH_NS(S, "uname_ns", "uname", 200, 5000,
             syscall(SYS_uname, &uts) == 0,
             sink = syscall(SYS_uname, &uts));

    struct sysinfo si;
    BENCH_NS(S, "sysinfo_ns", "sysinfo", 200, 5000,
             syscall(SYS_sysinfo, &si) == 0,
             sink = syscall(SYS_sysinfo, &si));

    struct rlimit rl;
    BENCH_NS(S, "getrlimit_ns", "getrlimit", 200, 5000,
             syscall(SYS_getrlimit, RLIMIT_NOFILE, &rl) == 0,
             sink = syscall(SYS_getrlimit, RLIMIT_NOFILE, &rl));

    BENCH_NS(S, "prlimit64_ns", "prlimit64", 200, 5000,
             syscall(SYS_prlimit64, 0, RLIMIT_NOFILE, NULL, &rl) == 0,
             sink = syscall(SYS_prlimit64, 0, RLIMIT_NOFILE, NULL, &rl));

    struct rusage ru;
    BENCH_NS(S, "getrusage_ns", "getrusage", 200, 5000,
             syscall(SYS_getrusage, RUSAGE_SELF, &ru) == 0,
             sink = syscall(SYS_getrusage, RUSAGE_SELF, &ru));

    struct tms tms_buf;
    BENCH_NS(S, "times_ns", "times", 200, 5000,
             syscall(SYS_times, &tms_buf) != -1,
             sink = syscall(SYS_times, &tms_buf));

    char comm[16];
    BENCH_NS(S, "prctl_get_name_ns", "prctl", 200, 5000,
             prctl(PR_GET_NAME, comm, 0, 0, 0) == 0,
             sink = prctl(PR_GET_NAME, comm, 0, 0, 0));

    BENCH_NS(S, "sched_yield_ns", "sched_yield", 200, 5000,
             syscall(SYS_sched_yield) == 0,
             sink = syscall(SYS_sched_yield));

    cpu_set_t cpuset;
    BENCH_NS(S, "sched_getaffinity_ns", "sched_getaffinity", 200, 5000,
             syscall(SYS_sched_getaffinity, 0, sizeof(cpuset), &cpuset) >= 0,
             sink = syscall(SYS_sched_getaffinity, 0, sizeof(cpuset), &cpuset));

    struct cap_header_compat ch = { 0x20080522U, 0 };
    struct cap_data_compat cd[2];
    BENCH_NS(S, "capget_ns", "capget", 200, 5000,
             syscall(SYS_capget, &ch, cd) == 0,
             sink = syscall(SYS_capget, &ch, cd));

    /* fork + _exit + wait4 latency (ns) */
    {
        const uint64_t iters = 60;
        uint64_t samples[3];
        int ok = 1;
        /* warmup */
        for (int w = 0; w < 5; w++) {
            pid_t c = fork();
            if (c < 0) { ok = 0; break; }
            if (c == 0) _exit(0);
            int st = 0;
            while (waitpid(c, &st, 0) < 0 && errno == EINTR) {}
        }
        if (!ok) {
            emit_skip(S, "fork_exit_wait4_ns", errno ? errno : ENOSYS);
        } else {
            for (int k = 0; k < 3; k++) {
                uint64_t t0 = now_ns();
                for (uint64_t i = 0; i < iters; i++) {
                    pid_t c = fork();
                    if (c < 0) { ok = 0; break; }
                    if (c == 0) _exit(0);
                    int st = 0;
                    while (waitpid(c, &st, 0) < 0 && errno == EINTR) {}
                }
                uint64_t el = now_ns() - t0;
                samples[k] = el / iters;
            }
            if (ok) {
                emit_metric(S, "fork_exit_wait4_ns", median3(samples[0], samples[1], samples[2]),
                            "ns", "lower", "fork,exit_group,wait4");
            } else {
                emit_skip(S, "fork_exit_wait4_ns", errno ? errno : EAGAIN);
            }
        }
    }

    /* pthread create + join (clone + futex + set_tid_address + exit) */
    {
        const uint64_t iters = 60;
        uint64_t samples[3];
        int ok = 1;
        pthread_t th;
        if (pthread_create(&th, NULL, noop_thread, NULL) == 0) {
            pthread_join(th, NULL);
        } else {
            ok = 0;
        }
        if (!ok) {
            emit_skip(S, "clone_thread_join_ns", errno ? errno : ENOSYS);
        } else {
            for (int k = 0; k < 3; k++) {
                uint64_t t0 = now_ns();
                for (uint64_t i = 0; i < iters; i++) {
                    if (pthread_create(&th, NULL, noop_thread, NULL) != 0) { ok = 0; break; }
                    pthread_join(th, NULL);
                }
                uint64_t el = now_ns() - t0;
                samples[k] = el / iters;
            }
            if (ok) {
                emit_metric(S, "clone_thread_join_ns", median3(samples[0], samples[1], samples[2]),
                            "ns", "lower", "clone,futex,exit");
            } else {
                emit_skip(S, "clone_thread_join_ns", errno ? errno : EAGAIN);
            }
        }
    }

    (void)sink;
}

/* ============================================================================
 * Suite 2: time (Clocks, Timers, Random)
 * ============================================================================ */

static void run_suite_time(void) {
    const char *S = "time";
    volatile long sink = 0;
    struct timespec ts;
    struct timeval tv;
    uint8_t rbuf32[32];
    uint8_t rbuf4k[4096];

    BENCH_NS(S, "clock_gettime_raw_ns", "clock_gettime", 500, 10000,
             syscall(SYS_clock_gettime, CLOCK_MONOTONIC, &ts) == 0,
             sink = syscall(SYS_clock_gettime, CLOCK_MONOTONIC, &ts));

    BENCH_NS(S, "clock_getres_ns", "clock_getres", 200, 5000,
             syscall(SYS_clock_getres, CLOCK_MONOTONIC, &ts) == 0,
             sink = syscall(SYS_clock_getres, CLOCK_MONOTONIC, &ts));

    BENCH_NS(S, "gettimeofday_raw_ns", "gettimeofday", 500, 10000,
             syscall(SYS_gettimeofday, &tv, NULL) == 0,
             sink = syscall(SYS_gettimeofday, &tv, NULL));

    BENCH_NS(S, "getrandom_32b_ns", "getrandom", 100, 2000,
             syscall(SYS_getrandom, rbuf32, sizeof(rbuf32), 0) == (long)sizeof(rbuf32),
             sink = syscall(SYS_getrandom, rbuf32, sizeof(rbuf32), 0));

    BENCH_NS(S, "getrandom_4k_ns", "getrandom", 20, 500,
             syscall(SYS_getrandom, rbuf4k, sizeof(rbuf4k), 0) == (long)sizeof(rbuf4k),
             sink = syscall(SYS_getrandom, rbuf4k, sizeof(rbuf4k), 0));

    struct timespec zero_ts = { 0, 0 };
    BENCH_NS(S, "nanosleep_0_ns", "nanosleep", 100, 2000,
             syscall(SYS_nanosleep, &zero_ts, NULL) == 0,
             sink = syscall(SYS_nanosleep, &zero_ts, NULL));

    BENCH_NS(S, "clock_nanosleep_0_ns", "clock_nanosleep", 100, 2000,
             syscall(SYS_clock_nanosleep, CLOCK_MONOTONIC, 0, &zero_ts, NULL) == 0,
             sink = syscall(SYS_clock_nanosleep, CLOCK_MONOTONIC, 0, &zero_ts, NULL));

    (void)sink;
}

/* ============================================================================
 * Suite 3: vfs_meta (Path Lookup, Metadata, FD Table, Directory Mutations)
 * ============================================================================ */

static void run_suite_vfs_meta(void) {
    const char *S = "vfs_meta";
    volatile long sink = 0;

    const char *dir = "/tmp/nb_vfs";
    const char *fpath = "/tmp/nb_vfs/probe.txt";
    const char *lpath = "/tmp/nb_vfs/probe.sym";
    const char *hpath = "/tmp/nb_vfs/probe.hard";
    const char *rpath1 = "/tmp/nb_vfs/ren1.txt";
    const char *rpath2 = "/tmp/nb_vfs/ren2.txt";
    const char *cpath = "/tmp/nb_vfs/tmp_create.txt";
    const char *subdir = "/tmp/nb_vfs/sub";

    mkdir(dir, 0755);
    int fd = open(fpath, O_CREAT | O_TRUNC | O_RDWR, 0644);
    if (fd < 0) {
        emit_skip(S, "vfs_meta_setup", errno);
        return;
    }
    const char msg[] = "nilix-bench-vfs-probe\n";
    (void)write_all(fd, (const uint8_t *)msg, sizeof(msg) - 1);
    unlink(lpath);
    int has_sym = (symlink(fpath, lpath) == 0);
    int dfd = open(dir, O_RDONLY | O_DIRECTORY);

    /* Canonical open + read + close ops/sec (matches perf_baseline) */
    {
        const uint64_t iters = 1500;
        char rbuf[32];
        uint64_t samples[3];
        for (int k = 0; k < 3; k++) {
            uint64_t t0 = now_ns();
            for (uint64_t i = 0; i < iters; i++) {
                int rfd = open(fpath, O_RDONLY);
                if (rfd < 0) break;
                ssize_t n = read(rfd, rbuf, sizeof(rbuf));
                close(rfd);
                if (n <= 0) break;
            }
            uint64_t el = now_ns() - t0;
            if (el == 0) el = 1;
            samples[k] = (iters * 1000000000ULL) / el;
        }
        emit_metric(S, "open_read_close_ops_sec", median3(samples[0], samples[1], samples[2]),
                    "ops/s", "higher", "open,read,close");
    }

    BENCH_NS(S, "openat_close_ns", "openat,close", 100, 1500,
             ({ int _f = openat(AT_FDCWD, fpath, O_RDONLY); if (_f >= 0) close(_f); _f >= 0; }),
             { int _f = openat(AT_FDCWD, fpath, O_RDONLY); if (_f >= 0) close(_f); });

    struct open_how_compat how = { .flags = O_RDONLY, .mode = 0, .resolve = 0 };
    BENCH_NS(S, "openat2_close_ns", "openat2,close", 100, 1500,
             ({ long _f = syscall(SYS_openat2, AT_FDCWD, fpath, &how, sizeof(how));
                if (_f >= 0) close((int)_f); _f >= 0; }),
             { long _f = syscall(SYS_openat2, AT_FDCWD, fpath, &how, sizeof(how));
               if (_f >= 0) close((int)_f); });

    struct stat st;
    BENCH_NS(S, "stat_ns", "stat", 200, 3000,
             stat(fpath, &st) == 0,
             sink = stat(fpath, &st));

    BENCH_NS(S, "fstat_ns", "fstat", 200, 5000,
             fstat(fd, &st) == 0,
             sink = fstat(fd, &st));

    BENCH_NS(S, "lstat_ns", "lstat", 200, 3000,
             has_sym && lstat(lpath, &st) == 0,
             sink = lstat(lpath, &st));

    BENCH_NS(S, "newfstatat_ns", "newfstatat", 200, 3000,
             fstatat(AT_FDCWD, fpath, &st, 0) == 0,
             sink = fstatat(AT_FDCWD, fpath, &st, 0));

    uint8_t statx_buf[256];
    BENCH_NS(S, "statx_ns", "statx", 200, 3000,
             syscall(SYS_statx, AT_FDCWD, fpath, 0, 0x7ffU, statx_buf) == 0,
             sink = syscall(SYS_statx, AT_FDCWD, fpath, 0, 0x7ffU, statx_buf));

    BENCH_NS(S, "access_ns", "access", 200, 3000,
             access(fpath, R_OK) == 0,
             sink = access(fpath, R_OK));

    BENCH_NS(S, "faccessat2_ns", "faccessat2", 200, 3000,
             syscall(SYS_faccessat2, AT_FDCWD, fpath, R_OK, 0) == 0,
             sink = syscall(SYS_faccessat2, AT_FDCWD, fpath, R_OK, 0));

    char cwdbuf[256];
    BENCH_NS(S, "getcwd_ns", "getcwd", 200, 3000,
             syscall(SYS_getcwd, cwdbuf, sizeof(cwdbuf)) > 0,
             sink = syscall(SYS_getcwd, cwdbuf, sizeof(cwdbuf)));

    struct statfs sfs;
    BENCH_NS(S, "statfs_ns", "statfs", 100, 2000,
             statfs(fpath, &sfs) == 0,
             sink = statfs(fpath, &sfs));

    BENCH_NS(S, "fstatfs_ns", "fstatfs", 100, 2000,
             fstatfs(fd, &sfs) == 0,
             sink = fstatfs(fd, &sfs));

    char rlbuf[128];
    BENCH_NS(S, "readlink_ns", "readlink", 100, 2000,
             has_sym && readlink(lpath, rlbuf, sizeof(rlbuf)) > 0,
             sink = readlink(lpath, rlbuf, sizeof(rlbuf)));

    uint8_t dentbuf[1024];
    BENCH_NS(S, "getdents64_ns", "getdents64,lseek", 100, 2000,
             dfd >= 0 && lseek(dfd, 0, SEEK_SET) == 0 &&
                 syscall(SYS_getdents64, dfd, dentbuf, sizeof(dentbuf)) > 0,
             { (void)lseek(dfd, 0, SEEK_SET);
               sink = syscall(SYS_getdents64, dfd, dentbuf, sizeof(dentbuf)); });

    BENCH_NS(S, "fcntl_getfl_ns", "fcntl", 200, 5000,
             fcntl(fd, F_GETFL) >= 0,
             sink = fcntl(fd, F_GETFL));

    BENCH_NS(S, "fcntl_getfd_ns", "fcntl", 200, 5000,
             fcntl(fd, F_GETFD) >= 0,
             sink = fcntl(fd, F_GETFD));

    BENCH_NS(S, "dup_close_ns", "dup,close", 100, 3000,
             ({ int _d = dup(fd); if (_d >= 0) close(_d); _d >= 0; }),
             { int _d = dup(fd); if (_d >= 0) close(_d); });

    BENCH_NS(S, "dup2_close_ns", "dup2,close", 100, 3000,
             ({ int _d = dup2(fd, 42); if (_d >= 0) close(_d); _d == 42; }),
             { int _d = dup2(fd, 42); if (_d >= 0) close(_d); });

    BENCH_NS(S, "dup3_close_ns", "dup3,close", 100, 3000,
             ({ int _d = dup3(fd, 43, O_CLOEXEC); if (_d >= 0) close(_d); _d == 43; }),
             { int _d = dup3(fd, 43, O_CLOEXEC); if (_d >= 0) close(_d); });

    unlink(cpath);
    BENCH_NS(S, "create_unlink_ns", "open,close,unlink", 50, 800,
             ({ int _f = open(cpath, O_CREAT | O_EXCL | O_WRONLY, 0644);
                if (_f >= 0) { close(_f); unlink(cpath); } _f >= 0; }),
             { int _f = open(cpath, O_CREAT | O_EXCL | O_WRONLY, 0644);
               if (_f >= 0) { close(_f); unlink(cpath); } });

    rmdir(subdir);
    BENCH_NS(S, "mkdir_rmdir_ns", "mkdir,rmdir", 50, 800,
             mkdir(subdir, 0755) == 0 && rmdir(subdir) == 0,
             { (void)mkdir(subdir, 0755); (void)rmdir(subdir); });

    int rfd = open(rpath1, O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (rfd >= 0) close(rfd);
    unlink(rpath2);
    BENCH_NS(S, "rename_pair_ns", "rename", 50, 800,
             rfd >= 0 && rename(rpath1, rpath2) == 0 && rename(rpath2, rpath1) == 0,
             { (void)rename(rpath1, rpath2); (void)rename(rpath2, rpath1); });

    unlink(hpath);
    BENCH_NS(S, "link_unlink_ns", "link,unlink", 50, 800,
             link(fpath, hpath) == 0 && unlink(hpath) == 0,
             { (void)link(fpath, hpath); (void)unlink(hpath); });

    BENCH_NS(S, "chmod_ns", "chmod", 50, 1500,
             chmod(fpath, 0644) == 0,
             sink = chmod(fpath, 0644));

    struct timespec ut[2] = { { 0, UTIME_NOW }, { 0, UTIME_NOW } };
    BENCH_NS(S, "utimensat_ns", "utimensat", 50, 1500,
             utimensat(AT_FDCWD, fpath, ut, 0) == 0,
             sink = utimensat(AT_FDCWD, fpath, ut, 0));

    if (dfd >= 0) close(dfd);
    close(fd);
    unlink(rpath1);
    unlink(rpath2);
    unlink(lpath);
    unlink(fpath);
    rmdir(dir);
    (void)sink;
}

/* ============================================================================
 * Suite 4: vfs_io (File Data Read/Write, Positioned, Vectored, Memfd)
 * ============================================================================ */

static void run_suite_vfs_io(void) {
    const char *S = "vfs_io";
    volatile long sink = 0;

    const char *fpath = "/tmp/nb_vfs_io.bin";
    int fd = open(fpath, O_CREAT | O_TRUNC | O_RDWR, 0644);
    if (fd < 0) {
        emit_skip(S, "vfs_io_setup", errno);
        return;
    }
    static uint8_t buf4k[4096];
    memset(buf4k, 0x5a, sizeof(buf4k));
    (void)write_all(fd, buf4k, sizeof(buf4k));

    BENCH_NS(S, "lseek_ns", "lseek", 200, 5000,
             lseek(fd, 0, SEEK_SET) == 0,
             sink = lseek(fd, 0, SEEK_SET));

    BENCH_NS(S, "pread64_4k_ns", "pread64", 100, 3000,
             pread(fd, buf4k, sizeof(buf4k), 0) == (ssize_t)sizeof(buf4k),
             sink = pread(fd, buf4k, sizeof(buf4k), 0));

    BENCH_NS(S, "pwrite64_4k_ns", "pwrite64", 100, 3000,
             pwrite(fd, buf4k, sizeof(buf4k), 0) == (ssize_t)sizeof(buf4k),
             sink = pwrite(fd, buf4k, sizeof(buf4k), 0));

    BENCH_NS(S, "read_4k_ramfs_ns", "lseek,read", 100, 3000,
             lseek(fd, 0, SEEK_SET) == 0 && read(fd, buf4k, sizeof(buf4k)) == (ssize_t)sizeof(buf4k),
             { (void)lseek(fd, 0, SEEK_SET); sink = read(fd, buf4k, sizeof(buf4k)); });

    BENCH_NS(S, "write_4k_ramfs_ns", "lseek,write", 100, 3000,
             lseek(fd, 0, SEEK_SET) == 0 && write(fd, buf4k, sizeof(buf4k)) == (ssize_t)sizeof(buf4k),
             { (void)lseek(fd, 0, SEEK_SET); sink = write(fd, buf4k, sizeof(buf4k)); });

    struct iovec iov[4];
    for (int i = 0; i < 4; i++) {
        iov[i].iov_base = buf4k + i * 1024;
        iov[i].iov_len = 1024;
    }
    BENCH_NS(S, "readv_4k_ns", "lseek,readv", 100, 2000,
             lseek(fd, 0, SEEK_SET) == 0 && readv(fd, iov, 4) == 4096,
             { (void)lseek(fd, 0, SEEK_SET); sink = readv(fd, iov, 4); });

    BENCH_NS(S, "writev_4k_ns", "lseek,writev", 100, 2000,
             lseek(fd, 0, SEEK_SET) == 0 && writev(fd, iov, 4) == 4096,
             { (void)lseek(fd, 0, SEEK_SET); sink = writev(fd, iov, 4); });

    BENCH_NS(S, "ftruncate_4k_ns", "ftruncate", 100, 2000,
             ftruncate(fd, 4096) == 0,
             sink = ftruncate(fd, 4096));

    BENCH_NS(S, "fsync_ramfs_ns", "fsync", 100, 2000,
             fsync(fd) == 0,
             sink = fsync(fd));

    BENCH_NS(S, "memfd_rw_close_ns", "memfd_create,write,pread64,close", 50, 800,
             ({ long _m = syscall(SYS_memfd_create, "nb", 0);
                if (_m >= 0) {
                    (void)write((int)_m, buf4k, 64);
                    (void)pread((int)_m, buf4k, 64, 0);
                    close((int)_m);
                } _m >= 0; }),
             { long _m = syscall(SYS_memfd_create, "nb", 0);
               if (_m >= 0) {
                   (void)write((int)_m, buf4k, 64);
                   (void)pread((int)_m, buf4k, 64, 0);
                   close((int)_m);
               } });

    close(fd);
    unlink(fpath);
    (void)sink;
}

/* ============================================================================
 * Suite 5: mm (Virtual Memory, Page Faults, Protection, Remap)
 * ============================================================================ */

static void run_suite_mm(void) {
    const char *S = "mm";
    volatile long sink = 0;

    BENCH_NS(S, "brk_noop_ns", "brk", 500, 10000,
             syscall(SYS_brk, 0) > 0,
             sink = syscall(SYS_brk, 0));

    BENCH_NS(S, "mmap_munmap_4k_ns", "mmap,munmap", 100, 2000,
             ({ void *_p = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
                                MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
                if (_p != MAP_FAILED) munmap(_p, 4096);
                _p != MAP_FAILED; }),
             { void *_p = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
               if (_p != MAP_FAILED) munmap(_p, 4096); });

    /* Canonical 4K mmap + touch + munmap ops/sec (matches perf_baseline) */
    {
        const uint64_t iters = 1000;
        uint64_t samples[3];
        int ok = 1;
        for (int k = 0; k < 3; k++) {
            uint64_t t0 = now_ns();
            for (uint64_t i = 0; i < iters; i++) {
                uint8_t *q = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
                                  MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
                if (q == MAP_FAILED) { ok = 0; break; }
                volatile uint8_t *vq = (volatile uint8_t *)q;
                vq[0] = (uint8_t)i;
                if (munmap(q, 4096) != 0) { ok = 0; break; }
            }
            uint64_t el = now_ns() - t0;
            if (el == 0) el = 1;
            samples[k] = (iters * 1000000000ULL) / el;
        }
        if (ok) {
            emit_metric(S, "mmap_touch_munmap_ops_sec", median3(samples[0], samples[1], samples[2]),
                        "ops/s", "higher", "mmap,munmap");
        } else {
            emit_skip(S, "mmap_touch_munmap_ops_sec", errno ? errno : ENOMEM);
        }
    }

    /* Canonical 16 MiB anonymous page fault latency (matches perf_baseline) */
    {
        const size_t pages = 4096;
        const size_t len = pages * 4096;
        uint64_t samples[3];
        int ok = 1;
        for (int k = 0; k < 3; k++) {
            uint8_t *p = mmap(NULL, len, PROT_READ | PROT_WRITE,
                              MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            if (p == MAP_FAILED) { ok = 0; break; }
            volatile uint8_t *vp = (volatile uint8_t *)p;
            uint64_t t0 = now_ns();
            for (size_t i = 0; i < pages; i++) {
                vp[i * 4096] = (uint8_t)(i & 0xff);
            }
            uint64_t el = now_ns() - t0;
            munmap(p, len);
            if (el == 0) el = 1;
            uint64_t ns = el / pages;
            samples[k] = ns ? ns : 1;
        }
        if (ok) {
            emit_metric(S, "page_fault_anon_4k_ns", median3(samples[0], samples[1], samples[2]),
                        "ns", "lower", "mmap,munmap");
        } else {
            emit_skip(S, "page_fault_anon_4k_ns", errno ? errno : ENOMEM);
        }
    }

    uint8_t *pg = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (pg != MAP_FAILED) {
        pg[0] = 1;
        BENCH_NS(S, "mprotect_toggle_4k_ns", "mprotect", 100, 2000,
                 mprotect(pg, 4096, PROT_READ) == 0 && mprotect(pg, 4096, PROT_READ | PROT_WRITE) == 0,
                 { (void)mprotect(pg, 4096, PROT_READ);
                   (void)mprotect(pg, 4096, PROT_READ | PROT_WRITE); });

        BENCH_NS(S, "madvise_dontneed_4k_ns", "madvise", 50, 1000,
                 madvise(pg, 4096, MADV_DONTNEED) == 0,
                 { pg[0] = 2; sink = madvise(pg, 4096, MADV_DONTNEED); });

        BENCH_NS(S, "mlock_munlock_4k_ns", "mlock,munlock", 50, 1000,
                 mlock(pg, 4096) == 0 && munlock(pg, 4096) == 0,
                 { (void)mlock(pg, 4096); (void)munlock(pg, 4096); });

        munmap(pg, 4096);
    }

    BENCH_NS(S, "mremap_4k_8k_ns", "mmap,mremap,munmap", 50, 800,
             ({ void *_p = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
                                MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
                void *_q = (_p != MAP_FAILED) ? mremap(_p, 4096, 8192, MREMAP_MAYMOVE) : MAP_FAILED;
                if (_q != MAP_FAILED) munmap(_q, 8192);
                else if (_p != MAP_FAILED) munmap(_p, 4096);
                _q != MAP_FAILED; }),
             { void *_p = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
               if (_p != MAP_FAILED) {
                   void *_q = mremap(_p, 4096, 8192, MREMAP_MAYMOVE);
                   if (_q != MAP_FAILED) munmap(_q, 8192);
                   else munmap(_p, 4096);
               } });

    (void)sink;
}

/* ============================================================================
 * Suite 6: ipc (Pipes, Futex, Epoll/Poll/Select, Eventfd/Timerfd/Signalfd)
 * ============================================================================ */

static void run_suite_ipc(void) {
    const char *S = "ipc";
    volatile long sink = 0;

    BENCH_NS(S, "pipe_create_close_ns", "pipe,close", 100, 2000,
             ({ int _p[2]; int _r = pipe(_p);
                if (_r == 0) { close(_p[0]); close(_p[1]); } _r == 0; }),
             { int _p[2]; if (pipe(_p) == 0) { close(_p[0]); close(_p[1]); } });

    BENCH_NS(S, "pipe2_create_close_ns", "pipe2,close", 100, 2000,
             ({ int _p[2]; int _r = pipe2(_p, O_CLOEXEC | O_NONBLOCK);
                if (_r == 0) { close(_p[0]); close(_p[1]); } _r == 0; }),
             { int _p[2]; if (pipe2(_p, O_CLOEXEC | O_NONBLOCK) == 0) { close(_p[0]); close(_p[1]); } });

    int p[2];
    if (pipe(p) == 0) {
        uint8_t b = 1;
        BENCH_NS(S, "pipe_1b_rtt_ns", "write,read", 100, 3000,
                 write(p[1], &b, 1) == 1 && read(p[0], &b, 1) == 1,
                 { (void)write(p[1], &b, 1); (void)read(p[0], &b, 1); });

        /* epoll_pipe_rtt_ns (canonical perf_baseline metric) */
        int ep = epoll_create1(EPOLL_CLOEXEC);
        if (ep >= 0) {
            struct epoll_event ev;
            memset(&ev, 0, sizeof(ev));
            ev.events = EPOLLIN;
            ev.data.fd = p[0];
            if (epoll_ctl(ep, EPOLL_CTL_ADD, p[0], &ev) == 0) {
                struct epoll_event out;
                BENCH_NS(S, "epoll_pipe_rtt_ns", "write,epoll_wait,read", 100, 2000,
                         write(p[1], &b, 1) == 1 &&
                             epoll_wait(ep, &out, 1, 1000) == 1 &&
                             read(p[0], &b, 1) == 1,
                         { (void)write(p[1], &b, 1);
                           (void)epoll_wait(ep, &out, 1, 1000);
                           (void)read(p[0], &b, 1); });
                epoll_ctl(ep, EPOLL_CTL_DEL, p[0], NULL);
            }
            BENCH_NS(S, "epoll_ctl_add_del_ns", "epoll_ctl", 100, 2000,
                     epoll_ctl(ep, EPOLL_CTL_ADD, p[0], &ev) == 0 &&
                         epoll_ctl(ep, EPOLL_CTL_DEL, p[0], NULL) == 0,
                     { (void)epoll_ctl(ep, EPOLL_CTL_ADD, p[0], &ev);
                       (void)epoll_ctl(ep, EPOLL_CTL_DEL, p[0], NULL); });
            close(ep);
        }

        /* poll / ppoll / select / pselect6 on ready pipe */
        (void)write(p[1], &b, 1);
        struct pollfd pfd = { .fd = p[0], .events = POLLIN, .revents = 0 };
        BENCH_NS(S, "poll_pipe_ready_ns", "poll", 100, 3000,
                 poll(&pfd, 1, 0) == 1,
                 sink = poll(&pfd, 1, 0));

        struct timespec zts = { 0, 0 };
        BENCH_NS(S, "ppoll_pipe_ready_ns", "ppoll", 100, 3000,
                 ppoll(&pfd, 1, &zts, NULL) == 1,
                 sink = ppoll(&pfd, 1, &zts, NULL));

        BENCH_NS(S, "select_pipe_ready_ns", "select", 100, 2000,
                 ({ fd_set rfds; FD_ZERO(&rfds); FD_SET(p[0], &rfds);
                    struct timeval ztv = { 0, 0 };
                    select(p[0] + 1, &rfds, NULL, NULL, &ztv) == 1; }),
                 { fd_set rfds; FD_ZERO(&rfds); FD_SET(p[0], &rfds);
                   struct timeval ztv = { 0, 0 };
                   sink = select(p[0] + 1, &rfds, NULL, NULL, &ztv); });

        BENCH_NS(S, "pselect6_pipe_ready_ns", "pselect6", 100, 2000,
                 ({ fd_set rfds; FD_ZERO(&rfds); FD_SET(p[0], &rfds);
                    struct timespec t = { 0, 0 };
                    pselect(p[0] + 1, &rfds, NULL, NULL, &t, NULL) == 1; }),
                 { fd_set rfds; FD_ZERO(&rfds); FD_SET(p[0], &rfds);
                   struct timespec t = { 0, 0 };
                   sink = pselect(p[0] + 1, &rfds, NULL, NULL, &t, NULL); });

        (void)read(p[0], &b, 1);
        close(p[0]);
        close(p[1]);
    }

    /* 2-process pipe context switch (canonical perf_baseline metric) */
    {
        const uint64_t rounds = 1500;
        int p1[2], p2[2];
        if (pipe(p1) == 0 && pipe(p2) == 0) {
            pid_t pid = fork();
            if (pid == 0) {
                close(p1[1]);
                close(p2[0]);
                uint8_t b = 0;
                for (uint64_t i = 0; i < rounds; i++) {
                    if (read_all(p1[0], &b, 1) != 0) _exit(2);
                    if (write_all(p2[1], &b, 1) != 0) _exit(3);
                }
                _exit(0);
            } else if (pid > 0) {
                close(p1[0]);
                close(p2[1]);
                uint8_t b = 0x5a;
                int ok = 1;
                for (int w = 0; w < 30; w++) {
                    if (write_all(p1[1], &b, 1) != 0 || read_all(p2[0], &b, 1) != 0) { ok = 0; break; }
                }
                uint64_t samples[3];
                const uint64_t seg = (rounds - 30) / 3;
                for (int k = 0; k < 3 && ok; k++) {
                    uint64_t t0 = now_ns();
                    for (uint64_t i = 0; i < seg; i++) {
                        if (write_all(p1[1], &b, 1) != 0 || read_all(p2[0], &b, 1) != 0) { ok = 0; break; }
                    }
                    uint64_t el = now_ns() - t0;
                    uint64_t ns = el / (seg * 2);
                    samples[k] = ns ? ns : 1;
                }
                close(p1[1]);
                close(p2[0]);
                int st = 0;
                while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
                if (ok && WIFEXITED(st) && WEXITSTATUS(st) == 0) {
                    emit_metric(S, "ctx_switch_pipe_ns", median3(samples[0], samples[1], samples[2]),
                                "ns", "lower", "write,read");
                } else {
                    emit_skip(S, "ctx_switch_pipe_ns", EIO);
                }
            }
        }
    }

    /* Pipe 4 KiB streaming throughput (Mbps) */
    {
        const size_t chunk = 4096;
        const size_t total = 8 * 1024 * 1024; /* 8 MiB */
        int pp[2];
        if (pipe(pp) == 0) {
            pid_t pid = fork();
            if (pid == 0) {
                close(pp[0]);
                static uint8_t tx[4096];
                memset(tx, 0x33, sizeof(tx));
                for (size_t off = 0; off < total; off += chunk) {
                    if (write_all(pp[1], tx, chunk) != 0) _exit(2);
                }
                close(pp[1]);
                _exit(0);
            } else if (pid > 0) {
                close(pp[1]);
                static uint8_t rx[4096];
                uint64_t t0 = now_ns();
                size_t got = 0;
                while (got < total) {
                    ssize_t n = read(pp[0], rx, chunk);
                    if (n <= 0) break;
                    got += (size_t)n;
                }
                uint64_t el = now_ns() - t0;
                close(pp[0]);
                int st = 0;
                while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
                if (got == total && el > 0) {
                    uint64_t mbps = (uint64_t)((double)total * 8.0 * 1000.0 / (double)el);
                    emit_metric(S, "pipe_4k_bw_mbps", mbps ? mbps : 1, "Mbps", "higher", "write,read");
                } else {
                    emit_skip(S, "pipe_4k_bw_mbps", EIO);
                }
            }
        }
    }

    uint32_t futex_word = 0;
    BENCH_NS(S, "futex_wake_empty_ns", "futex", 200, 5000,
             syscall(SYS_futex, &futex_word, FUTEX_WAKE_PRIVATE, 1, NULL, NULL, 0) == 0,
             sink = syscall(SYS_futex, &futex_word, FUTEX_WAKE_PRIVATE, 1, NULL, NULL, 0));

    BENCH_NS(S, "futex_wait_eagain_ns", "futex", 200, 5000,
             syscall(SYS_futex, &futex_word, FUTEX_WAIT_PRIVATE, 1, NULL, NULL, 0) == -1 && errno == EAGAIN,
             sink = syscall(SYS_futex, &futex_word, FUTEX_WAIT_PRIVATE, 1, NULL, NULL, 0));

    int efd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
    if (efd >= 0) {
        uint64_t v = 1;
        BENCH_NS(S, "eventfd2_rw_ns", "eventfd2,write,read", 100, 2000,
                 write(efd, &v, 8) == 8 && read(efd, &v, 8) == 8,
                 { v = 1; (void)write(efd, &v, 8); (void)read(efd, &v, 8); });
        close(efd);
    } else {
        emit_skip(S, "eventfd2_rw_ns", errno);
    }

    int tfd = timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC);
    if (tfd >= 0) {
        struct itimerspec its;
        memset(&its, 0, sizeof(its));
        its.it_value.tv_sec = 3600;
        struct itimerspec cur;
        BENCH_NS(S, "timerfd_set_get_ns", "timerfd_settime,timerfd_gettime", 100, 2000,
                 timerfd_settime(tfd, 0, &its, NULL) == 0 && timerfd_gettime(tfd, &cur) == 0,
                 { (void)timerfd_settime(tfd, 0, &its, NULL);
                   (void)timerfd_gettime(tfd, &cur); });
        close(tfd);
    } else {
        emit_skip(S, "timerfd_set_get_ns", errno);
    }

    /* signalfd4 read round-trip */
    {
        sigset_t mask, oldmask;
        sigemptyset(&mask);
        sigaddset(&mask, SIGUSR2);
        if (sigprocmask(SIG_BLOCK, &mask, &oldmask) == 0) {
            int sfd = signalfd(-1, &mask, SFD_NONBLOCK | SFD_CLOEXEC);
            if (sfd >= 0) {
                struct signalfd_siginfo ssi;
                pid_t self = getpid();
                BENCH_NS(S, "signalfd4_read_ns", "kill,signalfd4,read", 50, 1000,
                         kill(self, SIGUSR2) == 0 && read(sfd, &ssi, sizeof(ssi)) == (ssize_t)sizeof(ssi),
                         { (void)kill(self, SIGUSR2);
                           (void)read(sfd, &ssi, sizeof(ssi)); });
                close(sfd);
            } else {
                emit_skip(S, "signalfd4_read_ns", errno);
            }
            sigprocmask(SIG_SETMASK, &oldmask, NULL);
        }
    }

    BENCH_NS(S, "membarrier_query_ns", "membarrier", 200, 5000,
             syscall(SYS_membarrier, 0 /* MEMBARRIER_CMD_QUERY */, 0) >= 0,
             sink = syscall(SYS_membarrier, 0, 0));

    (void)sink;
}

/* ============================================================================
 * Suite 7: signal (Signal Mask, Action, Pending, Full Delivery + Sigreturn)
 * ============================================================================ */

static volatile sig_atomic_t g_sigusr1_count = 0;

static void sigusr1_handler(int sig) {
    (void)sig;
    g_sigusr1_count++;
}

static void run_suite_signal(void) {
    const char *S = "signal";
    volatile long sink = 0;
    sigset_t cur;

    BENCH_NS(S, "rt_sigprocmask_noop_ns", "rt_sigprocmask", 200, 5000,
             sigprocmask(SIG_BLOCK, NULL, &cur) == 0,
             sink = sigprocmask(SIG_BLOCK, NULL, &cur));

    struct sigaction sa;
    BENCH_NS(S, "rt_sigaction_query_ns", "rt_sigaction", 200, 5000,
             sigaction(SIGUSR1, NULL, &sa) == 0,
             sink = sigaction(SIGUSR1, NULL, &sa));

    BENCH_NS(S, "rt_sigpending_ns", "rt_sigpending", 200, 5000,
             sigpending(&cur) == 0,
             sink = sigpending(&cur));

    stack_t ss;
    BENCH_NS(S, "sigaltstack_query_ns", "sigaltstack", 200, 5000,
             sigaltstack(NULL, &ss) == 0,
             sink = sigaltstack(NULL, &ss));

    /* Full kill(self, SIGUSR1) -> handler -> rt_sigreturn RTT */
    struct sigaction new_sa, old_sa;
    memset(&new_sa, 0, sizeof(new_sa));
    new_sa.sa_handler = sigusr1_handler;
    sigemptyset(&new_sa.sa_mask);
    if (sigaction(SIGUSR1, &new_sa, &old_sa) == 0) {
        pid_t self = getpid();
        g_sigusr1_count = 0;
        BENCH_NS(S, "kill_sigusr1_rtt_ns", "kill,rt_sigreturn", 50, 1000,
                 kill(self, SIGUSR1) == 0 && g_sigusr1_count > 0,
                 (void)kill(self, SIGUSR1));
        sigaction(SIGUSR1, &old_sa, NULL);
    } else {
        emit_skip(S, "kill_sigusr1_rtt_ns", errno);
    }

    (void)sink;
}

/* ============================================================================
 * Suite 8: net (AF_UNIX Stream/Dgram, TCP/UDP Loopback, Socket Metadata)
 * ============================================================================ */

static void run_suite_net(void) {
    const char *S = "net";
    volatile long sink = 0;

    BENCH_NS(S, "socket_close_unix_ns", "socket,close", 100, 2000,
             ({ int _s = socket(AF_UNIX, SOCK_STREAM, 0);
                if (_s >= 0) close(_s); _s >= 0; }),
             { int _s = socket(AF_UNIX, SOCK_STREAM, 0); if (_s >= 0) close(_s); });

    BENCH_NS(S, "socket_close_inet_ns", "socket,close", 100, 2000,
             ({ int _s = socket(AF_INET, SOCK_STREAM, 0);
                if (_s >= 0) close(_s); _s >= 0; }),
             { int _s = socket(AF_INET, SOCK_STREAM, 0); if (_s >= 0) close(_s); });

    BENCH_NS(S, "socketpair_unix_close_ns", "socketpair,close", 100, 1500,
             ({ int _sv[2]; int _r = socketpair(AF_UNIX, SOCK_STREAM, 0, _sv);
                if (_r == 0) { close(_sv[0]); close(_sv[1]); } _r == 0; }),
             { int _sv[2]; if (socketpair(AF_UNIX, SOCK_STREAM, 0, _sv) == 0) {
                   close(_sv[0]); close(_sv[1]); } });

    /* AF_UNIX SOCK_STREAM 64 KiB throughput (canonical perf_baseline metric) */
    {
        int sv[2];
        if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == 0) {
            const size_t chunk = 65536;
            const size_t total = 32 * 1024 * 1024;
            pid_t pid = fork();
            if (pid == 0) {
                close(sv[0]);
                uint8_t *buf = malloc(chunk);
                if (!buf) _exit(2);
                memset(buf, 0xa5, chunk);
                for (size_t off = 0; off < total; off += chunk) {
                    if (write_all(sv[1], buf, chunk) != 0) _exit(3);
                }
                free(buf);
                close(sv[1]);
                _exit(0);
            } else if (pid > 0) {
                close(sv[1]);
                uint8_t *buf = malloc(chunk);
                uint64_t t0 = now_ns();
                size_t got = 0;
                while (buf && got < total) {
                    ssize_t n = read(sv[0], buf, chunk);
                    if (n <= 0) break;
                    got += (size_t)n;
                }
                uint64_t el = now_ns() - t0;
                free(buf);
                close(sv[0]);
                int st = 0;
                while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
                if (got == total && el > 0) {
                    uint64_t mbps = (uint64_t)((double)total * 8.0 * 1000.0 / (double)el);
                    emit_metric(S, "unix_stream_64k_mbps", mbps ? mbps : 1,
                                "Mbps", "higher", "socketpair,write,read");
                } else {
                    emit_skip(S, "unix_stream_64k_mbps", EIO);
                }
            }
        }
    }

    /* AF_UNIX SOCK_DGRAM 1 KiB RTT */
    {
        int sv[2];
        if (socketpair(AF_UNIX, SOCK_DGRAM, 0, sv) == 0) {
            static uint8_t dtx[1024], drx[1024];
            memset(dtx, 0x77, sizeof(dtx));
            BENCH_NS(S, "unix_dgram_1k_rtt_ns", "sendto,recvfrom", 100, 2000,
                     send(sv[1], dtx, sizeof(dtx), 0) == (ssize_t)sizeof(dtx) &&
                         recv(sv[0], drx, sizeof(drx), 0) == (ssize_t)sizeof(drx),
                     { (void)send(sv[1], dtx, sizeof(dtx), 0);
                       (void)recv(sv[0], drx, sizeof(drx), 0); });
            close(sv[0]);
            close(sv[1]);
        } else {
            emit_skip(S, "unix_dgram_1k_rtt_ns", errno);
        }
    }

    /* IPv4 TCP loopback 64 KiB throughput + getsockname/getpeername/sockopt */
    {
        int srv = socket(AF_INET, SOCK_STREAM, 0);
        if (srv >= 0) {
            int one = 1;
            setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
            struct sockaddr_in addr;
            memset(&addr, 0, sizeof(addr));
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            addr.sin_port = 0;
            socklen_t alen = sizeof(addr);
            if (bind(srv, (struct sockaddr *)&addr, sizeof(addr)) == 0 &&
                getsockname(srv, (struct sockaddr *)&addr, &alen) == 0 &&
                listen(srv, 4) == 0) {

                /* Quick sockopt & getsockname microbench on srv */
                int optval = 0;
                socklen_t optlen = sizeof(optval);
                BENCH_NS(S, "setsockopt_getsockopt_ns", "setsockopt,getsockopt", 100, 3000,
                         setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one)) == 0 &&
                             getsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &optval, &optlen) == 0,
                         { (void)setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
                           optlen = sizeof(optval);
                           (void)getsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &optval, &optlen); });

                struct sockaddr_in qaddr;
                socklen_t qlen = sizeof(qaddr);
                BENCH_NS(S, "getsockname_ns", "getsockname", 100, 3000,
                         getsockname(srv, (struct sockaddr *)&qaddr, &qlen) == 0,
                         { qlen = sizeof(qaddr);
                           sink = getsockname(srv, (struct sockaddr *)&qaddr, &qlen); });

                const size_t chunk = 65536;
                const size_t total = 16 * 1024 * 1024;
                pid_t pid = fork();
                if (pid == 0) {
                    close(srv);
                    int cli = socket(AF_INET, SOCK_STREAM, 0);
                    if (cli < 0) _exit(2);
                    setsockopt(cli, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
                    if (connect(cli, (struct sockaddr *)&addr, sizeof(addr)) != 0) _exit(3);
                    uint8_t *buf = malloc(chunk);
                    if (!buf) _exit(4);
                    memset(buf, 0x5c, chunk);
                    for (size_t off = 0; off < total; off += chunk) {
                        if (write_all(cli, buf, chunk) != 0) _exit(5);
                    }
                    free(buf);
                    close(cli);
                    _exit(0);
                } else if (pid > 0) {
                    int conn = accept(srv, NULL, NULL);
                    if (conn >= 0) {
                        uint8_t *buf = malloc(chunk);
                        uint64_t t0 = now_ns();
                        size_t got = 0;
                        while (buf && got < total) {
                            ssize_t n = read(conn, buf, chunk);
                            if (n <= 0) break;
                            got += (size_t)n;
                        }
                        uint64_t el = now_ns() - t0;
                        free(buf);
                        close(conn);
                        int st = 0;
                        while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
                        if (got == total && el > 0) {
                            uint64_t mbps = (uint64_t)((double)total * 8.0 * 1000.0 / (double)el);
                            emit_metric(S, "tcp_loopback_64k_mbps", mbps ? mbps : 1,
                                        "Mbps", "higher", "socket,bind,listen,accept,connect,write,read");
                        } else {
                            emit_skip(S, "tcp_loopback_64k_mbps", EIO);
                        }
                    } else {
                        int st = 0;
                        while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
                        emit_skip(S, "tcp_loopback_64k_mbps", errno);
                    }
                }
            }
            close(srv);
        }
    }

    /* IPv4 UDP loopback 1 KiB RTT */
    {
        int s1 = socket(AF_INET, SOCK_DGRAM, 0);
        int s2 = socket(AF_INET, SOCK_DGRAM, 0);
        if (s1 >= 0 && s2 >= 0) {
            struct sockaddr_in a1;
            memset(&a1, 0, sizeof(a1));
            a1.sin_family = AF_INET;
            a1.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            a1.sin_port = 0;
            socklen_t len = sizeof(a1);
            if (bind(s1, (struct sockaddr *)&a1, sizeof(a1)) == 0 &&
                getsockname(s1, (struct sockaddr *)&a1, &len) == 0) {
                static uint8_t utx[1024], urx[1024];
                memset(utx, 0x42, sizeof(utx));
                BENCH_NS(S, "udp_loopback_1k_rtt_ns", "sendto,recvfrom", 50, 1500,
                         sendto(s2, utx, sizeof(utx), 0, (struct sockaddr *)&a1, sizeof(a1)) == (ssize_t)sizeof(utx) &&
                             recvfrom(s1, urx, sizeof(urx), 0, NULL, NULL) == (ssize_t)sizeof(urx),
                         { (void)sendto(s2, utx, sizeof(utx), 0, (struct sockaddr *)&a1, sizeof(a1));
                           (void)recvfrom(s1, urx, sizeof(urx), 0, NULL, NULL); });
            } else {
                emit_skip(S, "udp_loopback_1k_rtt_ns", errno);
            }
        } else {
            emit_skip(S, "udp_loopback_1k_rtt_ns", errno);
        }
        if (s1 >= 0) close(s1);
        if (s2 >= 0) close(s2);
    }

    (void)sink;
}

/* ============================================================================
 * Suite 9: io_ext (Extended VFS I/O, Zero-Copy, Locking & Legacy Dir Ops)
 * ============================================================================ */

struct file_handle_compat {
    uint32_t handle_bytes;
    int32_t handle_type;
    uint8_t f_handle[64];
};

static void run_suite_io_ext(void) {
    const char *S = "io_ext";
    volatile long sink = 0;

    static uint8_t buf_a[4096];
    static uint8_t buf_b[4096];
    memset(buf_a, 0x5a, sizeof(buf_a));

    const char *p_src = "/tmp/nilix_bench_ioext_src";
    const char *p_dst = "/tmp/nilix_bench_ioext_dst";
    const char *p_creat = "/tmp/nilix_bench_ioext_creat";

    int fd_src = open(p_src, O_CREAT | O_RDWR | O_TRUNC, 0600);
    int fd_dst = open(p_dst, O_CREAT | O_RDWR | O_TRUNC, 0600);
    if (fd_src >= 0 && fd_dst >= 0) {
        (void)pwrite(fd_src, buf_a, sizeof(buf_a), 0);
        (void)pwrite(fd_dst, buf_a, sizeof(buf_a), 0);

        struct iovec iov_r[2] = {
            { buf_b, 2048 },
            { buf_b + 2048, 2048 },
        };
        struct iovec iov_w[2] = {
            { buf_a, 2048 },
            { buf_a + 2048, 2048 },
        };

        BENCH_NS(S, "preadv_4k_ns", "preadv", 200, 5000,
                 syscall(SYS_preadv, fd_src, iov_r, 2, 0L, 0L) == 4096,
                 sink = syscall(SYS_preadv, fd_src, iov_r, 2, 0L, 0L));

        BENCH_NS(S, "pwritev_4k_ns", "pwritev", 200, 5000,
                 syscall(SYS_pwritev, fd_src, iov_w, 2, 0L, 0L) == 4096,
                 sink = syscall(SYS_pwritev, fd_src, iov_w, 2, 0L, 0L));

        BENCH_NS(S, "preadv2_4k_ns", "preadv2", 200, 5000,
                 syscall(SYS_preadv2, fd_src, iov_r, 2, 0L, 0L, 0) == 4096,
                 sink = syscall(SYS_preadv2, fd_src, iov_r, 2, 0L, 0L, 0));

        BENCH_NS(S, "pwritev2_4k_ns", "pwritev2", 200, 5000,
                 syscall(SYS_pwritev2, fd_src, iov_w, 2, 0L, 0L, 0) == 4096,
                 sink = syscall(SYS_pwritev2, fd_src, iov_w, 2, 0L, 0L, 0));

        {
            off_t off = 0;
            BENCH_NS(S, "sendfile_4k_ns", "sendfile", 200, 4000,
                     ({ off = 0; lseek(fd_dst, 0, SEEK_SET); sendfile(fd_dst, fd_src, &off, 4096) == 4096; }),
                     { off = 0; (void)lseek(fd_dst, 0, SEEK_SET); sink = sendfile(fd_dst, fd_src, &off, 4096); });
        }

        {
            int64_t off_in = 0, off_out = 0;
            BENCH_NS(S, "copy_file_range_4k_ns", "copy_file_range", 200, 4000,
                     ({ off_in = 0; off_out = 0; syscall(SYS_copy_file_range, fd_src, &off_in, fd_dst, &off_out, 4096UL, 0U) == 4096; }),
                     { off_in = 0; off_out = 0; sink = syscall(SYS_copy_file_range, fd_src, &off_in, fd_dst, &off_out, 4096UL, 0U); });
        }

        {
            int p1[2] = {-1, -1};
            int p2[2] = {-1, -1};
            if (pipe(p1) == 0 && pipe(p2) == 0) {
                int64_t off_in = 0;
                BENCH_NS(S, "splice_4k_ns", "splice", 100, 3000,
                         ({ off_in = 0;
                            long r1 = syscall(SYS_splice, fd_src, &off_in, p1[1], NULL, 4096UL, 0U);
                            long r2 = (r1 == 4096) ? read(p1[0], buf_b, 4096) : -1;
                            r1 == 4096 && r2 == 4096; }),
                         { off_in = 0;
                           sink = syscall(SYS_splice, fd_src, &off_in, p1[1], NULL, 4096UL, 0U);
                           sink += read(p1[0], buf_b, 4096); });

                BENCH_NS(S, "tee_4k_ns", "tee", 100, 3000,
                         ({ long w = write(p1[1], buf_a, 4096);
                            long t = (w == 4096) ? syscall(SYS_tee, p1[0], p2[1], 4096UL, 0U) : -1;
                            long r1 = (t == 4096) ? read(p1[0], buf_b, 4096) : -1;
                            long r2 = (r1 == 4096) ? read(p2[0], buf_b, 4096) : -1;
                            t == 4096 && r2 == 4096; }),
                         { (void)write(p1[1], buf_a, 4096);
                           sink = syscall(SYS_tee, p1[0], p2[1], 4096UL, 0U);
                           (void)read(p1[0], buf_b, 4096);
                           (void)read(p2[0], buf_b, 4096); });

                struct iovec viov = { buf_a, 4096 };
                BENCH_NS(S, "vmsplice_4k_ns", "vmsplice", 100, 3000,
                         ({ long v = syscall(SYS_vmsplice, p1[1], &viov, 1UL, 0U);
                            long r = (v == 4096) ? read(p1[0], buf_b, 4096) : -1;
                            v == 4096 && r == 4096; }),
                         { sink = syscall(SYS_vmsplice, p1[1], &viov, 1UL, 0U);
                           sink += read(p1[0], buf_b, 4096); });
            }
            if (p1[0] >= 0) close(p1[0]);
            if (p1[1] >= 0) close(p1[1]);
            if (p2[0] >= 0) close(p2[0]);
            if (p2[1] >= 0) close(p2[1]);
        }

        BENCH_NS(S, "flock_cycle_ns", "flock", 200, 5000,
                 flock(fd_src, LOCK_EX) == 0 && flock(fd_src, LOCK_UN) == 0,
                 { sink = flock(fd_src, LOCK_EX); sink += flock(fd_src, LOCK_UN); });

        BENCH_NS(S, "fallocate_4k_ns", "fallocate", 200, 5000,
                 syscall(SYS_fallocate, fd_src, 0, 0L, 4096L) == 0,
                 sink = syscall(SYS_fallocate, fd_src, 0, 0L, 4096L));

        BENCH_NS(S, "close_range_ns", "dup2,close_range", 200, 4000,
                 dup2(fd_src, 60) == 60 && syscall(SYS_close_range, 60U, 63U, 0U) == 0,
                 { (void)dup2(fd_src, 60); sink = syscall(SYS_close_range, 60U, 63U, 0U); });

        BENCH_NS(S, "creat_unlink_ns", "creat,close,unlink", 50, 1500,
                 ({ int f = (int)syscall(SYS_creat, p_creat, 0600);
                    if (f >= 0) { close(f); unlink(p_creat); }
                    f >= 0; }),
                 { int f = (int)syscall(SYS_creat, p_creat, 0600);
                   if (f >= 0) close(f);
                   (void)unlink(p_creat); });

        {
            struct utimbuf ut = { 1700000000, 1700000000 };
            BENCH_NS(S, "utime_ns", "utime", 200, 4000,
                     syscall(SYS_utime, p_src, &ut) == 0,
                     sink = syscall(SYS_utime, p_src, &ut));

            struct timeval tv[2] = { { 1700000000, 0 }, { 1700000000, 0 } };
            BENCH_NS(S, "utimes_ns", "utimes", 200, 4000,
                     syscall(SYS_utimes, p_src, tv) == 0,
                     sink = syscall(SYS_utimes, p_src, tv));

            BENCH_NS(S, "futimesat_ns", "futimesat", 200, 4000,
                     syscall(SYS_futimesat, AT_FDCWD, p_src, tv) == 0,
                     sink = syscall(SYS_futimesat, AT_FDCWD, p_src, tv));
        }

        BENCH_NS(S, "fadvise64_ns", "fadvise64", 200, 8000,
                 syscall(SYS_fadvise64, fd_src, 0L, 4096L, 0) == 0,
                 sink = syscall(SYS_fadvise64, fd_src, 0L, 4096L, 0));

        BENCH_NS(S, "readahead_ns", "readahead", 200, 8000,
                 syscall(SYS_readahead, fd_src, 0L, 4096UL) == 0,
                 sink = syscall(SYS_readahead, fd_src, 0L, 4096UL));

        BENCH_NS(S, "syncfs_ns", "syncfs", 100, 3000,
                 syscall(SYS_syncfs, fd_src) == 0,
                 sink = syscall(SYS_syncfs, fd_src));
    }
    if (fd_src >= 0) close(fd_src);
    if (fd_dst >= 0) close(fd_dst);
    unlink(p_src);
    unlink(p_dst);
    unlink(p_creat);

    {
        /* Isolate getdents in a dedicated directory with a fixed entry count
         * (matching getdents64_ns in vfs_meta) so Host /tmp clutter does not
         * skew directory scan work. */
        const char *gdir = "/tmp/nb_getdents";
        char fpath[64];
        (void)mkdir(gdir, 0755);
        for (int i = 0; i < 8; i++) {
            snprintf(fpath, sizeof(fpath), "%s/f%d", gdir, i);
            int tfd = open(fpath, O_CREAT | O_WRONLY | O_TRUNC, 0600);
            if (tfd >= 0) close(tfd);
        }
        int dfd = open(gdir, O_RDONLY | O_DIRECTORY);
        if (dfd >= 0) {
            static uint8_t dbuf[4096];
            BENCH_NS(S, "getdents_ns", "getdents,lseek", 200, 4000,
                     lseek(dfd, 0, SEEK_SET) == 0 && syscall(SYS_getdents, dfd, dbuf, sizeof(dbuf)) > 0,
                     { (void)lseek(dfd, 0, SEEK_SET);
                       sink = syscall(SYS_getdents, dfd, dbuf, sizeof(dbuf)); });
            close(dfd);
        }
        for (int i = 0; i < 8; i++) {
            snprintf(fpath, sizeof(fpath), "%s/f%d", gdir, i);
            unlink(fpath);
        }
        rmdir(gdir);
    }

    (void)sink;
}

/* ============================================================================
 * Suite 10: sched_ext (Scheduling, Pidfd, Batch Net, VM Cross-IO & Queries)
 * ============================================================================ */

struct sched_attr_compat {
    uint32_t size;
    uint32_t sched_policy;
    uint64_t sched_flags;
    int32_t sched_nice;
    uint32_t sched_priority;
    uint64_t sched_runtime;
    uint64_t sched_deadline;
    uint64_t sched_period;
    uint32_t sched_util_min;
    uint32_t sched_util_max;
};

static __attribute__((noinline)) int vfork_exit_wait4_once(void) {
    pid_t c = vfork();
    if (c == 0) _exit(0);
    int st = 0;
    if (c > 0) {
        while (wait4(c, &st, 0, NULL) < 0 && errno == EINTR) {}
        return 1;
    }
    return 0;
}

static void run_suite_sched_ext(void) {
    const char *S = "sched_ext";
    volatile long sink = 0;
    pid_t self_pid = getpid();

    /* epoll_pwait2 on ready pipe */
    {
        int pfd[2] = {-1, -1};
        int ep = epoll_create1(EPOLL_CLOEXEC);
        if (pipe(pfd) == 0 && ep >= 0) {
            uint8_t b = 1;
            (void)write(pfd[1], &b, 1);
            struct epoll_event ev;
            memset(&ev, 0, sizeof(ev));
            ev.events = EPOLLIN;
            ev.data.fd = pfd[0];
            (void)epoll_ctl(ep, EPOLL_CTL_ADD, pfd[0], &ev);
            struct timespec zero_ts = { 0, 0 };
            struct epoll_event out;
            BENCH_NS(S, "epoll_pwait2_ready_ns", "epoll_pwait2", 200, 6000,
                     syscall(SYS_epoll_pwait2, ep, &out, 1, &zero_ts, NULL, 8UL) == 1,
                     sink = syscall(SYS_epoll_pwait2, ep, &out, 1, &zero_ts, NULL, 8UL));
        }
        if (ep >= 0) close(ep);
        if (pfd[0] >= 0) close(pfd[0]);
        if (pfd[1] >= 0) close(pfd[1]);
    }

    {
        struct sched_param sp;
        memset(&sp, 0, sizeof(sp));
        BENCH_NS(S, "sched_getscheduler_ns", "sched_getscheduler", 300, 8000,
                 syscall(SYS_sched_getscheduler, 0) >= 0,
                 sink = syscall(SYS_sched_getscheduler, 0));

        BENCH_NS(S, "sched_setscheduler_ns", "sched_setscheduler", 300, 6000,
                 syscall(SYS_sched_setscheduler, 0, SCHED_OTHER, &sp) == 0,
                 sink = syscall(SYS_sched_setscheduler, 0, SCHED_OTHER, &sp));

        BENCH_NS(S, "sched_getparam_ns", "sched_getparam", 300, 8000,
                 syscall(SYS_sched_getparam, 0, &sp) == 0,
                 sink = syscall(SYS_sched_getparam, 0, &sp));

        BENCH_NS(S, "sched_setparam_ns", "sched_setparam", 300, 6000,
                 syscall(SYS_sched_setparam, 0, &sp) == 0,
                 sink = syscall(SYS_sched_setparam, 0, &sp));

        BENCH_NS(S, "sched_get_priority_max_ns", "sched_get_priority_max", 300, 10000,
                 syscall(SYS_sched_get_priority_max, SCHED_FIFO) > 0,
                 sink = syscall(SYS_sched_get_priority_max, SCHED_FIFO));

        BENCH_NS(S, "sched_get_priority_min_ns", "sched_get_priority_min", 300, 10000,
                 syscall(SYS_sched_get_priority_min, SCHED_FIFO) >= 0,
                 sink = syscall(SYS_sched_get_priority_min, SCHED_FIFO));

        struct timespec rr_ts;
        BENCH_NS(S, "sched_rr_get_interval_ns", "sched_rr_get_interval", 300, 8000,
                 syscall(SYS_sched_rr_get_interval, 0, &rr_ts) == 0,
                 sink = syscall(SYS_sched_rr_get_interval, 0, &rr_ts));

        struct sched_attr_compat attr;
        memset(&attr, 0, sizeof(attr));
        BENCH_NS(S, "sched_getattr_ns", "sched_getattr", 300, 8000,
                 syscall(SYS_sched_getattr, 0, &attr, (unsigned int)sizeof(attr), 0U) == 0,
                 sink = syscall(SYS_sched_getattr, 0, &attr, (unsigned int)sizeof(attr), 0U));

        if (syscall(SYS_sched_getattr, 0, &attr, (unsigned int)sizeof(attr), 0U) == 0) {
            BENCH_NS(S, "sched_setattr_ns", "sched_setattr", 300, 6000,
                     syscall(SYS_sched_setattr, 0, &attr, 0U) == 0,
                     sink = syscall(SYS_sched_setattr, 0, &attr, 0U));
        } else {
            emit_skip(S, "sched_setattr_ns", errno);
        }
    }

    /* pidfd_open / pidfd_send_signal / pidfd_getfd */
    {
        BENCH_NS(S, "pidfd_open_close_ns", "pidfd_open,close", 200, 4000,
                 ({ int f = (int)syscall(SYS_pidfd_open, self_pid, 0U);
                    if (f >= 0) close(f);
                    f >= 0; }),
                 { int f = (int)syscall(SYS_pidfd_open, self_pid, 0U);
                   if (f >= 0) close(f); });

        int pfd = (int)syscall(SYS_pidfd_open, self_pid, 0U);
        int tgt = open("/dev/null", O_RDONLY);
        if (pfd >= 0) {
            BENCH_NS(S, "pidfd_send_signal_0_ns", "pidfd_send_signal", 300, 6000,
                     syscall(SYS_pidfd_send_signal, pfd, 0, NULL, 0U) == 0,
                     sink = syscall(SYS_pidfd_send_signal, pfd, 0, NULL, 0U));

            if (tgt >= 0) {
                BENCH_NS(S, "pidfd_getfd_close_ns", "pidfd_getfd,close", 200, 4000,
                         ({ int df = (int)syscall(SYS_pidfd_getfd, pfd, tgt, 0U);
                            if (df >= 0) close(df);
                            df >= 0; }),
                         { int df = (int)syscall(SYS_pidfd_getfd, pfd, tgt, 0U);
                           if (df >= 0) close(df); });
            }
            close(pfd);
        }
        if (tgt >= 0) close(tgt);
    }

    /* sendmmsg + recvmmsg batch (4 x 256B = 1 KiB over AF_UNIX DGRAM) */
    {
        int sv[2] = {-1, -1};
        if (socketpair(AF_UNIX, SOCK_DGRAM, 0, sv) == 0) {
            static uint8_t txbuf[4][256];
            static uint8_t rxbuf[4][256];
            memset(txbuf, 0x33, sizeof(txbuf));
            struct iovec txiov[4], rxiov[4];
            struct mmsghdr txm[4], rxm[4];
            memset(txm, 0, sizeof(txm));
            memset(rxm, 0, sizeof(rxm));
            for (int i = 0; i < 4; i++) {
                txiov[i].iov_base = txbuf[i];
                txiov[i].iov_len = 256;
                txm[i].msg_hdr.msg_iov = &txiov[i];
                txm[i].msg_hdr.msg_iovlen = 1;
                rxiov[i].iov_base = rxbuf[i];
                rxiov[i].iov_len = 256;
                rxm[i].msg_hdr.msg_iov = &rxiov[i];
                rxm[i].msg_hdr.msg_iovlen = 1;
            }
            BENCH_NS(S, "sendmmsg_recvmmsg_1k_ns", "sendmmsg,recvmmsg", 100, 2000,
                     syscall(SYS_sendmmsg, sv[0], txm, 4U, 0U) == 4 &&
                         syscall(SYS_recvmmsg, sv[1], rxm, 4U, MSG_DONTWAIT, NULL) == 4,
                     { sink = syscall(SYS_sendmmsg, sv[0], txm, 4U, 0U);
                       sink += syscall(SYS_recvmmsg, sv[1], rxm, 4U, MSG_DONTWAIT, NULL); });
            close(sv[0]);
            close(sv[1]);
        }
    }

    BENCH_NS(S, "time_raw_ns", "time", 300, 10000,
             syscall(SYS_time, NULL) >= 0,
             sink = syscall(SYS_time, NULL));

    /* mincore, mlock2, process_vm_readv/writev */
    {
        void *pg = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        void *pg2 = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (pg != MAP_FAILED && pg2 != MAP_FAILED) {
            memset(pg, 0x11, 4096);
            memset(pg2, 0x22, 4096);
            unsigned char vec = 0;
            BENCH_NS(S, "mincore_4k_ns", "mincore", 200, 6000,
                     syscall(SYS_mincore, pg, 4096UL, &vec) == 0,
                     sink = syscall(SYS_mincore, pg, 4096UL, &vec));

            BENCH_NS(S, "mlock2_munlock_4k_ns", "mlock2,munlock", 100, 3000,
                     syscall(SYS_mlock2, pg, 4096UL, 0U) == 0 && munlock(pg, 4096) == 0,
                     { (void)syscall(SYS_mlock2, pg, 4096UL, 0U); (void)munlock(pg, 4096); });

            struct iovec liov = { pg2, 4096 };
            struct iovec riov = { pg, 4096 };
            BENCH_NS(S, "process_vm_readv_4k_ns", "process_vm_readv", 200, 4000,
                     syscall(SYS_process_vm_readv, self_pid, &liov, 1UL, &riov, 1UL, 0UL) == 4096,
                     sink = syscall(SYS_process_vm_readv, self_pid, &liov, 1UL, &riov, 1UL, 0UL));

            BENCH_NS(S, "process_vm_writev_4k_ns", "process_vm_writev", 200, 4000,
                     syscall(SYS_process_vm_writev, self_pid, &liov, 1UL, &riov, 1UL, 0UL) == 4096,
                     sink = syscall(SYS_process_vm_writev, self_pid, &liov, 1UL, &riov, 1UL, 0UL));
        }
        if (pg != MAP_FAILED) munmap(pg, 4096);
        if (pg2 != MAP_FAILED) munmap(pg2, 4096);
    }

    /* vfork + _exit + wait4 */
    {
        BENCH_NS(S, "vfork_exit_wait4_ns", "vfork,exit_group,wait4", 5, 100,
                 vfork_exit_wait4_once(),
                 sink = vfork_exit_wait4_once());
    }

    /* ioprio_get / ioprio_set, kcmp, personality, adjtimex, clock_adjtime, sysfs */
    {
        long cur_prio = syscall(SYS_ioprio_get, 1, 0);
        BENCH_NS(S, "ioprio_get_ns", "ioprio_get", 300, 8000,
                 syscall(SYS_ioprio_get, 1, 0) >= 0,
                 sink = syscall(SYS_ioprio_get, 1, 0));

        BENCH_NS(S, "ioprio_set_ns", "ioprio_set", 300, 6000,
                 cur_prio >= 0 && syscall(SYS_ioprio_set, 1, 0, (int)cur_prio) == 0,
                 sink = syscall(SYS_ioprio_set, 1, 0, (int)cur_prio));

        BENCH_NS(S, "kcmp_vm_ns", "kcmp", 300, 6000,
                 syscall(SYS_kcmp, self_pid, self_pid, 1, 0UL, 0UL) == 0,
                 sink = syscall(SYS_kcmp, self_pid, self_pid, 1, 0UL, 0UL));

        BENCH_NS(S, "personality_query_ns", "personality", 300, 10000,
                 syscall(SYS_personality, 0xffffffffUL) >= 0,
                 sink = syscall(SYS_personality, 0xffffffffUL));

        struct timex tx;
        memset(&tx, 0, sizeof(tx));
        BENCH_NS(S, "adjtimex_query_ns", "adjtimex", 200, 6000,
                 ({ tx.modes = 0; syscall(SYS_adjtimex, &tx) >= 0; }),
                 { tx.modes = 0; sink = syscall(SYS_adjtimex, &tx); });

        BENCH_NS(S, "clock_adjtime_query_ns", "clock_adjtime", 200, 6000,
                 ({ tx.modes = 0; syscall(SYS_clock_adjtime, CLOCK_REALTIME, &tx) >= 0; }),
                 { tx.modes = 0; sink = syscall(SYS_clock_adjtime, CLOCK_REALTIME, &tx); });

        BENCH_NS(S, "sysfs_count_ns", "sysfs", 300, 8000,
                 syscall(SYS_sysfs, 3, 0UL, 0UL) > 0,
                 sink = syscall(SYS_sysfs, 3, 0UL, 0UL));
    }

    (void)sink;
}

/* ============================================================================
 * Suite 11: xattr_notify (Extended Attributes xattr/xattrat & Inotify)
 * ============================================================================ */

struct xattr_args_compat {
    uint64_t value;
    uint32_t size;
    uint32_t flags;
};

static void run_suite_xattr_notify(void) {
    const char *S = "xattr_notify";
    volatile long sink = 0;

    const char *path = "/tmp/nilix_bench_xattr_file";
    int fd = open(path, O_CREAT | O_RDWR | O_TRUNC, 0600);
    if (fd >= 0) {
        static const char xval[16] = "nilix_xattr_val";
        static char xbuf[256];

        BENCH_NS(S, "setxattr_ns", "setxattr", 200, 4000,
                 syscall(SYS_setxattr, path, "user.bench", xval, 16UL, 0) == 0,
                 sink = syscall(SYS_setxattr, path, "user.bench", xval, 16UL, 0));

        BENCH_NS(S, "lsetxattr_ns", "lsetxattr", 200, 4000,
                 syscall(SYS_lsetxattr, path, "user.bench", xval, 16UL, 0) == 0,
                 sink = syscall(SYS_lsetxattr, path, "user.bench", xval, 16UL, 0));

        BENCH_NS(S, "fsetxattr_ns", "fsetxattr", 200, 5000,
                 syscall(SYS_fsetxattr, fd, "user.bench", xval, 16UL, 0) == 0,
                 sink = syscall(SYS_fsetxattr, fd, "user.bench", xval, 16UL, 0));

        BENCH_NS(S, "getxattr_ns", "getxattr", 200, 4000,
                 syscall(SYS_getxattr, path, "user.bench", xbuf, sizeof(xbuf)) == 16,
                 sink = syscall(SYS_getxattr, path, "user.bench", xbuf, sizeof(xbuf)));

        BENCH_NS(S, "lgetxattr_ns", "lgetxattr", 200, 4000,
                 syscall(SYS_lgetxattr, path, "user.bench", xbuf, sizeof(xbuf)) == 16,
                 sink = syscall(SYS_lgetxattr, path, "user.bench", xbuf, sizeof(xbuf)));

        BENCH_NS(S, "fgetxattr_ns", "fgetxattr", 200, 5000,
                 syscall(SYS_fgetxattr, fd, "user.bench", xbuf, sizeof(xbuf)) == 16,
                 sink = syscall(SYS_fgetxattr, fd, "user.bench", xbuf, sizeof(xbuf)));

        BENCH_NS(S, "listxattr_ns", "listxattr", 200, 4000,
                 syscall(SYS_listxattr, path, xbuf, sizeof(xbuf)) > 0,
                 sink = syscall(SYS_listxattr, path, xbuf, sizeof(xbuf)));

        BENCH_NS(S, "llistxattr_ns", "llistxattr", 200, 4000,
                 syscall(SYS_llistxattr, path, xbuf, sizeof(xbuf)) > 0,
                 sink = syscall(SYS_llistxattr, path, xbuf, sizeof(xbuf)));

        BENCH_NS(S, "flistxattr_ns", "flistxattr", 200, 5000,
                 syscall(SYS_flistxattr, fd, xbuf, sizeof(xbuf)) > 0,
                 sink = syscall(SYS_flistxattr, fd, xbuf, sizeof(xbuf)));

        BENCH_NS(S, "set_removexattr_ns", "setxattr,removexattr", 100, 2500,
                 syscall(SYS_setxattr, path, "user.tmp", xval, 16UL, 0) == 0 &&
                     syscall(SYS_removexattr, path, "user.tmp") == 0,
                 { (void)syscall(SYS_setxattr, path, "user.tmp", xval, 16UL, 0);
                   sink = syscall(SYS_removexattr, path, "user.tmp"); });

        BENCH_NS(S, "lset_lremovexattr_ns", "lsetxattr,lremovexattr", 100, 2500,
                 syscall(SYS_lsetxattr, path, "user.tmp", xval, 16UL, 0) == 0 &&
                     syscall(SYS_lremovexattr, path, "user.tmp") == 0,
                 { (void)syscall(SYS_lsetxattr, path, "user.tmp", xval, 16UL, 0);
                   sink = syscall(SYS_lremovexattr, path, "user.tmp"); });

        BENCH_NS(S, "fset_fremovexattr_ns", "fsetxattr,fremovexattr", 100, 3000,
                 syscall(SYS_fsetxattr, fd, "user.tmp", xval, 16UL, 0) == 0 &&
                     syscall(SYS_fremovexattr, fd, "user.tmp") == 0,
                 { (void)syscall(SYS_fsetxattr, fd, "user.tmp", xval, 16UL, 0);
                   sink = syscall(SYS_fremovexattr, fd, "user.tmp"); });

        /* Linux 6.13+ *xattrat family */
        {
            struct xattr_args_compat set_args = { (uint64_t)(uintptr_t)xval, 16, 0 };
            struct xattr_args_compat get_args = { (uint64_t)(uintptr_t)xbuf, (uint32_t)sizeof(xbuf), 0 };

            BENCH_NS(S, "setxattrat_ns", "setxattrat", 200, 4000,
                     syscall(SYS_setxattrat, AT_FDCWD, path, 0U, "user.at", &set_args, sizeof(set_args)) == 0,
                     sink = syscall(SYS_setxattrat, AT_FDCWD, path, 0U, "user.at", &set_args, sizeof(set_args)));

            BENCH_NS(S, "getxattrat_ns", "getxattrat", 200, 4000,
                     syscall(SYS_getxattrat, AT_FDCWD, path, 0U, "user.at", &get_args, sizeof(get_args)) == 16,
                     sink = syscall(SYS_getxattrat, AT_FDCWD, path, 0U, "user.at", &get_args, sizeof(get_args)));

            BENCH_NS(S, "listxattrat_ns", "listxattrat", 200, 4000,
                     syscall(SYS_listxattrat, AT_FDCWD, path, 0U, xbuf, sizeof(xbuf)) > 0,
                     sink = syscall(SYS_listxattrat, AT_FDCWD, path, 0U, xbuf, sizeof(xbuf)));

            BENCH_NS(S, "set_removexattrat_ns", "setxattrat,removexattrat", 100, 2500,
                     syscall(SYS_setxattrat, AT_FDCWD, path, 0U, "user.at2", &set_args, sizeof(set_args)) == 0 &&
                         syscall(SYS_removexattrat, AT_FDCWD, path, 0U, "user.at2") == 0,
                     { (void)syscall(SYS_setxattrat, AT_FDCWD, path, 0U, "user.at2", &set_args, sizeof(set_args));
                       sink = syscall(SYS_removexattrat, AT_FDCWD, path, 0U, "user.at2"); });
        }

        /* inotify */
        BENCH_NS(S, "inotify_init1_close_ns", "inotify_init1,close", 100, 2500,
                 ({ int ifd = (int)syscall(SYS_inotify_init1, IN_NONBLOCK | IN_CLOEXEC);
                    if (ifd >= 0) close(ifd);
                    ifd >= 0; }),
                 { int ifd = (int)syscall(SYS_inotify_init1, IN_NONBLOCK | IN_CLOEXEC);
                   if (ifd >= 0) close(ifd); });

        BENCH_NS(S, "inotify_init_close_ns", "inotify_init,close", 100, 2500,
                 ({ int ifd = (int)syscall(SYS_inotify_init);
                    if (ifd >= 0) close(ifd);
                    ifd >= 0; }),
                 { int ifd = (int)syscall(SYS_inotify_init);
                   if (ifd >= 0) close(ifd); });

        {
            int ifd = (int)syscall(SYS_inotify_init1, IN_NONBLOCK | IN_CLOEXEC);
            if (ifd >= 0) {
                BENCH_NS(S, "inotify_watch_add_rm_ns", "inotify_add_watch,inotify_rm_watch", 100, 2500,
                         ({ int wd = inotify_add_watch(ifd, path, IN_MODIFY);
                            int rm = (wd >= 0) ? inotify_rm_watch(ifd, wd) : -1;
                            wd >= 0 && rm == 0; }),
                         { int wd = inotify_add_watch(ifd, path, IN_MODIFY);
                           if (wd >= 0) sink = inotify_rm_watch(ifd, wd); });
                close(ifd);
            }
        }

        close(fd);
    }
    unlink(path);

    (void)sink;
}

/* ============================================================================
 * Suite 12: sysv_mq (SysV SHM / SEM / MSG & POSIX Message Queues)
 * ============================================================================ */

struct mq_attr_compat {
    long mq_flags;
    long mq_maxmsg;
    long mq_msgsize;
    long mq_curmsgs;
    long __pad[4];
};

static void run_suite_sysv_mq(void) {
    const char *S = "sysv_mq";
    volatile long sink = 0;

    /* SysV Shared Memory */
    BENCH_NS(S, "shmget_shmctl_rmid_ns", "shmget,shmctl", 50, 2000,
             ({ int id = shmget(IPC_PRIVATE, 4096, IPC_CREAT | 0600);
                int r = (id >= 0) ? shmctl(id, IPC_RMID, NULL) : -1;
                id >= 0 && r == 0; }),
             { int id = shmget(IPC_PRIVATE, 4096, IPC_CREAT | 0600);
               if (id >= 0) sink = shmctl(id, IPC_RMID, NULL); });

    {
        int shmid = shmget(IPC_PRIVATE, 4096, IPC_CREAT | 0600);
        if (shmid >= 0) {
            BENCH_NS(S, "shmat_shmdt_4k_ns", "shmat,shmdt", 100, 2500,
                     ({ void *p = shmat(shmid, NULL, 0);
                        int r = (p != (void *)-1) ? shmdt(p) : -1;
                        p != (void *)-1 && r == 0; }),
                     { void *p = shmat(shmid, NULL, 0);
                       if (p != (void *)-1) sink = shmdt(p); });

            struct shmid_ds ds;
            BENCH_NS(S, "shmctl_stat_ns", "shmctl", 200, 5000,
                     shmctl(shmid, IPC_STAT, &ds) == 0,
                     sink = shmctl(shmid, IPC_STAT, &ds));

            (void)shmctl(shmid, IPC_RMID, NULL);
        }
    }

    /* SysV Semaphores */
    BENCH_NS(S, "semget_semctl_rmid_ns", "semget,semctl", 50, 2000,
             ({ int id = semget(IPC_PRIVATE, 1, IPC_CREAT | 0600);
                int r = (id >= 0) ? semctl(id, 0, IPC_RMID) : -1;
                id >= 0 && r == 0; }),
             { int id = semget(IPC_PRIVATE, 1, IPC_CREAT | 0600);
               if (id >= 0) sink = semctl(id, 0, IPC_RMID); });

    {
        int semid = semget(IPC_PRIVATE, 1, IPC_CREAT | 0600);
        if (semid >= 0) {
            struct sembuf inc = { 0, 1, 0 };
            struct sembuf dec = { 0, -1, 0 };
            BENCH_NS(S, "semop_inc_dec_ns", "semop", 200, 4000,
                     semop(semid, &inc, 1) == 0 && semop(semid, &dec, 1) == 0,
                     { (void)semop(semid, &inc, 1); sink = semop(semid, &dec, 1); });

            BENCH_NS(S, "semtimedop_inc_dec_ns", "semtimedop", 200, 4000,
                     syscall(SYS_semtimedop, semid, &inc, 1UL, NULL) == 0 &&
                         syscall(SYS_semtimedop, semid, &dec, 1UL, NULL) == 0,
                     { (void)syscall(SYS_semtimedop, semid, &inc, 1UL, NULL);
                       sink = syscall(SYS_semtimedop, semid, &dec, 1UL, NULL); });

            BENCH_NS(S, "semctl_getval_ns", "semctl", 200, 6000,
                     semctl(semid, 0, GETVAL) >= 0,
                     sink = semctl(semid, 0, GETVAL));

            (void)semctl(semid, 0, IPC_RMID);
        }
    }

    /* SysV Message Queues */
    BENCH_NS(S, "msgget_msgctl_rmid_ns", "msgget,msgctl", 50, 2000,
             ({ int id = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
                int r = (id >= 0) ? msgctl(id, IPC_RMID, NULL) : -1;
                id >= 0 && r == 0; }),
             { int id = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
               if (id >= 0) sink = msgctl(id, IPC_RMID, NULL); });

    {
        int msqid = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
        if (msqid >= 0) {
            struct { long mtype; char mtext[64]; } txm, rxm;
            txm.mtype = 1;
            memset(txm.mtext, 0x41, sizeof(txm.mtext));
            BENCH_NS(S, "msgsnd_msgrcv_64b_ns", "msgsnd,msgrcv", 200, 4000,
                     msgsnd(msqid, &txm, 64, 0) == 0 && msgrcv(msqid, &rxm, 64, 1, 0) == 64,
                     { (void)msgsnd(msqid, &txm, 64, 0);
                       sink = msgrcv(msqid, &rxm, 64, 1, 0); });

            struct msqid_ds ds;
            BENCH_NS(S, "msgctl_stat_ns", "msgctl", 200, 5000,
                     msgctl(msqid, IPC_STAT, &ds) == 0,
                     sink = msgctl(msqid, IPC_STAT, &ds));

            (void)msgctl(msqid, IPC_RMID, NULL);
        }
    }

    /* POSIX Message Queues */
    {
        const char *mqname = "nilix_bench_mq0";
        struct mq_attr_compat attr = { 0, 4, 64, 0, { 0, 0, 0, 0 } };
        (void)syscall(SYS_mq_unlink, mqname);

        BENCH_NS(S, "mq_open_unlink_ns", "mq_open,close,mq_unlink", 20, 800,
                 ({ int q = (int)syscall(SYS_mq_open, mqname, O_CREAT | O_RDWR | O_NONBLOCK, 0600, &attr);
                    int u = -1;
                    if (q >= 0) { close(q); u = (int)syscall(SYS_mq_unlink, mqname); }
                    q >= 0 && u == 0; }),
                 { int q = (int)syscall(SYS_mq_open, mqname, O_CREAT | O_RDWR | O_NONBLOCK, 0600, &attr);
                   if (q >= 0) { close(q); sink = syscall(SYS_mq_unlink, mqname); } });

        int q = (int)syscall(SYS_mq_open, mqname, O_CREAT | O_RDWR | O_NONBLOCK, 0600, &attr);
        if (q >= 0) {
            char mqtx[64], mqrx[64];
            memset(mqtx, 0x77, sizeof(mqtx));
            unsigned int prio = 0;
            BENCH_NS(S, "mq_send_recv_64b_ns", "mq_timedsend,mq_timedreceive", 200, 4000,
                     syscall(SYS_mq_timedsend, q, mqtx, 64UL, 1U, NULL) == 0 &&
                         syscall(SYS_mq_timedreceive, q, mqrx, 64UL, &prio, NULL) == 64,
                     { (void)syscall(SYS_mq_timedsend, q, mqtx, 64UL, 1U, NULL);
                       sink = syscall(SYS_mq_timedreceive, q, mqrx, 64UL, &prio, NULL); });

            struct mq_attr_compat old_attr;
            BENCH_NS(S, "mq_getsetattr_ns", "mq_getsetattr", 200, 6000,
                     syscall(SYS_mq_getsetattr, q, NULL, &old_attr) == 0,
                     sink = syscall(SYS_mq_getsetattr, q, NULL, &old_attr));

            struct sigevent sev;
            memset(&sev, 0, sizeof(sev));
            sev.sigev_notify = SIGEV_NONE;
            BENCH_NS(S, "mq_notify_clear_ns", "mq_notify", 200, 4000,
                     syscall(SYS_mq_notify, q, &sev) == 0 && syscall(SYS_mq_notify, q, NULL) == 0,
                     { (void)syscall(SYS_mq_notify, q, &sev);
                       sink = syscall(SYS_mq_notify, q, NULL); });

            close(q);
            (void)syscall(SYS_mq_unlink, mqname);
        }
    }

    (void)sink;
}

/* ============================================================================
 * Suite 13: modern_vfs_mm (Futex2, Cachestat, Statmount, Listmount, Listns)
 * ============================================================================ */

struct futex_waitv_compat {
    uint64_t val;
    uint64_t uaddr;
    uint32_t flags;
    uint32_t __reserved;
};

struct mnt_id_req_compat {
    uint32_t size;
    uint32_t mnt_ns_fd;
    uint64_t mnt_id;
    uint64_t param;
    uint64_t mnt_ns_id;
};

struct ns_id_req_compat {
    uint32_t size;
    uint32_t spare;
    uint64_t ns_id;
    uint32_t ns_type;
    uint32_t spare2;
    uint64_t user_ns_id;
};

static void run_suite_modern_vfs_mm(void) {
    const char *S = "modern_vfs_mm";
    volatile long sink = 0;

    /* Futex2 family */
    {
        uint32_t fval = 0;
        const uint32_t f2_flags = 2U | 128U; /* FUTEX2_SIZE_U32 | FUTEX2_PRIVATE */

        BENCH_NS(S, "futex_wake_empty_v2_ns", "futex_wake", 300, 8000,
                 syscall(SYS_futex_wake, &fval, 1ULL, 1, f2_flags) == 0,
                 sink = syscall(SYS_futex_wake, &fval, 1ULL, 1, f2_flags));

        BENCH_NS(S, "futex_wait_eagain_v2_ns", "futex_wait", 300, 8000,
                 syscall(SYS_futex_wait, &fval, 1ULL, 0xffffffffULL, f2_flags, NULL, CLOCK_MONOTONIC) == -1 && errno == EAGAIN,
                 sink = syscall(SYS_futex_wait, &fval, 1ULL, 0xffffffffULL, f2_flags, NULL, CLOCK_MONOTONIC));

        struct futex_waitv_compat fw = { 1ULL, (uint64_t)(uintptr_t)&fval, f2_flags, 0U };
        BENCH_NS(S, "futex_waitv_eagain_ns", "futex_waitv", 300, 8000,
                 syscall(SYS_futex_waitv, &fw, 1U, 0U, NULL, CLOCK_MONOTONIC) == -1 && errno == EAGAIN,
                 sink = syscall(SYS_futex_waitv, &fw, 1U, 0U, NULL, CLOCK_MONOTONIC));

        struct futex_waitv_compat fr[2] = {
            { 0ULL, (uint64_t)(uintptr_t)&fval, f2_flags, 0U },
            { 0ULL, (uint64_t)(uintptr_t)&fval, f2_flags, 0U },
        };
        BENCH_NS(S, "futex_requeue_empty_ns", "futex_requeue", 300, 8000,
                 syscall(SYS_futex_requeue, fr, 0U, 1, 0) == 0,
                 sink = syscall(SYS_futex_requeue, fr, 0U, 1, 0));
    }

    /* cachestat & file_getattr */
    {
        const char *path = "/tmp/nilix_bench_modern_file";
        int fd = open(path, O_CREAT | O_RDWR | O_TRUNC, 0600);
        if (fd >= 0) {
            static uint8_t page[4096];
            memset(page, 0xaa, sizeof(page));
            (void)write(fd, page, sizeof(page));

            struct { uint64_t off; uint64_t len; } crange = { 0, 4096 };
            struct { uint64_t nr_cache, nr_dirty, nr_wb, nr_evicted, nr_recent; } cstat;
            BENCH_NS(S, "cachestat_4k_ns", "cachestat", 200, 6000,
                     syscall(SYS_cachestat, fd, &crange, &cstat, 0U) == 0,
                     sink = syscall(SYS_cachestat, fd, &crange, &cstat, 0U));

            uint8_t fabuf[64];
            BENCH_NS(S, "file_getattr_ns", "file_getattr", 200, 4000,
                     syscall(SYS_file_getattr, AT_FDCWD, path, fabuf, 24UL, 0U) == 0,
                     sink = syscall(SYS_file_getattr, AT_FDCWD, path, fabuf, 24UL, 0U));

            close(fd);
        }
        unlink(path);
    }

    /* listmount & statmount */
    {
        struct mnt_id_req_compat lreq;
        memset(&lreq, 0, sizeof(lreq));
        lreq.size = sizeof(lreq);
        lreq.mnt_id = ~0ULL; /* LSMT_ROOT */
        uint64_t mids[64];

        /* Cap nr_mnt_ids to 4 so Host Linux (30+ mounts) and Nilix (few mounts)
         * copy a bounded, comparable number of mount IDs. */
        BENCH_NS(S, "listmount_root_ns", "listmount", 200, 4000,
                 syscall(SYS_listmount, &lreq, mids, 4UL, 0U) > 0,
                 sink = syscall(SYS_listmount, &lreq, mids, 4UL, 0U));

        long n = syscall(SYS_listmount, &lreq, mids, 64UL, 0U);
        if (n > 0) {
            struct mnt_id_req_compat sreq;
            memset(&sreq, 0, sizeof(sreq));
            sreq.size = sizeof(sreq);
            sreq.mnt_id = mids[0];
            sreq.param = 0x1ULL; /* STATMOUNT_SB_BASIC */
            static uint8_t smbuf[512];
            BENCH_NS(S, "statmount_root_ns", "statmount", 200, 4000,
                     syscall(SYS_statmount, &sreq, smbuf, sizeof(smbuf), 0U) == 0,
                     sink = syscall(SYS_statmount, &sreq, smbuf, sizeof(smbuf), 0U));
        } else {
            emit_skip(S, "statmount_root_ns", errno);
        }
    }

    /* listns */
    {
        struct ns_id_req_compat nsreq;
        memset(&nsreq, 0, sizeof(nsreq));
        nsreq.size = sizeof(nsreq);
        uint64_t nsids[64];
        BENCH_NS(S, "listns_ns", "listns", 200, 4000,
                 syscall(SYS_listns, &nsreq, nsids, 64UL, 0U) > 0,
                 sink = syscall(SYS_listns, &nsreq, nsids, 64UL, 0U));
    }

    /* process_madvise(MADV_COLD) on self pidfd */
    {
        int pfd = (int)syscall(SYS_pidfd_open, getpid(), 0U);
        void *pg = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (pfd >= 0 && pg != MAP_FAILED) {
            *(volatile char *)pg = 1;
            struct iovec iov = { pg, 4096 };
            BENCH_NS(S, "process_madvise_cold_ns", "process_madvise", 200, 4000,
                     syscall(SYS_process_madvise, pfd, &iov, 1UL, 20, 0U) == 4096,
                     sink = syscall(SYS_process_madvise, pfd, &iov, 1UL, 20, 0U));
        }
        if (pg != MAP_FAILED) munmap(pg, 4096);
        if (pfd >= 0) close(pfd);
    }

    (void)sink;
}

/* ============================================================================
 * Suite 14: sec_uring (io_uring, Landlock, LSM, Mseal, Keyring, NUMA & AIO)
 * ============================================================================ */

struct landlock_ruleset_attr_compat {
    uint64_t handled_access_fs;
    uint64_t handled_access_net;
};

struct landlock_net_port_compat {
    uint64_t allowed_access;
    uint64_t port;
};

struct iocb_compat {
    uint64_t aio_data;
    uint32_t aio_key;
    int32_t aio_rw_flags;
    uint16_t aio_lio_opcode;
    int16_t aio_reqprio;
    uint32_t aio_fildes;
    uint64_t aio_buf;
    uint64_t aio_nbytes;
    int64_t aio_offset;
    uint64_t aio_reserved2;
    uint32_t aio_flags;
    uint32_t aio_resfd;
};

struct io_event_compat {
    uint64_t data;
    uint64_t obj;
    int64_t res;
    int64_t res2;
};

static void run_suite_sec_uring(void) {
    const char *S = "sec_uring";
    volatile long sink = 0;

    /* io_uring setup/close, enter(0), register/unregister files */
    {
        uint8_t uparams[120];
        BENCH_NS(S, "io_uring_setup_close_ns", "io_uring_setup,close", 20, 600,
                 ({ memset(uparams, 0, sizeof(uparams));
                    int ufd = (int)syscall(SYS_io_uring_setup, 8U, uparams);
                    if (ufd >= 0) close(ufd);
                    ufd >= 0; }),
                 { memset(uparams, 0, sizeof(uparams));
                   int ufd = (int)syscall(SYS_io_uring_setup, 8U, uparams);
                   if (ufd >= 0) close(ufd); });

        memset(uparams, 0, sizeof(uparams));
        int ufd = (int)syscall(SYS_io_uring_setup, 8U, uparams);
        if (ufd >= 0) {
            BENCH_NS(S, "io_uring_enter_noop_ns", "io_uring_enter", 200, 6000,
                     syscall(SYS_io_uring_enter, (unsigned int)ufd, 0U, 0U, 0U, NULL, 0UL) == 0,
                     sink = syscall(SYS_io_uring_enter, (unsigned int)ufd, 0U, 0U, 0U, NULL, 0UL));

            /* IORING_REGISTER_PROBE (opcode 8) */
            {
                static uint8_t probe_buf[16 + 16 * 16];
                BENCH_NS(S, "io_uring_register_probe_ns", "io_uring_register", 200, 5000,
                         ({ memset(probe_buf, 0, sizeof(probe_buf));
                            syscall(SYS_io_uring_register, (unsigned int)ufd, 8U, probe_buf, 16U) == 0; }),
                         { memset(probe_buf, 0, sizeof(probe_buf));
                           sink = syscall(SYS_io_uring_register, (unsigned int)ufd, 8U, probe_buf, 16U); });
            }
            close(ufd);
        }
    }

    /* Landlock */
    {
        BENCH_NS(S, "landlock_version_ns", "landlock_create_ruleset", 300, 8000,
                 syscall(SYS_landlock_create_ruleset, NULL, 0UL, 1U) >= 1,
                 sink = syscall(SYS_landlock_create_ruleset, NULL, 0UL, 1U));

        struct landlock_ruleset_attr_compat lattr = { 0, 1ULL << 0 }; /* LANDLOCK_ACCESS_NET_BIND_TCP */
        struct landlock_net_port_compat lrule = { 1ULL << 0, 8080 };
        BENCH_NS(S, "landlock_ruleset_add_close_ns", "landlock_create_ruleset,landlock_add_rule,close", 50, 1500,
                 ({ int rfd = (int)syscall(SYS_landlock_create_ruleset, &lattr, sizeof(lattr), 0U);
                    int a = (rfd >= 0) ? (int)syscall(SYS_landlock_add_rule, rfd, 2U, &lrule, 0U) : -1;
                    if (rfd >= 0) close(rfd);
                    rfd >= 0 && a == 0; }),
                 { int rfd = (int)syscall(SYS_landlock_create_ruleset, &lattr, sizeof(lattr), 0U);
                   if (rfd >= 0) {
                       sink = syscall(SYS_landlock_add_rule, rfd, 2U, &lrule, 0U);
                       close(rfd);
                   } });
    }

    /* LSM introspection */
    {
        uint64_t lsm_ids[16];
        uint32_t lsm_sz = sizeof(lsm_ids);
        BENCH_NS(S, "lsm_list_modules_ns", "lsm_list_modules", 300, 8000,
                 ({ lsm_sz = sizeof(lsm_ids);
                    syscall(SYS_lsm_list_modules, lsm_ids, &lsm_sz, 0U) >= 0; }),
                 { lsm_sz = sizeof(lsm_ids);
                   sink = syscall(SYS_lsm_list_modules, lsm_ids, &lsm_sz, 0U); });

        uint8_t lsm_buf[256];
        uint32_t lsm_bsz = sizeof(lsm_buf);
        BENCH_NS(S, "lsm_get_self_attr_ns", "lsm_get_self_attr", 300, 6000,
                 ({ lsm_bsz = sizeof(lsm_buf);
                    syscall(SYS_lsm_get_self_attr, 100U, lsm_buf, &lsm_bsz, 0U) >= 0; }),
                 { lsm_bsz = sizeof(lsm_buf);
                   sink = syscall(SYS_lsm_get_self_attr, 100U, lsm_buf, &lsm_bsz, 0U); });
    }

    /* mseal (idempotent on already-sealed page) */
    {
        void *spg = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (spg != MAP_FAILED) {
            BENCH_NS(S, "mseal_4k_ns", "mseal", 200, 5000,
                     syscall(SYS_mseal, spg, 4096UL, 0UL) == 0,
                     sink = syscall(SYS_mseal, spg, 4096UL, 0UL));
        }
    }

    /* NUMA mempolicy & pkey_mprotect */
    {
        void *pg = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (pg != MAP_FAILED) {
            *(volatile char *)pg = 1;
            int mpol = 0;
            unsigned long nmask = 0;
            BENCH_NS(S, "get_mempolicy_ns", "get_mempolicy", 300, 8000,
                     syscall(SYS_get_mempolicy, &mpol, &nmask, 64UL, 0UL, 0UL) == 0,
                     sink = syscall(SYS_get_mempolicy, &mpol, &nmask, 64UL, 0UL, 0UL));

            BENCH_NS(S, "set_mempolicy_ns", "set_mempolicy", 300, 8000,
                     syscall(SYS_set_mempolicy, 0, NULL, 0UL) == 0,
                     sink = syscall(SYS_set_mempolicy, 0, NULL, 0UL));

            BENCH_NS(S, "mbind_4k_ns", "mbind", 200, 5000,
                     syscall(SYS_mbind, pg, 4096UL, 0, NULL, 0UL, 0U) == 0,
                     sink = syscall(SYS_mbind, pg, 4096UL, 0, NULL, 0UL, 0U));

            int status = -1;
            BENCH_NS(S, "move_pages_status_ns", "move_pages", 200, 5000,
                     syscall(SYS_move_pages, 0, 1UL, &pg, NULL, &status, 0) == 0,
                     sink = syscall(SYS_move_pages, 0, 1UL, &pg, NULL, &status, 0));

            unsigned long m0 = 1;
            BENCH_NS(S, "migrate_pages_noop_ns", "migrate_pages", 200, 5000,
                     syscall(SYS_migrate_pages, 0, 64UL, &m0, &m0) == 0,
                     sink = syscall(SYS_migrate_pages, 0, 64UL, &m0, &m0));

            BENCH_NS(S, "pkey_mprotect_4k_ns", "pkey_mprotect", 200, 4000,
                     syscall(SYS_pkey_mprotect, pg, 4096UL, PROT_READ | PROT_WRITE, -1) == 0,
                     sink = syscall(SYS_pkey_mprotect, pg, 4096UL, PROT_READ | PROT_WRITE, -1));

            munmap(pg, 4096);
        }
    }

    /* Keyring: add_key, request_key, keyctl(KEYCTL_READ) */
    {
        static const char kval[] = "benchval";
        static char kbuf[32];
        long key = syscall(SYS_add_key, "user", "nilix_bench_key", kval, 8UL, -2L);
        if (key > 0) {
            BENCH_NS(S, "add_key_update_ns", "add_key", 200, 4000,
                     syscall(SYS_add_key, "user", "nilix_bench_key", kval, 8UL, -2L) == key,
                     sink = syscall(SYS_add_key, "user", "nilix_bench_key", kval, 8UL, -2L));

            BENCH_NS(S, "request_key_ns", "request_key", 200, 4000,
                     syscall(SYS_request_key, "user", "nilix_bench_key", NULL, 0L) == key,
                     sink = syscall(SYS_request_key, "user", "nilix_bench_key", NULL, 0L));

            BENCH_NS(S, "keyctl_read_ns", "keyctl", 200, 6000,
                     syscall(SYS_keyctl, 11, key, kbuf, sizeof(kbuf), 0L) == 8,
                     sink = syscall(SYS_keyctl, 11, key, kbuf, sizeof(kbuf), 0L));

            (void)syscall(SYS_keyctl, 9, key, -2L, 0L, 0L); /* KEYCTL_UNLINK */
        }
    }

    /* Linux native AIO: io_setup, io_destroy, io_submit(PREAD 4K), io_getevents, io_pgetevents */
    {
        unsigned long ctx = 0;
        BENCH_NS(S, "io_setup_destroy_ns", "io_setup,io_destroy", 20, 600,
                 ({ ctx = 0;
                    long s = syscall(SYS_io_setup, 8U, &ctx);
                    long d = (s == 0) ? syscall(SYS_io_destroy, ctx) : -1;
                    s == 0 && d == 0; }),
                 { ctx = 0;
                   if (syscall(SYS_io_setup, 8U, &ctx) == 0) sink = syscall(SYS_io_destroy, ctx); });

        ctx = 0;
        const char *apath = "/tmp/nilix_bench_aio_file";
        int afd = open(apath, O_CREAT | O_RDWR | O_TRUNC, 0600);
        if (afd >= 0 && syscall(SYS_io_setup, 8U, &ctx) == 0) {
            static uint8_t abuf[4096];
            memset(abuf, 0x55, sizeof(abuf));
            (void)pwrite(afd, abuf, sizeof(abuf), 0);

            struct iocb_compat cb;
            memset(&cb, 0, sizeof(cb));
            cb.aio_data = 0x1234;
            cb.aio_lio_opcode = 0; /* IOCB_CMD_PREAD */
            cb.aio_fildes = (uint32_t)afd;
            cb.aio_buf = (uint64_t)(uintptr_t)abuf;
            cb.aio_nbytes = 4096;
            cb.aio_offset = 0;
            struct iocb_compat *cbp = &cb;
            struct io_event_compat ev;
            struct timespec zero_ts = { 0, 0 };

            BENCH_NS(S, "io_submit_getevents_4k_ns", "io_submit,io_getevents", 100, 3000,
                     syscall(SYS_io_submit, ctx, 1L, &cbp) == 1 &&
                         syscall(SYS_io_getevents, ctx, 1L, 1L, &ev, &zero_ts) == 1,
                     { (void)syscall(SYS_io_submit, ctx, 1L, &cbp);
                       sink = syscall(SYS_io_getevents, ctx, 1L, 1L, &ev, &zero_ts); });

            BENCH_NS(S, "io_pgetevents_empty_ns", "io_pgetevents", 200, 6000,
                     syscall(SYS_io_pgetevents, ctx, 0L, 1L, &ev, &zero_ts, NULL) == 0,
                     sink = syscall(SYS_io_pgetevents, ctx, 0L, 1L, &ev, &zero_ts, NULL));

            (void)syscall(SYS_io_destroy, ctx);
        }
        if (afd >= 0) close(afd);
        unlink(apath);
    }

    /* modify_ldt read */
    {
        uint8_t ldt_buf[64];
        BENCH_NS(S, "modify_ldt_read_ns", "modify_ldt", 300, 8000,
                 syscall(SYS_modify_ldt, 0, ldt_buf, sizeof(ldt_buf)) >= 0,
                 sink = syscall(SYS_modify_ldt, 0, ldt_buf, sizeof(ldt_buf)));
    }

    (void)sink;
}

/* ============================================================================
 * Suite 15: full_vfs_net (remaining 37 VFS, FD, Epoll/EventFD & Socket syscalls)
 * ============================================================================ */

static void run_suite_full_vfs_net(void) {
    const char *S = "full_vfs_net";
    volatile long sink = 0;

    const char *f1 = "/tmp/nilix_fvn_1";
    const char *f2 = "/tmp/nilix_fvn_2";
    const char *sym = "/tmp/nilix_fvn_sym";
    const char *sym2 = "/tmp/nilix_fvn_sym2";
    const char *lnk = "/tmp/nilix_fvn_lnk";
    const char *dirp = "/tmp/nilix_fvn_dir";
    const char *fifo = "/tmp/nilix_fvn_fifo";
    const char *tmpf = "/tmp/nilix_fvn_tmp";

    unlink(f1); unlink(f2); unlink(sym); unlink(sym2); unlink(lnk);
    unlink(fifo); unlink(tmpf); rmdir(dirp);

    int fd = open(f1, O_CREAT | O_RDWR | O_TRUNC, 0600);
    if (fd >= 0) {
        char zbuf[4096];
        memset(zbuf, 0x33, sizeof(zbuf));
        (void)write(fd, zbuf, sizeof(zbuf));
    }
    int dirfd = open("/tmp", O_RDONLY | O_DIRECTORY);
    char saved_cwd[256];
    int have_cwd = (getcwd(saved_cwd, sizeof(saved_cwd)) != NULL);
    (void)symlink(f1, sym);

    /* 16: ioctl (FIOCLEX on pipe) */
    {
        int p[2] = {-1, -1};
        if (pipe(p) == 0) {
            BENCH_NS(S, "ioctl_fioclex_ns", "ioctl", 300, 8000,
                     ioctl(p[0], FIOCLEX, 0) == 0,
                     sink = ioctl(p[0], FIOCLEX, 0));
            close(p[0]);
            close(p[1]);
        }
    }

    /* 75: fdatasync, 76: truncate, 91: fchmod, 92/93/94: chown/fchown/lchown */
    if (fd >= 0) {
        BENCH_NS(S, "fdatasync_ns", "fdatasync", 200, 5000,
                 fdatasync(fd) == 0,
                 sink = fdatasync(fd));

        BENCH_NS(S, "truncate_4k_ns", "truncate", 200, 4000,
                 truncate(f1, 4096) == 0,
                 sink = truncate(f1, 4096));

        BENCH_NS(S, "fchmod_ns", "fchmod", 200, 5000,
                 fchmod(fd, 0600) == 0,
                 sink = fchmod(fd, 0600));

        BENCH_NS(S, "chown_noop_ns", "chown", 200, 4000,
                 chown(f1, (uid_t)-1, (gid_t)-1) == 0,
                 sink = chown(f1, (uid_t)-1, (gid_t)-1));

        BENCH_NS(S, "fchown_noop_ns", "fchown", 200, 5000,
                 fchown(fd, (uid_t)-1, (gid_t)-1) == 0,
                 sink = fchown(fd, (uid_t)-1, (gid_t)-1));

        BENCH_NS(S, "lchown_noop_ns", "lchown", 200, 4000,
                 lchown(f1, (uid_t)-1, (gid_t)-1) == 0,
                 sink = lchown(f1, (uid_t)-1, (gid_t)-1));

        BENCH_NS(S, "sync_file_range_ns", "sync_file_range", 200, 6000,
                 syscall(SYS_sync_file_range, fd, 0L, 4096L, 0U) == 0,
                 sink = syscall(SYS_sync_file_range, fd, 0L, 4096L, 0U));
    }

    /* 80: chdir, 81: fchdir */
    BENCH_NS(S, "chdir_ns", "chdir", 200, 4000,
             chdir("/tmp") == 0,
             sink = chdir("/tmp"));
    if (dirfd >= 0) {
        BENCH_NS(S, "fchdir_ns", "fchdir", 200, 5000,
                 fchdir(dirfd) == 0,
                 sink = fchdir(dirfd));
    }
    if (have_cwd) (void)chdir(saved_cwd);

    /* 88: symlink */
    BENCH_NS(S, "symlink_unlink_ns", "symlink", 50, 1500,
             symlink(f1, sym2) == 0 && unlink(sym2) == 0,
             { (void)symlink(f1, sym2); sink = unlink(sym2); });

    /* 133: mknod (FIFO) */
    BENCH_NS(S, "mknod_fifo_ns", "mknod", 50, 1500,
             mknod(fifo, S_IFIFO | 0600, 0) == 0 && unlink(fifo) == 0,
             { (void)mknod(fifo, S_IFIFO | 0600, 0); sink = unlink(fifo); });

    /* 136: ustat */
    {
        uint8_t ubuf[64];
        memset(ubuf, 0, sizeof(ubuf));
        BENCH_NS(S, "ustat_ns", "ustat", 200, 5000,
                 ({ long r = syscall(SYS_ustat, 0U, ubuf); r == 0 || r == -1; }),
                 sink = syscall(SYS_ustat, 0U, ubuf));
    }

    /* 162: sync (low iterations to avoid host disk flush stall) */
    BENCH_NS(S, "sync_ns", "sync", 1, 5,
             ({ (void)syscall(SYS_sync); 1; }),
             sink = syscall(SYS_sync));

    /* 258..269, 316, 452, 469: *at VFS syscalls */
    BENCH_NS(S, "mkdirat_unlinkat_dir_ns", "mkdirat", 50, 1500,
             mkdirat(AT_FDCWD, dirp, 0700) == 0 && unlinkat(AT_FDCWD, dirp, AT_REMOVEDIR) == 0,
             { (void)mkdirat(AT_FDCWD, dirp, 0700); sink = unlinkat(AT_FDCWD, dirp, AT_REMOVEDIR); });

    BENCH_NS(S, "mknodat_fifo_ns", "mknodat", 50, 1500,
             mknodat(AT_FDCWD, fifo, S_IFIFO | 0600, 0) == 0 && unlinkat(AT_FDCWD, fifo, 0) == 0,
             { (void)mknodat(AT_FDCWD, fifo, S_IFIFO | 0600, 0); sink = unlinkat(AT_FDCWD, fifo, 0); });

    BENCH_NS(S, "fchownat_noop_ns", "fchownat", 200, 4000,
             fchownat(AT_FDCWD, f1, (uid_t)-1, (gid_t)-1, 0) == 0,
             sink = fchownat(AT_FDCWD, f1, (uid_t)-1, (gid_t)-1, 0));

    BENCH_NS(S, "unlinkat_create_ns", "unlinkat", 50, 1200,
             ({ int t = openat(AT_FDCWD, tmpf, O_CREAT | O_WRONLY | O_TRUNC, 0600);
                int r = (t >= 0) ? (close(t), unlinkat(AT_FDCWD, tmpf, 0)) : -1;
                t >= 0 && r == 0; }),
             { int t = openat(AT_FDCWD, tmpf, O_CREAT | O_WRONLY | O_TRUNC, 0600);
               if (t >= 0) close(t);
               sink = unlinkat(AT_FDCWD, tmpf, 0); });

    BENCH_NS(S, "renameat_swap_ns", "renameat", 50, 1500,
             renameat(AT_FDCWD, f1, AT_FDCWD, f2) == 0 && renameat(AT_FDCWD, f2, AT_FDCWD, f1) == 0,
             { (void)renameat(AT_FDCWD, f1, AT_FDCWD, f2); sink = renameat(AT_FDCWD, f2, AT_FDCWD, f1); });

    BENCH_NS(S, "renameat2_swap_ns", "renameat2", 50, 1500,
             syscall(SYS_renameat2, AT_FDCWD, f1, AT_FDCWD, f2, 0U) == 0 &&
                 syscall(SYS_renameat2, AT_FDCWD, f2, AT_FDCWD, f1, 0U) == 0,
             { (void)syscall(SYS_renameat2, AT_FDCWD, f1, AT_FDCWD, f2, 0U);
               sink = syscall(SYS_renameat2, AT_FDCWD, f2, AT_FDCWD, f1, 0U); });

    BENCH_NS(S, "linkat_unlink_ns", "linkat", 50, 1500,
             linkat(AT_FDCWD, f1, AT_FDCWD, lnk, 0) == 0 && unlinkat(AT_FDCWD, lnk, 0) == 0,
             { (void)linkat(AT_FDCWD, f1, AT_FDCWD, lnk, 0); sink = unlinkat(AT_FDCWD, lnk, 0); });

    BENCH_NS(S, "symlinkat_unlink_ns", "symlinkat", 50, 1500,
             symlinkat(f1, AT_FDCWD, sym2) == 0 && unlinkat(AT_FDCWD, sym2, 0) == 0,
             { (void)symlinkat(f1, AT_FDCWD, sym2); sink = unlinkat(AT_FDCWD, sym2, 0); });

    {
        char rbuf[128];
        BENCH_NS(S, "readlinkat_ns", "readlinkat", 200, 5000,
                 readlinkat(AT_FDCWD, sym, rbuf, sizeof(rbuf)) > 0,
                 sink = readlinkat(AT_FDCWD, sym, rbuf, sizeof(rbuf)));
    }

    BENCH_NS(S, "fchmodat_ns", "fchmodat", 200, 4000,
             fchmodat(AT_FDCWD, f1, 0600, 0) == 0,
             sink = fchmodat(AT_FDCWD, f1, 0600, 0));

    BENCH_NS(S, "fchmodat2_ns", "fchmodat2", 200, 4000,
             syscall(SYS_fchmodat2, AT_FDCWD, f1, 0600U, 0U) == 0,
             sink = syscall(SYS_fchmodat2, AT_FDCWD, f1, 0600U, 0U));

    BENCH_NS(S, "faccessat_ns", "faccessat", 200, 5000,
             faccessat(AT_FDCWD, f1, R_OK, 0) == 0,
             sink = faccessat(AT_FDCWD, f1, R_OK, 0));

    BENCH_NS(S, "file_setattr_validate_ns", "file_setattr", 200, 6000,
             syscall(SYS_file_setattr, -1, "", NULL, 0UL, 0U) == -1,
             sink = syscall(SYS_file_setattr, -1, "", NULL, 0UL, 0U));

    /* 213: epoll_create, 291: epoll_create1, 281: epoll_pwait */
    BENCH_NS(S, "epoll_create_close_ns", "epoll_create", 100, 3000,
             ({ int e = (int)syscall(SYS_epoll_create, 1); if (e >= 0) close(e); e >= 0; }),
             { int e = (int)syscall(SYS_epoll_create, 1); if (e >= 0) sink = close(e); });

    BENCH_NS(S, "epoll_create1_close_ns", "epoll_create1", 100, 3000,
             ({ int e = (int)syscall(SYS_epoll_create1, EPOLL_CLOEXEC); if (e >= 0) close(e); e >= 0; }),
             { int e = (int)syscall(SYS_epoll_create1, EPOLL_CLOEXEC); if (e >= 0) sink = close(e); });

    {
        int ep = epoll_create1(EPOLL_CLOEXEC);
        if (ep >= 0) {
            struct epoll_event ev;
            BENCH_NS(S, "epoll_pwait_empty_ns", "epoll_pwait", 300, 8000,
                     syscall(SYS_epoll_pwait, ep, &ev, 1, 0, NULL, 8UL) == 0,
                     sink = syscall(SYS_epoll_pwait, ep, &ev, 1, 0, NULL, 8UL));
            close(ep);
        }
    }

    /* 282: signalfd, 283: timerfd_create, 284: eventfd */
    {
        sigset_t smask;
        sigemptyset(&smask);
        sigaddset(&smask, SIGUSR2);
        BENCH_NS(S, "signalfd_create_close_ns", "signalfd", 100, 3000,
                 ({ int f = (int)syscall(SYS_signalfd, -1, &smask, 8UL); if (f >= 0) close(f); f >= 0; }),
                 { int f = (int)syscall(SYS_signalfd, -1, &smask, 8UL); if (f >= 0) sink = close(f); });
    }

    BENCH_NS(S, "timerfd_create_close_ns", "timerfd_create", 100, 3000,
             ({ int f = (int)syscall(SYS_timerfd_create, CLOCK_MONOTONIC, 0); if (f >= 0) close(f); f >= 0; }),
             { int f = (int)syscall(SYS_timerfd_create, CLOCK_MONOTONIC, 0); if (f >= 0) sink = close(f); });

    BENCH_NS(S, "eventfd_create_close_ns", "eventfd", 100, 3000,
             ({ int f = (int)syscall(SYS_eventfd, 0U); if (f >= 0) close(f); f >= 0; }),
             { int f = (int)syscall(SYS_eventfd, 0U); if (f >= 0) sink = close(f); });

    /* 46: sendmsg, 47: recvmsg, 48: shutdown, 52: getpeername, 288: accept4 */
    {
        int sv[2] = {-1, -1};
        if (socketpair(AF_UNIX, SOCK_DGRAM, 0, sv) == 0) {
            char tx[64], rx[64];
            memset(tx, 0x55, sizeof(tx));
            struct iovec tiov = { tx, sizeof(tx) };
            struct iovec riov = { rx, sizeof(rx) };
            struct msghdr tmsg, rmsg;
            memset(&tmsg, 0, sizeof(tmsg));
            memset(&rmsg, 0, sizeof(rmsg));
            tmsg.msg_iov = &tiov; tmsg.msg_iovlen = 1;
            rmsg.msg_iov = &riov; rmsg.msg_iovlen = 1;

            BENCH_NS(S, "sendmsg_recvmsg_unix_64b_ns", "sendmsg,recvmsg", 200, 4000,
                     sendmsg(sv[0], &tmsg, 0) == 64 && recvmsg(sv[1], &rmsg, 0) == 64,
                     { (void)sendmsg(sv[0], &tmsg, 0); sink = recvmsg(sv[1], &rmsg, 0); });

            struct sockaddr_un peer;
            socklen_t plen = sizeof(peer);
            BENCH_NS(S, "getpeername_unix_ns", "getpeername", 300, 8000,
                     getpeername(sv[0], (struct sockaddr *)&peer, &plen) == 0,
                     { plen = sizeof(peer); sink = getpeername(sv[0], (struct sockaddr *)&peer, &plen); });

            close(sv[0]);
            close(sv[1]);
        }

        BENCH_NS(S, "shutdown_unix_ns", "shutdown", 50, 1500,
                 ({ int sp[2] = {-1, -1}; int ok = 0;
                    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sp) == 0) {
                        ok = (shutdown(sp[0], SHUT_WR) == 0);
                        close(sp[0]); close(sp[1]);
                    }
                    ok; }),
                 { int sp[2] = {-1, -1};
                   if (socketpair(AF_UNIX, SOCK_STREAM, 0, sp) == 0) {
                       sink = shutdown(sp[0], SHUT_WR);
                       close(sp[0]); close(sp[1]);
                   } });

        /* 288: accept4 on AF_UNIX stream listener */
        const char *upath = "/tmp/nilix_fvn_sock";
        unlink(upath);
        int srv = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK, 0);
        if (srv >= 0) {
            struct sockaddr_un sa;
            memset(&sa, 0, sizeof(sa));
            sa.sun_family = AF_UNIX;
            snprintf(sa.sun_path, sizeof(sa.sun_path), "%s", upath);
            if (bind(srv, (struct sockaddr *)&sa, sizeof(sa)) == 0 && listen(srv, 8) == 0) {
                BENCH_NS(S, "accept4_unix_ns", "accept4", 50, 1200,
                         ({ int c = socket(AF_UNIX, SOCK_STREAM, 0);
                            int a = -1;
                            if (c >= 0 && connect(c, (struct sockaddr *)&sa, sizeof(sa)) == 0)
                                a = (int)syscall(SYS_accept4, srv, NULL, NULL, SOCK_CLOEXEC);
                            if (a >= 0) close(a);
                            if (c >= 0) close(c);
                            a >= 0; }),
                         { int c = socket(AF_UNIX, SOCK_STREAM, 0);
                           if (c >= 0 && connect(c, (struct sockaddr *)&sa, sizeof(sa)) == 0) {
                               int a = (int)syscall(SYS_accept4, srv, NULL, NULL, SOCK_CLOEXEC);
                               sink = a;
                               if (a >= 0) close(a);
                           }
                           if (c >= 0) close(c); });
            }
            close(srv);
            unlink(upath);
        }
    }

    if (fd >= 0) close(fd);
    if (dirfd >= 0) close(dirfd);
    unlink(f1); unlink(f2); unlink(sym); unlink(sym2); unlink(lnk);
    unlink(fifo); unlink(tmpf); rmdir(dirp);
    (void)sink;
}

/* ============================================================================
 * Suite 16: full_proc_sig (remaining 43 Proc/Cred/Timer/Signal/MM/Exec syscalls)
 * ============================================================================ */

/* 0 = idle (waker sleeps in futex), 1 = armed (main entering/in pause), 2 = stop */
static uint32_t g_pause_state = 0;
static pid_t g_pause_pid = 0;
static pid_t g_pause_tid = 0;

static void pause_sigusr1_handler(int sig) {
    (void)sig;
}

static void *pause_waker_thread(void *arg) {
    (void)arg;
    for (;;) {
        uint32_t st = __atomic_load_n(&g_pause_state, __ATOMIC_ACQUIRE);
        if (st == 2) break;
        if (st == 0) {
            /* Sleep cleanly on futex rather than calling sched_yield(), which
             * gets demoted for a full CFS/EEVDF slice on loaded Linux hosts. */
            (void)syscall(SYS_futex, &g_pause_state, FUTEX_WAIT_PRIVATE, 0, NULL, NULL, 0);
            continue;
        }
        (void)syscall(SYS_tgkill, g_pause_pid, g_pause_tid, SIGUSR1);
        for (int spin = 0;
             spin < 64 && __atomic_load_n(&g_pause_state, __ATOMIC_ACQUIRE) == 1;
             spin++) {
            __asm__ __volatile__("pause");
        }
    }
    return NULL;
}

struct clone_args_compat {
    uint64_t flags;
    uint64_t pidfd;
    uint64_t child_tid;
    uint64_t parent_tid;
    uint64_t exit_signal;
    uint64_t stack;
    uint64_t stack_size;
    uint64_t tls;
    uint64_t set_tid;
    uint64_t set_tid_size;
    uint64_t cgroup;
};

static void run_suite_full_proc_sig(void) {
    const char *S = "full_proc_sig";
    volatile long sink = 0;

    /* 26: msync, 151: mlockall, 152: munlockall, 450: set_mempolicy_home_node */
    void *pg = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (pg != MAP_FAILED) {
        ((volatile char *)pg)[0] = 1;
        BENCH_NS(S, "msync_4k_ns", "msync", 200, 6000,
                 msync(pg, 4096, MS_ASYNC) == 0,
                 sink = msync(pg, 4096, MS_ASYNC));

        BENCH_NS(S, "mlockall_validate_ns", "mlockall", 200, 6000,
                 syscall(SYS_mlockall, 0) == -1,
                 sink = syscall(SYS_mlockall, 0));

        BENCH_NS(S, "munlockall_ns", "munlockall", 200, 6000,
                 munlockall() == 0,
                 sink = munlockall());

        BENCH_NS(S, "set_mempolicy_home_node_ns", "set_mempolicy_home_node", 200, 6000,
                 ({ long r = syscall(SYS_set_mempolicy_home_node, (uintptr_t)pg, 4096UL, 0UL, 0UL);
                    r == 0 || r == -1; }),
                 sink = syscall(SYS_set_mempolicy_home_node, (uintptr_t)pg, 4096UL, 0UL, 0UL));
        munmap(pg, 4096);
    }

    /* 36: getitimer, 37: alarm, 38: setitimer */
    {
        struct itimerval itv;
        memset(&itv, 0, sizeof(itv));
        BENCH_NS(S, "getitimer_ns", "getitimer", 300, 8000,
                 getitimer(ITIMER_REAL, &itv) == 0,
                 sink = getitimer(ITIMER_REAL, &itv));

        BENCH_NS(S, "alarm_zero_ns", "alarm", 300, 8000,
                 alarm(0) == 0,
                 sink = (long)alarm(0));

        memset(&itv, 0, sizeof(itv));
        BENCH_NS(S, "setitimer_zero_ns", "setitimer", 300, 8000,
                 setitimer(ITIMER_REAL, &itv, NULL) == 0,
                 sink = setitimer(ITIMER_REAL, &itv, NULL));
    }

    /* 158: arch_prctl (ARCH_GET_FS = 0x1003) */
    {
        unsigned long fs_base = 0;
        BENCH_NS(S, "arch_prctl_get_fs_ns", "arch_prctl", 300, 8000,
                 syscall(SYS_arch_prctl, 0x1003, &fs_base) == 0,
                 sink = syscall(SYS_arch_prctl, 0x1003, &fs_base));
    }

    /* 218: set_tid_address, 273/274: set_robust_list/get_robust_list */
    {
        int tid_dummy = 0;
        BENCH_NS(S, "set_tid_address_ns", "set_tid_address", 300, 8000,
                 syscall(SYS_set_tid_address, &tid_dummy) > 0,
                 sink = syscall(SYS_set_tid_address, &tid_dummy));
        (void)syscall(SYS_set_tid_address, NULL);

        void *rhead = NULL;
        size_t rlen = 0;
        BENCH_NS(S, "get_robust_list_ns", "get_robust_list", 300, 8000,
                 syscall(SYS_get_robust_list, 0, &rhead, &rlen) == 0,
                 sink = syscall(SYS_get_robust_list, 0, &rhead, &rlen));

        struct { void *next; long off; void *pending; } rl = { &rl, 0, NULL };
        BENCH_NS(S, "set_robust_list_ns", "set_robust_list", 300, 8000,
                 syscall(SYS_set_robust_list, &rl, sizeof(rl)) == 0,
                 sink = syscall(SYS_set_robust_list, &rl, sizeof(rl)));
        if (rhead && rlen) (void)syscall(SYS_set_robust_list, rhead, rlen);
    }

    /* 203: sched_setaffinity, 141: setpriority, 160: setrlimit */
    {
        uint64_t mask = 0;
        if (syscall(SYS_sched_getaffinity, 0, sizeof(mask), &mask) > 0 && mask != 0) {
            BENCH_NS(S, "sched_setaffinity_ns", "sched_setaffinity", 200, 5000,
                     syscall(SYS_sched_setaffinity, 0, sizeof(mask), &mask) == 0,
                     sink = syscall(SYS_sched_setaffinity, 0, sizeof(mask), &mask));
        }

        errno = 0;
        int cur_prio = getpriority(PRIO_PROCESS, 0);
        if (errno == 0) {
            BENCH_NS(S, "setpriority_self_ns", "setpriority", 200, 5000,
                     setpriority(PRIO_PROCESS, 0, cur_prio) == 0,
                     sink = setpriority(PRIO_PROCESS, 0, cur_prio));
        }

        struct rlimit rl;
        if (getrlimit(RLIMIT_NOFILE, &rl) == 0) {
            BENCH_NS(S, "setrlimit_nofile_ns", "setrlimit", 200, 5000,
                     setrlimit(RLIMIT_NOFILE, &rl) == 0,
                     sink = setrlimit(RLIMIT_NOFILE, &rl));
        }
    }

    /* 105..126: idempotent credentials, pgrp/sid, capset */
    {
        uid_t uid = getuid();
        gid_t gid = getgid();

        BENCH_NS(S, "setuid_self_ns", "setuid", 200, 5000,
                 syscall(SYS_setuid, uid) == 0,
                 sink = syscall(SYS_setuid, uid));

        BENCH_NS(S, "setgid_self_ns", "setgid", 200, 5000,
                 syscall(SYS_setgid, gid) == 0,
                 sink = syscall(SYS_setgid, gid));

        BENCH_NS(S, "setreuid_self_ns", "setreuid", 200, 5000,
                 syscall(SYS_setreuid, uid, uid) == 0,
                 sink = syscall(SYS_setreuid, uid, uid));

        BENCH_NS(S, "setregid_self_ns", "setregid", 200, 5000,
                 syscall(SYS_setregid, gid, gid) == 0,
                 sink = syscall(SYS_setregid, gid, gid));

        BENCH_NS(S, "setresuid_self_ns", "setresuid", 200, 5000,
                 syscall(SYS_setresuid, uid, uid, uid) == 0,
                 sink = syscall(SYS_setresuid, uid, uid, uid));

        BENCH_NS(S, "setresgid_self_ns", "setresgid", 200, 5000,
                 syscall(SYS_setresgid, gid, gid, gid) == 0,
                 sink = syscall(SYS_setresgid, gid, gid, gid));

        BENCH_NS(S, "setfsuid_query_ns", "setfsuid", 200, 5000,
                 syscall(SYS_setfsuid, (uid_t)-1) >= 0,
                 sink = syscall(SYS_setfsuid, (uid_t)-1));

        BENCH_NS(S, "setfsgid_query_ns", "setfsgid", 200, 5000,
                 syscall(SYS_setfsgid, (gid_t)-1) >= 0,
                 sink = syscall(SYS_setfsgid, (gid_t)-1));

        BENCH_NS(S, "setpgid_self_ns", "setpgid", 200, 5000,
                 ({ long r = syscall(SYS_setpgid, 0, 0); r == 0 || r == -1; }),
                 sink = syscall(SYS_setpgid, 0, 0));

        BENCH_NS(S, "setsid_probe_ns", "setsid", 200, 5000,
                 ({ long r = syscall(SYS_setsid); r >= 0 || r == -1; }),
                 sink = syscall(SYS_setsid));

        BENCH_NS(S, "setgroups_empty_ns", "setgroups", 200, 5000,
                 ({ long r = syscall(SYS_setgroups, 0UL, NULL); r == 0 || r == -1; }),
                 sink = syscall(SYS_setgroups, 0UL, NULL));

        struct cap_header_compat hdr = { 0x20080522U, 0 };
        struct cap_data_compat data[2];
        memset(data, 0, sizeof(data));
        if (syscall(SYS_capget, &hdr, data) == 0) {
            BENCH_NS(S, "capset_self_ns", "capset", 200, 5000,
                     syscall(SYS_capset, &hdr, data) == 0,
                     sink = syscall(SYS_capset, &hdr, data));
        }
    }

    /* 200: tkill, 234: tgkill, 129: rt_sigqueueinfo, 297: rt_tgsigqueueinfo, 128: rt_sigtimedwait */
    {
        pid_t pid = getpid();
        pid_t tid = (pid_t)syscall(SYS_gettid);
        BENCH_NS(S, "tkill_0_ns", "tkill", 200, 6000,
                 syscall(SYS_tkill, tid, 0) == 0,
                 sink = syscall(SYS_tkill, tid, 0));

        BENCH_NS(S, "tgkill_0_ns", "tgkill", 200, 6000,
                 syscall(SYS_tgkill, pid, tid, 0) == 0,
                 sink = syscall(SYS_tgkill, pid, tid, 0));

        siginfo_t si;
        memset(&si, 0, sizeof(si));
        si.si_code = SI_QUEUE;
        si.si_pid = pid;
        si.si_uid = getuid();
        BENCH_NS(S, "rt_sigqueueinfo_0_ns", "rt_sigqueueinfo", 200, 5000,
                 syscall(SYS_rt_sigqueueinfo, pid, 0, &si) == 0,
                 sink = syscall(SYS_rt_sigqueueinfo, pid, 0, &si));

        BENCH_NS(S, "rt_tgsigqueueinfo_0_ns", "rt_tgsigqueueinfo", 200, 5000,
                 syscall(SYS_rt_tgsigqueueinfo, pid, tid, 0, &si) == 0,
                 sink = syscall(SYS_rt_tgsigqueueinfo, pid, tid, 0, &si));

        sigset_t wmask;
        sigemptyset(&wmask);
        sigaddset(&wmask, SIGUSR2);
        struct timespec zero_ts = { 0, 0 };
        BENCH_NS(S, "rt_sigtimedwait_poll_ns", "rt_sigtimedwait", 200, 6000,
                 syscall(SYS_rt_sigtimedwait, &wmask, &si, &zero_ts, 8UL) == -1 && errno == EAGAIN,
                 sink = syscall(SYS_rt_sigtimedwait, &wmask, &si, &zero_ts, 8UL));

        /* 130: rt_sigsuspend (immediate wakeup on queued SIGUSR1) */
        struct sigaction sa, old_sa;
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = pause_sigusr1_handler;
        sigaction(SIGUSR1, &sa, &old_sa);
        sigset_t blk, empty, old_mask;
        sigemptyset(&blk);
        sigaddset(&blk, SIGUSR1);
        sigemptyset(&empty);
        sigprocmask(SIG_BLOCK, &blk, &old_mask);
        BENCH_NS(S, "rt_sigsuspend_rtt_ns", "rt_sigsuspend", 50, 1500,
                 ({ (void)kill(pid, SIGUSR1);
                    long r = syscall(SYS_rt_sigsuspend, &empty, 8UL);
                    r == -1 && errno == EINTR; }),
                 { (void)kill(pid, SIGUSR1);
                   sink = syscall(SYS_rt_sigsuspend, &empty, 8UL); });
        sigprocmask(SIG_SETMASK, &old_mask, NULL);

        /* 34: pause (woken by dedicated futex-armed helper thread via tgkill) */
        g_pause_pid = pid;
        g_pause_tid = tid;
        __atomic_store_n(&g_pause_state, 0, __ATOMIC_RELEASE);
        pthread_t waker;
        if (pthread_create(&waker, NULL, pause_waker_thread, NULL) == 0) {
            BENCH_NS(S, "pause_signal_wake_ns", "pause", 10, 200,
                     ({ __atomic_store_n(&g_pause_state, 1, __ATOMIC_RELEASE);
                        (void)syscall(SYS_futex, &g_pause_state, FUTEX_WAKE_PRIVATE, 1, NULL, NULL, 0);
                        long r = syscall(SYS_pause);
                        __atomic_store_n(&g_pause_state, 0, __ATOMIC_RELEASE);
                        r == -1 && errno == EINTR; }),
                     { __atomic_store_n(&g_pause_state, 1, __ATOMIC_RELEASE);
                       (void)syscall(SYS_futex, &g_pause_state, FUTEX_WAKE_PRIVATE, 1, NULL, NULL, 0);
                       sink = syscall(SYS_pause);
                       __atomic_store_n(&g_pause_state, 0, __ATOMIC_RELEASE); });
            __atomic_store_n(&g_pause_state, 2, __ATOMIC_RELEASE);
            (void)syscall(SYS_futex, &g_pause_state, FUTEX_WAKE_PRIVATE, 1, NULL, NULL, 0);
            pthread_join(waker, NULL);
        }
        sigaction(SIGUSR1, &old_sa, NULL);
    }

    /* 222..226: POSIX interval timers */
    {
        struct sigevent sev;
        memset(&sev, 0, sizeof(sev));
        sev.sigev_notify = SIGEV_NONE;
        int tid_out = 0;
        BENCH_NS(S, "timer_create_delete_ns", "timer_create,timer_delete", 50, 2000,
                 ({ int id = 0;
                    int ok = (syscall(SYS_timer_create, CLOCK_MONOTONIC, &sev, &id) == 0 &&
                              syscall(SYS_timer_delete, id) == 0);
                    ok; }),
                 { int id = 0;
                   if (syscall(SYS_timer_create, CLOCK_MONOTONIC, &sev, &id) == 0)
                       sink = syscall(SYS_timer_delete, id); });

        if (syscall(SYS_timer_create, CLOCK_MONOTONIC, &sev, &tid_out) == 0) {
            struct itimerspec its;
            memset(&its, 0, sizeof(its));
            BENCH_NS(S, "timer_settime_disarm_ns", "timer_settime", 200, 6000,
                     syscall(SYS_timer_settime, tid_out, 0, &its, NULL) == 0,
                     sink = syscall(SYS_timer_settime, tid_out, 0, &its, NULL));

            BENCH_NS(S, "timer_gettime_ns", "timer_gettime", 200, 6000,
                     syscall(SYS_timer_gettime, tid_out, &its) == 0,
                     sink = syscall(SYS_timer_gettime, tid_out, &its));

            BENCH_NS(S, "timer_getoverrun_ns", "timer_getoverrun", 200, 6000,
                     syscall(SYS_timer_getoverrun, tid_out) >= 0,
                     sink = syscall(SYS_timer_getoverrun, tid_out));

            (void)syscall(SYS_timer_delete, tid_out);
        }
    }

    /* 247: waitid (ECHILD fast check) */
    {
        siginfo_t wsi;
        memset(&wsi, 0, sizeof(wsi));
        BENCH_NS(S, "waitid_nochild_ns", "waitid", 200, 6000,
                 syscall(SYS_waitid, P_ALL, 0, &wsi, WEXITED | WNOHANG, NULL) == -1 && errno == ECHILD,
                 sink = syscall(SYS_waitid, P_ALL, 0, &wsi, WEXITED | WNOHANG, NULL));
    }

    /* 435: clone3 lifecycle */
    {
        struct clone_args_compat cla;
        memset(&cla, 0, sizeof(cla));
        cla.exit_signal = SIGCHLD;
        BENCH_NS(S, "clone3_exit_wait4_ns", "clone3", 5, 60,
                 ({ long c = syscall(SYS_clone3, &cla, sizeof(cla));
                    if (c == 0) _exit(0);
                    int st = 0;
                    if (c > 0) (void)wait4((pid_t)c, &st, 0, NULL);
                    c > 0; }),
                 { long c = syscall(SYS_clone3, &cla, sizeof(cla));
                   if (c == 0) _exit(0);
                   int st = 0;
                   if (c > 0) sink = wait4((pid_t)c, &st, 0, NULL); });
    }

    /* 59: execve, 322: execveat (fork + exec self --noop) */
    if (g_self_exe && access(g_self_exe, X_OK) == 0) {
        char *const argv_noop[] = { (char *)g_self_exe, (char *)"--noop", NULL };
        char *const envp_noop[] = { NULL };
        BENCH_NS(S, "execve_noop_ns", "execve", 2, 20,
                 ({ pid_t c = fork();
                    if (c == 0) { execve(g_self_exe, argv_noop, envp_noop); _exit(127); }
                    int st = 0;
                    if (c > 0) (void)wait4(c, &st, 0, NULL);
                    c > 0 && WIFEXITED(st) && WEXITSTATUS(st) == 0; }),
                 { pid_t c = fork();
                   if (c == 0) { execve(g_self_exe, argv_noop, envp_noop); _exit(127); }
                   int st = 0;
                   if (c > 0) sink = wait4(c, &st, 0, NULL); });

        BENCH_NS(S, "execveat_noop_ns", "execveat", 2, 20,
                 ({ pid_t c = fork();
                    if (c == 0) { (void)syscall(SYS_execveat, AT_FDCWD, g_self_exe, argv_noop, envp_noop, 0); _exit(127); }
                    int st = 0;
                    if (c > 0) (void)wait4(c, &st, 0, NULL);
                    c > 0 && WIFEXITED(st) && WEXITSTATUS(st) == 0; }),
                 { pid_t c = fork();
                   if (c == 0) { (void)syscall(SYS_execveat, AT_FDCWD, g_self_exe, argv_noop, envp_noop, 0); _exit(127); }
                   int st = 0;
                   if (c > 0) sink = wait4(c, &st, 0, NULL); });
    }

    /* 317: seccomp, 334: rseq, 471: rseq_slice_yield */
    {
        BENCH_NS(S, "seccomp_validate_ns", "seccomp", 300, 8000,
                 syscall(SYS_seccomp, 0x7fffffffU, 0U, NULL) == -1,
                 sink = syscall(SYS_seccomp, 0x7fffffffU, 0U, NULL));

        BENCH_NS(S, "rseq_validate_ns", "rseq", 300, 8000,
                 syscall(SYS_rseq, NULL, 0U, 0, 0U) == -1,
                 sink = syscall(SYS_rseq, NULL, 0U, 0, 0U));

        BENCH_NS(S, "rseq_slice_yield_ns", "rseq_slice_yield", 300, 8000,
                 ({ long r = syscall(SYS_rseq_slice_yield); r == 0 || r == -1; }),
                 sink = syscall(SYS_rseq_slice_yield));
    }

    (void)sink;
}

/* ============================================================================
 * Suite 17: full_admin_ns (37 Admin, Mount API, Namespace & Privileged gates)
 * ============================================================================ */

static void run_suite_full_admin_ns(void) {
    const char *S = "full_admin_ns";
    volatile long sink = 0;

    BENCH_NS(S, "ptrace_invalid_pid_ns", "ptrace", 200, 6000,
             syscall(SYS_ptrace, 2 /* PTRACE_PEEKDATA */, -1, 0UL, 0UL) == -1,
             sink = syscall(SYS_ptrace, 2, -1, 0UL, 0UL));

    BENCH_NS(S, "syslog_size_buf_ns", "syslog", 200, 6000,
             ({ long r = syscall(SYS_syslog, 10, NULL, 0); r >= 0 || r == -1; }),
             sink = syscall(SYS_syslog, 10, NULL, 0));

    BENCH_NS(S, "vhangup_gate_ns", "vhangup", 200, 6000,
             syscall(SYS_vhangup) == -1,
             sink = syscall(SYS_vhangup));

    BENCH_NS(S, "pivot_root_gate_ns", "pivot_root", 200, 5000,
             syscall(SYS_pivot_root, "", "") == -1,
             sink = syscall(SYS_pivot_root, "", ""));

    BENCH_NS(S, "chroot_gate_ns", "chroot", 200, 5000,
             syscall(SYS_chroot, "") == -1,
             sink = syscall(SYS_chroot, ""));

    BENCH_NS(S, "fchroot_gate_ns", "fchroot", 200, 6000,
             syscall(SYS_fchroot, -1) == -1,
             sink = syscall(SYS_fchroot, -1));

    BENCH_NS(S, "acct_gate_ns", "acct", 200, 5000,
             syscall(SYS_acct, "/nonexistent_nilix_acct") == -1,
             sink = syscall(SYS_acct, "/nonexistent_nilix_acct"));

    {
        struct timeval bad_tv = { -1, -1 };
        BENCH_NS(S, "settimeofday_validate_ns", "settimeofday", 200, 6000,
                 syscall(SYS_settimeofday, &bad_tv, NULL) == -1,
                 sink = syscall(SYS_settimeofday, &bad_tv, NULL));

        struct timespec bad_ts = { -1, -1 };
        BENCH_NS(S, "clock_settime_validate_ns", "clock_settime", 200, 6000,
                 syscall(SYS_clock_settime, CLOCK_REALTIME, &bad_ts) == -1,
                 sink = syscall(SYS_clock_settime, CLOCK_REALTIME, &bad_ts));
    }

    BENCH_NS(S, "mount_gate_ns", "mount", 200, 5000,
             syscall(SYS_mount, NULL, NULL, NULL, 0UL, NULL) == -1,
             sink = syscall(SYS_mount, NULL, NULL, NULL, 0UL, NULL));

    BENCH_NS(S, "umount2_gate_ns", "umount2", 200, 5000,
             syscall(SYS_umount2, "/nonexistent_nilix_mnt", 0) == -1,
             sink = syscall(SYS_umount2, "/nonexistent_nilix_mnt", 0));

    BENCH_NS(S, "swapon_gate_ns", "swapon", 200, 5000,
             syscall(SYS_swapon, "/nonexistent_nilix_swap", 0) == -1,
             sink = syscall(SYS_swapon, "/nonexistent_nilix_swap", 0));

    BENCH_NS(S, "swapoff_gate_ns", "swapoff", 200, 5000,
             syscall(SYS_swapoff, "/nonexistent_nilix_swap") == -1,
             sink = syscall(SYS_swapoff, "/nonexistent_nilix_swap"));

    BENCH_NS(S, "reboot_gate_ns", "reboot", 200, 6000,
             syscall(SYS_reboot, 0, 0, 0, NULL) == -1,
             sink = syscall(SYS_reboot, 0, 0, 0, NULL));

    BENCH_NS(S, "sethostname_validate_ns", "sethostname", 200, 6000,
             syscall(SYS_sethostname, NULL, (size_t)-1) == -1,
             sink = syscall(SYS_sethostname, NULL, (size_t)-1));

    BENCH_NS(S, "setdomainname_validate_ns", "setdomainname", 200, 6000,
             syscall(SYS_setdomainname, NULL, (size_t)-1) == -1,
             sink = syscall(SYS_setdomainname, NULL, (size_t)-1));

    BENCH_NS(S, "iopl_validate_ns", "iopl", 200, 6000,
             syscall(SYS_iopl, 99) == -1,
             sink = syscall(SYS_iopl, 99));

    BENCH_NS(S, "ioperm_validate_ns", "ioperm", 200, 6000,
             syscall(SYS_ioperm, 0x20000UL, 1UL, 1) == -1,
             sink = syscall(SYS_ioperm, 0x20000UL, 1UL, 1));

    BENCH_NS(S, "init_module_gate_ns", "init_module", 200, 6000,
             syscall(SYS_init_module, NULL, 0UL, "") == -1,
             sink = syscall(SYS_init_module, NULL, 0UL, ""));

    BENCH_NS(S, "finit_module_gate_ns", "finit_module", 200, 6000,
             syscall(SYS_finit_module, -1, "", 0) == -1,
             sink = syscall(SYS_finit_module, -1, "", 0));

    BENCH_NS(S, "delete_module_gate_ns", "delete_module", 200, 6000,
             syscall(SYS_delete_module, "", 0) == -1,
             sink = syscall(SYS_delete_module, "", 0));

    BENCH_NS(S, "quotactl_gate_ns", "quotactl", 200, 6000,
             syscall(SYS_quotactl, 0, NULL, 0, NULL) == -1,
             sink = syscall(SYS_quotactl, 0, NULL, 0, NULL));

    BENCH_NS(S, "quotactl_fd_gate_ns", "quotactl_fd", 200, 6000,
             syscall(SYS_quotactl_fd, -1, 0, 0, NULL) == -1,
             sink = syscall(SYS_quotactl_fd, -1, 0, 0, NULL));

    BENCH_NS(S, "kexec_load_gate_ns", "kexec_load", 200, 6000,
             syscall(SYS_kexec_load, 0UL, 0UL, NULL, 0UL) == -1,
             sink = syscall(SYS_kexec_load, 0UL, 0UL, NULL, 0UL));

    BENCH_NS(S, "kexec_file_load_gate_ns", "kexec_file_load", 200, 6000,
             syscall(SYS_kexec_file_load, -1, -1, 0UL, "", 0UL) == -1,
             sink = syscall(SYS_kexec_file_load, -1, -1, 0UL, "", 0UL));

    BENCH_NS(S, "unshare_noop_ns", "unshare", 200, 6000,
             syscall(SYS_unshare, 0) == 0,
             sink = syscall(SYS_unshare, 0));

    BENCH_NS(S, "setns_validate_ns", "setns", 200, 6000,
             syscall(SYS_setns, -1, 0) == -1,
             sink = syscall(SYS_setns, -1, 0));

    BENCH_NS(S, "open_tree_validate_ns", "open_tree", 200, 6000,
             syscall(SYS_open_tree, -1, "", 0U) == -1,
             sink = syscall(SYS_open_tree, -1, "", 0U));

    BENCH_NS(S, "open_tree_attr_validate_ns", "open_tree_attr", 200, 6000,
             syscall(SYS_open_tree_attr, -1, "", 0U, NULL, 0UL) == -1,
             sink = syscall(SYS_open_tree_attr, -1, "", 0U, NULL, 0UL));

    BENCH_NS(S, "move_mount_validate_ns", "move_mount", 200, 6000,
             syscall(SYS_move_mount, -1, "", -1, "", 0U) == -1,
             sink = syscall(SYS_move_mount, -1, "", -1, "", 0U));

    BENCH_NS(S, "fsopen_validate_ns", "fsopen", 200, 6000,
             syscall(SYS_fsopen, "", 0U) == -1,
             sink = syscall(SYS_fsopen, "", 0U));

    BENCH_NS(S, "fsconfig_validate_ns", "fsconfig", 200, 6000,
             syscall(SYS_fsconfig, -1, 0U, NULL, NULL, 0) == -1,
             sink = syscall(SYS_fsconfig, -1, 0U, NULL, NULL, 0));

    BENCH_NS(S, "fsmount_validate_ns", "fsmount", 200, 6000,
             syscall(SYS_fsmount, -1, 0U, 0U) == -1,
             sink = syscall(SYS_fsmount, -1, 0U, 0U));

    BENCH_NS(S, "fspick_validate_ns", "fspick", 200, 6000,
             syscall(SYS_fspick, -1, "", 0U) == -1,
             sink = syscall(SYS_fspick, -1, "", 0U));

    BENCH_NS(S, "mount_setattr_validate_ns", "mount_setattr", 200, 6000,
             syscall(SYS_mount_setattr, -1, "", 0U, NULL, 0UL) == -1,
             sink = syscall(SYS_mount_setattr, -1, "", 0U, NULL, 0UL));

    BENCH_NS(S, "name_to_handle_at_validate_ns", "name_to_handle_at", 200, 6000,
             syscall(SYS_name_to_handle_at, AT_FDCWD, "", NULL, NULL, 0) == -1,
             sink = syscall(SYS_name_to_handle_at, AT_FDCWD, "", NULL, NULL, 0));

    BENCH_NS(S, "open_by_handle_at_gate_ns", "open_by_handle_at", 200, 6000,
             syscall(SYS_open_by_handle_at, -1, NULL, 0) == -1,
             sink = syscall(SYS_open_by_handle_at, -1, NULL, 0));

    (void)sink;
}

/* ============================================================================
 * Suite 18: full_compat_abi (37 AIO/Security/Feature-Probe & Legacy ABI syscalls)
 * ============================================================================ */

static void run_suite_full_compat_abi(void) {
    const char *S = "full_compat_abi";
    volatile long sink = 0;

    /* 210: io_cancel */
    {
        uint64_t ctx = 0;
        if (syscall(SYS_io_setup, 4U, &ctx) == 0) {
            struct iocb_compat cb;
            struct io_event_compat ev;
            memset(&cb, 0, sizeof(cb));
            memset(&ev, 0, sizeof(ev));
            BENCH_NS(S, "io_cancel_validate_ns", "io_cancel", 200, 6000,
                     syscall(SYS_io_cancel, ctx, &cb, &ev) == -1,
                     sink = syscall(SYS_io_cancel, ctx, &cb, &ev));
            (void)syscall(SYS_io_destroy, ctx);
        }
    }

    /* Pass a valid stack buffer with invalid flags (0xffffffff) so both Host
     * Linux and Nilix take the identical EINVAL validation path without
     * triggering a NULL-pointer hardware page fault fixup or LSM denial. */
    {
        uint32_t pattr[32];
        memset(pattr, 0, sizeof(pattr));
        pattr[1] = 128U; /* valid perf_event_attr.size */
        BENCH_NS(S, "perf_event_open_validate_ns", "perf_event_open", 200, 6000,
                 syscall(SYS_perf_event_open, pattr, 0, -1, -1, 0xffffffffUL) == -1 && errno == EINVAL,
                 sink = syscall(SYS_perf_event_open, pattr, 0, -1, -1, 0xffffffffUL));
    }

    BENCH_NS(S, "fanotify_init_validate_ns", "fanotify_init", 200, 6000,
             syscall(SYS_fanotify_init, 0xffffffffU, 0U) == -1,
             sink = syscall(SYS_fanotify_init, 0xffffffffU, 0U));

    BENCH_NS(S, "fanotify_mark_validate_ns", "fanotify_mark", 200, 6000,
             syscall(SYS_fanotify_mark, -1, 0U, 0UL, -1, NULL) == -1,
             sink = syscall(SYS_fanotify_mark, -1, 0U, 0UL, -1, NULL));

    BENCH_NS(S, "bpf_validate_ns", "bpf", 200, 6000,
             syscall(SYS_bpf, 999, NULL, 0U) == -1,
             sink = syscall(SYS_bpf, 999, NULL, 0U));

    BENCH_NS(S, "userfaultfd_validate_ns", "userfaultfd", 200, 6000,
             syscall(SYS_userfaultfd, 0xffffffffU) == -1,
             sink = syscall(SYS_userfaultfd, 0xffffffffU));

    BENCH_NS(S, "landlock_restrict_self_validate_ns", "landlock_restrict_self", 200, 6000,
             syscall(SYS_landlock_restrict_self, -1, 0U) == -1,
             sink = syscall(SYS_landlock_restrict_self, -1, 0U));

    BENCH_NS(S, "lsm_set_self_attr_validate_ns", "lsm_set_self_attr", 200, 6000,
             syscall(SYS_lsm_set_self_attr, 0U, NULL, 0U, 0U) == -1,
             sink = syscall(SYS_lsm_set_self_attr, 0U, NULL, 0U, 0U));

    BENCH_NS(S, "memfd_secret_validate_ns", "memfd_secret", 200, 6000,
             syscall(SYS_memfd_secret, 0xffffffffU) == -1,
             sink = syscall(SYS_memfd_secret, 0xffffffffU));

    BENCH_NS(S, "process_mrelease_validate_ns", "process_mrelease", 200, 6000,
             syscall(SYS_process_mrelease, -1, 0U) == -1,
             sink = syscall(SYS_process_mrelease, -1, 0U));

    BENCH_NS(S, "map_shadow_stack_validate_ns", "map_shadow_stack", 200, 6000,
             syscall(SYS_map_shadow_stack, 0UL, 0UL, 0xffffffffU) == -1,
             sink = syscall(SYS_map_shadow_stack, 0UL, 0UL, 0xffffffffU));

    BENCH_NS(S, "pkey_alloc_validate_ns", "pkey_alloc", 200, 6000,
             syscall(SYS_pkey_alloc, 0xffffffffU, 0U) == -1,
             sink = syscall(SYS_pkey_alloc, 0xffffffffU, 0U));

    BENCH_NS(S, "pkey_free_validate_ns", "pkey_free", 200, 6000,
             syscall(SYS_pkey_free, -1) == -1,
             sink = syscall(SYS_pkey_free, -1));

    BENCH_NS(S, "remap_file_pages_validate_ns", "remap_file_pages", 200, 6000,
             syscall(SYS_remap_file_pages, 0UL, 0UL, 1UL, 0UL, 0UL) == -1,
             sink = syscall(SYS_remap_file_pages, 0UL, 0UL, 1UL, 0UL, 0UL));

    BENCH_NS(S, "restart_syscall_ns", "restart_syscall", 300, 8000,
             syscall(SYS_restart_syscall) == -1,
             sink = syscall(SYS_restart_syscall));

    BENCH_NS(S, "uselib_stub_ns", "uselib", 300, 8000,
             syscall(SYS_uselib, "") == -1,
             sink = syscall(SYS_uselib, ""));

    BENCH_NS(S, "sysctl_stub_ns", "_sysctl", 300, 8000,
             syscall(156, NULL) == -1,
             sink = syscall(156, NULL));

    BENCH_NS(S, "create_module_stub_ns", "create_module", 300, 8000,
             syscall(174) == -1,
             sink = syscall(174));

    BENCH_NS(S, "get_kernel_syms_stub_ns", "get_kernel_syms", 300, 8000,
             syscall(177, NULL) == -1,
             sink = syscall(177, NULL));

    BENCH_NS(S, "query_module_stub_ns", "query_module", 300, 8000,
             syscall(178) == -1,
             sink = syscall(178));

    BENCH_NS(S, "nfsservctl_stub_ns", "nfsservctl", 300, 8000,
             syscall(180) == -1,
             sink = syscall(180));

    BENCH_NS(S, "getpmsg_stub_ns", "getpmsg", 300, 8000,
             syscall(181) == -1,
             sink = syscall(181));

    BENCH_NS(S, "putpmsg_stub_ns", "putpmsg", 300, 8000,
             syscall(182) == -1,
             sink = syscall(182));

    BENCH_NS(S, "afs_syscall_stub_ns", "afs_syscall", 300, 8000,
             syscall(183) == -1,
             sink = syscall(183));

    BENCH_NS(S, "tuxcall_stub_ns", "tuxcall", 300, 8000,
             syscall(184) == -1,
             sink = syscall(184));

    BENCH_NS(S, "security_stub_ns", "security", 300, 8000,
             syscall(185) == -1,
             sink = syscall(185));

    BENCH_NS(S, "set_thread_area_stub_ns", "set_thread_area", 300, 8000,
             syscall(205, NULL) == -1,
             sink = syscall(205, NULL));

    BENCH_NS(S, "get_thread_area_stub_ns", "get_thread_area", 300, 8000,
             syscall(211, NULL) == -1,
             sink = syscall(211, NULL));

    BENCH_NS(S, "lookup_dcookie_stub_ns", "lookup_dcookie", 300, 8000,
             syscall(212, 0UL, NULL, 0UL) == -1,
             sink = syscall(212, 0UL, NULL, 0UL));

    BENCH_NS(S, "epoll_ctl_old_stub_ns", "epoll_ctl_old", 300, 8000,
             syscall(214) == -1,
             sink = syscall(214));

    BENCH_NS(S, "epoll_wait_old_stub_ns", "epoll_wait_old", 300, 8000,
             syscall(215) == -1,
             sink = syscall(215));

    BENCH_NS(S, "vserver_stub_ns", "vserver", 300, 8000,
             syscall(236) == -1,
             sink = syscall(236));

    BENCH_NS(S, "uprobe_stub_ns", "uprobe", 300, 8000,
             syscall(SYS_uprobe) == -1,
             sink = syscall(SYS_uprobe));

    /* 335: uretprobe (isolated in child since Host Linux 6.11+ raises SIGILL outside trampoline) */
    BENCH_NS(S, "uretprobe_child_ns", "uretprobe", 2, 20,
             ({ pid_t c = fork();
                if (c == 0) {
                    (void)prctl(PR_SET_DUMPABLE, 0, 0, 0, 0);
                    (void)syscall(SYS_uretprobe);
                    _exit(0);
                }
                int st = 0;
                if (c > 0) (void)wait4(c, &st, 0, NULL);
                c > 0; }),
             { pid_t c = fork();
               if (c == 0) {
                   (void)prctl(PR_SET_DUMPABLE, 0, 0, 0, 0);
                   (void)syscall(SYS_uretprobe);
                   _exit(0);
               }
               int st = 0;
               if (c > 0) sink = wait4(c, &st, 0, NULL); });

    (void)sink;
}

int main(int argc, char **argv) {
    if (argc >= 2 && strcmp(argv[1], "--noop") == 0) {
        _exit(0);
    }
    g_self_exe = (argc > 0) ? argv[0] : NULL;
    const char *only_suite = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--suite") == 0 && i + 1 < argc) {
            only_suite = argv[++i];
        }
    }

    struct {
        const char *name;
        int group; /* 0 = orig, 1 = wave_new, 2 = full_386_ext */
        void (*fn)(void);
    } suites[] = {
        { "proc",            0, run_suite_proc },
        { "time",            0, run_suite_time },
        { "vfs_meta",        0, run_suite_vfs_meta },
        { "vfs_io",          0, run_suite_vfs_io },
        { "mm",              0, run_suite_mm },
        { "ipc",             0, run_suite_ipc },
        { "signal",          0, run_suite_signal },
        { "net",             0, run_suite_net },
        { "io_ext",          1, run_suite_io_ext },
        { "sched_ext",       1, run_suite_sched_ext },
        { "xattr_notify",    1, run_suite_xattr_notify },
        { "sysv_mq",         1, run_suite_sysv_mq },
        { "modern_vfs_mm",   1, run_suite_modern_vfs_mm },
        { "sec_uring",       1, run_suite_sec_uring },
        { "full_vfs_net",    2, run_suite_full_vfs_net },
        { "full_proc_sig",   2, run_suite_full_proc_sig },
        { "full_admin_ns",   2, run_suite_full_admin_ns },
        { "full_compat_abi", 2, run_suite_full_compat_abi },
    };

    /* Let guest vDSO/TSC timekeeping settle past initial calibration before
     * timing the first microbenchmark (avoids 0-ns / 1-ns quantization). */
    {
        struct timespec settle = { .tv_sec = 0, .tv_nsec = 25000000 };
        (void)nanosleep(&settle, NULL);
    }

    int ran_suites = 0;
    for (size_t i = 0; i < sizeof(suites) / sizeof(suites[0]); i++) {
        if (only_suite) {
            if (strcmp(only_suite, "new") == 0) {
                if (suites[i].group != 1) continue;
            } else if (strcmp(only_suite, "orig") == 0) {
                if (suites[i].group != 0) continue;
            } else if (strcmp(only_suite, "full") == 0) {
                if (suites[i].group != 2) continue;
            } else if (strcmp(only_suite, suites[i].name) != 0) {
                continue;
            }
        }
        suites[i].fn();
        ran_suites++;
    }

    printf("NILIX-BENCH-OK suites=%d metrics=%d skipped=%d\n",
           ran_suites, g_metrics_emitted, g_metrics_skipped);
    fflush(stdout);
    return 0;
}
