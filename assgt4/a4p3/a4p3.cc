#include <iostream>
#include <string>
#include <cassert>
#include "a4p3.h"
using namespace std;

// You'll want to insert (and adapt) the code for queues & BSTs here
// so that you can use it in your SBL functions.
bool Q_isEmpty (const Queue& q) {
    return (q.first == nullptr) && (q.last == nullptr);
}

bool BST_isEmpty (const BST& root) {
    return nullptr == root;
}

int Q_size (const Queue& q) {
    if (Q_isEmpty(q)){
        return 0;
    }
    Qnode* currNode = q.first;
    int cnt = 0;
    while (currNode->next){
        cnt++;
        currNode = currNode->next;
    }
    return cnt;
}

void BST_insert (BST& root, BST_Node* node) {
    if (nullptr == root) {
        root = node;
        root->left = nullptr; 
        root->right = nullptr;
    } else if (node->name < root->name) {
        BST_insert(root->left, node);
    } else {
        BST_insert(root->right, node);
    } 
}

bool BST_has (const BST& root, std::string name) {
    if (nullptr == root) {
	    return false;
    } else if (root->name == name) {
	    return true;
    } else if (root->name > name) {
	    return BST_has (root->left, name);
    } else {
	    return BST_has (root->right, name);
    }
}

void BST_remove (BST& root, std::string name) { 
    // base case
    if (!root){
        cerr << "Error, couldn't find \"" << name << "\" in the BST\n";
        assert(false);
    }
    // recursive case
    if (name < root->name) {
        BST_remove(root->left, name);
    } else if (name > root->name) {
        BST_remove(root->right, name);
    } else { 
        // Case 1: No children
        if (!root->left && !root->right) {
            delete root;
            root = nullptr;
        } 
        // Case 2: One child (right)
        else if (!root->left) {
            BST temp = root;
            root = root->right;
            delete temp;
        // Case 2: One child (left)
        } else if (!root->right) {
            BST temp = root;
            root = root->left;
            delete temp;
        } 
        // Case 3: Two children
        else {
            BST_Node* successor = root->right;
            while (successor->left) {
                successor = successor->left;
            }
            root->name = successor->name;
            BST_remove(root->right, successor->name);
        }
    }
}


string BST_toString(const BST& root) {
    if (root == nullptr) {
        return "";
    }
    string left = BST_toString(root->left);
    string right = BST_toString(root->right);
    if (!left.empty()) left += ", ";
    if (!right.empty()) right = ", " + right;
    return left + root->name + right;
}


void BST_nuke (BST & root) {
    // base case
    if (!root){
        return;
    }
    // recursive case
    BST_nuke(root->left);
    BST_nuke(root->right);
    delete root;
    root = nullptr;
}


// Now implement the SBL functions
void SBL_init (SBL& sbl) {
    sbl.q.first = nullptr;
    sbl.q.last = nullptr;
    sbl.root = nullptr;
    sbl.numElts = 0;
} 


int SBL_size (const SBL& sbl){
    return sbl.numElts;
} 


void SBL_arrive(SBL& sbl, std::string name) {
    SBLnode* newNode = new SBLnode{name, nullptr, nullptr, nullptr};
    if (Q_isEmpty(sbl.q) && BST_isEmpty(sbl.root)) {
        sbl.q.first = newNode;
        sbl.q.last = newNode;
        sbl.root = newNode;
    }
    else {
        BST_insert(sbl.root, newNode);
        sbl.q.last->next = newNode;
        sbl.q.last = newNode;
    }
    sbl.numElts++;
}


void SBL_leave (SBL& sbl){
    if (Q_isEmpty(sbl.q) && BST_isEmpty(sbl.root)){
        cerr << "Error, SBL is empty." << endl;
        assert(false);
    }
    else{
        SBLnode* tempNode = sbl.q.first;
        sbl.q.first = tempNode->next;
        if (sbl.q.first == nullptr){
            sbl.q.last = nullptr;
        }
        BST_remove(sbl.root, tempNode->name);
    }
    sbl.numElts--;
} 


string SBL_first (const SBL& sbl) { 
    if (Q_isEmpty(sbl.q) && BST_isEmpty(sbl.root)){
        cerr << "Error, SBL is empty." << endl;
        assert(false);
    }
    else{
        return sbl.q.first->name;
    }
} 


bool SBL_has (const SBL& sbl, std::string name) {
    return BST_has(sbl.root, name);
} 


string SBL_toArrivalOrderString (const SBL& sbl) {
    if (Q_isEmpty(sbl.q)){
        return "[]";
    }
    SBLnode* currNode = sbl.q.first;
    string arrivalOrder = "[";
    while (currNode->next){
        arrivalOrder += currNode->name + ", ";
        currNode = currNode->next;
    }
    arrivalOrder += currNode->name + "]";
    return arrivalOrder;
}


string SBL_toLexicographicalOrderString (const SBL& sbl) {
    if (BST_isEmpty(sbl.root)){
        return "[]";
    }
    return "[" + BST_toString(sbl.root) + "]";
}


void SBL_nuke (SBL& sbl) {
    BST_nuke(sbl.root);
    sbl.q.first = nullptr;
    sbl.q.last = nullptr;
    sbl.numElts = 0;
}