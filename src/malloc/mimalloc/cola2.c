/*
 * Some glue for mimalloc on musl.
 * Originally made by Nina Kolesová (q66) as a single file for mimalloc.
 * Adapted for musl 1.2.6 by Luiz Antônio Rangel (takusuman).
 */

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"

#include <stddef.h>

/* chimera entrypoints */
extern int __malloc_replaced;
extern int __aligned_alloc_replaced;

void __malloc_init(void) {
	_mi_auto_process_init();
}

/* we have nothing to do here, mimalloc is lock-free */
void __malloc_atfork(int who) {
	if (who < 0) {
	/* disable */
	} else {
	/* enable */
	}
}

/* we have no way to implement this AFAICT */
void __malloc_donate(char *a, char *b) { (void)a; (void)b; }

void *__libc_malloc_impl(size_t len) {
	return mi_malloc(len);
}
