#include "common/protocol.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

#include <sys/socket.h>

#include "common/libs/liberror.h"
#include "common/libs/socket.h"
#include "common/requests/create_request.h"
#include "common/requests/join_request.h"
#include "common/requests/send_message_request.h"
#include "common/responses/available_maps_response.h"
#include "common/responses/farm_update_response.h"
#include "common/responses/game_state_response.h"
#include "common/responses/status_response.h"
#include "common/utils/buffer_constructor.h"
#include "common/utils/request_parser.h"
#include "common/utils/response_parser.h"
#include "gtest/gtest.h"

inline constexpr char PORT[] = "8080";
inline constexpr char LOCALHOST[] = "127.0.0.1";
inline const std::vector<std::string> strings = {"facu", "berni", "gero", ""};

namespace {
TEST(ProtocolTest, ReadingFromShutdownProtocolFails) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);
    sender.shutdown(SHUT_WR);


    EXPECT_THROW(receiver.readByte(), std::runtime_error);
}

TEST(ProtocolTest, SendingOnShutdownProtocolFails) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), RequestParser::fromProtocol);
    Socket receiver = listener.accept();

    StatusResponse response(CREATE, 0, "");
    sender.shutdown();

    EXPECT_THROW(sender.send(response), std::runtime_error);
}

TEST(ProtocolStringTest, ReadsString) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);

    const std::string sent = "Ana";
    BufferConstructor message;
    message.writeString(sent);
    const auto bytes = message.getBuffer();

    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));

    sender.shutdown(SHUT_WR);

    EXPECT_EQ(receiver.readString(), sent);
}

TEST(ProtocolStringTest, ReadsEmptyStringBeforeNextString) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);

    BufferConstructor message;
    message.writeString("");
    message.writeString("Ana");
    const auto bytes = message.getBuffer();

    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));
    sender.shutdown(SHUT_WR);

    EXPECT_EQ(receiver.readString(), "");
    EXPECT_EQ(receiver.readString(), "Ana");
}

TEST(ProtocolStringTest, ReadsCollection) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);
    BufferConstructor message;

    for (const auto& string: strings) {
        message.writeString(string);
    }
    const auto bytes = message.getBuffer();

    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));
    sender.shutdown(SHUT_WR);

    for (const auto& string: strings) {
        EXPECT_EQ(receiver.readString(), string);
    }
}

TEST(ProtocolInt8Test, ReadsPositive) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);
    BufferConstructor message;

    constexpr int8_t number = 124;
    message.writeByte(number);

    const auto bytes = message.getBuffer();

    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));
    sender.shutdown(SHUT_WR);

    EXPECT_EQ(receiver.readByte(), number);
}

TEST(ProtocolInt8Test, ReadsNegative) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);
    BufferConstructor message;

    constexpr int8_t number = -29;
    message.writeByte(number);
    const auto bytes = message.getBuffer();

    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));
    sender.shutdown(SHUT_WR);

    EXPECT_EQ(receiver.readByte(), number);
}

TEST(ProtocolInt16Test, ReadsPositive) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);
    BufferConstructor message;

    constexpr int16_t number = 12345;
    message.writeInt16(number);
    const auto bytes = message.getBuffer();

    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));
    sender.shutdown(SHUT_WR);

    EXPECT_EQ(receiver.readInt16(), number);
}

TEST(ProtocolInt16Test, ReadsNegative) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);
    BufferConstructor message;

    constexpr int16_t number = -12345;
    message.writeInt16(number);
    const auto bytes = message.getBuffer();

    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));
    sender.shutdown(SHUT_WR);

    EXPECT_EQ(receiver.readInt16(), number);
}

TEST(ProtocolInt32Test, ReadsPositive) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);
    BufferConstructor message;

    constexpr int32_t number = 123456789;
    message.writeUInt32(static_cast<uint32_t>(number));
    const auto bytes = message.getBuffer();

    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));
    sender.shutdown(SHUT_WR);

    EXPECT_EQ(static_cast<int32_t>(receiver.readUInt32()), number);
}

TEST(ProtocolInt32Test, ReadsNegative) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);
    BufferConstructor message;

    constexpr int32_t number = -123456789;
    message.writeUInt32(static_cast<uint32_t>(number));
    const auto bytes = message.getBuffer();

    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));
    sender.shutdown(SHUT_WR);

    EXPECT_EQ(static_cast<int32_t>(receiver.readUInt32()), number);
}

