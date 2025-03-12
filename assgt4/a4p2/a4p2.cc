#include <iostream>
#include <string>
#include <cassert>
#include "a4p2.h"

using namespace std;

void BST_init (BST& root) {
    root = nullptr;
}

bool BST_isEmpty (const BST& root) {
    return nullptr == root;
}

bool BST_has (const BST& root, std::string key) {
    if (nullptr == root) {
	    return false;
    } else if (root->key == key) {
	    return true;
    } else if (root->key > key) {
	    return BST_has (root->left, key);
    } else {
	    return BST_has (root->right, key);
    }
}

void BST_insert (BST& root, std::string key) {
    if (nullptr == root) {
        root = new BST_Node; 
        root->key = key; 
        root->left = nullptr; 
        root->right = nullptr;
    } else if (key < root->key) {
	    BST_insert(root->left, key);
    } else {
	    BST_insert(root->right, key);
    } 
}

void BST_print (const BST& root) {
    if (nullptr != root) {
        BST_print (root->left);
        cout << root->key << endl;
        BST_print (root->right);
    }
}

// Now you do this one ...
void BST_remove (BST& root, std::string key) { 
    // base case
    if (!root){
        cerr << "Error, couldn't find \"" << key << "\" in the BST\n";
        assert(false);
    }
    // recursive case
    if (key < root->key) {
        BST_remove(root->left, key);
    } else if (key > root->key) {
        BST_remove(root->right, key);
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
            root->key = successor->key;
            BST_remove(root->right, successor->key);
        }
    }
}

// ... and this one too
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
