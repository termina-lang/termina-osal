
#include "app.h"

CEmuSensorArray emu_sensor_array;

CSystemDataPool sys_data_pool;

CTMStore tm_store;

CHKSubsystem hk_subsystem;

CGroundChecker ground_checker;

termina__pool_t tc_pool;

termina__msg_queue_t tc_channel;

PeriodicTimer hk_timer;

PeriodicTimer downlink_timer;

PeriodicTimer end_timer;

PeriodicTimer ground_timer;

CTCReceiver tc_receiver;

CManagerTask manager_task;

CHKTask hk_task;

CDownlinkTask downlink_task;

CGroundTask ground_task;

CVerdictTask verdict_task;
