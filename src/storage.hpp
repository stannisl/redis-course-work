#ifndef STORAGE_HPP
#define STORAGE_HPP

#include "common.hpp"
#include "operation_log.hpp"
#include "response.hpp"
#include "storage_entry.hpp"

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

class EvictionPolicy;
class Snapshot;

class Storage {
public:
    Storage(std::size_t max_entries,
            std::unique_ptr<EvictionPolicy> eviction_policy,
            std::unique_ptr<Snapshot> snapshot);

    Response set(const std::string& key, const std::string& value);
    Response get(const std::string& key);
    Response del(const std::string& key);
    Response exists(const std::string& key);
    Response expire(const std::string& key, int seconds);
    Response keys();
    Response clear();
    Response save();
    Response load();

    std::vector<const StorageEntry*> get_entries() const;
    void load_records(const std::vector<StorageEntry>& entries);
    std::size_t size() const;
    std::size_t get_max_entries() const;
    void remove_expired_entries();

private:
    std::unordered_map<std::string, StorageEntry> entries_;
    std::size_t max_entries_;
    std::unique_ptr<EvictionPolicy> eviction_policy_;
    std::unique_ptr<Snapshot> snapshot_;
    OperationLog operation_log_;

    Response validate_key(const std::string& key) const;
    void evict_if_needed();
};

#endif
