#include <iostream>
#include <string>
#include <cctype> // for tolower()
#include <map>
#include <cassert>
#include "a5p2.h"

using namespace std;
    
// Default constructor
LexTree::LexTree() : isWord(false), children() {}

// Default destructor
LexTree::~LexTree() {
    for (auto& child : children) {
        delete child.second;
    }
}

bool LexTree::isValid() const {
    // Check root node
    if (!isWord && children.empty()) {
        return true;
    }

    for (auto& child : children){
        assert(islower(child.first));
        assert(child.second->isValidHelper());
    }

    return true;
}

bool LexTree::isValidHelper() const {
    // Check if all leaf nodes have isWord = true
    if (!isWord && children.empty()) {
        assert(false);
    }

    for (auto& child : children) {
        assert(islower(child.first));
        assert(child.second->isValidHelper());
    }

    return true;
}

void LexTree::addWord(const string& s) {
    assert(isValid()); // precondition

    LexTree* current = this;
    for (char c : s) {
        c = tolower(c);
        if (current->children.find(c) == current->children.end()) {
            current->children[c] = new LexTree();
        }
        current = current->children[c];
    }
    current->isWord = true;

    assert(isValid()); // postcondition
}

bool LexTree::hasWord(const string& s) const {
    assert(isValid()); // precondition

    const LexTree* current = this;
    for (char c : s) {
        c = tolower(c);
        if (current->children.find(c) == current->children.end()) {
            return false;
        }
        current = current->children.at(c);
    }

    return current->isWord;
}

string LexTree::toString() const {
    assert(isValid()); // precondition

    string result = "";
    string currentWord = "";
    toStringHelper(result, currentWord);

    return result;
}

void LexTree::toStringHelper(string& result, string& currentWord) const {
    if (isWord) {
        result += currentWord + '\n';
    }

    for (const auto& child : children) {
        currentWord.push_back(child.first);
        child.second->toStringHelper(result, currentWord);
        currentWord.pop_back();
    }
}
