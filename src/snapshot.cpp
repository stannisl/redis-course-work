#include "snapshot.hpp"
#include "key.hpp"
#include "storage.hpp"
#include "storage_entry.hpp"
#include "value.hpp"

#include <fstream>
#include <sstream>

Snapshot::Snapshot(const std::string& path) : path_(path) {}

bool Snapshot::save(const Storage& storage, std::string& error_message) const {
    std::ofstream out(path_);
    if (!out.is_open()) {
        error_message = "Could not open snapshot file for writing";
        return false;
    }

    const auto entries = storage.get_entries();
    for (const StorageEntry* entry : entries) {
        long long expire_value = -1;
        if (entry->get_expire_at().has_value()) {
            expire_value = std::chrono::duration_cast<std::chrono::seconds>(
                entry->get_expire_at().value().time_since_epoch()).count();
        }
        out << encode_field(entry->get_key().get_name()) << '\t'
            << encode_field(entry->get_value().get_data()) << '\t'
            << expire_value << '\n';
    }

    return true;
}

bool Snapshot::load(Storage& storage, std::string& error_message) const {
    std::ifstream in(path_);
    if (!in.is_open()) {
        error_message = "Snapshot file not found";
        return false;
    }

    std::vector<StorageEntry> entries;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        const auto parts = split_line(line);
        if (parts.size() != 3) {
            error_message = "Snapshot format is invalid";
            return false;
        }

        Key key(decode_field(parts[0]));
        Value value(decode_field(parts[1]));
        StorageEntry entry(key, value);

        if (parts[2] != "-1") {
            const long long seconds = std::stoll(parts[2]);
            const TimePoint expire_at{std::chrono::seconds(seconds)};
            entry.restore_timer(std::make_optional(expire_at));
        }

        if (!entry.is_expired()) {
            entries.push_back(entry);
        }
    }

    storage.load_records(entries);
    return true;
}

const std::string& Snapshot::get_path() const {
    return path_;
}

std::string Snapshot::encode_field(const std::string& field) const {
    std::string encoded;
    for (char ch : field) {
        if (ch == '\\') {
            encoded += "\\\\";
        } else if (ch == '\t') {
            encoded += "\\t";
        } else if (ch == '\n') {
            encoded += "\\n";
        } else {
            encoded += ch;
        }
    }
    return encoded;
}

std::string Snapshot::decode_field(const std::string& field) const {
    std::string decoded;
    for (std::size_t i = 0; i < field.size(); ++i) {
        if (field[i] == '\\' && i + 1 < field.size()) {
            ++i;
            if (field[i] == 't') {
                decoded += '\t';
            } else if (field[i] == 'n') {
                decoded += '\n';
            } else {
                decoded += field[i];
            }
        } else {
            decoded += field[i];
        }
    }
    return decoded;
}

std::vector<std::string> Snapshot::split_line(const std::string& line) const {
    std::vector<std::string> parts;
    std::string current;
    bool escaped = false;

    for (char ch : line) {
        if (escaped) {
            current += '\\';
            current += ch;
            escaped = false;
            continue;
        }

        if (ch == '\\') {
            escaped = true;
            continue;
        }

        if (ch == '\t') {
            parts.push_back(current);
            current.clear();
            continue;
        }

        current += ch;
    }

    if (escaped) {
        current += '\\';
    }
    parts.push_back(current);
    return parts;
}
