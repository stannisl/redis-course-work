#ifndef CLIENT_SESSION_HPP
#define CLIENT_SESSION_HPP

#include "client.hpp"
#include "command.hpp"
#include "response.hpp"

#include <string>

class Storage;

class ClientSession {
public:
    explicit ClientSession(const Client& client);

    Response handle_input(const std::string& input, Storage& storage);
    bool is_active() const;
    void close();
    const std::string& get_last_command() const;

private:
    Client client_;
    bool active_;
    std::string last_command_;
};

#endif
