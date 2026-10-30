#ifndef TERMINA__SHARED__EXCEPT_H__
#define TERMINA__SHARED__EXCEPT_H__

#include <termina.h>

typedef struct {

    termina__id_t emitter_id;
    termina__system_except_connection_t connection;

} termina__emitter_system_except_t;

extern termina__emitter_system_except_t system_except;

/**
 * \brief Initializes the system exception emitter. This function is implemented
 *        for each operating system.
 */
void termina__os__except__init_emitter(void);

/**
 * \brief Tells the operating system which exception ends the system, for the
 *        back-ends that report it when they stop. It is called once the
 *        quiesce has finished, on every raise: the first cause is the one that
 *        counts. This function is implemented for each operating system.
 *
 * @param[in] variant  the exception.
 */
void termina__os__except__set_cause(const termina__enum__Exception_t variant);

/**
 * \brief Raises the exception EActionFailure for the action of a handler that
 *        returned a failure.
 *
 * A handler has a single sink port, so the port is always 0.
 *
 * @param[in] handler_id  identifier of the handler.
 * @param[in] error_code  the value of the failure.
 */
_Noreturn void termina__shared__except__handler_failure(const termina__id_t handler_id,
                                              const int32_t error_code);


#endif // TERMINA__SHARED__EXCEPT_H__

