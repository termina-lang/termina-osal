#ifndef TERMINA__MUTEX_H__
#define TERMINA__MUTEX_H__

#include "config.h"
#include "platform.h"

#include <termina/types.h>
#include <termina/task.h>

/**
 * \brief Mutex locking protocol.
 */
typedef enum {

    MutexProtocol__Ceiling,
    MutexProtocol__MrsP

} termina__enum__MutexProtocol_t;

typedef struct {

    termina__task_prio_t _0;

} termina__enum__MutexProtocol__Ceiling_params_t;

/**
 * \brief Ceilings of a mutex used from several cores (Multiprocessor
 *        Resource Sharing Protocol): one per core, index = core.
 */
typedef struct {

    termina__task_prio_t _0[CORES_NUM];

} termina__enum__MutexProtocol__MrsP_params_t;

typedef struct {

    termina__enum__MutexProtocol_t _variant;
    termina__enum__MutexProtocol__Ceiling_params_t Ceiling;
    termina__enum__MutexProtocol__MrsP_params_t MrsP;

} MutexProtocol;

/**
 * \brief Initializes a mutex.
 *
 * @param[in]  mutex_id  the mutex to initialize.
 * @param[in]  protocol  the locking protocol: Ceiling when every user runs on
 *                       the same core, MrsP when they run on several.
 * @param[in]  core      the core of every user of a Ceiling mutex (0 without
 *                       SMP); not used by MrsP.
 * @param[out] status    Success if the resource was initialized successfully or
 *                       an error otherwise.
 */
void termina__mutex__init(const termina__id_t mutex_id,
                           const MutexProtocol protocol,
                           const termina__core_t core,
                           termina__error_code_t * const status);

/**
 * \brief Locks a mutex.
 * 
 * This function is used to lock a mutex-protected resource. If the mutex is already
 * locked, the task is blocked until the mutex is unlocked.
 * 
 * The function can be called from tasks only.
 *
 * @param[in]   mutex_id  the identifier of the mutex.
 * @param[out]  status    Success if the resource was locked successfully or an error
 *                        otherwise.  
 */
void termina__mutex__lock(const termina__id_t mutex_id,
                           termina__error_code_t * const status);

/**
 * \brief Unlocks a previously locked mutex-protected resource.
 * 
 * This function is used to unlock a mutex-protected resource. The resource must have
 * been previously locked by the same task.
 * 
 * The function can be called from tasks only.
 *
 * @param[in]  mutex_id  the identifier of the mutex.
 * @param[out] status    Success if the resource was unlocked successfully or an error
 *                       otherwise.
 */
void termina__mutex__unlock(const termina__id_t mutex_id,
                             termina__error_code_t * const status);

#endif // TERMINA__MUTEX_H__
