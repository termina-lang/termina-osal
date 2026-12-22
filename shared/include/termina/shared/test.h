/**
 * @file
 * @ingroup termina__osal__shared
 *
 * @brief Writing of the record of a test and test operations that each
 *        operating system implements.
 */

#ifndef TERMINA__SHARED__TEST_H__
#define TERMINA__SHARED__TEST_H__

#include <termina.h>

/**
 * @brief Writes a record in the area of the test.
 *
 * The record is written whole or not at all: when it does not fit, the
 * function sets `TERMINA__TEST__FLAG_OVERFLOW` and writes nothing.
 *
 * @param[in]  record  Bytes of the record, starting with its tag.
 * @param[in]  size    Number of bytes of the record.
 */
void termina__shared__test__write(const uint8_t * const record, const size_t size);

/**
 * @brief Counts a check that passed.
 */
void termina__shared__test__pass(void);

/**
 * @brief Counts a check that failed and writes its record.
 *
 * The record carries the tag, the last step, the address of the call, the
 * index when there is one and, when `size` is not zero, the value obtained
 * and the value expected.
 *
 * @param[in]  tag       Tag of the failure.
 * @param[in]  where     Return address of the check.
 * @param[in]  index     Pointer to the index of the check, or `NULL`.
 * @param[in]  actual    Pointer to the value obtained, or `NULL`.
 * @param[in]  expected  Pointer to the value expected, or `NULL`.
 * @param[in]  size      Bytes of each value, at most `sizeof(TimeVal)`.
 */
void termina__shared__test__fail(const termina__test__tag_t tag,
                                 const void * const where,
                                 const size_t * const index,
                                 const void * const actual,
                                 const void * const expected,
                                 const size_t size);

/**
 * @brief Writes the record of a measurement, which counts as no check.
 *
 * The record has the layout of a failure: the tag, the last step, the address
 * of the call and the two values.
 *
 * @param[in]  tag       Tag of the measurement.
 * @param[in]  where     Return address of the check.
 * @param[in]  actual    Pointer to the value measured.
 * @param[in]  expected  Pointer to the bound of the check.
 * @param[in]  size      Bytes of each value, at most `sizeof(TimeVal)`.
 */
void termina__shared__test__measure(const termina__test__tag_t tag,
                                    const void * const where,
                                    const void * const actual,
                                    const void * const expected,
                                    const size_t size);

/**
 * @brief Gets the time of the test clock.
 *
 * @param[out]  now  Time of the test clock.
 */
void termina__shared__test__clock_get(TimeVal * const now);

/**
 * @brief Tells whether the operating system gives a verdict on time.
 *
 * Without the test clock, `check_elapsed` only fails on an operating system
 * with timing guarantees, and on any other it writes a measurement.
 *
 * @return True when `check_elapsed` can fail.
 */
_Bool termina__os__test__has_timing(void);

/**
 * @brief Sets the last step of the current case or scenario.
 *
 * @param[in]  n  Number of the step.
 */
void termina__shared__test__step(const size_t n);

/**
 * @brief Records the first call to `finish()` of a concurrent test.
 *
 * The function writes the `FINISH` record and sets the finished flag of the
 * header, unless the flag is already set.
 *
 * @return True on the first call, false on every later one.
 */
_Bool termina__shared__test__finish(void);

/**
 * @brief Gets the header and the area of the record.
 *
 * @param[out]  header  Pointer to the header of the record.
 * @param[out]  area    Pointer to the start of the record area.
 */
void termina__os__test__open(termina__test__header_t ** const header,
                             uint8_t ** const area);

/**
 * @brief Stops the machine without restarting it.
 */
_Noreturn void termina__os__test__halt(void);

#endif // TERMINA__SHARED__TEST_H__
