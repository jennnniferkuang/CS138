#include <string>
#include "a6p2.h"

using namespace std;

// TODO - Implement the SmartHashTable class
SmartHashTable::SmartHashTable() : HashTable() {}

SmartHashTable::SmartHashTable(int k) : HashTable(k) {}

SmartHashTable::~SmartHashTable() {}

int SmartHashTable::hash(string key) const{
    /* Simplified polynomial rolling (Rabin-Karp) algorithm
    Sources:
     * https://stackoverflow.com/questions/71861791/how-can-we-write-a-polynomial-hash-function-with-given-prime
     * https://cp-algorithms.com/string/string-hashing.html
     * https://cp-algorithms.com/string/rabin-karp.html
     * https://github.com/jermp/pthash/blob/master/src/example.cpp
     */

    int hashValue = 0;
    const int base = 31; // A prime number
    const int mod = 1000000007; // Arbitrary large prime number
    int power = 1;

    for (int i = 0; i < key.size(); i++) {
        int val = key[i];
        hashValue = (hashValue + val * power) % mod;
        power = (power * base) % mod;
    }

    hashValue %= getTableSize();
    if (hashValue < 0) {
        hashValue += getTableSize();
    }
    
    return hashValue;
}