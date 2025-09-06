// T10 — Stale pointer após realloc mover o bloco (C99 estrito)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void touch(volatile char *x) { *x = 'X'; }

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    size_t n = 64;
    char *p = malloc(n);
    if (!p) { perror("malloc"); return 1; }
    memset(p, 'A', n);

    char *old = p;                           // alias antigo
    size_t newn = 8*1024*1024 + 123;         // crescer MUITO para forçar "move"
    printf("[T10] old=%p n=%zu -> realloc(newn=%zu)\n", (void*)old, n, newn);

    p = realloc(p, newn);
    if (!p) { perror("realloc"); return 1; }
    printf("[T10] novo p=%p (moved? %s)\n", (void*)p, (p != old ? "sim" : "não"));

    // Se moveu, 'old' ficou obsoleto (deve estar protegido pelo DUMA após o free interno):
    printf("[T10] Vou ACESSAR o ponteiro antigo (stale): old[0] = 'X'...\n");
    fflush(stdout);

    touch((volatile char*)old);              // BUG: acesso ao ponteiro antigo

    // Se DUMA estiver ativo e o bloco antigo foi liberado/mapeado como protegido,
    // não chegaremos aqui.
    printf("[T10] (inesperado) terminou sem falha; talvez o realloc não tenha movido.\n");
    // Evita leak no caminho “feliz”
    free(p);
    return 0;
}