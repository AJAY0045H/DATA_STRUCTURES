#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct queue{
    int data;
    struct queue *next;
};

struct queue *front = NULL;
struct queue *rear = NULL;

struct queue *createNode(int data){
    struct queue *newNode = malloc( sizeof(struct queue));

    if(newNode == NULL){
        printf("Memory allocation failed\n");
        return NULL;
    }

    newNode->data = data;
    newNode->next = NULL;

    return newNode;
}

void enqueue(int data){
    struct queue *newNode = createNode(data);

    if(newNode == NULL){
        printf("Enqueue failed\n");
        return;
    }

    if(rear == NULL){
        front = rear = newNode;
        return;
    }

    rear->next = newNode;
    rear = newNode;
}

void dequeue(){
    
    if(front == NULL){
        printf("Queue is empty\n");
        return;
    }

    struct queue *temp = front;
    front = front->next;
    if(front == NULL){
        rear = NULL;    
    }

    printf("Dequeued data: %d\n",temp->data);
    free(temp);
}

void peek(){

    if(front == NULL){
        printf("Queue is empty\n");
        return;
    }

    printf("The front of the queue is: %d\n",front->data);

}

int main(){
    dequeue();
    enqueue(10);   
    enqueue(20);   
    enqueue(30);   
    enqueue(40);   
    enqueue(50);

    dequeue();
    dequeue();
    dequeue();
    dequeue();
    peek();
    dequeue();

}