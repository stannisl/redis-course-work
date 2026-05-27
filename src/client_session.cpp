#include "client_session.hpp"
#include "storage.hpp"

ClientSession::ClientSession(const Client& client) : client_(client), active_(true) {}

Response ClientSession::handle_input(const std::string& input, Storage& storage) {
    last_command_ = input;
    Command command = Command::parse(input);
    Response response = command.execute(storage);
    if (command.get_type() == CommandType::EXIT_CMD && command.is_valid()) {
        close();
    }
    return response;
}

bool ClientSession::is_active() const {
    return active_;
}

void ClientSession::close() {
    active_ = false;
}

const std::string& ClientSession::get_last_command() const {
    return last_command_;
}
