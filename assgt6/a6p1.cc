#include <string>
#include <fstream>
#include "HashTable.h"
#include "a6p1.h"

using namespace std;

// TODO - Implement the SimpleHashTable class
SimpleHashTable::SimpleHashTable() : HashTable() {}

SimpleHashTable::SimpleHashTable(int k) : HashTable(k) {}

SimpleHashTable::~SimpleHashTable() {}

int SimpleHashTable::hash (string key) const{
    int hashValue = 0;
    // Add ASCII value of each character
    for (char c : key) {
        hashValue += c;
    }
    return hashValue % getTableSize();
}


// TODO - Finsh off the implementation of the HashTable class
void HashTable::remove(string word) {
    if (!lookup(word)) {
        return; // Word does not exist in table, do nothing
    }

    // Find bucket and remove word
    const int bucket = hash(word);
    Node* currNode = table.at(bucket);
    Node* prevNode = nullptr;
    while (currNode) {
        if (currNode->word == word) {
            if (prevNode == nullptr) {
                table.at(bucket) = currNode->next;
            } else {
                prevNode->next = currNode->next;
            }
            delete currNode;
            return;
        }
        prevNode = currNode;
        currNode = currNode->next;
    }
}

void HashTable::insert(ifstream& file) {
    string word;
    while (file >> word) {
        insert(word);
    }
}
