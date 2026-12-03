#ifndef APP_H__
#define APP_H__

#include <termina.h>

#include "tasks/consumer.h"
#include "tasks/producer.h"
#include "tasks/ticker.h"

extern PeriodicTimer producer_timer;

extern PeriodicTimer ticker_timer;

extern termina__msg_queue_t seq_channel;

extern CProducer producer_task;

extern CConsumer consumer_task;

extern CTicker ticker_task;

#endif
