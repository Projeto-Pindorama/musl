/*
 * Some glue for mimalloc on musl.
 * Originally made by Nina Kolesová (q66) as a single file for mimalloc.
 * Adapted for musl 1.2.6 by Luiz Antônio Rangel (takusuman) and
 * posteriorly corrected by Daan Leijen (daanx).
 */

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"

#include <unistd.h> /* For the syscall macro. */
#include "dynlink.h"
#include "pthread_impl.h"

void * const __malloc_tls_default = (void *)&_mi_theap_empty;

void __malloc_init(void) {
	_mi_auto_process_init();
}

/*
 * Configuration for mimalloc, since we're
 * steam-rolling over its build system.
 */
#define MI_LIBC_MUSL                1
#define MI_TLS_MODEL_FIXED          1
#define MI_PRIM_THREAD_POINTER()    ((void**)__pthread_self())
#define MI_TLS_MODEL_FIXED_DEFAULT  ((int)(offsetof(struct pthread, malloc_tls) / sizeof(void*)))
#define MI_TLS_MODEL_FIXED_CACHED   (MI_TLS_MODEL_FIXED_DEFAULT + 1)
#define MI_PRIM_THREAD_ID()         ((size_t)__pthread_self()->malloc_tls[2])
#define MI_PRIM_HAS_PROCESS_ATTACH  1       /* we call _mi_auto_process_init ourselves */
#define MI_NO_GETENV		    1
#define MI_MALLOC_OVERRIDE          1       /* provides malloc, free, ..., and __libc_malloc etc. */
#define MI_ENV_PREFIX               "MUSL"  /* read options as MUSL_MIMALLOC_<option> */

/* Pull mimalloc's own source. */
#include "static.c" 

/* we have no way to implement this AFAICT */
void __malloc_donate(char *a, char *b) { (void)a; (void)b; }
