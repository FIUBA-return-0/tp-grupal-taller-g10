#ifndef CHATLOG_H
#define CHATLOG_H
#include <string>
#include <vector>

#include "common/types_temp.h"

class Chatlog {
private:
    std::vector<message_t> history;

public:
    Chatlog(const Chatlog&) = delete;
    Chatlog& operator=(const Chatlog&) = delete;
    Chatlog() = default;

    [[nodiscard]] std::vector<message_t> getHistoryFor(const std::string& username) const;
    void logMessage(const message_t& message);
    std::vector<std::string> send(const message_t& message,
                                  const std::vector<std::string>& connected);
};

#endif
