#include "a3p2.h"

#include <string>
#include <cassert>

using namespace std;


// provided for you
NodeChunk* createNewNodeChunk(const int chunkSize) {
    // preconditions
    assert(chunkSize > 0);
    // implementation
    NodeChunk* newNodeChunk = new NodeChunk;
    newNodeChunk->next = nullptr;
    newNodeChunk->val = new string[chunkSize];
    // C++ will initialize this array with empty strings
    // we will switch to our special value for unused stack slots
    for (int i=0; i < chunkSize; i++) {
        newNodeChunk->val[i] = UNUSED_SLOT;
    }
    // postconditions
    return newNodeChunk;
}

// provided for you
void initStack(const int chunkSize, Stack& s){
    // preconditions
    assert(chunkSize > 0);
    // implementation
    s.chunkSize = chunkSize;
    s.firstChunk = nullptr;
    s.topElt = -1;
    // postconditions
    assert(isEmpty(s));
    assert(isValidStack(s));
}

// provided for you
bool isEmpty(const Stack& s) {
    // do not call isValidStack() from here
    // because isEmpty() is part of isValidStack()
    return nullptr == s.firstChunk;
}

// @TODO: define what a wellformed chunkystack looks like
// Note that simply returning true will pass some tests.
// Similarly, simply triggering an assertion will pass some tests.
// That is inherent in any procedure that returns bool.
// The challenge is to pass all the tests.
bool isValidStack(const Stack& s) {
    // either trip an assertion or return true
    // never return false
    assert(true); // make this more interesting
    // no assertions tripped, so return true
    return true;
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void push(const string v, Stack& s) {
    // preconditions
    // implementation
    // postconditions
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void pop(Stack& s) {
    // preconditions
    // implementation
    // postconditions
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
int size(const Stack& s) {
    // preconditions
    // implementation
    // postconditions
    // return result
    return -1; // something so this stub compiles
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void swap(Stack& s) {
    // preconditions
    // implementation
    // postconditions
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
string toString(const Stack& s) {
    // preconditions
    // implementation
    // postconditions
    // return result
    return "[]"; // something so this stub compiles
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
string top(const Stack& s) {
    // preconditions
    // implementation
    // postconditions
    // return result
    return ""; // something so this stub compiles
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void nuke(Stack& s) {
    // preconditions
    // implementation
    // postconditions
}
