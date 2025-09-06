// T15 — Use-after-free entre threads (C99 estrito)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

static volatile char *gptr = NULL;

static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  cv  = PTHREAD_COND_INITIALIZER;
static int freed = 0; // sinaliza que o free ocorreu

static void *thr_free(void *arg) {
    (void)arg;
    printf("[T15] [A] free(gptr) agora.\n");
    free((void*)gptr);              // libera o bloco
    pthread_mutex_lock(&mtx);
    freed = 1;                      // sinaliza para o leitor
    pthread_cond_broadcast(&cv);
    pthread_mutex_unlock(&mtx);
    return NULL;
}

static void *thr_read(void *arg) {
    (void)arg;
    pthread_mutex_lock(&mtx);
    while (!freed) pthread_cond_wait(&cv, &mtx); // espera até A liberar
    pthread_mutex_unlock(&mtx);

    printf("[T15] [B] Vou LER gptr[0] após free (deve falhar com DUMA).\n");
    volatile char x = gptr[0];      // BUG: use-after-free
    (void)x;
    printf("[T15] (inesperado) leu sem falhar: x=%d\n", (int)x);
    return NULL;
}

int main(void) {
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 199901L
# error "Compile estritamente com -std=c99 (199901L)."
#endif
    size_t n = 64;
    char *p = malloc(n);
    if (!p) { perror("malloc"); return 1; }
    memset(p, 'A', n);
    gptr = p;

    pthread_t ta, tb;
    if (pthread_create(&ta, NULL, thr_free, NULL) != 0) { perror("pthread_create"); return 1; }
    if (pthread_create(&tb, NULL, thr_read, NULL) != 0) { perror("pthread_create"); return 1; }

    pthread_join(ta, NULL);
    pthread_join(tb, NULL);

    printf("[T15] (fim)\n");
    return 0;
}