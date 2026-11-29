#include "common/protocol.h"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <sys/socket.h>

#include "common/libs/socket.h"
#include "common/requests/create_request.h"
#include "common/requests/join_request.h"
#include "common/requests/send_message_request.h"
#include "common/responses/status_response.h"
#include "common/utils/buffer_constructor.h"
#include "common/utils/request_parser.h"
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

    int8_t number = 124;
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

    int8_t number = -29;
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

    const int16_t number = 12345;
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

    const int16_t number = -12345;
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

    const int32_t number = 123456789;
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

    const int32_t number = -123456789;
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

    const auto& received_appearance = received->getAppearance();
    EXPECT_EQ(received_appearance.shirt, appearance.shirt);
    EXPECT_EQ(received_appearance.pants, appearance.pants);
    EXPECT_EQ(received_appearance.extra, appearance.extra);
    EXPECT_EQ(received_appearance.hair, appearance.hair);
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

TEST(ProtocolMessageTest, SendsPublicMessage) {
    Socket listener(PORT);
    Protocol sender(Socket(LOCALHOST, PORT), RequestParser::fromProtocol);
    Protocol receiver(listener.accept(), RequestParser::fromProtocol);

    constexpr std::string speaker = "Facu";
    constexpr std::string target = "";
    constexpr std::string content = "Hello world";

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

    constexpr std::string speaker = "Facu";
    constexpr std::string target = "Gero";
    constexpr std::string content = "Hello Gero";

    SendMessageRequest msg(speaker, content, target);

    sender.send(msg);

    const auto received = std::dynamic_pointer_cast<SendMessageRequest>(receiver.recv());

    ASSERT_NE(received, nullptr);
    EXPECT_EQ(received->receiver, target);
    EXPECT_EQ(received->sender, speaker);
    EXPECT_EQ(received->content, content);
}

}  // namespace
