#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
	char value;
	struct Node* next;
} Node;

typedef struct {
	Node* bucket[3][3];
} MyHashSet;

int hashrow(int row) {
	return row / 3;
}

int hashcol(int col) {
	return col / 3;
}

MyHashSet* MyHashCreate(char** board) {
	MyHashSet* obj = calloc(1, sizeof(MyHashSet));

	for (int i = 0; i < 9; i++) {
		for (int j = 0; j < 9; j++) {
			if(board[i][j] != '.') {
				Node* newNode = malloc(sizeof(Node));
				int idr = hashrow(i);
				int idc = hashcol(j);
				newNode->value = board[i][j];
				newNode->next = obj->bucket[idr][idc];
				obj->bucket[idr][idc] = newNode;
			}
		}
	}

	return obj;
}

bool check_block(MyHashSet* obj, char value, int i, int j) {
	Node* curr = obj->bucket[i][j];
	int count = 0;
	while(curr) {
		if(curr == NULL) {
			printf("%d %d", i, j);
			return false;
		}
		if(curr->value == value) {
			count++;
			if (count == 2 ) return false;
		}
		curr = curr->next;
	}
	return true;
}



bool isValidSudoku(char** board, int boardSize, int* boardColSize) {
    int row_size = boardSize;
    int col_size = (*boardColSize);
    MyHashSet* obj = MyHashCreate(board);
    for (int i = 0; i < col_size; i++) {
    	for (int j = 0; j < row_size; j++) {
     		if(board[i][j] != '.') {
       				int idr = hashrow(i);
              		int idc = hashcol(j);
                	bool valid = check_block(obj, board[i][j], idr, idc);
                 	if (!valid) return false;
                  	for (int i1 = i + 1; i1 < col_size; i1++) {
                   		if(board[i][j] == board[i1][j]) return false;
                   	}
                   	for (int j1 = j + 1; j1 < row_size; j1++) {
                    	if(board[i][j] == board[i][j1]) return false;
                    }
       		}
     	}
    }
    return true;
}


int main() {
	int row = 9;
	int *col;
	*col = 9;
	char **board = malloc((*col) * sizeof(char*));

	for (int i = 0; i < 9; i++) {
		board[i] = malloc(row * sizeof(char));
	}
	for (int i = 0;  i < 9; i ++) {
		for (int j = 0; j < 9; j++) {
			scanf("%c", &board[i][j]);
		}
	}
	bool valid = isValidSudoku(board, row, col);
	printf("%b", valid);
	return 0;
}
