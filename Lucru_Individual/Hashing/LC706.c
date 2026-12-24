#include <stdio.h>
#include <stdlib.h>

#define SIZE 1009

typedef struct Node {
	int key;
	int value;
	struct Node* next;
} Node;

typedef struct {
	Node* bucket[SIZE];
} MyHashMap;

MyHashMap* myHashMapCreate() {
	MyHashMap* obj = calloc(1, sizeof(MyHashMap));
	return obj;
}

int hash(int key) {
	return key % SIZE;
}

void myHashMapPut(MyHashMap* obj, int key, int value) {
	int idx = hash(key);
	Node* curr = obj->bucket[idx];
	while(curr != NULL) {
		if(curr->key == key) {
			curr->value = value;
			return;
		}
		curr = curr->next;
	}

	Node* newNode = malloc(sizeof(Node));
	newNode->key = key;
	newNode->value = value;
	newNode->next = obj->bucket[idx];
	obj->bucket[idx] = newNode;
}

int myHashMapGet(MyHashMap* obj, int key) {
	int idx = hash(key);
    Node* curr = obj->bucket[idx];
    while (curr != NULL) {
    	if(curr->key == key) {
     		return curr->value;
     	}
    curr = curr->next;
    }
    return -1;
}

void myHashMapRemove(MyHashMap* obj, int key) {
	int idx = hash(key);
	Node* curr = obj->bucket[idx];
	Node* prev = NULL;
	while(curr != NULL) {
		if(curr->key == key) {
			if(prev != NULL) {
				prev->next = curr->next;
			}
			else {
				obj->bucket[idx] = curr->next;
			}
			free(curr);
			return;
		}
		prev = curr;
		curr = curr->next;
	}
}

void myHashMapFree(MyHashMap* obj) {
	for(size_t i = 0; i < SIZE; i++) {
		Node* curr = obj->bucket[i];
		while(curr != NULL) {
			Node* prev = curr;
			curr = curr->next;
			free(prev);
		}
	}
	free(obj);
}
