/**
 * @file
 * @ingroup termina__osal__os
 *
 * @brief Files of the host, which only the POSIX back end has.
 *
 * Every file is opened with O_NONBLOCK, so that opening a FIFO or a device does
 * not wait, and is rejected after the open unless it is a regular file.
 */

#include <termina.h>

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

// Largest value of off_t, a signed integer type that POSIX gives no maximum for.
#define TERMINA__POSIX__SYS_FILE__OFF_MAX \
    ((((uintmax_t)1U) << ((sizeof(off_t) * 8U) - 1U)) - 1U)

// The error of a failed call, from its errno.
static termina__enum__SysFileError_t termina__posix__sys_file__error(const int error) {

    termina__enum__SysFileError_t file_error = SysFileError__IOError;

    if (ENOENT == error) {

        file_error = SysFileError__NotFound;

    } else if ((EACCES == error) || (EPERM == error)) {

        file_error = SysFileError__AccessDenied;

    } else if ((ENAMETOOLONG == error) || (ENOTDIR == error)) {

        file_error = SysFileError__InvalidPath;

    } else if (EISDIR == error) {

        file_error = SysFileError__NotRegular;

    } else {

        // Any other error of the system.

    }

    return file_error;

}

static void termina__posix__sys_file__fail(Status__SysFileError * const status,
                                           const termina__enum__SysFileError_t file_error) {

    status->_variant = Status__Failure;
    status->Failure._0._variant = file_error;

    return;

}

// Whether the path ends with '\0' inside its array.
static _Bool termina__posix__sys_file__valid_path(const char path[TERMINA__SYS_FILE__PATH_SIZE]) {

    return NULL != memchr(path, '\0', TERMINA__SYS_FILE__PATH_SIZE);

}

// Opens a regular file with the flags given and gives its status, or gives -1
// and the error.
static int termina__posix__sys_file__open(const char path[TERMINA__SYS_FILE__PATH_SIZE],
                                          const int flags,
                                          struct stat * const st,
                                          Status__SysFileError * const status) {

    int fd = -1;

    if (false == termina__posix__sys_file__valid_path(path)) {

        termina__posix__sys_file__fail(status, SysFileError__InvalidPath);

    } else {

        fd = open(path, flags | O_NONBLOCK | O_NOCTTY, (mode_t)0644);

        if (fd < 0) {

            termina__posix__sys_file__fail(status, termina__posix__sys_file__error(errno));

        } else {

            if (0 != fstat(fd, st)) {

                termina__posix__sys_file__fail(status, termina__posix__sys_file__error(errno));
                (void)close(fd);
                fd = -1;

            } else if (0 == S_ISREG(st->st_mode)) {

                termina__posix__sys_file__fail(status, SysFileError__NotRegular);
                (void)close(fd);
                fd = -1;

            } else {

                // A regular file, open.

            }

        }

    }

    return fd;

}

static void termina__posix__sys_file__close(const int fd, Status__SysFileError * const status) {

    if ((0 != close(fd)) && (Status__Success == status->_variant)) {

        termina__posix__sys_file__fail(status, SysFileError__IOError);

    }

    return;

}

void SystemEntry__file_size(const termina__event_t * const termina__ev,
                            void * const termina__this,
                            const char path[TERMINA__SYS_FILE__PATH_SIZE],
                            size_t * const size,
                            Status__SysFileError * const status) {

    termina__system_entry_t * self = (termina__system_entry_t * const)termina__this;

    struct stat st;

    int fd = -1;

    termina__resource__lock(&termina__ev->owner, &self->_lock_type);

    status->_variant = Status__Success;
    *size = 0U;

    fd = termina__posix__sys_file__open(path, O_RDONLY, &st, status);

    if (fd >= 0) {

        *size = (size_t)st.st_size;

        termina__posix__sys_file__close(fd, status);

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type);

}

