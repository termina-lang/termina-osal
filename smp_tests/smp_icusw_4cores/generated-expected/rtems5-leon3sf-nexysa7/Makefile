R:=$(shell pwd)

MKDIR:=mkdir

PROJECT_NAME:=smp_icusw_4cores
PLATFORM:=rtems5-leon3sf-nexysa7
TERMINA_OSAL_DIR:=/opt/termina-osal
TERMINA_PROFILE:=release

TERMINA_CORES:=4

include $(TERMINA_OSAL_DIR)/platform/$(PLATFORM)/platform.mk

TARGET_DIR_NAME:=$R/bin
TARGET:=$(TARGET_DIR_NAME)/$(PROJECT_NAME)

PROJECT_INCLUDE_DIRS+=$R/include

SRCS+=$(wildcard $R/*.c)
SRCS+=$(wildcard $R/src/./*.c)
SRCS+=$(wildcard $R/src/common/*.c)
SRCS+=$(wildcard $R/src/handlers/*.c)
SRCS+=$(wildcard $R/src/lib/*.c)
SRCS+=$(wildcard $R/src/resources/*.c)
SRCS+=$(wildcard $R/src/tasks/*.c)

OBJS+=$(patsubst %.c, %.o, $(patsubst %.s, %.o, $(patsubst $(TERMINA_OSAL_DIR)/%, $(TARGET_DIR_NAME)/termina/%, $(wildcard $(OSAL_SRCS)))))
OBJS+=$(patsubst %.c, %.o, $(patsubst $R/%, $(TARGET_DIR_NAME)/%, $(SRCS)))

CPPFLAGS+=$(patsubst %, -iquote %, $(PROJECT_INCLUDE_DIRS))
CPPFLAGS+=$(patsubst %, -I %, $(INCLUDE_DIRS))

DEPS:=$(patsubst %.o, %.d, $(OBJS))

all: $(TARGET)


$(TARGET_DIR_NAME)/termina/%.o: $(TERMINA_OSAL_DIR)/%.s
	@echo Building $<
	@$(MKDIR) -p $(@D)
	@$(AS) $(ASMFLAGS) $(CFLAGS) $(CPPFLAGS) -MMD -MP -c -o $@ $<

$(TARGET_DIR_NAME)/termina/%.o: $(TERMINA_OSAL_DIR)/%.c
	@echo Building $<
	@$(MKDIR) -p $(@D)
	@$(CC) $(CFLAGS) $(CPPFLAGS) -MMD -MP -c -o $@ $<

$(TARGET_DIR_NAME)/%.o: $(R)/%.c
	@echo Building $<
	@$(MKDIR) -p $(@D)
	@$(CC) $(CFLAGS) $(CPPFLAGS) -MMD -MP -c -o $@ $<

$(TARGET): $(OBJS)
	@echo Linking $@
	@$(MKDIR) -p $(@D)
	@$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $@

clean: 
	@echo Cleaning up
	@$(RM) $(OBJS) $(DEPS) $(TARGET)

dist-clean: clean
	@echo Mr. Proper is cleaning up
	@$(RM) -rf $(TARGET_DIR_NAME)

-include $(DEPS)

include $(TERMINA_OSAL_DIR)/platform/common.mk
