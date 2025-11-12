#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdint.h>

typedef void *(*malloc_t)(size_t);
static malloc_t real_malloc = NULL;

/* simple itoa for positive numbers into buffer, returns length */
static int utoa_dec(char *buf, size_t v) {
    char tmp[32];
    int i = 0;
    if (v == 0) { buf[0] = '0'; return 1; }
    while (v) {
        tmp[i++] = '0' + (v % 10);
        v /= 10;
    }
    int len = 0;
    while (i--) buf[len++] = tmp[i];
    return len;
}

__attribute__((constructor))
static void init_malloc_hook(void) {
    real_malloc = (malloc_t)dlsym(RTLD_NEXT, "malloc");
    /* dlsym could return NULL — that's handled later */
}

void *malloc(size_t size) {
    if (!real_malloc) {
        real_malloc = (malloc_t)dlsym(RTLD_NEXT, "malloc");
        if (!real_malloc) {
            /* if we can't resolve, return NULL so caller sees failure */
            return NULL;
        }
    }

    char buf[64];
    int p = 0;
    const char *msg1 = "Intercepted malloc(";
    const char *msg2 = ") bytes\n";
    while (msg1[p] != '\0') p++; /* make p nonzero, then overwrite below */
    /* build message without using stdio */
    int idx = 0;
    for (const char *s = msg1; *s; ++s) buf[idx++] = *s;
    idx += utoa_dec(buf + idx, size);
    for (const char *s = msg2; *s; ++s) buf[idx++] = *s;
    /* write to stderr (fd 2) — write is async-signal-safe and won't call malloc */
    write(2, buf, idx);

    return real_malloc(size);
}
