#include <stdio.h>
#include <stdlib.h>


typedef struct node{
    int data;
    struct node *next;
}listNode;

listNode *head = NULL;
void freeList(){
    if(head == NULL){
        return;
    }
    while(head != NULL){
        listNode *temp = head;
        head = head->next;
        free(temp);
    }
    head = NULL;
    printf("The list is freed\n");
}
listNode *createNode(int data){
    listNode *newNode = calloc(1,sizeof(listNode));
    if(newNode == NULL){
        printf("Memory allocation failed\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void displayList(){
    listNode *curr = head;
    if(curr == NULL){
        printf("List is empty\n");
        return;
    }
    while(curr != NULL) {
        printf("%d",curr->data);
        if(curr->next != NULL){
            printf("->");
        }
        curr = curr->next;
    }
    printf("\n");
}
int insertAtBeginning(int data){
    listNode *newNode = createNode(data);
    if(newNode == NULL) return 0;

    newNode->next = head;
    head = newNode;

    return 1;
}
int insertAtMiddle(int data, int pos){
    if(pos < 1) return 0;

    if(pos == 1){
        return insertAtBeginning(data);
    }

    listNode *curr = head;
    for(int listIndex = 1; curr != NULL && listIndex < pos - 1; listIndex++, curr = curr->next);
    
    if(!curr) {
        printf("Invalid position\n");
        return 0;
    }

    listNode *newNode = createNode(data);

    if(!newNode) return 0;

    newNode->next = curr->next;
    curr->next = newNode;

    return 1;
}

int insertAtEnd(int data){
    listNode *newNode = createNode(data);
    if(newNode == NULL){
        printf("Memory allocation failed\n");
        return 0;
    }
    listNode *curr = head;
    if(head == NULL){
        return insertAtBeginning(data);
    }
    while(curr->next != NULL){
        curr = curr->next;
    }
    curr->next = newNode;
    return 1;
}

int delete(int data) {
    if (head == NULL) return 0;

    if (head->data == data) {
        listNode *temp = head;
        head = head->next;
        free(temp);
        return 1;
    }

    listNode *curr = head;

    while (curr->next != NULL && curr->next->data != data) {
        curr = curr->next;
    }

    if (curr->next == NULL) return 0;

    listNode *temp = curr->next;
    curr->next = curr->next->next;
    free(temp);

    return 1;
}

void deleteAtPosition(int pos){
    listNode *curr = head;
    int idx = 1;
    while(!curr->next && idx < pos){
        idx++;
        curr = curr->next;
    }
    if(idx + 1 != pos){
        printf("Invalid position\n");
        return;
    }
    curr->next = curr->next->next;
}   
listNode *findMiddle(listNode *start, listNode *end){
    if(start == NULL){
        return NULL;
    }
    listNode *fast = start;
    listNode *slow = start;

    while(fast != end && fast->next != end){
        fast = fast->next->next;
        slow = slow->next;
    }

    return slow;
}
int search(int key){
    listNode *start = head, *end = NULL;
    while(start != end){
        listNode *middle = findMiddle(start,end);

        if(middle == NULL) return 0;

        if(middle->data == key){
            return 1;
        }

        else if(middle->data < key){
            start = middle->next;
        }
        else{
            end = middle;
        }
    }
    return 0;
}

void insertSorted(int data){
    listNode *newNode = createNode(data);
    if(newNode == NULL){
        printf("Memory allocation failed!\n");
        return;
    }
    listNode *curr = head;

    if(head == NULL || head->data > data){
        newNode->next = head;
        head = newNode;
        return;
    }
    listNode *prev = NULL;
    while(curr->next != NULL && curr->next->data < data){
        curr = curr->next;
    }

    newNode->next = curr->next;
    curr->next = newNode;
}

int main(){
    insertSorted(50);
    insertSorted(10);
    insertSorted(20);
    insertSorted(40);
    insertSorted(30);
    insertSorted(20);

    displayList();

    //deleteAtPosition(10);
    delete(0);

    displayList();
    freeList();
}