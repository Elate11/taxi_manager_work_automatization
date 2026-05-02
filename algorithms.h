

#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "structures.h"

void bubbleSortByPrice(Order arr[], int n);

void selectionSortByDate(Order arr[], int n);

int linearSearchByLogin(Account accounts[], int n, const char* login);

int binarySearchById(Order arr[], int n, int id);

void infixToPostfix(const char* infix, char* postfix);

double evaluatePostfix(const char* postfix);

void inorderTraversal(TreeNode* root);

TreeNode* insertTreeNode(TreeNode* root, Order order);

TreeNode* searchTreeNode(TreeNode* root, int id);

int fibonacci(int n);

int factorial(int n);

void stackInit(Stack* s);

void stackPush(Stack* s, int value);

int stackPop(Stack* s);

bool stackIsEmpty(Stack* s);

void queueInit(Queue* q);

bool queueEnqueue(Queue* q, QueueItem item);

bool queueDequeue(Queue* q, QueueItem* item);

bool queueIsEmpty(Queue* q);

bool queueIsFull(Queue* q);

Node* listAddFront(Node* head, Order order);

void listPrintAll(Node* head);

void listFree(Node* head);

void hashTableInit(HashTable* ht);

int hashFunction(const char* key, int size);

void hashTableInsert(HashTable* ht, const char* key, int account_id);

int hashTableSearch(HashTable* ht, const char* key);

void hashTableRemove(HashTable* ht, const char* key);

void hashTableFree(HashTable* ht);

double calculateDistance(const char* from, const char* to);

double calculatePrice(double distance);

#endif 
