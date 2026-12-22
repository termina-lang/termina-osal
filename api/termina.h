/**
 * @file
 * @ingroup termina__osal__api
 *
 * @brief Main header of the OSAL, which includes the interfaces that the
 *        generated code uses.
 */

#ifndef TERMINA_H__
#define TERMINA_H__

/* Configuration of the platform: its number of cores (TERMINA__PLATFORM__CORES) */
#include "platform.h"

/* termina common types */
#include <termina/types.h>

/* Termina floating point types and bit reinterpretation */
#include <termina/float.h>

/* Termina operating system-dependent types */
#include <termina/prelude.h>

/* Termina run-time check interface */
#include <termina/check.h>

/* Termina coverage: placement of the flags and witness */
#include <termina/coverage.h>

/* Termina execution trace: instrumentation points */
#include <termina/trace.h>

/* Termina resource locking interface */
#include <termina/lock.h>

/* Termina mutex interface */
#include <termina/mutex.h>

/* Termina pool management interface */
#include <termina/pool.h>

/* Termina deque interface */
#include <termina/deque.h>

/* Termina task management interface */
#include <termina/task.h>

/* Termina message queue management interface */
#include <termina/msg_queue.h>

/* Termina periodic timer management interface */
#include <termina/periodic_timer.h>

/* Termina interrupt management interface */
#include <termina/interrupt.h>

/* Termina system initialization interface */
#include <termina/system_init.h>

/* Termina application interface */
#include <termina/app.h>

/* Termina executive interface */
#include <termina/exec.h>

/* Termina exception management */
#include <termina/except.h>

/* Termina System API */
#include <termina/system/system.h>
#include <termina/system/sys_time.h>
#include <termina/system/sys_print.h>
#include <termina/system/sys_read.h>
#include <termina/system/sys_file.h>

/* Termina test runtime, only in a test build */
#if defined(TERMINA__TEST)
#include <termina/test/test.h>
#include <termina/test/checks.h>
#include <termina/test/clock.h>
#include <termina/test/pool.h>
#include <termina/test/channel.h>
#include <termina/test/emitter.h>
#include <termina/test/scenario.h>
#endif

#endif // TERMINA_H__
