#pragma once
#include<cstddef>
#include<string>
#include<optional>
#include<unordered_map>

class KVStore{
    
    std::unordered_map<std::string, std::string> store;

    public:

    void set(const std::string& key, const std::string& value);
    std::optional<std::string> get(const std::string& key);
    bool del(const std::string& key);
    std::size_t size() const;

};