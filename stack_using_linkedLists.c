#include <stdio.h>
#include <stdlib.h>

struct node{
    int data;
    struct node *next;
};

struct node *top = NULL;

void freeStack(){
    while(top != NULL){
        struct node *temp = top;
        top = top->next;
        free(temp);
    }
}

struct node* createNode(int data){
    struct node *newNode = malloc(sizeof(struct node));
    if(newNode == NULL){
        printf("Memory allocation failed\n");
        return NULL;
    }

    newNode->data = data;
    newNode->next = NULL;

    return newNode;
}

int push(int data){
    struct node *newNode = createNode(data);
    if(newNode == NULL){
        return 0;
    }

    newNode->next = top;
    top = newNode;
    return 1;
}

int pop(){
    if(top == NULL){
        printf("Stack is Empty\n");
        return 0;
    }

    struct node *temp = top;
    top = top->next;
    printf("Popped data: %d\n", temp->data);
    free(temp);
    return 1;
}

int peek(){
    if(top == NULL){
        printf("Stack is empty\n");
        return 0;
    }
    printf("The top of the stack is: %d",top->data);
    return 1;
}

int main(){
    int choice;
    int value;
    bool flag = true;
    while(flag){
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }
        switch(choice){
            case 1:
                printf("Enter the value to be pushed: ");
                scanf(" %d", &value);
                push(value);
                break;
            case 2:
                pop();
                break;
            case 3:
                peek();
                break;
            case 4:
                flag = false;
                break;
            default:
                printf("Invalid option\n");
                break;
        }
    }
    freeStack();
}