TEST(ProtocolRequestTest, ReceivesCreate) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), RequestParser::fromProtocol);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);
    const std::string party_name = "best_party";
    const std::string username = "username";
    constexpr CharacterAppearance appearance{.shirt = 3, .pants = 7, .extra = 12, .hair = 5};
    const std::string world_name = "world_1";
    CreateRequest req(party_name, username, appearance, world_name);

    sender.send(req);

    const auto received = std::dynamic_pointer_cast<CreateRequest>(receiver.recv());
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getUsername(), username);
    EXPECT_EQ(received->getPartyName(), party_name);
    EXPECT_EQ(received->getMapId(), world_name);

    const auto& [shirt, pants, extra, hair] = received->getAppearance();
    EXPECT_EQ(shirt, appearance.shirt);
    EXPECT_EQ(pants, appearance.pants);
    EXPECT_EQ(extra, appearance.extra);
    EXPECT_EQ(hair, appearance.hair);
}

TEST(ProtocolRequestTest, ReceivesJoin) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), RequestParser::fromProtocol);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);

    const std::string username = "Facu";
    const std::string party_code = "AB";
    JoinRequest request(username, party_code);
    sender.send(request);
    sender.shutdown();

    const auto received = std::dynamic_pointer_cast<JoinRequest>(receiver.recv());
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->username, username);
    EXPECT_EQ(received->party_code, party_code);
}

TEST(ProtocolRequestTest, ReceivesTwoRequestsInOrder) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), RequestParser::fromProtocol);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);

    SendMessageRequest chat("Facu", "Hello Gero", "Gero");
    JoinRequest join("Ana", "AB");

    sender.send(chat);
    sender.send(join);
    sender.shutdown();

    const auto received_chat = std::dynamic_pointer_cast<SendMessageRequest>(receiver.recv());
    ASSERT_NE(received_chat, nullptr);
    EXPECT_EQ(received_chat->sender, "Facu");
    EXPECT_EQ(received_chat->content, "Hello Gero");
    EXPECT_EQ(received_chat->receiver, "Gero");

    const auto received_join = std::dynamic_pointer_cast<JoinRequest>(receiver.recv());
    ASSERT_NE(received_join, nullptr);
    EXPECT_EQ(received_join->username, "Ana");
    EXPECT_EQ(received_join->party_code, "AB");
}

TEST(ProtocolMessageTest, SendsPublicMessage) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), RequestParser::fromProtocol);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);

    const std::string speaker = "Facu";
    const std::string target = "";
    const std::string content = "Hello world";

    SendMessageRequest msg(speaker, content, target);

    sender.send(msg);

    const auto received = std::dynamic_pointer_cast<SendMessageRequest>(receiver.recv());

    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->receiver, target);
    EXPECT_EQ(received->sender, speaker);
    EXPECT_EQ(received->content, content);
}
TEST(ProtocolMessageTest, SendsPrivateMessage) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), RequestParser::fromProtocol);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);

    const std::string speaker = "Facu";
    const std::string target = "Gero";
    const std::string content = "Hello Gero";

    SendMessageRequest msg(speaker, content, target);

    sender.send(msg);

    const auto received = std::dynamic_pointer_cast<SendMessageRequest>(receiver.recv());

    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->receiver, target);
    EXPECT_EQ(received->sender, speaker);
    EXPECT_EQ(received->content, content);
}


TEST(ProtocolResponseTest, ReceivesStatus) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), ResponseParser::fromProtocol);
    Protocol receiver(listener.accept(), ResponseParser::fromProtocol);

    StatusResponse response(CREATE, 1, "Partida creada");
    sender.send(response);
    sender.shutdown();

    const auto received = std::dynamic_pointer_cast<StatusResponse>(receiver.recv());
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->getOpcode(), CREATE);
    EXPECT_EQ(received->getStatus(), 1);
    EXPECT_EQ(received->getMessage(), "Partida creada");
}

TEST(ProtocolResponseTest, ReceivesEmptyMapList) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), ResponseParser::fromProtocol);
    Protocol receiver(listener.accept(), ResponseParser::fromProtocol);

    AvailableMapResponse response("Ana", {});
    sender.send(response);
    sender.shutdown();

    const auto received = std::dynamic_pointer_cast<AvailableMapResponse>(receiver.recv());
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->username, "Ana");
    EXPECT_TRUE(received->available_maps.empty());
}

TEST(ProtocolResponseTest, ReceivesMapsInOrder) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), ResponseParser::fromProtocol);
    Protocol receiver(listener.accept(), ResponseParser::fromProtocol);

    const std::vector<std::string> maps{"world_2", "world_1"};
    AvailableMapResponse response("Ana", maps);
    sender.send(response);
    sender.shutdown();

    const auto received = std::dynamic_pointer_cast<AvailableMapResponse>(receiver.recv());
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->username, "Ana");
    EXPECT_EQ(received->available_maps, maps);
}

