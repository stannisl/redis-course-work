#include "eviction_policy.hpp"
#include "storage.hpp"

#include <limits>

std::optional<std::string> LRUEvictionPolicy::select_key_for_eviction(const Storage& storage) const {
    const auto entries = storage.get_entries();
    if (entries.empty()) {
        return std::nullopt;
    }

    const StorageEntry* oldest = nullptr;
    for (const StorageEntry* entry : entries) {
        if (oldest == nullptr || entry->get_last_access_at() < oldest->get_last_access_at()) {
            oldest = entry;
        }
    }

    if (oldest == nullptr) {
        return std::nullopt;
    }
    return oldest->get_key().get_name();
}

std::string LRUEvictionPolicy::get_name() const {
    return "LRU";
}
