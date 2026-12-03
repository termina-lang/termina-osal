#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "handlers/tc_receiver.h"
#include "resources/ground_checker.h"
#include "resources/hk_subsystem.h"
#include "resources/sensor_array.h"
#include "resources/sys_data_pool.h"
#include "resources/tm_store.h"
#include "tasks/downlink.h"
#include "tasks/ground.h"
#include "tasks/housekeeping.h"
#include "tasks/manager.h"
#include "tasks/verdict.h"

#include "option.h"
#include "status.h"

extern CEmuSensorArray emu_sensor_array;

extern CSystemDataPool sys_data_pool;

extern CTMStore tm_store;

extern CHKSubsystem hk_subsystem;

extern CGroundChecker ground_checker;

extern termina__pool_t tc_pool;

extern termina__msg_queue_t tc_channel;

extern PeriodicTimer hk_timer;

extern PeriodicTimer downlink_timer;

extern PeriodicTimer end_timer;

extern PeriodicTimer ground_timer;

extern CTCReceiver tc_receiver;

extern CManagerTask manager_task;

extern CHKTask hk_task;

extern CDownlinkTask downlink_task;

extern CGroundTask ground_task;

extern CVerdictTask verdict_task;

#endif
