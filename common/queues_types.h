#ifndef QUEUE_TYPES_H
#define QUEUE_TYPES_H

#include <memory>

#include "common/libs/queue.h"
#include "common/parseable.h"

// Las dos colas llevan el mismo tipo pero el nombre dice en que sentido viaja cada una.
using SenderQueue = Queue<std::shared_ptr<IParseable>>;  // servidor -> cliente (s->c)
using RecvQueue = Queue<std::shared_ptr<IParseable>>;    // cliente -> servidor (c->s)

#endif
