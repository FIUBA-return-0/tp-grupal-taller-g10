#ifndef CONSTANTS_H
#define CONSTANTS_H

const int SHUT_RDWR = 2;

const char CLOSED_CONNECTION[] = "The connection has already been closed\n";

const char ACCEPTOR_SHUTDOWN[] = "Stopped accepting new connections (shutdown).";
const char CLOSING_CLIENT_ERROR[] = "Error while closing a client: ";
const char UNEXPECTED_ERROR[] = "Unexpected error: ";
const char SHUTDOWN_ERROR[] = "Error during shutdown: ";
const char CLOSING_SOCKET_ERROR[] = "Error closing the socket: ";

#endif
