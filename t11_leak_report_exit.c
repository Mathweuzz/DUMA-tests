// T11 — Leak: deixar alocações sem free e observar o relatório (C99 estrito)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *c99_strdup(const char *s) {          // versão portátil
    size_t n = strlen(s) + 1;
    char *p = (char*)malloc(n);
    if (p) memcpy(p, s, n);
    return p;
}

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile com -std=c99 (199901L)."
#endif
    char *p1 = malloc(128);               // leak 1
    char *p2 = calloc(64, 1);             // leak 2
    char *p3 = c99_strdup("leak via strdup"); // leak 3

    if (!p1 || !p2 || !p3) { perror("alloc"); return 1; }
    memset(p1, 0xAA, 128);
    memset(p2, 0xBB, 64);

    printf("[T11] Alocou p1=%p, p2=%p, p3=%p e NÃO vai dar free.\n",
           (void*)p1, (void*)p2, (void*)p3);
    printf("[T11] Ao terminar, o DUMA deve reportar leaks (se leak detection estiver ativo).\n");
    return 0; // sem free de propósito
}