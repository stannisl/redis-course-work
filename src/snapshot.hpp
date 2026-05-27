#ifndef SNAPSHOT_HPP
#define SNAPSHOT_HPP

#include "common.hpp"

#include <optional>
#include <string>
#include <vector>

struct SnapshotRecord {
    std::string key;
    std::string value;
    std::optional<TimePoint> expire_at;
};

class Storage;

class Snapshot {
public:
    explicit Snapshot(const std::string& path);

    bool save(const Storage& storage, std::string& error_message) const;
    bool load(Storage& storage, std::string& error_message) const;
    const std::string& get_path() const;

private:
    std::string path_;

    std::string encode_field(const std::string& field) const;
    std::string decode_field(const std::string& field) const;
    std::vector<std::string> split_line(const std::string& line) const;
};

#endif
