#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 1009

typedef struct Node{
	int key;
	struct Node* next;
}Node;

typedef struct {
	Node* bucket[SIZE];
}MyHashSet;

int hash(int key) {
	return key % SIZE;
}

MyHashSet* myHashSetCreate() {
	MyHashSet* obj = malloc(sizeof(MyHashSet));
	for (size_t i = 0; i < SIZE; i++) {
		obj->bucket[i] = NULL;
	}
	return obj;
}

void myHashSetAdd(MyHashSet* obj, int key) {
	int idx = hash(key);
	Node* curr = obj->bucket[idx];

	while(curr != NULL) {
		if(curr->key == key) {
			return;
		}
		curr = curr->next;
	}

	Node* newNode = malloc(sizeof(Node));
	newNode->key = key;
	newNode->next = obj->bucket[idx];
	obj->bucket[idx] = newNode;
}

void myHasSetRemove(MyHashSet* obj, int key) {
	int idx = hash(key);
	Node* curr = obj->bucket[idx];
	Node* prev = NULL;
	while(curr != NULL) {
		if (curr->key == key) {
			if(prev == NULL) {
				obj->bucket[idx] = curr->next;
			}
			else {
				prev->next = curr->next;
			}
			free(curr);
			return;
		}
		prev = curr;
		curr = curr->next;
	}
}

bool myHashSetContains(MyHashSet* obj, int key) {
	int idx = hash(key);
	Node* curr = obj->bucket[idx];
	while (curr != NULL) {
		if (curr->key == key) {
			return true;
		}
		else {
			curr = curr->next;
		}
	}
	return false;
}

void myHashSetFree(MyHashSet* obj) {
	for (size_t i = 0; i < SIZE; i++) {
		Node* curr = obj->bucket[i];
		while(curr != NULL) {
			Node* temp = curr;
			curr = curr->next;
			free(temp);
		}
	}
	free(obj);
}
