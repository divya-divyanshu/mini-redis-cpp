#include<string>
#include "kv_store.hpp"


KVStore::KVStore(std::size_t capacity) : capacity(capacity){}  

void KVStore::set(const std::string& key, const std::string& value, std::optional<std::int64_t>ttl_ms){
    std::lock_guard<std::mutex> lock(mtx); // mutex
    std::optional<std::chrono::steady_clock::time_point> timee = std::nullopt;
    if(ttl_ms.has_value())
        timee = std::chrono::steady_clock::now()+std::chrono::milliseconds(*ttl_ms);
    
    auto it = store.find(key);
    if(it != store.end()){
        it->second.value = value;
        it->second.expires_at = timee;
        lru_list.splice(lru_list.begin(), lru_list, it->second.lru_it);
    }
    else{
        lru_list.push_front(key);
        store[key] = {value, timee, lru_list.begin()};
    }
    if (capacity > 0 && store.size() > capacity){
        store.erase(lru_list.back());
        lru_list.pop_back();
    }
}

std::optional<std::string> KVStore::get(const std::string& key){

    std::lock_guard<std::mutex> lock(mtx);

    auto it = store.find(key);
    if(it == store.end()) return std::nullopt;

    if(it->second.expires_at.has_value() && *(it->second.expires_at) <= std::chrono::steady_clock::now()){
        lru_list.erase(it->second.lru_it);
        store.erase(it);
        return std::nullopt;
    }
 
        lru_list.splice(lru_list.begin(), lru_list, it->second.lru_it);
        return it->second.value;
}

bool KVStore::del(const std::string& key){

    std::lock_guard<std::mutex> lock(mtx);

    auto it = store.find(key);

    if(it == store.end()) return false;

    bool isExp = false;
    if(it->second.expires_at.has_value() && *(it->second.expires_at) <= std::chrono::steady_clock::now()) isExp = true;
    lru_list.erase(it->second.lru_it);
    store.erase(it);

    return !isExp;
}

std::size_t KVStore::size() const{

    std::lock_guard<std::mutex> lock(mtx);
    
    return store.size();
}