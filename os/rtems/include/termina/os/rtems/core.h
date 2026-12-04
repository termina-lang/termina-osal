#ifndef TERMINA__OS__RTEMS__CORE_H__
#define TERMINA__OS__RTEMS__CORE_H__

#include <termina.h>

#include <rtems.h>

#if defined(RTEMS_SMP)

/**
 * \brief A function that Init runs on a given core through
 *        termina__rtems__core__run. It must be short and never block.
 *
 * @param[in]  arg     its data.
 * @param[out] status  its result.
 */
typedef void (*termina__rtems__core__fn_t)(void * const arg,
                                           termina__error_code_t * const status);

/**
 * \brief Starts one helper task on each core but core 0, before
 *        termina__app__init. Each helper holds its core, at the highest
 *        priority of an application task, and runs what Init asks for until
 *        termina__rtems__core__release. Each start sends one inter-processor
 *        interrupt: the only ones of the initialization.
 *
 * @param[out] status  termina__error__os_failure if RTEMS refuses to create,
 *                     move or start a helper; termina__error__none otherwise.
 */
void termina__rtems__core__start_helpers(termina__error_code_t * const status);

/**
 * \brief Runs fn(arg) on a core and returns when it has finished: directly on
 *        core 0, where Init runs, and through the helper of any other core.
 *        Used for what RTEMS ties to the core that creates it (a Ceiling
 *        mutex, a timer) and to start the tasks of each core.
 *
 * Only Init calls it, one request at a time, and it waits with interrupts
 * enabled and no lock held: if the helper's core fails, the shutdown request
 * of its quiesce reaches core 0.
 *
 * @param[in]  core    the core, below CORES_NUM.
 * @param[in]  fn      the function.
 * @param[in]  arg     its data, read and written by the helper while Init
 *                     waits.
 * @param[out] status  the status of fn; termina__error__os_failure if the
 *                     helper does not answer in time (its core is stuck or
 *                     never started).
 */
void termina__rtems__core__run(const termina__core_t core,
                               const termina__rtems__core__fn_t fn,
                               void * const arg,
                               termina__error_code_t * const status);

/**
 * \brief Every helper leaves its core and deletes itself: each core then runs
 *        its highest-priority task. Init calls it at the end of a
 *        successful initialization. After a failure the helpers are not
 *        released: the quiesce parks them.
 */
void termina__rtems__core__release(void);

#endif

#endif // TERMINA__OS__RTEMS__CORE_H__
