/*
 * MoTE, *the* modal text editor.
 *
 * Copyright (C) 2026- Vladislav Kurbakov <heaprot@undecla.red>
 *
 * SPDX-License-Identifier: AGPL-3.0-or-later
 *
 * This source file is part of Mote, a piece of free-as-in-freedom software.
 * Permission to redistribute and modify it is granted under the terms of the
 * GNU Affero General Public License, version 3 or any subsequent version
 * published by the Free Software Foundation.
 *
 * Native plugins linking libmote fall under the "combined work" as per FSF, so
 * be sure to publish the source when distributing such a plugin.
 *
 * No warranty is provided, including any implied warranty of "MERCHANTABILITY"
 * or "FITNESS FOR A PARTICULAR PURPOSE," hear that? An editor dismantling its
 * own premise! *Allegedly* you won't regret, but it's not something I'd bet my
 * entire savings on. Also, you don't pay me, and it's not like I expect you to.
 *
 * The full text of the license can be found in the "LICENSE" file, along with
 * all the legal disclaimers and other stuff you won't read.
 *
 * Enjoy!
 */

/// @file
/// @brief Live refresh for manpages. Specify the file and it'll recompile on
///        change.

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static volatile sig_atomic_t interrupted;

static void on_signal(int sig)
{
    interrupted = sig;
}

struct stamp
{
    int exists;
    dev_t dev;
    ino_t ino;
    off_t size;
    struct timespec mtime, ctime;
};

static struct stamp file_stamp(const char *path)
{
    struct stat s;
    struct stamp out = {0};
    if (stat(path, &s) == 0)
    {
        out.exists = 1;
        out.dev = s.st_dev;
        out.ino = s.st_ino;
        out.size = s.st_size;
        out.mtime = s.st_mtim;
        out.ctime = s.st_ctim;
    }
    return out;
}

static int same_stamp(
    struct stamp a,
    struct stamp b)
{
    return a.exists == b.exists && (!a.exists ||
        (a.dev == b.dev && a.ino == b.ino && a.size == b.size &&
            a.mtime.tv_sec == b.mtime.tv_sec && a.mtime.tv_nsec == b.mtime.tv_nsec &&
            a.ctime.tv_sec == b.ctime.tv_sec && a.ctime.tv_nsec == b.ctime.tv_nsec));
}

static void child_signals(void)
{
    struct sigaction sa = {0};
    sa.sa_handler = SIG_DFL;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGHUP, &sa, NULL);
}

static int wait_for(
    pid_t pid,
    int *status)
{
    while (waitpid(pid, status, 0) < 0)
    {
        if (errno != EINTR)
            return -1;
        if (interrupted)
            kill(pid, SIGINT);
    }
    return 0;
}

static int exit_code(int status)
{
    if (WIFEXITED(status))
        return WEXITSTATUS(status);
    if (WIFSIGNALED(status))
        return 128 + WTERMSIG(status);
    return 1;
}

int main(
    int argc,
    char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return 2;
    }
    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO))
    {
        fprintf(stderr, "run this in an interactive terminal\n");
        return 1;
    }
    if (!file_stamp(argv[1]).exists)
    {
        fprintf(stderr, "cannot stat %s: %s\n", argv[1], strerror(errno));
        return 1;
    }

    struct sigaction sa = {0};
    sa.sa_handler = on_signal;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGHUP, &sa, NULL);

    char tmp[] = "/tmp/manlive.XXXXXX";
    int fd = mkstemp(tmp);
    if (fd < 0)
    {
        perror("mkstemp");
        return 1;
    }
    int result = 1;
    while (!interrupted)
    {
        struct stamp before = file_stamp(argv[1]);
        if (ftruncate(fd, 0) < 0 || lseek(fd, 0, SEEK_SET) < 0)
        {
            perror("temporary file");
            break;
        }
        pid_t man = fork();
        if (man < 0)
        {
            perror("fork"); break;
        }
        if (man == 0)
        {
            child_signals();
            if (dup2(fd, STDOUT_FILENO) < 0)
            {
                perror("dup2"); _exit(127);
            }
            close(fd);
            struct winsize ws;
            if (ioctl(STDERR_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col)
            {
                char width[16];
                snprintf(width, sizeof(width), "%u", (unsigned)ws.ws_col);
                setenv("MANWIDTH", width, 1);
            }
            setenv("MAN_KEEP_FORMATTING", "1", 1);
            execlp("man", "man", "-l", argv[1], (char *)NULL);
            perror("man");
            _exit(127);
        }
        int status;
        if (wait_for(man, &status) < 0)
        {
            perror("waitpid"); break;
        }
        if (interrupted)
            break;
        if (exit_code(status) != 0)
        {
            result = exit_code(status); break;
        }

        pid_t pager = fork();
        if (pager < 0)
        {
            perror("fork"); break;
        }
        if (pager == 0)
        {
            child_signals();
            close(fd);
            execlp("less", "less", "-K", "-R", tmp, (char *)NULL);
            perror("less");
            _exit(127);
        }
        int changed = 0;
        for (;;)
        {
            pid_t done = waitpid(pager, &status, WNOHANG);
            if (done == pager)
                break;
            if (done < 0 && errno != EINTR)
            {
                perror("waitpid"); goto cleanup;
            }
            if (interrupted || !same_stamp(before, file_stamp(argv[1])))
            {
                changed = !interrupted;
                if (kill(pager, SIGINT) < 0 && errno != ESRCH)
                    perror("kill");
                if (wait_for(pager, &status) < 0)
                {
                    perror("waitpid"); goto cleanup;
                }
                break;
            }
            struct timespec delay = {0, 200000000L};
            nanosleep(&delay, NULL);
        }
        if (interrupted)
            break;
        if (!changed)
        {
            result = exit_code(status); break;
        }
    }
    if (interrupted)
        result = 128 + interrupted;
cleanup:
    close(fd);
    unlink(tmp);
    return result;
}
