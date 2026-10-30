#ifndef I_RESPONSE_HANDLER_H
#define I_RESPONSE_HANDLER_H

#include "../../common/parseable.h"

class IResponseHandler {
public:
    virtual void handleResponse(const IParseable& response) = 0;

    virtual ~IResponseHandler() = default;
};

#endif
