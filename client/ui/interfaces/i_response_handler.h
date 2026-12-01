#ifndef I_RESPONSE_HANDLER_H
#define I_RESPONSE_HANDLER_H

#include "../../../common/responses/response.h"

class IResponseHandler {
public:
    virtual void handleResponse(const IResponse& response) = 0;

    virtual ~IResponseHandler() = default;
};

#endif
