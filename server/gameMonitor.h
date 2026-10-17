#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H
#include <memory>


class GameMonitor {
public:
    static int process_command(std::shared_ptr<Command> req) { return req->process_self(); }
};

#endif
