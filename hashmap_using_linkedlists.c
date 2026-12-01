#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAP 17
#define LINE_MAX 256

typedef struct mapNode{
    int key;
    char *value;
    struct mapNode *next;
    struct mapNode *prev;
} mapNode;

typedef struct mapEntry{
    mapNode *buckets[CAP];
}mapEntry;

mapEntry *hashMap;

int hash(int key){
    return key % CAP;
}

int put(int key, char *value){
    int index = hash(key);
    for(mapNode *node = hashMap->buckets[index]; node; node = node->next){
        if(node->key == key){
            free(node->value);
            node->value = strdup(value);
            return -1;
        }
    }

    mapNode *newNode = malloc(sizeof(mapNode));
    newNode->key = key;
    newNode->value = strdup(value);
    newNode->prev = NULL;
    newNode->next = hashMap->buckets[index];

    if(hashMap->buckets[index] != NULL){
        hashMap->buckets[index]->prev = newNode;
    }

    hashMap->buckets[index] = newNode;
}
void moveToFront(mapNode *node, int key){
    int index = hash(key);

    if(node->prev == NULL){
        return;
    }
    
    node->prev->next = node->next;

    node->next = hashMap->buckets[index];
    hashMap->buckets[index]->prev = node;
    node->prev = NULL;
    hashMap->buckets[index] = node;

}
void get(int key){
    int index = hash(key);
    for(mapNode *node = hashMap->buckets[index]; node != NULL ; node = node->next){
        if(node->key == key){
            moveToFront(node, key);
            printf("%d %s\n", node->key, node->value);
            return;
        }
    }
    printf("No key found");
}

int main(){
    hashMap = calloc(1, sizeof(mapEntry));
    if(hashMap == NULL){
        printf("Memory allocation failed\n");
        return 1;
    }
    put(1,"ajay");
    put(2,"Kumar");
    get(1);
    put(1,"kumar");
    get(1);
    
}
