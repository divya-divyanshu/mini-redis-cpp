#include "kv_store.hpp"
#include<iostream>
#include<cassert>
#include<chrono>
#include<thread>

int main(){
    KVStore kv;

    //Empty store
    assert(kv.size() == 0 && "Store should be Empty");
    assert(!(kv.get("a").has_value()) && "Store should not have key as 'a'");

    // Insert and get
    kv.set("a", "1"); // set is void so can't be inside assert
    assert(kv.get("a") == "1" && "At key a, value 1 is present");
    assert(kv.size() == 1 && "Size of store is 1");

    // Overwrite and get
    kv.set("a", "2");
    assert(kv.get("a") == "2" && "At key a, value 2 is present");
    assert(kv.size() == 1 && "Size of store is 1");

    // Delete
    assert(kv.del("a") == true && "Key a is successfully deleted");
    assert(kv.del("a") == false && "Key a is already deleted");
    assert(kv.size() == 0 && "Store should be Empty");

    std::cout<<"All test cases of step 1 passed successfully"<<std::endl;

    KVStore lru(2);

    // LRU eviction after get
    lru.set("a", "1");
    lru.set("b", "2");
    assert(lru.get("a") == "1" && "Key a has value 1");
    lru.set("c", "3");
    assert(!lru.get("b").has_value() && "b should been evicted");
    assert(lru.get("a") == "1" && "key a has value 1");
    assert(lru.get("c") == "3" && "key c has value 3");
    assert(lru.size() == 2 && "Store has size as 2");

    // LRU eviction after set overwrite
    KVStore lru2(2);
    lru2.set("a", "1");
    lru2.set("b", "2");
    lru2.set("a", "10");
    lru2.set("c", "3");
    assert(!lru2.get("b").has_value() && "b should been evicted");
    assert(lru2.get("a") == "10" && "updated value of kay 'a' is 10");
    assert(lru2.get("c").has_value() && "c exists");

    // LRU consistency after del
    KVStore lru3(2);
    lru3.set("a", "1");
    lru3.set("b", "2");
    lru3.del("a");
    lru3.set("c", "3");
    assert(lru3.get("b") == "2" && "key b has value 2");
    assert(lru3.get("c") == "3" && "key c has value 3");
    assert(lru3.size() == 2 && "Store has size as 2");

    // TTL expiration on get
    KVStore ttl(2);
    ttl.set("a", "1", 50);
    assert(ttl.get("a") == "1" && "key a has value as 1");
    assert(ttl.size() == 1 && "Store size is currently 1");
    
    std::this_thread::sleep_for(std::chrono::milliseconds(80));

    assert(ttl.get("a").has_value() == false && "Key should expire after ttl expiration");
    assert(ttl.size() == 0 && "Store size is 0, key a is purged at get, after ttl expiration");

    //  TTL expiration on del

    KVStore ttl2(2);

    ttl2.set("a", "1", 50);
    
    std::this_thread::sleep_for(std::chrono::milliseconds(80));

    assert(ttl2.del("a") == false && "Key a's ttl is already expired");
    assert(ttl2.size() == 0 && "Store size is 0, key a is purged after ttl expiration");

    // TTL cleared on overwrite

    KVStore ttl3(2);
    ttl3.set("a", "1", 50);
    ttl3.set("a", "1");
    std::this_thread::sleep_for(std::chrono::milliseconds(80));
    assert(ttl3.get("a") == "1" && "Key has no ttl so, is not expired even after 80ms sleep");

    std::cout<<"All test cases of step 2 passed successfully"<<std::endl;
    
    
    return 0;

}