
#include "app.h"

PeriodicTimer producer_timer;

PeriodicTimer ticker_timer;

termina__msg_queue_t seq_channel;

CProducer producer_task;

CConsumer consumer_task;

CTicker ticker_task;
