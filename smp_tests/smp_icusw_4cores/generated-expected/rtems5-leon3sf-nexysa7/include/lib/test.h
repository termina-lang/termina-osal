#ifndef LIB__TEST_H__
#define LIB__TEST_H__

#include <termina.h>

#include "option.h"
#include "status.h"

uint32_t test_core(void);

void test_expect_core(const uint32_t kind, const uint32_t expected,
                      const uint32_t tag);

void test_check(const _Bool ok, const uint32_t tag);

void test_log(const uint32_t tag, const uint32_t value);

void test_done(const uint32_t id);

void test_note(const uint32_t tag, const uint32_t value);

void test_raise_irq(const uint32_t n);

uint32_t test_processors(void);

_Bool test_partitioned_schedulers(void);

void test_spin(const uint32_t loops);

size_t test_opaque(const size_t value);

void test_except_mark(void);

void test_bench_mutex(const uint32_t mutex_id, const uint32_t ceiling,
                      const uint32_t loops, const uint32_t tag);

void test_fatal_raise(void);

void test_fatal_peer(void);

void test_fatal_handler(void);

#endif
