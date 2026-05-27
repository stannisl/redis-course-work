#ifndef OPERATION_LOG_HPP
#define OPERATION_LOG_HPP

#include <string>
#include <vector>

class OperationLog {
public:
    void record(const std::string& operation);
    std::vector<std::string> get_recent_operations(std::size_t count = 10) const;
    void clear();

private:
    std::vector<std::string> operations_;
};

#endif
