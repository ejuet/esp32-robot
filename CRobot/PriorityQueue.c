//
// Created by li on 26.01.2022.
//

//Priority Queue Implementation
//TODO: Implement Priority Queue as Max Heap

#include "PriorityQueue.h"
#include <stdlib.h>
#include <stdio.h>


typedef struct Node node;
struct Node{
    void* content;
    int priority; // the higher the priority, the more important content is
    node* nextNode;
};


typedef struct PriorityQueue priorityQueue;

void insert(priorityQueue* pq, void* content, int priority){
    //Create new Node
    node* n = malloc(sizeof(node));
    n->priority = priority;
    n->content = content;
    n->nextNode = NULL;

    if((pq->head)==NULL){
        pq->head = n;
        return;
    }
    node* current = pq->head;
    node* predecessor = NULL;
    while(current!=NULL){
        if(current->priority<priority){
            //Insert node before current
            break;
        }
        predecessor = current;
        current = current->nextNode;
    }
    if(predecessor==NULL){
        //Insert node as head;
        n->nextNode = pq->head;
        pq->head = n;
    }
    else{
        //Insert node between predecessor and current
        predecessor->nextNode = n;
        n->nextNode = current;
    }

}

void print(priorityQueue* pq){
    node* current = pq->head;
    while(current!=NULL){
        printf("%i, ", *((int*)current->content));
        current = current->nextNode;
    }
    printf("\n");
}

void* front(priorityQueue* pq){
    return pq->head->content;
}

void dequeue(priorityQueue* pq){
    node* front_node = pq->head;
    pq->head = pq->head->nextNode;
    free(front_node);
}

priorityQueue* createPriorityQueue(){
    priorityQueue* q = malloc(sizeof(priorityQueue));
    q->head=NULL;
    return q;
}

void deletePriorityQueue(priorityQueue* pq){
    free(pq);
}

void foreachNode(priorityQueue* pq, void(*funct)(void*)){
    node* n = pq->head;
    while(n!=NULL){
        funct(n->content);
        n = n->nextNode;
    }
}

unsigned char isEmpty(priorityQueue* pq){
    return pq->head==NULL;
}

void doSth(void* b){
    printf("%i, hihi, ", *((int*)b));
}

/*
int main(){
    priorityQueue* r = createPriorityQueue();

    int a = 4;
    int b = 234;
    int c = 756234;
    insert(r, &a, 12);
    printf("Head: %i\n", *((int*)front(r)));
    insert(r, &c, 11);
    insert(r, &b, 13);
    insert(r, &b, 0);
    print(r);

    foreachNode(r, &doSth);

    dequeue(r);
    dequeue(r);
    dequeue(r);
    dequeue(r);
    print(r);
    printf("%i", isEmpty(r));


    //deletePriorityQueue(r);
}
 */
