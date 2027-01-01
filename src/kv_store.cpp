#include<string>
#include "kv_store.hpp"

void KVStore::set(const std::string& key, const std::string& value){
    store[key] = value;
}

std::optional<std::string> KVStore::get(const std::string& key){
    auto it = store.find(key);
    if(it == store.end()) return std::nullopt;
    return it->second;
}

bool KVStore::del(const std::string& key){
    if(store.erase(key)) return true;
    return false;
}

std::size_t KVStore::size() const{
    return store.size();
}