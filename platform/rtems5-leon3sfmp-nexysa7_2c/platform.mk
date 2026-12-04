# Termina OSAL Makefile
#
# rtems5-leon3sfmp-nexysa7_2c: RTEMS 5 (RCC 1.3.2) on the Nexys A7 with the
# bitstream leon3sfmp-nexysa7_2c.bit, a LEON3 design with soft float and 2
# processors. Its number of cores is CORES_NUM of include/platform.h.

CROSS:=/opt/rcc/bin/sparc-gaisler-rtems5-

CC:=$(CROSS)gcc
LD:=$(CROSS)ld
OBJCOPY:=$(CROSS)objcopy
NM:=$(CROSS)nm
OBJDUMP:=$(CROSS)objdump

# Adding Termina OSAL header folders

# Main Termina OSAL API
INCLUDE_DIRS+=$(TERMINA_OSAL_DIR)/api
# Shared Termina OSAL API
INCLUDE_DIRS+=$(TERMINA_OSAL_DIR)/shared/include
# Implementation of the Termina OSAL for RTEMS
INCLUDE_DIRS+=$(TERMINA_OSAL_DIR)/os/rtems/include
# Implementation of the Termina OSAL for RTEMS5-LEON3SFMP-NEXYSA7_2C
INCLUDE_DIRS+=$(TERMINA_OSAL_DIR)/platform/rtems5-leon3sfmp-nexysa7_2c/include

# Adding Termina OSAL source folders

# Termina OSAL shared sources
#
# The shared system sources are listed one by one instead of taken with a
# wildcard: this back end implements time, but neither print nor read, so
# shared/src/system/sys_print.c and shared/src/system/sys_read.c must stay out
# of the build.
OSAL_SRCS+=$(wildcard $(TERMINA_OSAL_DIR)/shared/src/*.c)
OSAL_SRCS+=$(TERMINA_OSAL_DIR)/shared/src/system/system.c
OSAL_SRCS+=$(TERMINA_OSAL_DIR)/shared/src/system/sys_time.c
# Implementation of the Termina OSAL for RTEMS
OSAL_SRCS+=$(wildcard $(TERMINA_OSAL_DIR)/os/rtems/src/*.c)
# Implementation of the System API of the Termina OSAL for RTEMS
OSAL_SRCS+=$(wildcard $(TERMINA_OSAL_DIR)/os/rtems/src/system/*.c)
# Platform-specific files
OSAL_SRCS+=$(wildcard $(TERMINA_OSAL_DIR)/platform/rtems5-leon3sfmp-nexysa7_2c/src/*.c)

# Board support package of RCC, with soft float: leon3_sf_smp (2 processors,
# RTEMS built with SMP). The OSAL code tells SMP apart with RTEMS_SMP, which
# the board support package defines.
RCC_BSP:=leon3_sf_smp

# Compilation flags

# The RCC headers are added with -isystem so that the compiler treats them as
# system headers and does not report diagnostics from them under
# -pedantic-errors and -Wextra. _DEFAULT_SOURCE keeps visible the POSIX and BSD
# declarations that newlib hides when compiling with -std=c11 and that the RTEMS
# headers need (for instance, struct bintime in rtems/confdefs.h).
CFLAGS+= -isystem /opt/rcc/sparc-gaisler-rtems5/$(RCC_BSP)/lib/include -fmessage-length=0 -mcpu=leon3 -qbsp=$(RCC_BSP) -msoft-float -D_DEFAULT_SOURCE

# The RCC manual recommends -O2 and writes -g -O2 in every example of it, so the
# debugging information stays in the release build. TERMINA_PROFILE comes from
# the generated makefile, and a build made by hand without it gets the flags of
# the debug profile.
ifeq ($(TERMINA_PROFILE),release)
CFLAGS+= -O2 -g
else
CFLAGS+= -O0 -g3
endif

# Static analysis and additional warnings
CFLAGS+= -fanalyzer -Wcast-align=strict -Wlogical-op -Wduplicated-cond -Wduplicated-branches

# Static analysis platform (SPARC V8, 32 bits)

CPPCHECK_PLATFORM:=unix32
