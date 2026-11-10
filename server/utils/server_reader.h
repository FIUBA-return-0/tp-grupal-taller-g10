#ifndef SERVER_READER_H
#define SERVER_READER_H

class ServerReader {
public:
    ServerReader(const ServerReader& other) = delete;
    ServerReader& operator=(const ServerReader& other) = delete;

    ServerReader() = default;

    static void wait_exit_command();
};

#endif