TEST(ProtocolResponseTest, ReceivesFarmUpdate) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), ResponseParser::fromProtocol);
    Protocol receiver(listener.accept(), ResponseParser::fromProtocol);

    FarmUpdateResponse response({{{3, -4}, "fertilized_earth"}, {{10, 20}, "watered_earth"}},
                                {{{3, -4}, ItemType::POTATO_SEEDS, 2}});
    sender.send(response);
    sender.shutdown();

    const auto received = std::dynamic_pointer_cast<FarmUpdateResponse>(receiver.recv());
    ASSERT_NE(received, nullptr);
    ASSERT_EQ(received->tiles.size(), 2u);
    EXPECT_EQ(received->tiles[0].pos.x, 3);
    EXPECT_EQ(received->tiles[0].pos.y, -4);
    EXPECT_EQ(received->tiles[0].tile, "fertilized_earth");
    EXPECT_EQ(received->tiles[1].tile, "watered_earth");
    ASSERT_EQ(received->crops.size(), 1u);
    EXPECT_EQ(received->crops[0].pos.x, 3);
    EXPECT_EQ(received->crops[0].seed, ItemType::POTATO_SEEDS);
    EXPECT_EQ(received->crops[0].stage, 2);
}

TEST(ProtocolResponseTest, ReceivesGameState) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), ResponseParser::fromProtocol);
    Protocol receiver(listener.accept(), ResponseParser::fromProtocol);

    FullState state{};
    state.time_of_day = {12, 18, 40};
    state.dayphase = DayPhase::EVENING;
    state.map_name = "farm";
    state.visible_players.emplace("Ana", std::make_tuple(position_t{7, 13}, PlayerState::ALIVE));
    state.visible_players.emplace("Beto", std::make_tuple(position_t{4, 8}, PlayerState::FAINTED));
    state.visible_players.emplace("Caro", std::make_tuple(position_t{5, 9}, PlayerState::IN_BED));
    state.players.emplace_back("Ana", "farm", position_t{7, 13});
    state.players.emplace_back("Beto", "farm", position_t{4, 8});
    state.players.emplace_back("Caro", "farm", position_t{5, 9});
    state.players.emplace_back("Gero", "town", position_t{21, 9});
    state.animals.push_back({AnimalType::chicken, {4, 8}, 23, true});
    state.farm_animals = {2, 3};

    GameStateResponse response(state);
    sender.send(response);
    sender.shutdown();

    const auto received = std::dynamic_pointer_cast<GameStateResponse>(receiver.recv());
    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->time.day, state.time_of_day.day);
    EXPECT_EQ(received->time.hour, state.time_of_day.hour);
    EXPECT_EQ(received->time.minute, state.time_of_day.minute);
    EXPECT_EQ(received->dayphase, state.dayphase);
    EXPECT_EQ(received->map_name, state.map_name);
    EXPECT_EQ(received->visible_players, state.visible_players);
    EXPECT_EQ(received->players, state.players);
    EXPECT_EQ(received->farm_animals.cows, state.farm_animals.cows);
    EXPECT_EQ(received->farm_animals.chickens, state.farm_animals.chickens);

    ASSERT_EQ(received->animals.size(), 1u);
    const auto& animal = received->animals.front();
    EXPECT_EQ(animal.type, state.animals.front().type);
    EXPECT_EQ(animal.pos, state.animals.front().pos);
    EXPECT_EQ(animal.id, state.animals.front().id);
    EXPECT_EQ(animal.ready, state.animals.front().ready);
}

TEST(ProtocolRequestTest, RejectsUnknownOpcode) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);

    constexpr uint8_t unknown_opcode = 255;
    ASSERT_EQ(sender.sendall(&unknown_opcode, sizeof(unknown_opcode)), 1);
    sender.shutdown(SHUT_WR);

    EXPECT_THROW(receiver.recv(), std::invalid_argument);
}

TEST(ProtocolRequestTest, RejectsTruncatedJoin) {
    Socket listener(PORT);
    Socket sender(LOCALHOST, PORT);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);

    JoinRequest request("Ana", "AB");
    auto bytes = request.parse();
    bytes.pop_back();
    ASSERT_EQ(sender.sendall(bytes.data(), bytes.size()), static_cast<int>(bytes.size()));
    sender.shutdown(SHUT_WR);

    EXPECT_THROW(receiver.recv(), LibError);
}

}  // namespace
