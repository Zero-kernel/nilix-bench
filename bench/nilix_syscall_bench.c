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
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/select.h>
#include <sys/signalfd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <sys/syscall.h>
#include <sys/sysinfo.h>
#include <sys/time.h>
#include <sys/timerfd.h>
#include <sys/times.h>
#include <sys/uio.h>
#include <sys/un.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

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

int main(int argc, char **argv) {
    const char *only_suite = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--suite") == 0 && i + 1 < argc) {
            only_suite = argv[++i];
        }
    }

    struct {
        const char *name;
        void (*fn)(void);
    } suites[] = {
        { "proc",     run_suite_proc },
        { "time",     run_suite_time },
        { "vfs_meta", run_suite_vfs_meta },
        { "vfs_io",   run_suite_vfs_io },
        { "mm",       run_suite_mm },
        { "ipc",      run_suite_ipc },
        { "signal",   run_suite_signal },
        { "net",      run_suite_net },
    };

    int ran_suites = 0;
    for (size_t i = 0; i < sizeof(suites) / sizeof(suites[0]); i++) {
        if (only_suite && strcmp(only_suite, suites[i].name) != 0) {
            continue;
        }
        suites[i].fn();
        ran_suites++;
    }

    printf("NILIX-BENCH-OK suites=%d metrics=%d skipped=%d\n",
           ran_suites, g_metrics_emitted, g_metrics_skipped);
    fflush(stdout);
    return 0;
}
