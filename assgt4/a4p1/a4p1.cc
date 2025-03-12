#include <iostream>
#include <string>
#include <cassert>
#include "a4p1.h"
using namespace std;

// Implement these using a linked list, using your class notes

void Q_init (Queue& q) {
    q.first = nullptr;
    q.last = nullptr;
}


bool Q_isEmpty (const Queue& q) {
    return (q.first == nullptr) && (q.last == nullptr);
}


int Q_size (const Queue& q) {
    if (Q_isEmpty(q)){
        return 0;
    }
    Qnode* currNode = q.first;
    int cnt = 0;
    while (currNode){
        cnt++;
        currNode = currNode->next;
    }
    return cnt;
}


void Q_enter(Queue& q, std::string val) {
    Qnode* newNode = new Qnode{val, nullptr};
    if (Q_isEmpty(q)) {
        q.first = newNode;
        q.last = newNode;
    } else {
        q.last->next = newNode;
        q.last = newNode;
    }
    assert(!Q_isEmpty(q));
}


string Q_first (const Queue& q) { 
    if (Q_isEmpty(q)){
        cerr << "Error, queue is empty." << endl;
        assert(false);
    }
    else{
        return q.first->val;
    }
}


void Q_leave (Queue& q) {
    if (Q_isEmpty(q)){
        cerr << "Error, queue is empty." << endl;
        assert(false);
    }
    else{
        Qnode* tempNode = q.first;
        q.first = tempNode->next;
        delete tempNode;
        if (q.first == nullptr){
            q.last = nullptr;
        }
    }
}


void Q_nuke (Queue& q) {
    if (Q_isEmpty(q)){
        return;
    }
    Qnode* currNode = q.first;
    while(currNode->next){
        Qnode* tempNode = currNode;
        currNode = tempNode->next;
        delete tempNode;
    }
    delete currNode;
    q.first = nullptr;
    q.last = nullptr;
} 


// Now onto the PQ stuff, which makes use of the above Queue routines

// Free sample :)
void PQ_init (PQ& pq) { 
    pq = nullptr;
}

// Now implement these yourself.

bool PQ_isEmpty (const PQ& pq) {
    return !pq;
}


void PQ_enter(PQ& pq, std::string val, int priority) {
    if (pq == nullptr) {
        Qnode* newQnode = new Qnode{val, nullptr};
        pq = new PQnode{priority, Queue{newQnode, newQnode}, nullptr};
        return;
    }
    PQnode* currPQnode = pq;
    PQnode* prevPQnode = nullptr;
    while (currPQnode && (currPQnode->priority < priority)) {
        prevPQnode = currPQnode;
        currPQnode = currPQnode->next;
    }
    // priority already exists
    if (currPQnode && currPQnode->priority == priority) {
        Q_enter(currPQnode->q, val);
        return;
    }
    Qnode* newQnode = new Qnode{val, nullptr};
    Queue newQueue = {newQnode, newQnode};
    PQnode* newPQnode = new PQnode{priority, newQueue, currPQnode};
    if (prevPQnode == nullptr) {
        pq = newPQnode;
    } else {
        prevPQnode->next = newPQnode;
    }
}


string PQ_first (const PQ& pq) {
    if (PQ_isEmpty(pq)){
        cerr << "Error, priority queue is empty." << endl;
        assert(false);
    }
    else{
        return Q_first(pq->q);
    }
}


void PQ_leave (PQ& pq) {
    if (PQ_isEmpty(pq)){
        cerr << "Error, priority queue is empty." << endl;
        assert(false);
    }
    else{
        Q_leave(pq->q);
        if (Q_isEmpty(pq->q)){
            PQnode* tempPQnode = pq;
            pq = pq->next;
            delete tempPQnode;
        }
    }
}


int PQ_size (const PQ& pq) {
    if (PQ_isEmpty(pq)){
        return 0;
    }
    PQnode* currPQnode = pq;
    int cnt = 0;
    while (currPQnode){
        cnt+= Q_size(currPQnode->q);
        currPQnode = currPQnode->next;
    }
    return cnt;
}


int PQ_sizeByPriority (const PQ& pq, int priority) {
    if (PQ_isEmpty(pq)){
        return 0;
    }
    PQnode* currPQnode = pq;
    while (currPQnode){
        if (currPQnode->priority == priority){
            return Q_size(currPQnode->q);
        }
        currPQnode = currPQnode->next;
    }
    return 0;
}


int PQ_numPriorities (const PQ& pq) {
    if (PQ_isEmpty(pq)){
        return 0;
    }
    PQnode* currPQnode = pq;
    int cnt = 0;
    while (currPQnode){
        cnt++;
        currPQnode = currPQnode->next;
    }
    return cnt;
}


void PQ_nuke (PQ & pq) {
    if (PQ_isEmpty(pq)){
        return;
    }
    PQnode* currPQnode = pq;
    while (currPQnode->next){
        PQnode* tempPQnode = currPQnode;
        currPQnode = tempPQnode->next;
        Q_nuke(tempPQnode->q);
        delete tempPQnode;
    }
    Q_nuke(currPQnode->q);
    delete currPQnode;
    pq = nullptr;
}