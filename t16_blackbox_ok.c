// T16-ok — Aloca/usa/libera corretamente (C99 estrito)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    char *p = malloc(32);
    if (!p) { perror("malloc"); return 1; }
    memset(p, 'K', 32);
    printf("[T16-ok] OK: vou dar free.\n");
    free(p);
    return 0;
}