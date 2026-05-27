#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>

class Client {
public:
    Client(int id, const std::string& name, const std::string& access_level);

    int get_id() const;
    const std::string& get_name() const;
    const std::string& get_access_level() const;

private:
    int id_;
    std::string name_;
    std::string access_level_;
};

#endif
