/**
 * @file
 * @ingroup termina__osal__api
 *
 * @brief Files of the host, which only the POSIX back end has.
 *
 * Each operation opens the file and closes it before it returns, and works only
 * on regular files. A path without '\0' inside its array, too long, or with a
 * part that is not a directory fails with InvalidPath.
 */

#ifndef TERMINA__SYSTEM__SYS_FILE_H__
#define TERMINA__SYSTEM__SYS_FILE_H__

#include <termina/types.h>
#include <termina/prelude.h>

#ifndef TERMINA__SYS_FILE__PATH_SIZE
#define TERMINA__SYS_FILE__PATH_SIZE 256
#endif

#ifndef TERMINA__SYS_FILE__BUFFER_SIZE
#define TERMINA__SYS_FILE__BUFFER_SIZE 4096
#endif

/**
 * @brief Enumeration of the possible variants of the SysFileError type.
 */
typedef enum {
    SysFileError__NotFound,
    SysFileError__NotRegular,
    SysFileError__AccessDenied,
    SysFileError__InvalidPath,
    SysFileError__InvalidOffset,
    SysFileError__InvalidNumOfBytes,
    SysFileError__IOError
} termina__enum__SysFileError_t;

/**
 * @brief Structure that implements the SysFileError type, the error of an
 *        operation on a file.
 */
typedef struct {
    termina__enum__SysFileError_t _variant;
} SysFileError;

/**
 * @brief Parameters of the variant Failure of Status<SysFileError>.
 */
typedef struct {
    SysFileError _0;
} termina__enum__Status__SysFileError__Failure_params_t;

/**
 * @brief Structure that implements the Status<SysFileError> type.
 */
typedef struct {
    termina__enum__Status__SysFileError__Failure_params_t Failure;
    termina__enum__Status_t _variant;
} Status__SysFileError;

/**
 * @brief Gets the size of a file.
 *
 * @param[in]  termina__ev    Pointer to the event that is being processed.
 * @param[in]  termina__this  Pointer to the system entry.
 * @param[in]  path           Path of the file, ended with '\0'.
 * @param[out] size           Size of the file, in octets.
 * @param[out] status         Result of the operation.
 */
extern void SystemEntry__file_size(const termina__event_t * const termina__ev,
                                   void * const termina__this,
                                   const char path[TERMINA__SYS_FILE__PATH_SIZE],
                                   size_t * const size,
                                   Status__SysFileError * const status);

/**
 * @brief Reads a file from an offset, until num_of_bytes octets are read or the
 *        file ends.
 *
 * An offset at the end of the file reads no octet. An offset beyond the end of
 * the file, or whose last octet to read does not fit in an off_t, fails with
 * InvalidOffset.
 *
 * @param[in]  termina__ev    Pointer to the event that is being processed.
 * @param[in]  termina__this  Pointer to the system entry.
 * @param[in]  path           Path of the file, ended with '\0'.
 * @param[in]  offset         Offset of the first octet to read.
 * @param[out] data           Octets read.
 * @param[in]  num_of_bytes   Number of octets to read, at most
 *                            TERMINA__SYS_FILE__BUFFER_SIZE, or the operation
 *                            fails with InvalidNumOfBytes.
 * @param[out] read_bytes     Number of octets read.
 * @param[out] status         Result of the operation.
 */
extern void SystemEntry__read_file(const termina__event_t * const termina__ev,
                                   void * const termina__this,
                                   const char path[TERMINA__SYS_FILE__PATH_SIZE],
                                   const size_t offset,
                                   uint8_t data[TERMINA__SYS_FILE__BUFFER_SIZE],
                                   const size_t num_of_bytes,
                                   size_t * const read_bytes,
                                   Status__SysFileError * const status);

/**
 * @brief Creates an empty file, or empties a file that exists.
 *
 * @param[in]  termina__ev    Pointer to the event that is being processed.
 * @param[in]  termina__this  Pointer to the system entry.
 * @param[in]  path           Path of the file, ended with '\0'.
 * @param[out] status         Result of the operation.
 */
extern void SystemEntry__create_file(const termina__event_t * const termina__ev,
                                     void * const termina__this,
                                     const char path[TERMINA__SYS_FILE__PATH_SIZE],
                                     Status__SysFileError * const status);

/**
 * @brief Appends octets at the end of a file that exists.
 *
 * @param[in]  termina__ev    Pointer to the event that is being processed.
 * @param[in]  termina__this  Pointer to the system entry.
 * @param[in]  path           Path of the file, ended with '\0'.
 * @param[in]  data           Octets to append.
 * @param[in]  num_of_bytes   Number of octets of data to append, at most
 *                            TERMINA__SYS_FILE__BUFFER_SIZE, or the operation
 *                            fails with InvalidNumOfBytes.
 * @param[out] status         Result of the operation.
 */
extern void SystemEntry__append_file(const termina__event_t * const termina__ev,
                                     void * const termina__this,
                                     const char path[TERMINA__SYS_FILE__PATH_SIZE],
                                     const uint8_t data[TERMINA__SYS_FILE__BUFFER_SIZE],
                                     const size_t num_of_bytes,
                                     Status__SysFileError * const status);

#endif // TERMINA__SYSTEM__SYS_FILE_H__
