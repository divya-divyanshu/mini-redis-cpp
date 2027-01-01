#include "kv_store.hpp"
#include<iostream>
#include<cassert>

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
    
    return 0;

}