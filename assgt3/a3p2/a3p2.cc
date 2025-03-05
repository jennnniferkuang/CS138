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
    assert(s.chunkSize > 0);
    assert(s.topElt < s.chunkSize);
    
    if (isEmpty(s)){
        assert(s.topElt == -1);
        return true;
    }

    NodeChunk* slow = s.firstChunk;
    NodeChunk* fast = s.firstChunk;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        assert(slow != fast);
    }

    NodeChunk* currChunk = s.firstChunk;
    assert(currChunk->next != currChunk);
    assert(currChunk->next != s.firstChunk);
    for (int i = 0; i <= s.topElt; i++){
        assert(currChunk->val[i] != UNUSED_SLOT);
    }
    for (int i = s.topElt + 1; i < s.chunkSize; i++){
        assert(currChunk->val[i] == UNUSED_SLOT);
    }
    currChunk = currChunk->next;
    while(currChunk){
        assert(currChunk->next != currChunk);
        assert(currChunk->next != s.firstChunk);
        for (int i = 0; i < s.chunkSize; i++){
            assert(currChunk->val[i] != UNUSED_SLOT);
        }
        currChunk = currChunk->next;
    }
    // no assertions tripped, so return true
    return true;
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void push(const string v, Stack& s) {
    // preconditions
    assert(isValidStack(s));
    // implementation
    if(isEmpty(s)){ // empty list, create new chunk
        NodeChunk* newNode = createNewNodeChunk(s.chunkSize);
        newNode->val[0] = v;
        s.firstChunk = newNode;
        s.topElt = 0;
    }
    else if (s.topElt == s.chunkSize - 1){ // chunk overflow, create new chunk
        NodeChunk* newNode = createNewNodeChunk(s.chunkSize);
        newNode->val[0] = v;
        newNode->next = s.firstChunk;
        s.firstChunk = newNode;
        s.topElt = 0;
    }
    else{ // add to existing chunk
        s.topElt++;
        s.firstChunk->val[s.topElt] = v;
    }
    // postconditions
    assert(isValidStack(s));
    assert(!isEmpty(s));
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void pop(Stack& s) {
    // preconditions
    assert(isValidStack(s));
    assert(!isEmpty(s));
    // implementation
    if (size(s) == 1){
        nuke(s);
    }
    else{
        s.firstChunk->val[s.topElt] = UNUSED_SLOT;
        s.topElt--;
        if (s.topElt < 0){
            NodeChunk* temp = s.firstChunk;
            s.firstChunk = s.firstChunk->next;
            delete[] temp->val;
            delete temp;
            s.topElt = s.chunkSize - 1;
        }
    }
    // postconditions
    assert(isValidStack(s));
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
int size(const Stack& s) {
    // preconditions
    assert(isValidStack(s));
    // implementation
    if (isEmpty(s)){
        return 0;
    }
    size_t size = s.topElt + 1;
    if (s.firstChunk->next){
        NodeChunk* currNode = s.firstChunk->next;
        while(currNode){
            size += s.chunkSize;
            currNode = currNode->next;
        }
    }
    // postconditions
    assert(isValidStack(s));
    // return result
    return size;
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void swap(Stack& s) {
    // preconditions
    assert(isValidStack(s));
    assert(size(s) > 1);
    // implementation
    // NodeChunk* currNode = s.firstChunk;
    // NodeChunk* prevNode = nullptr;
    // while(currNode->next){
    //     prevNode = currNode;
    //     currNode = currNode->next;
    // }
    if (s.topElt == 0){ // swap between chunks
        string temp = s.firstChunk->val[s.topElt];
        s.firstChunk->val[s.topElt] = s.firstChunk->next->val[s.chunkSize - 1];
        s.firstChunk->next->val[s.chunkSize - 1] = temp;
    }
    else{ // swap within chunk
        string temp = s.firstChunk->val[s.topElt];
        s.firstChunk->val[s.topElt] = s.firstChunk->val[s.topElt - 1];
        s.firstChunk->val[s.topElt - 1] = temp;
    }
    // postconditions
    assert(isValidStack(s));
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
string toString(const Stack& s) {
    // preconditions
    assert(isValidStack(s));
    // implementation
    if (isEmpty(s)){
        return "[]";
    }
    string str = "[";
    for (int i = s.topElt; i > 0; i--){ // iterate only up to the topElt in first chunk
        str += s.firstChunk->val[i] + ", ";
    }
    if (size(s) <= s.chunkSize){
        str += s.firstChunk->val[0] + "]";
    }
    else{
        str += s.firstChunk->val[0] + ", ";
        NodeChunk* currNode = s.firstChunk->next;
        while(currNode->next){ // iterate and add all vals in chunks before the last chunk
            for (int i = s.chunkSize - 1; i >= 0; i--){
                str += currNode->val[i] + ", ";
            }
            currNode = currNode->next;
        }
        for (int i = s.chunkSize - 1; i > 0; i--){
            str += currNode->val[i] + ", ";
        }
        str += currNode->val[0] + "]";
    }
    // postconditions
    assert(isValidStack(s));
    // return result
    return str;
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
string top(const Stack& s) {
    // preconditions
    assert(isValidStack(s));
    assert(!isEmpty(s));
    // return result
    return s.firstChunk->val[s.topElt];
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void nuke(Stack& s) {
    // preconditions
    assert(isValidStack(s));
    // implementation
    if (isEmpty(s)){
        return;
    }
    NodeChunk* currChunk = s.firstChunk;
    while(currChunk){
        NodeChunk* temp = currChunk;
        currChunk = currChunk->next;
        delete[] temp->val;
        delete temp;
    }
    s.topElt = -1;
    s.firstChunk = nullptr;
    // postconditions
    assert(isValidStack(s));
    assert(isEmpty(s));
}
