
#include <termina.h>

#include "app.h"
#include "lib/test.h"
#include "tasks/consumer.h"
#include "tasks/producer.h"
#include "tasks/ticker.h"

void termina__app__init_globals(void) {
    
    producer_timer.period.tv_sec = 0U;
    producer_timer.period.tv_usec = 100000U;
    ticker_timer.period.tv_sec = 0U;
    ticker_timer.period.tv_usec = 50000U;
    producer_task.count = 0U;
    producer_task.seq_out = &seq_channel;
    consumer_task.expected = 0U;
    ticker_task.count = 0U;

    return;

}
