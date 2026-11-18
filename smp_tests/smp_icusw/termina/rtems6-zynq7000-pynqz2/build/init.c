
#include <termina.h>

#include "app.h"
#include "common/pus.h"
#include "handlers/tc_receiver.h"
#include "lib/test.h"
#include "lib/uplink.h"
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

void termina__app__init_globals(void) {
    
    emu_sensor_array._lock_type.type = termina__resource_lock_type__none;
    emu_sensor_array.seed = 0U;
    sys_data_pool._lock_type.type = termina__resource_lock_type__none;
    for (size_t termina__i0 = 0U;
         termina__i0 < 10U;
         termina__i0 = termina__i0 + 1U) {
        sys_data_pool.param_values[termina__i0] = 0U;
    }
    tm_store._lock_type.type = termina__resource_lock_type__none;
    tm_store.count = 0U;
    tm_store.head = 0U;
    tm_store.lost_tms = 0U;
    for (size_t termina__i0 = 0U;
         termina__i0 < 32U;
         termina__i0 = termina__i0 + 1U) {
        for (size_t termina__i1 = 0U;
             termina__i1 < 12U;
             termina__i1 = termina__i1 + 1U) {
            tm_store.tms[termina__i0].data[termina__i1] = 0U;
        }
        tm_store.tms[termina__i0].data_len = 0U;
        tm_store.tms[termina__i0].service = 0U;
        tm_store.tms[termina__i0].subtype = 0U;
    }
    hk_subsystem._lock_type.type = termina__resource_lock_type__none;
    hk_subsystem.interval = 5U;
    hk_subsystem.interval_control = 0U;
    hk_subsystem.mon_above = 0U;
    hk_subsystem.mon_enabled = 1U;
    hk_subsystem.report_count = 0U;
    hk_subsystem.reports_enabled = true;
    hk_subsystem.samples = 0U;
    hk_subsystem.sensor_array_port._that = &emu_sensor_array;
    hk_subsystem.sensor_array_port.get_sensor_value = &CEmuSensorArray__get_sensor_value;
    hk_subsystem.started = false;
    hk_subsystem.sys_data_pool_port._that = &sys_data_pool;
    hk_subsystem.sys_data_pool_port.get_param = &CSystemDataPool__get_param;
    hk_subsystem.sys_data_pool_port.set_param = &CSystemDataPool__set_param;
    hk_subsystem.tm_store_port._that = &tm_store;
    hk_subsystem.tm_store_port.put = &CTMStore__put;
    ground_checker._lock_type.type = termina__resource_lock_type__none;
    ground_checker.acc_reports = 0U;
    ground_checker.alive_reports = 0U;
    ground_checker.early_events_1 = 0U;
    ground_checker.exec_reports = 0U;
    ground_checker.finished = false;
    ground_checker.hk_off_done = false;
    ground_checker.hk_on_done = false;
    ground_checker.interval_2_done = false;
    ground_checker.last_report = 0U;
    ground_checker.limit_events_0 = 0U;
    ground_checker.limit_events_1 = 0U;
    ground_checker.mon_1_on_done = false;
    ground_checker.reports_after_on = 0U;
    ground_checker.reports_interval_2 = 0U;
    ground_checker.reports_not_2 = 0U;
    ground_checker.reports_out_of_order = 0U;
    ground_checker.reports_while_off = 0U;
    ground_checker.startup_events = 0U;
    tc_pool._lock_type.type = termina__resource_lock_type__none;
    hk_timer.period.tv_sec = 0U;
    hk_timer.period.tv_usec = 100000U;
    downlink_timer.period.tv_sec = 0U;
    downlink_timer.period.tv_usec = 50000U;
    end_timer.period.tv_sec = 4U;
    end_timer.period.tv_usec = 0U;
    ground_timer.period.tv_sec = 0U;
    ground_timer.period.tv_usec = 100000U;
    tc_receiver.next = 0U;
    tc_receiver.tc_channel_out = &tc_channel;
    tc_receiver.tc_pool_port._that = &tc_pool;
    tc_receiver.tc_pool_port.alloc = termina__pool__alloc;
    tc_receiver.tc_pool_port.free = termina__pool__free;
    manager_task.hk_subsystem_port._that = &hk_subsystem;
    manager_task.hk_subsystem_port.set_reports = &CHKSubsystem__set_reports;
    manager_task.hk_subsystem_port.set_interval = &CHKSubsystem__set_interval;
    manager_task.hk_subsystem_port.set_monitoring = &CHKSubsystem__set_monitoring;
    manager_task.tc_pool_port._that = &tc_pool;
    manager_task.tc_pool_port.alloc = termina__pool__alloc;
    manager_task.tc_pool_port.free = termina__pool__free;
    manager_task.tm_store_port._that = &tm_store;
    manager_task.tm_store_port.put = &CTMStore__put;
    hk_task.hk_subsystem_port._that = &hk_subsystem;
    hk_task.hk_subsystem_port.hk_cycle = &CHKSubsystem__hk_cycle;
    downlink_task.ground_port._that = &ground_checker;
    downlink_task.ground_port.receive = &CGroundChecker__receive;
    downlink_task.tm_store_port._that = &tm_store;
    downlink_task.tm_store_port.take = &CTMStore__take;
    ground_task.sent = 0U;
    ground_task.ticks = 0U;
    verdict_task.ground_port._that = &ground_checker;
    verdict_task.ground_port.final_check = &CGroundChecker__final_check;
    verdict_task.tm_store_port._that = &tm_store;
    verdict_task.tm_store_port.lost = &CTMStore__lost;

    return;

}
