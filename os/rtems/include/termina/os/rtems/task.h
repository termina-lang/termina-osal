#ifndef TERMINA__OS__RTEMS__TASK_H__
#define TERMINA__OS__RTEMS__TASK_H__

#include <termina.h>

#include <rtems.h>

/**
 * \brief Finds the Termina task created with a given RTEMS identifier.
 *
 * @param[in] rtems_task_id  Identifier of the task in RTEMS.
 *
 * @return The identifier of the task, or TERMINA__ID__INVALID when no task of
 *         the application has that RTEMS identifier.
 */
termina__id_t termina__rtems__task__find_task(const rtems_id rtems_task_id);

#if defined(RTEMS_SMP)

/**
 * \brief Moves the calling task to the scheduler of a core, keeping its
 *        priority. When it returns, the caller runs on that core.
 *
 * Init uses it during termina__app__init for the objects that RTEMS ties to
 * the core that creates them (a Ceiling mutex belongs to the scheduler of its
 * creator). Init stays on that core and moves back to core 0 only before
 * termina__app__start. Moving to the current core does nothing. The caller
 * must hold no mutex.
 *
 * @param[in]  core    the core, below TERMINA__APP_CONFIG__CORES.
 * @param[out] status  termina__error__os_failure if RTEMS refuses or the
 *                     caller does not end up on core; termina__error__none
 *                     otherwise.
 */
void termina__rtems__task__move_self(const termina__core_t core,
                                     termina__error_code_t * const status);

#endif

#endif // TERMINA__OS__RTEMS__TASK_H__
