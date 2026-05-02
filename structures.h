

#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
using namespace std;

enum Role {
    ROLE_DISPATCHER = 0,  
    ROLE_DRIVER = 1,      
    ROLE_PASSENGER = 2    
};

enum OrderStatus {
    STATUS_PENDING = 0,    
    STATUS_ASSIGNED = 1,   
    STATUS_IN_PROGRESS = 2,
    STATUS_COMPLETED = 3,  
    STATUS_CANCELLED = 4   
};

enum DispatchMode {
    MODE_AUTO = 1,     
    MODE_MANUAL = 2,   
    MODE_HYBRID = 3    
};

struct Account {
    int id;                 
    char login[50];         
    char password[50];      
    int role;               
    char name[100];         
    char phone[20];         
    double rating;          
    int total_trips;        
    double total_earnings;  
};

struct Order {
    int id;                 
    int passenger_id;       
    int driver_id;          
    char from_addr[200];    
    char to_addr[200];      
    int status;             
    double price;           
    double distance;        
    char date[20];          
    int rating;             
    char promo_code[20];    
    double discount;        
};

struct Rating {
    int id;                 
    int order_id;           
    int driver_id;          
    int passenger_id;       
    int value;              
    char comment[200];      
    char date[20];          
};

struct FavoriteAddress {
    int id;                 
    int passenger_id;       
    char name[50];          
    char address[200];      
};

struct DriverInfo {
    int id;                 
    char name[100];         
    char phone[20];         
    double rating;          
    bool is_free;           
};

struct PromoCode {
    char code[20];          
    double discount;        
    char valid_until[20];   
    int is_active;          
};

struct QueueItem {
    int id;                 
    char order_data[300];   
    char added_time[20];    
};

struct Node {
    Order data;             
    Node* next;             
};

struct Stack {
    int data[100];          
    int top;                
};

struct Queue {
    QueueItem data[100];    
    int front;              
    int rear;               
    int count;              
};

struct TreeNode {
    Order data;             
    TreeNode* left;         
    TreeNode* right;        
};

struct HashNode {
    char key[50];           
    int account_id;         
    HashNode* next;         
};

struct HashTable {
    HashNode** buckets;     
    int size;               
};

const int MAX_ACCOUNTS = 1000;    
const int MAX_ORDERS = 500;       
const int HASH_TABLE_SIZE = 64;   

#endif 
