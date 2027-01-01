//go:build musl

// The Go runtime built with `-buildmode=c-shared` expects that constructors in .init_array receive argc, argv and envp.
// Only glibc passes them. musl passes nothing, so the runtime reads garbage and crashes with SEGV.
//
// musl.ld moves the constructor of the Go runtime to another section, and it's called here with valid arguments.
//
// c.f. https://github.com/golang/go/issues/13492

#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef void (*go_init_func)(int argc, char **argv, char **envp);

// Defined in musl.ld
extern go_init_func go_gem_init_array_start[] __attribute__((visibility("hidden")));
extern go_init_func go_gem_init_array_end[] __attribute__((visibility("hidden")));

static char *
duplicate_string(const char *str)
{
    char *copied = strdup(str);

    if (copied == NULL) {
        abort();
    }
    return copied;
}

// Read arguments of the current process separated by NUL. The result always ends with NUL.
// Returns NULL when they can't be read (e.g. /proc isn't mounted).
static char *
read_cmdline(size_t *length)
{
    size_t capacity = 4096;
    size_t size = 0;
    ssize_t count;
    int fd = open("/proc/self/cmdline", O_RDONLY | O_CLOEXEC);

    if (fd < 0) {
        return NULL;
    }

    char *buffer = malloc(capacity);

    if (buffer == NULL) {
        abort();
    }

    // 1 byte is reserved for the last NUL
    while ((count = read(fd, buffer + size, capacity - size - 1)) != 0) {
        if (count < 0) {
            if (errno == EINTR) {
                continue;
            }
            size = 0;
            break;
        }

        size += (size_t)count;
        if (size == capacity - 1) {
            capacity *= 2;
            buffer = realloc(buffer, capacity);
            if (buffer == NULL) {
                abort();
            }
        }
    }
    close(fd);

    if (size == 0) {
        free(buffer);
        return NULL;
    }

    if (buffer[size - 1] != '\0') {
        buffer[size++] = '\0';
    }

    *length = size;
    return buffer;
}

__attribute__((constructor)) static void
init_go_runtime(void)
{
    size_t cmdline_length = 0;
    char *cmdline = read_cmdline(&cmdline_length);

    if (cmdline == NULL) {
        cmdline = duplicate_string(program_invocation_name != NULL ? program_invocation_name : "");
        cmdline_length = strlen(cmdline) + 1;
    }

    size_t arg_count = 0;

    for (size_t i = 0; i < cmdline_length; i++) {
        if (cmdline[i] == '\0') {
            arg_count++;
        }
    }

    size_t env_count = 0;

    while (environ != NULL && environ[env_count] != NULL) {
        env_count++;
    }

    // Same layout as the initial stack of a process: argv, NULL, envp, NULL, auxv.
    // auxv is empty (AT_NULL), so the runtime reads /proc/self/auxv instead.
    // These are never freed because the runtime keeps referring to them.
    char **args = calloc(arg_count + 1 + env_count + 1 + 2, sizeof(char *));

    if (args == NULL) {
        abort();
    }

    char *arg = cmdline;

    for (size_t i = 0; i < arg_count; i++) {
        args[i] = arg;
        arg += strlen(arg) + 1;
    }

    char **envp = args + arg_count + 1;

    for (size_t i = 0; i < env_count; i++) {
        envp[i] = duplicate_string(environ[i]);
    }

    for (go_init_func *func = go_gem_init_array_start; func < go_gem_init_array_end; func++) {
        (*func)((int)arg_count, args, envp);
    }
}
