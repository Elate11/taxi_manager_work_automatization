

#include "algorithms.h"
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <iostream>
using namespace std;

void bubbleSortByPrice(Order arr[], int n) {
    
    for (int i = 0; i < n - 1; i++) {
        
        for (int j = 0; j < n - i - 1; j++) {
            
            if (arr[j].price > arr[j + 1].price) {
                Order temp = arr[j];       
                arr[j] = arr[j + 1];       
                arr[j + 1] = temp;         
            }
        }
    }
}

void selectionSortByDate(Order arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;  

        
        for (int j = i + 1; j < n; j++) {
            
            if (strcmp(arr[j].date, arr[minIdx].date) < 0) {
                minIdx = j;  
            }
        }

        
        if (minIdx != i) {
            Order temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
        }
    }
}

int linearSearchByLogin(Account accounts[], int n, const char* login) {
    for (int i = 0; i < n; i++) {
        
        if (strcmp(accounts[i].login, login) == 0) {
            return i;  
        }
    }
    return -1;  
}

int binarySearchById(Order arr[], int n, int id) {
    int left = 0;       
    int right = n - 1;  

    while (left <= right) {
        int mid = (left + right) / 2;  

        if (arr[mid].id == id) {
            return mid;  
        } else if (arr[mid].id < id) {
            left = mid + 1;  
        } else {
            right = mid - 1;  
        }
    }

    return -1;  
}

 

void infixToPostfix(const char* infix, char* postfix) {
    char stackOp[100];   
    int topOp = -1;      
    int k = 0;           
    int len = strlen(infix);

    for (int i = 0; i < len; i++) {
        char c = infix[i];

        
        if ((c >= '0' && c <= '9') || c == '.') {
            postfix[k++] = c;
            
            if (i + 1 >= len || !((infix[i + 1] >= '0' && infix[i + 1] <= '9') || infix[i + 1] == '.')) {
                postfix[k++] = ' ';
            }
        }
        
        else if (c == '(') {
            stackOp[++topOp] = c;
        }
        
        else if (c == ')') {
            while (topOp >= 0 && stackOp[topOp] != '(') {
                postfix[k++] = stackOp[topOp--];
                postfix[k++] = ' ';
            }
            if (topOp >= 0) topOp--;  
        }
        
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            
            while (topOp >= 0 && stackOp[topOp] != '(') {
                char top = stackOp[topOp];
                
                int prioCur = (c == '*' || c == '/') ? 2 : 1;
                int prioTop = (top == '*' || top == '/') ? 2 : 1;
                if (prioTop >= prioCur) {
                    postfix[k++] = stackOp[topOp--];
                    postfix[k++] = ' ';
                } else {
                    break;
                }
            }
            stackOp[++topOp] = c;  
        }
    }

    
    while (topOp >= 0) {
        postfix[k++] = stackOp[topOp--];
        postfix[k++] = ' ';
    }
    postfix[k] = '\0';  
}

double evaluatePostfix(const char* postfix) {
    double stackVal[100];  
    int topVal = -1;       

    int len = strlen(postfix);
    int i = 0;

    while (i < len) {
        char c = postfix[i];

        
        if (c == ' ') {
            i++;
            continue;
        }

        
        if ((c >= '0' && c <= '9') || c == '.') {
            char numStr[50];
            int j = 0;
            while (i < len && ((postfix[i] >= '0' && postfix[i] <= '9') || postfix[i] == '.')) {
                numStr[j++] = postfix[i++];
            }
            numStr[j] = '\0';
            double val = atof(numStr);  
            stackVal[++topVal] = val;   
            continue;
        }

        
        if (c == '+' || c == '-' || c == '*' || c == '/') {
            double b = stackVal[topVal--];  
            double a = stackVal[topVal--];  
            double result = 0;

            if (c == '+') result = a + b;
            else if (c == '-') result = a - b;
            else if (c == '*') result = a * b;
            else if (c == '/' && b != 0) result = a / b;

            stackVal[++topVal] = result;  
        }

        i++;
    }

    
    return (topVal >= 0) ? stackVal[topVal] : 0;
}

void inorderTraversal(TreeNode* root) {
    if (root == NULL) return;  

    inorderTraversal(root->left);   

    
    printf("  Заказ #%d: %s -> %s | Цена: %.2f руб | Статус: %d\n",
           root->data.id, root->data.from_addr, root->data.to_addr,
           root->data.price, root->data.status);

    inorderTraversal(root->right);  
}

