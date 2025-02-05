#include <iostream>
#include <string>
#include <vector>
#include <cassert>

#include "a2p2.h"

using namespace std;

Node* makeList (const std::vector<std::string> v) {
    // recursive case
    if (v.size() > 0){
        vector<string> sv(v.begin() + 1, v.end());
        Node* entry = new Node();
        entry->val = v[0];
        entry->next = makeList(sv);
        return entry;
    }
    // base case
    return nullptr;
}

std::string list2string (const Node *first) {
    // base case 1: first is null
    if (first == nullptr){
        return "";
    }
    // base case 2: next is null
    if (first->next == nullptr){
        return first->val;
    }
    // recursive case
    return first->val + " " + list2string(first->next);
}

std::string pair2sortedString (const Node *p1, const Node *p2) {
    assert(p1);
    assert(p2);
    if (p1->val < p2->val){
        return p1->val + " " + p2->val;
    }
    return p2->val + " " + p1->val;
}

Node* sortPair (Node *p1, Node *p2) {
    assert(p1);
    assert(p2);
    if (p1->val < p2->val){
        p1->next = p2;
        p2->next = nullptr;
        return p1;
    }
    p2->next = p1;
    p1->next = nullptr;
    return p2;
}

Node* makeSortedPairList (const std::string s1, const std::string s2) {
    vector<string> sorted;
    if (s1 < s2){
        sorted.push_back(s1);
        sorted.push_back(s2);
    }
    else{
        sorted.push_back(s2);
        sorted.push_back(s1);
    }
    return makeList(sorted);
}

Node* append (Node *p1, Node *p2) {
    if (!p1){
        return p2;
    }
    Node* curr = p1;
    while(curr->next){
        curr = curr->next;
    }
    curr->next = p2;
    return p1;
}

void printReverseRecursive () {
    string s;
    cin >> s;
    if (!cin.fail()){
        printReverseRecursive();
        cout << s << endl;
    }
}
