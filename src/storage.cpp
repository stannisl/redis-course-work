#include "storage.hpp"
#include "eviction_policy.hpp"
#include "key.hpp"
#include "snapshot.hpp"
#include "value.hpp"

#include <sstream>

Storage::Storage(std::size_t max_entries,
                 std::unique_ptr<EvictionPolicy> eviction_policy,
                 std::unique_ptr<Snapshot> snapshot)
    : max_entries_(max_entries),
      eviction_policy_(std::move(eviction_policy)),
      snapshot_(std::move(snapshot)) {}

Response Storage::set(const std::string& key, const std::string& value) {
    remove_expired_entries();
    const Response validation = validate_key(key);
    if (validation.get_status() == ResponseStatus::ERROR) {
        return validation;
    }

    auto it = entries_.find(key);
    if (it != entries_.end()) {
        it->second.set_value(Value(value));
        operation_log_.record("SET " + key + " " + value);
        return Response::ok("Value updated");
    }

    evict_if_needed();
    entries_.insert({key, StorageEntry(Key(key), Value(value))});
    operation_log_.record("SET " + key + " " + value);
    return Response::ok("Value stored");
}

Response Storage::get(const std::string& key) {
    remove_expired_entries();
    auto it = entries_.find(key);
    if (it == entries_.end()) {
        return Response::not_found("Key not found");
    }

    it->second.touch();
    return Response::ok("Value found", it->second.get_value().get_data());
}

Response Storage::del(const std::string& key) {
    remove_expired_entries();
    auto it = entries_.find(key);
    if (it == entries_.end()) {
        return Response::not_found("Key not found");
    }

    entries_.erase(it);
    operation_log_.record("DEL " + key);
    return Response::ok("Key deleted");
}

Response Storage::exists(const std::string& key) {
    remove_expired_entries();
    return entries_.find(key) != entries_.end()
        ? Response::ok("Key exists", "1")
        : Response::not_found("Key does not exist");
}

Response Storage::expire(const std::string& key, int seconds) {
    remove_expired_entries();
    auto it = entries_.find(key);
    if (it == entries_.end()) {
        return Response::not_found("Key not found");
    }
    if (seconds <= 0) {
        return Response::error("TTL must be greater than zero");
    }

    it->second.set_ttl(seconds);
    operation_log_.record("EXPIRE " + key + " " + std::to_string(seconds));
    return Response::ok("TTL set");
}

Response Storage::keys() {
    remove_expired_entries();
    if (entries_.empty()) {
        return Response::ok("Storage is empty");
    }

    std::ostringstream out;
    bool first = true;
    for (const auto& pair : entries_) {
        if (!first) {
            out << ", ";
        }
        out << pair.first;
        first = false;
    }
    return Response::ok("Keys", out.str());
}

Response Storage::clear() {
    entries_.clear();
    operation_log_.record("CLEAR");
    return Response::ok("Storage cleared");
}

Response Storage::save() {
    std::string error_message;
    if (!snapshot_->save(*this, error_message)) {
        return Response::error(error_message);
    }
    operation_log_.record("SAVE");
    return Response::ok("Snapshot saved to " + snapshot_->get_path());
}

Response Storage::load() {
    std::string error_message;
    if (!snapshot_->load(*this, error_message)) {
        return Response::error(error_message);
    }
    operation_log_.record("LOAD");
    return Response::ok("Snapshot loaded from " + snapshot_->get_path());
}

std::vector<const StorageEntry*> Storage::get_entries() const {
    std::vector<const StorageEntry*> result;
    result.reserve(entries_.size());
    for (const auto& pair : entries_) {
        if (pair.second.is_active() && !pair.second.is_expired()) {
            result.push_back(&pair.second);
        }
    }
    return result;
}

void Storage::load_records(const std::vector<StorageEntry>& entries) {
    entries_.clear();
    for (const StorageEntry& entry : entries) {
        entries_[entry.get_key().get_name()] = entry;
    }
    while (entries_.size() > max_entries_) {
        evict_if_needed();
    }
}

std::size_t Storage::size() const {
    return entries_.size();
}

std::size_t Storage::get_max_entries() const {
    return max_entries_;
}

void Storage::remove_expired_entries() {
    std::vector<std::string> keys_to_delete;
    for (const auto& pair : entries_) {
        if (pair.second.is_expired()) {
            keys_to_delete.push_back(pair.first);
        }
    }

    for (const std::string& key : keys_to_delete) {
        entries_.erase(key);
    }
}

Response Storage::validate_key(const std::string& key) const {
    Key wrapped_key(key);
    if (!wrapped_key.is_valid()) {
        return Response::error("Key must not be empty");
    }
    return Response::ok("Key is valid");
}

void Storage::evict_if_needed() {
    if (entries_.size() < max_entries_) {
        return;
    }

    const std::optional<std::string> victim_key = eviction_policy_->select_key_for_eviction(*this);
    if (victim_key.has_value()) {
        entries_.erase(victim_key.value());
        operation_log_.record("EVICT " + victim_key.value());
    }
}
