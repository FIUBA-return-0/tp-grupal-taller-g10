#include "chatlog.h"

#include <algorithm>

/* otra alternativa a considerar:
 * me guardo un diccionario con los mensajes visibles para cada jugador, entonces despues solo
 * devuelvo esa entrada del dict. Si un mensaje es global, se lo guardo a todos los del diccionario.
 * */

std::vector<message_t> Chatlog::getHistoryFor(const std::string& username) const {
    std::vector<message_t> res;
    res.reserve(history.size());
    std::ranges::copy_if(history, std::back_inserter(res), [&username](const message_t& message) {
        return message.target.empty() || message.target == username || message.speaker == username;
    });
    return res;
}
void Chatlog::logMessage(const message_t& message) { history.push_back(message); }

std::vector<std::string> Chatlog::send(const message_t& message,
                                       const std::vector<std::string>& connected) {
    logMessage(message);
    if (message.target.empty()) {
        return connected;
    }
    std::vector<std::string> recipients{message.target};
    if (message.speaker != message.target &&
        std::ranges::find(connected, message.speaker) != connected.end()) {
        recipients.push_back(message.speaker);
    }
    return recipients;
}
