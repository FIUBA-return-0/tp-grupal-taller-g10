#include "bundle_info_response.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

BundleInfoResponse::BundleInfoResponse(std::string map_name, BundleInfo bundle):
        map_name(std::move(map_name)), bundle(std::move(bundle)) {}

// formato: opcode | len(map_name) u16 | map_name | bundle_type u8 | completed u8 |
//          cantidad de items u8 | por item: item_type u8, required u16, current u16
std::shared_ptr<BundleInfoResponse> BundleInfoResponse::fromProtocol(Protocol& protocol) {
    auto map_name = protocol.readString();
    BundleInfo bundle{};
    bundle.type = static_cast<BundleType>(protocol.readByte());
    bundle.completed = protocol.readByte() != 0;
    const auto count = static_cast<uint8_t>(protocol.readByte());
    bundle.items.reserve(count);
    for (uint8_t i = 0; i < count; ++i) {
        BundleItemProgress progress{};
        progress.item = static_cast<ItemType>(protocol.readByte());
        progress.required = static_cast<uint16_t>(protocol.readInt16());
        progress.current = static_cast<uint16_t>(protocol.readInt16());
        bundle.items.push_back(progress);
    }
    return std::make_shared<BundleInfoResponse>(std::move(map_name), std::move(bundle));
}

std::vector<char> BundleInfoResponse::parse() {
    auto buff = BufferConstructor(6 + map_name.size() + 5 * bundle.items.size());
    buff.writeByte(Opcode::BUNDLE_INFO);
    buff.writeInt16(static_cast<int16_t>(map_name.size()));
    buff.writeString(map_name);
    buff.writeByte(static_cast<int8_t>(bundle.type));
    buff.writeByte(bundle.completed ? 1 : 0);
    buff.writeByte(static_cast<int8_t>(bundle.items.size()));
    for (const auto& progress: bundle.items) {
        buff.writeByte(static_cast<int8_t>(progress.item));
        buff.writeInt16(static_cast<int16_t>(progress.required));
        buff.writeInt16(static_cast<int16_t>(progress.current));
    }
    return buff.getBuffer();
}

// TODO(cliente): agregar visit(const BundleInfoResponse&) a ResponseVisitor y despachar aca
void BundleInfoResponse::accept(ResponseVisitor&) const {}
