#include "operation_log.hpp"

void OperationLog::record(const std::string& operation) {
    operations_.push_back(operation);
}

std::vector<std::string> OperationLog::get_recent_operations(std::size_t count) const {
    if (count >= operations_.size()) {
        return operations_;
    }
    return std::vector<std::string>(operations_.end() - static_cast<long>(count), operations_.end());
}

void OperationLog::clear() {
    operations_.clear();
}
