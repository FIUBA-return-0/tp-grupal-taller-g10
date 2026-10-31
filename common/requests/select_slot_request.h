/*
#ifndef SELECT_SLOT_REQUEST_H
#define SELECT_SLOT_REQUEST_H

#include <cstdint>
#include <memory>
#include <string>

#include "common/opcodes.h"
#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

class SelectSlotRequest : public IRequest, public IParseable {
    private:
        std::string username;
        uint8_t slot_index;

    public:
        SelectSlotRequest(std::string username, uint8_t slot);

        const std::string& getUsername() const;
        uint8_t getSlotIndex() const;

        // void accept(RequestVisitor& visitor) const override;

        std::vector<char> parse() override;

        static std::shared_ptr<SelectSlotRequest> fromProtocol(Protocol& protocol);
};

#endif
*/
