#include "a3p1.h"

#include <string>
#include <cassert>
#include <iostream>

using namespace std;

// provided for you
void initStew(Stew& q) {
    // no preconditions
    // implementation
    q.first = nullptr;
    q.last = nullptr;
    // postconditions
    assert(isEmpty(q));
    assert(isValidStew(q));
}

// provided for you
bool isEmpty(const Stew& q) {
    // no preconditions
    // note: if we called isValidStew(q) here we would likely get
    // stuck in an infinite loop, because isValidStew(q) might
    // call isEmpty(q)
    return (q.first == nullptr) && (q.last == nullptr);
}

// @TODO: define what a wellformed node looks like
// Note that simply returning true will pass some tests.
// Similarly, simply triggering an assertion will pass some tests.
// That is inherent in any procedure that returns bool.
// The challenge is to pass all the tests.
bool isValidNode(const Node& n) {
    // either trip an assertion or return true
    assert(n.next != &n);
    assert(n.prev != &n);
    if (n.next || n.prev){
        assert(n.next != n.prev);
    }
    // // never return false
    // assert(true); // make this more interesting
    // no assertions tripped, so return true
    return true;
}

// @TODO: define what a wellformed stew looks like
// Note that simply returning true will pass some tests.
// Similarly, simply triggering an assertion will pass some tests.
// That is inherent in any procedure that returns bool.
// The challenge is to pass all the tests.
bool isValidStew(const Stew& s) {
    // either trip an assertion or return true
    if (s.first) {
        assert(isValidNode(*s.first));
        assert(s.last);
    }
    if (s.last) {
        assert(isValidNode(*s.last));
        assert(s.first);
    }
    
    Node* currNode = s.first;
    Node* prevNode = nullptr;
    while (currNode) {
        assert(isValidNode(*currNode));
        assert(currNode->prev == prevNode);
        prevNode = currNode;
        currNode = currNode->next;
    }
    assert(prevNode == s.last);
    // // never return false
    // assert(true); // make this more interesting
    // no assertions tripped, so return true
    return true;
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void addFront(Stew& q, string val) {
    // preconditions
    assert(isValidStew(q));
    // implementation
    Node* addNode = new Node;
    addNode->val = val;
    addNode->prev = nullptr;
    if (!isEmpty(q)){
        addNode->next = q.first;
        q.first->prev = addNode;
        q.first = addNode;
    }
    else{
        addNode->next = nullptr;
        q.first = addNode;
        q.last = addNode;
    }
    // postconditions
    assert(!isEmpty(q));
    assert(isValidStew(q));
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void addBack(Stew& q, string val) {
    // preconditions
    assert(isValidStew(q));
    // implementation
    Node* addNode = new Node;
    addNode->val = val;
    addNode->next = nullptr;
    if (!isEmpty(q)){
        addNode->prev = q.last;
        q.last->next = addNode;
        q.last = addNode;
    }
    else{
        addNode->prev = nullptr;
        q.first = addNode;
        q.last = addNode;
    }
    // postconditions
    assert(!isEmpty(q));
    assert(isValidStew(q));
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void leaveFront(Stew& q) {
    // preconditions
    assert(isValidStew(q));
    assert(!isEmpty(q));
    // implementation
    Node* tempFirst = q.first;
    if (q.first != q.last){
        q.first = q.first->next;
        q.first->prev = nullptr;
    }
    else{
        q.first = nullptr;
        q.last = nullptr;
    }
    delete(tempFirst);
    // postconditions
    assert(isValidStew(q));
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void leaveBack(Stew& q) {
    // preconditions
    assert(isValidStew(q));
    assert(!isEmpty(q));
    // implementation
    Node* tempLast = q.last;
    if (q.first != q.last){
        q.last = q.last->prev;
        q.last->next = nullptr;
    }
    else{
        q.first = nullptr;
        q.last = nullptr;
    }
    delete(tempLast);
    // postconditions
    assert(isValidStew(q));
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
string peekBack(const Stew& q) {
    // preconditions
    assert(isValidStew(q));
    assert(!isEmpty(q));
    // implementation
    // postconditions
    // return result
    return q.last->val; // so this stub compiles and runs
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
string peekFront(const Stew& q) {
    // preconditions
    assert(isValidStew(q));
    assert(!isEmpty(q));
    // implementation
    // postconditions ??
    // return result
    return q.first->val; // so this stub compiles and runs
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
string toString(const Stew& q, char direction) {
    // preconditions
    assert(isValidStew(q));
    // implementation
    if (direction == 'f'){
        if (isEmpty(q)){
            return "[]";
        }
        string str = "[";
        Node* currNode = q.first;
        while(currNode->next){
            str += currNode->val + ", ";
            currNode = currNode->next;
        }
        str += currNode->val + "]";
        // postconditions
        assert(isValidStew(q));
        // return result
        return str; // so this stub compiles and runs
    }
    else if (direction == 'r'){
        if (isEmpty(q)){
            return "[]";
        }
        string str = "[";
        Node* currNode = q.last;
        while(currNode->prev){
            str += currNode->val + ", ";
            currNode = currNode->prev;
        }
        str += currNode->val + "]";
        // postconditions
        assert(isValidStew(q));
        // return result
        return str;
    }
    else{
        return "Error, illegal direction: (" + string(1, direction) + ")";;
    }
}

// @TODO: Preconditions, Postconditions, Tests, Implementation (in that order)
void nuke(Stew& q) {
    // preconditions
    assert(isValidStew(q));
    // implementation
    Node* currNode = q.first;
    while (currNode) {
        Node* toDestroy = currNode;
        currNode = currNode->next;
        delete(toDestroy);
    }
    q.first = nullptr;
    q.last = nullptr;
    // postconditions
    assert(isEmpty(q));
}
