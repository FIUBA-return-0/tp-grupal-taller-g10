#include "callback_command.h"

CallbackCommand::CallbackCommand(std::function<void()> callback): callback(std::move(callback)) {}
void CallbackCommand::execute(Context&) { this->callback(); }
