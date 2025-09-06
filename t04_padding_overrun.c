// T04 — Overrun "no padding": demonstra limitação e como revelar (C99 estrito)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    // Tamanho "ruim" para provocar padding quando alinhado a sizeof(int)
    const size_t n = 17;              // com alinhamento 4, vira 20 (exemplo típico em x86_64)
    char *p = malloc(n);
    if (!p) { perror("malloc"); return 1; }
    memset(p, 'A', n);

    printf("[T04] ptr=%p, n=%zu. Vou escrever 2 bytes ALÉM do fim.\n", (void*)p, n);
    fflush(stdout);

    volatile char *q = p;             // evita otimização agressiva
    q[n]   = 'X';                     // BUG 1: 1 byte além
    q[n+1] = 'Y';                     // BUG 2: 2 bytes além (ainda pequeno)

    // Com alinhamento padrão, isso pode NÃO atingir a página protegida e "passar".
    // Agora liberamos só para completar o fluxo:
    free(p);

    printf("[T04] (atenção) Se isso NÃO quebrou, é porque o overrun ficou no padding.\n");
    printf("     Rode novamente com DUMA_ALIGNMENT=0 para forçar a detecção.\n");
    return 0;
}