void SystemEntry__read_file(const termina__event_t * const termina__ev,
                            void * const termina__this,
                            const char path[TERMINA__SYS_FILE__PATH_SIZE],
                            const size_t offset,
                            uint8_t data[TERMINA__SYS_FILE__BUFFER_SIZE],
                            const size_t num_of_bytes,
                            size_t * const read_bytes,
                            Status__SysFileError * const status) {

    termina__system_entry_t * self = (termina__system_entry_t * const)termina__this;

    struct stat st;

    int fd = -1;

    termina__resource__lock(&termina__ev->owner, &self->_lock_type);

    status->_variant = Status__Success;
    *read_bytes = 0U;

    if (num_of_bytes > TERMINA__SYS_FILE__BUFFER_SIZE) {

        termina__posix__sys_file__fail(status, SysFileError__InvalidNumOfBytes);

    } else if ((uintmax_t)offset > (TERMINA__POSIX__SYS_FILE__OFF_MAX - num_of_bytes)) {

        // The last octet that the read can reach does not fit in an off_t.
        termina__posix__sys_file__fail(status, SysFileError__InvalidOffset);

    } else {

        fd = termina__posix__sys_file__open(path, O_RDONLY, &st, status);

    }

    if (fd >= 0) {

        _Bool done = (0U == num_of_bytes);

        if ((uintmax_t)offset > (uintmax_t)st.st_size) {

            // An offset at the end of the file reads nothing; one beyond it is
            // an error.
            termina__posix__sys_file__fail(status, SysFileError__InvalidOffset);
            done = true;

        }

        // A signal can interrupt the read before num_of_bytes octets are read, and
        // the read is then repeated from where it stopped.
        for (size_t i = 0U; (i < TERMINA__SYS_FILE__BUFFER_SIZE) && (false == done); i = i + 1U) {

            const ssize_t result = pread(fd, &data[*read_bytes],
                                         num_of_bytes - *read_bytes,
                                         (off_t)(offset + *read_bytes));

            if (result > 0) {

                *read_bytes = *read_bytes + (size_t)result;
                done = (num_of_bytes == *read_bytes);

            } else if (0 == result) {

                // The end of the file.
                done = true;

            } else if (EINTR != errno) {

                termina__posix__sys_file__fail(status, termina__posix__sys_file__error(errno));
                done = true;

            } else {

                // A signal interrupted the read, which is tried again.

            }

        }

        termina__posix__sys_file__close(fd, status);

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type);

}

void SystemEntry__create_file(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const char path[TERMINA__SYS_FILE__PATH_SIZE],
                              Status__SysFileError * const status) {

    termina__system_entry_t * self = (termina__system_entry_t * const)termina__this;

    struct stat st;

    int fd = -1;

    termina__resource__lock(&termina__ev->owner, &self->_lock_type);

    status->_variant = Status__Success;

    // The file is emptied after checking that it is regular, which O_TRUNC
    // would do before.
    fd = termina__posix__sys_file__open(path, O_WRONLY | O_CREAT, &st, status);

    if (fd >= 0) {

        if (0 != ftruncate(fd, (off_t)0)) {

            termina__posix__sys_file__fail(status, termina__posix__sys_file__error(errno));

        }

        termina__posix__sys_file__close(fd, status);

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type);

}

void SystemEntry__append_file(const termina__event_t * const termina__ev,
                              void * const termina__this,
                              const char path[TERMINA__SYS_FILE__PATH_SIZE],
                              const uint8_t data[TERMINA__SYS_FILE__BUFFER_SIZE],
                              const size_t num_of_bytes,
                              Status__SysFileError * const status) {

    termina__system_entry_t * self = (termina__system_entry_t * const)termina__this;

    struct stat st;

    int fd = -1;

    termina__resource__lock(&termina__ev->owner, &self->_lock_type);

    status->_variant = Status__Success;

    if (num_of_bytes > TERMINA__SYS_FILE__BUFFER_SIZE) {

        termina__posix__sys_file__fail(status, SysFileError__InvalidNumOfBytes);

    } else {

        fd = termina__posix__sys_file__open(path, O_WRONLY | O_APPEND, &st, status);

    }

    if (fd >= 0) {

        size_t written = 0U;

        _Bool done = (0U == num_of_bytes);

        // A signal can interrupt the write before every octet is written, and the
        // write is then repeated from where it stopped.
        for (size_t i = 0U; (i < TERMINA__SYS_FILE__BUFFER_SIZE) && (false == done); i = i + 1U) {

            const ssize_t result = write(fd, &data[written], num_of_bytes - written);

            if (result > 0) {

                written = written + (size_t)result;
                done = (num_of_bytes == written);

            } else if ((0 == result) || (EINTR != errno)) {

                termina__posix__sys_file__fail(status, SysFileError__IOError);
                done = true;

            } else {

                // A signal interrupted the write, which is tried again.

            }

        }

        termina__posix__sys_file__close(fd, status);

    }

    termina__resource__unlock(&termina__ev->owner, &self->_lock_type);

}
