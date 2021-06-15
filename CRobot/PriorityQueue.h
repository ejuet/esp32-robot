//
// Created by li on 26.01.2022.
//

#ifndef TESTC17_PRIORITYQUEUE_H
#define TESTC17_PRIORITYQUEUE_H

struct Node; typedef struct Node node;

struct PriorityQueue{
    node* head;
};
typedef struct PriorityQueue priorityQueue;

void foreachNode(priorityQueue* pq, void(*funct)(void*));

void deletePriorityQueue(priorityQueue* pq);

priorityQueue* createPriorityQueue();

void dequeue(priorityQueue* pq);

void* front(priorityQueue* pq);

void print(priorityQueue* pq);

void insert(priorityQueue* pq, void* content, int priority);

unsigned char isEmpty(priorityQueue* pq);

#endif //TESTC17_PRIORITYQUEUE_H
