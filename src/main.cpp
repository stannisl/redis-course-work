#include "client.hpp"
#include "client_session.hpp"
#include "eviction_policy.hpp"
#include "response.hpp"
#include "snapshot.hpp"
#include "storage.hpp"

#include <iostream>
#include <memory>
#include <string>

int main() {
    Storage storage(5,
                    std::make_unique<LRUEvictionPolicy>(),
                    std::make_unique<Snapshot>("snapshot.txt"));

    Response startup = storage.load();
    if (startup.get_status() == ResponseStatus::OK) {
        std::cout << startup.to_text() << '\n';
    }

    Client client(1, "local-user", "full");
    ClientSession session(client);

    std::cout << "Resident key-value storage started. Type commands or EXIT.\n";
    while (session.is_active()) {
        std::cout << "> ";
        std::string input;
        if (!std::getline(std::cin, input)) {
            break;
        }
        if (input.empty()) {
            continue;
        }

        const Response response = session.handle_input(input, storage);
        std::cout << response.to_text() << '\n';
    }

    return 0;
}