TreeNode* insertTreeNode(TreeNode* root, Order order) {
    
    if (root == NULL) {
        TreeNode* newNode = new TreeNode;
        newNode->data = order;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    
    if (order.id < root->data.id) {
        root->left = insertTreeNode(root->left, order);   
    } else if (order.id > root->data.id) {
        root->right = insertTreeNode(root->right, order);  
    }
    

    return root;
}

TreeNode* searchTreeNode(TreeNode* root, int id) {
    
    if (root == NULL || root->data.id == id) {
        return root;
    }

    
    if (id < root->data.id) {
        return searchTreeNode(root->left, id);
    } else {
        return searchTreeNode(root->right, id);
    }
}

int fibonacci(int n) {
    if (n <= 1) return n;              
    return fibonacci(n - 1) + fibonacci(n - 2);  
}

int factorial(int n) {
    if (n <= 1) return 1;      
    return n * factorial(n - 1);  
}

void stackInit(Stack* s) {
    s->top = -1;  
}

void stackPush(Stack* s, int value) {
    if (s->top < 99) {  
        s->top++;
        s->data[s->top] = value;
    }
}

int stackPop(Stack* s) {
    if (s->top >= 0) {  
        int val = s->data[s->top];
        s->top--;
        return val;
    }
    return -1;  
}

bool stackIsEmpty(Stack* s) {
    return s->top == -1;
}

void queueInit(Queue* q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

bool queueEnqueue(Queue* q, QueueItem item) {
    if (q->count >= 100) return false;  

    q->rear = (q->rear + 1) % 100;  
    q->data[q->rear] = item;
    q->count++;
    return true;
}

bool queueDequeue(Queue* q, QueueItem* item) {
    if (q->count <= 0) return false;  

    *item = q->data[q->front];
    q->front = (q->front + 1) % 100;  
    q->count--;
    return true;
}

bool queueIsEmpty(Queue* q) {
    return q->count == 0;
}

bool queueIsFull(Queue* q) {
    return q->count >= 100;
}

Node* listAddFront(Node* head, Order order) {
    Node* newNode = new Node;   
    newNode->data = order;      
    newNode->next = head;       
    return newNode;             
}

void listPrintAll(Node* head) {
    Node* current = head;  
    int count = 0;

    if (current == NULL) {
        printf("  Список пуст.\n");
        return;
    }

    while (current != NULL) {
        count++;
        printf("  %d. Заказ #%d: %s -> %s | Цена: %.2f руб\n",
               count, current->data.id,
               current->data.from_addr, current->data.to_addr,
               current->data.price);
        current = current->next;  
    }
}

void listFree(Node* head) {
    Node* current = head;
    while (current != NULL) {
        Node* next = current->next;  
        delete current;              
        current = next;              
    }
}

void hashTableInit(HashTable* ht) {
    ht->size = HASH_TABLE_SIZE;
    ht->buckets = new HashNode*[ht->size];  

    
    for (int i = 0; i < ht->size; i++) {
        ht->buckets[i] = NULL;
    }
}

int hashFunction(const char* key, int size) {
    int sum = 0;
    int len = strlen(key);

    for (int i = 0; i < len; i++) {
        sum += (int)key[i];  
    }

    return sum % size;  
}

 

void hashTableInsert(HashTable* ht, const char* key, int account_id) {
    int idx = hashFunction(key, ht->size);  

    
    HashNode* newNode = new HashNode;
    strcpy(newNode->key, key);
    newNode->account_id = account_id;
    newNode->next = ht->buckets[idx];  
    ht->buckets[idx] = newNode;        
}

int hashTableSearch(HashTable* ht, const char* key) {
    int idx = hashFunction(key, ht->size);  
    HashNode* current = ht->buckets[idx];   

    
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->account_id;  
        }
        current = current->next;
    }

    return -1;  
}

void hashTableRemove(HashTable* ht, const char* key) {
    int idx = hashFunction(key, ht->size);
    HashNode* current = ht->buckets[idx];
    HashNode* prev = NULL;

    
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            
            if (prev == NULL) {
                
                ht->buckets[idx] = current->next;
            } else {
                
                prev->next = current->next;
            }
            delete current;  
            return;
        }
        prev = current;
        current = current->next;
    }
}

void hashTableFree(HashTable* ht) {
    for (int i = 0; i < ht->size; i++) {
        HashNode* current = ht->buckets[i];
        while (current != NULL) {
            HashNode* next = current->next;
            delete current;
            current = next;
        }
    }
    delete[] ht->buckets;
}

double calculateDistance(const char* from, const char* to) {
    
    int seed = strlen(from) + strlen(to);
    
    double dist = 2.0 + (seed % 230) / 10.0;
    return dist;
}

double calculatePrice(double distance) {
    return 5.00 + 1.80 * distance;
}
