#include <stdint.h>
#include "console.h"

__attribute__((weak)) int console_write(const char *buf, int len) {
    (void)buf;
    return len;
}

int _write(int fd, char *ptr, int len) { (void)fd; return console_write(ptr, len); }
int _read(int fd, char *ptr, int len)  { (void)fd; (void)ptr; (void)len; return 0; }
int _close(int fd)                     { (void)fd; return -1; }
int _fstat(int fd, void *st)           { (void)fd; (void)st; return 0; }
int _isatty(int fd)                    { (void)fd; return 1; }
int _lseek(int fd, int p, int d)       { (void)fd; (void)p; (void)d; return 0; }