/*
 * hello-claude: print a greeting with the hostname, kernel release and uptime.
 *
 * SPDX-License-Identifier: MIT
 */
#include <errno.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <sys/utsname.h>

#ifndef HELLO_CLAUDE_VERSION
#error "HELLO_CLAUDE_VERSION must be defined by the build (the recipe passes PV)"
#endif

#define PROGRAM_NAME "hello-claude"
#define EXIT_USAGE 2

static void print_usage(FILE *stream)
{
    fprintf(stream,
            "Usage: " PROGRAM_NAME " [OPTION]\n"
            "Print a greeting with the hostname, kernel release and uptime.\n"
            "\n"
            "  -h, --help     print this help and exit\n"
            "  -V, --version  print the version and exit\n");
}

/* stdout is buffered, so write errors may only show up when it is flushed. */
static int finish_stdout(void)
{
    int failed = ferror(stdout);

    errno = 0;
    if (fclose(stdout) != 0)
        failed = 1;

    if (failed) {
        fprintf(stderr, PROGRAM_NAME ": cannot write to stdout: %s\n",
                errno ? strerror(errno) : "write error");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

static int print_greeting(void)
{
    struct utsname uts;
    struct sysinfo info;

    if (uname(&uts) != 0) {
        fprintf(stderr, PROGRAM_NAME ": uname: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }
    if (sysinfo(&info) != 0) {
        fprintf(stderr, PROGRAM_NAME ": sysinfo: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    long uptime = info.uptime;

    printf("Hello from Claude on %s!\n", uts.nodename);
    printf("Kernel: %s\n", uts.release);
    printf("Uptime: %ld days, %02ld:%02ld:%02ld\n", uptime / 86400,
           uptime / 3600 % 24, uptime / 60 % 60, uptime % 60);

    return finish_stdout();
}

int main(int argc, char *argv[])
{
    static const struct option options[] = {
        { "help", no_argument, NULL, 'h' },
        { "version", no_argument, NULL, 'V' },
        { NULL, 0, NULL, 0 },
    };
    int opt;

    while ((opt = getopt_long(argc, argv, "hV", options, NULL)) != -1) {
        switch (opt) {
        case 'h':
            print_usage(stdout);
            return finish_stdout();
        case 'V':
            printf(PROGRAM_NAME " %s\n", HELLO_CLAUDE_VERSION);
            return finish_stdout();
        default:
            /* getopt_long() has already printed the error. */
            print_usage(stderr);
            return EXIT_USAGE;
        }
    }

    if (optind < argc) {
        fprintf(stderr, PROGRAM_NAME ": unexpected argument '%s'\n", argv[optind]);
        print_usage(stderr);
        return EXIT_USAGE;
    }

    return print_greeting();
}
