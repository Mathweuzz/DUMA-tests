// T03 — Small overrun (off-by-one) em C99 estrito
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    const size_t n = 17;           // tamanho propositalmente “ruim” p/ alinhamento padrão
    char *p = malloc(n);
    if (!p) { perror("malloc"); return 1; }

    memset(p, 'A', n);

    // Só para fins de ilustração (endereços ajudam a entender alinhamento)
    printf("[T03] bloco @ %p, tamanho %zu. Vou escrever 1 byte ALÉM do fim.\n", (void*)p, n);
    fflush(stdout);

    volatile char *q = p;          // evita otimização agressiva
    q[n] = 'Z';                    // BUG: 1 byte além do fim (off-by-one)

    // Se DUMA estiver “folgado” no alinhamento, talvez NÃO quebre aqui.
    // Com DUMA_ALIGNMENT=1, a chance de SIGSEGV sobe muito.
    printf("[T03] (inesperado) terminou sem falha\n");
    free(p);
    return 0;
}
