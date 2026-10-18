// game_monitor.h
#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H

#include <memory>
#include <utility>

#include "../common/executable.h"
#include "../common/libs/queue.h"

using RecvQueue = Queue<std::shared_ptr<IExecutable>>;
using SendQueue = Queue<int>;
using QueuePair = std::pair<std::shared_ptr<RecvQueue>, std::shared_ptr<SendQueue>>;

class GameMonitor {
public:
    QueuePair create_party();
    QueuePair join_player();
};

#endif
