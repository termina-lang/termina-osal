/**
 * @file
 * @ingroup termina__osal__api
 *
 * @brief Procedures of the `test_checks` resource of a test build.
 */

#ifndef TERMINA__TEST__CHECKS_H__
#define TERMINA__TEST__CHECKS_H__

#include <termina/types.h>
#include <termina/prelude.h>

/**
 * @brief Type of the objects of the test resources.
 */
typedef struct {
    termina__resource_lock_type_t _lock_type;
} termina__test__entry_t;

/**
 * @brief The `test_checks` object.
 */
extern termina__test__entry_t test_checks;

/**
 * @brief Fails when the condition is false.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] cond           Condition to check.
 */
extern void TestChecksEntry__check(const termina__event_t * const termina__ev,
                                   void * const termina__this,
                                   const _Bool cond);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_u8(const termina__event_t * const termina__ev,
                                         void * const termina__this,
                                         const uint8_t actual, const uint8_t expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_u16(const termina__event_t * const termina__ev,
                                          void * const termina__this,
                                          const uint16_t actual, const uint16_t expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_u32(const termina__event_t * const termina__ev,
                                          void * const termina__this,
                                          const uint32_t actual, const uint32_t expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_u64(const termina__event_t * const termina__ev,
                                          void * const termina__this,
                                          const uint64_t actual, const uint64_t expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_i8(const termina__event_t * const termina__ev,
                                         void * const termina__this,
                                         const int8_t actual, const int8_t expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_i16(const termina__event_t * const termina__ev,
                                          void * const termina__this,
                                          const int16_t actual, const int16_t expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_i32(const termina__event_t * const termina__ev,
                                          void * const termina__this,
                                          const int32_t actual, const int32_t expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_i64(const termina__event_t * const termina__ev,
                                          void * const termina__this,
                                          const int64_t actual, const int64_t expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_usize(const termina__event_t * const termina__ev,
                                            void * const termina__this,
                                            const size_t actual, const size_t expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_bool(const termina__event_t * const termina__ev,
                                           void * const termina__this,
                                           const _Bool actual, const _Bool expected);

/**
 * @brief Fails when the two values differ, and records both.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_char(const termina__event_t * const termina__ev,
                                           void * const termina__this,
                                           const char actual, const char expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_u8_at(const termina__event_t * const termina__ev,
                                            void * const termina__this,
                                            const size_t index,
                                            const uint8_t actual, const uint8_t expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_u16_at(const termina__event_t * const termina__ev,
                                             void * const termina__this,
                                             const size_t index,
                                             const uint16_t actual, const uint16_t expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_u32_at(const termina__event_t * const termina__ev,
                                             void * const termina__this,
                                             const size_t index,
                                             const uint32_t actual, const uint32_t expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_u64_at(const termina__event_t * const termina__ev,
                                             void * const termina__this,
                                             const size_t index,
                                             const uint64_t actual, const uint64_t expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_i8_at(const termina__event_t * const termina__ev,
                                            void * const termina__this,
                                            const size_t index,
                                            const int8_t actual, const int8_t expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_i16_at(const termina__event_t * const termina__ev,
                                             void * const termina__this,
                                             const size_t index,
                                             const int16_t actual, const int16_t expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_i32_at(const termina__event_t * const termina__ev,
                                             void * const termina__this,
                                             const size_t index,
                                             const int32_t actual, const int32_t expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_i64_at(const termina__event_t * const termina__ev,
                                             void * const termina__this,
                                             const size_t index,
                                             const int64_t actual, const int64_t expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_usize_at(const termina__event_t * const termina__ev,
                                               void * const termina__this,
                                               const size_t index,
                                               const size_t actual, const size_t expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_bool_at(const termina__event_t * const termina__ev,
                                              void * const termina__this,
                                              const size_t index,
                                              const _Bool actual, const _Bool expected);

/**
 * @brief Fails when the two values differ, and records both with the index.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] index          Index of the element checked.
 * @param[in] actual         Value obtained.
 * @param[in] expected       Value expected.
 */
extern void TestChecksEntry__check_eq_char_at(const termina__event_t * const termina__ev,
                                              void * const termina__this,
                                              const size_t index,
                                              const char actual, const char expected);

/**
 * @brief Fails when more than `max` has elapsed since `t0`, and records the
 *        time elapsed and `max`.
 *
 * A `t0` later than the current time counts as no time elapsed. On an
 * operating system without timing guarantees and without the test clock, the
 * function records the time elapsed without a verdict.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] t0             Start of the interval.
 * @param[in] max            Longest time allowed.
 */
extern void TestChecksEntry__check_elapsed(const termina__event_t * const termina__ev,
                                           void * const termina__this,
                                           const TimeVal t0,
                                           const TimeVal max);

/**
 * @brief Fails unconditionally.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 */
extern void TestChecksEntry__fail(const termina__event_t * const termina__ev,
                                  void * const termina__this);

/**
 * @brief Marks the progress of the current case or scenario.
 *
 * Every later failure records the step.
 *
 * @param[in] termina__ev    Pointer to the event that is being processed.
 * @param[in] termina__this  Pointer to the `test_checks` object.
 * @param[in] n              Number of the step.
 */
extern void TestChecksEntry__step(const termina__event_t * const termina__ev,
                                  void * const termina__this,
                                  const size_t n);

#endif // TERMINA__TEST__CHECKS_H__
