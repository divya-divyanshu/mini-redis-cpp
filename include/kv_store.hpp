#pragma once
#include<cstddef>
#include<string>
#include<optional>
#include<unordered_map>

#include<chrono>
#include<cstdint>
#include<list>
#include<mutex>

class KVStore{
    
    struct Entry{
        std::string value;
        std::optional<std::chrono::steady_clock::time_point> expires_at;
        std::list<std::string>::iterator lru_it;
    };

    std::size_t capacity;
    std::list<std::string> lru_list; // front = most recently used, back = least recently used
    std::unordered_map<std::string, Entry>store;

    mutable std::mutex mtx;

    public:

    explicit KVStore(std::size_t capacity = 0);

    void set(const std::string& key, const std::string& value, std::optional<std::int64_t> ttl_ms = std::nullopt);
    std::optional<std::string> get(const std::string& key);
    bool del(const std::string& key);
    std::size_t size() const;

};