

#include "auth.h"
#include "database.h"
#include "utils.h"
#include <cstdio>
#include <cstring>
#include <iostream>
using namespace std;

HashTable authHashTable;

int login(Account* acc) {
    char login[50];
    char password[50];
    int attempts = 0;
    const int maxAttempts = 5;  

    printf("         ВХОД В СИСТЕМУ\n");

    while (attempts < maxAttempts) {
        
        printf("\n  Введите логин (или 0 для отмены): ");
        cin >> login;

        
        if (strcmp(login, "0") == 0) {
            printf("  Вход отменён.\n");
            return 0;
        }

        
        if (!auth_validate_login(login)) {
            printf("  Ошибка: логин должен быть от 3 до 20 символов (буквы, цифры, _).\n");
            attempts++;
            continue;
        }

        
        printf("  Введите пароль: ");
        cin >> password;

        
        if (!auth_validate_password(password)) {
            printf("  Ошибка: пароль должен быть от 3 до 30 символов.\n");
            attempts++;
            continue;
        }

        
        if (db_auth(login, password, acc)) {
            
            printf("  Вход выполнен успешно!\n");
            printf("  Добро пожаловать, %s!\n", acc->name);

            
            log_action("login", acc->login);

            return 1;
        } else {
            
            printf("  Ошибка: неверный логин или пароль!\n");
            attempts++;
            printf("  Осталось попыток: %d\n", maxAttempts - attempts);

            
            log_action("login_failed", login);
        }
    }

    return 0;
}

 
 
 
 

int auth_register() {
    char login[50];
    char password[50];
    char name[100];
    char phone[20];
    int role;

    printf("       РЕГИСТРАЦИЯ АККАУНТА\n");

    
    while (1) {
        printf("\n  Придумайте логин (3-20 символов): ");
        cin >> login;

        if (auth_validate_login(login)) {
            
            if (auth_fast_search(login) == -1) {
                break;  
            } else {
                printf("  Ошибка: логин '%s' уже занят. Выберите другой.\n", login);
            }
        } else {
            printf("  Ошибка: логин должен быть от 3 до 20 символов (буквы, цифры, _).\n");
        }
    }

    
    while (1) {
        printf("  Придумайте пароль (3-30 символов): ");
        cin >> password;

        if (auth_validate_password(password)) {
            break;
        } else {
            printf("  Ошибка: пароль должен быть от 3 до 30 символов.\n");
        }
    }

    
    printf("  Введите ФИО: ");
    cin.ignore();  
    cin.getline(name, 100);

    if (strlen(name) == 0) {
        strcpy(name, "Не указано");
    }

    
    printf("  Введите номер телефона: ");
    cin.getline(phone, 20);

    if (strlen(phone) == 0) {
        strcpy(phone, "Не указан");
    }

    
    printf("\n  Выберите роль:\n");
    printf("  1. Диспетчер\n");
    printf("  2. Водитель\n");
    printf("  3. Пассажир\n");
    printf("  Ваш выбор: ");

    int roleChoice = readInt(1, 3);

    if (roleChoice == 1) role = ROLE_DISPATCHER;
    else if (roleChoice == 2) role = ROLE_DRIVER;
    else role = ROLE_PASSENGER;

    
    
    
    if (role == ROLE_DISPATCHER) {
        const char* SECRET_WORD = "taxi2026";  
        char secretInput[100];

        printf("\n  [!] Для регистрации диспетчера введите секретное слово:\n");
        printf("  Ввод: ");
        cin >> secretInput;

        if (strcmp(secretInput, SECRET_WORD) != 0) {
            printf("  Ошибка: неверное секретное слово!\n");
            log_action("register_dispatcher_denied", login);
            return 0;  
        }

        printf("  Секретное слово подтверждено!\n");
    }

    

    if (db_register(login, password, role, name, phone)) {
        printf("  Аккаунт успешно создан!\n");

        
        hashTableInsert(&authHashTable, login, auth_fast_search(login) + 1);

        
        log_action("register", login);

        return 1;
    } else {
        printf("  Ошибка регистрации. Попробуйте ещё раз.\n");
        return 0;
    }
}

int auth_validate_login(const char* login) {
    int len = strlen(login);

    
    if (len < 3 || len > 20) {
        return 0;
    }

    
    for (int i = 0; i < len; i++) {
        unsigned char c = login[i];
        
        int isLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                       (c >= '0' && c <= '9') || (c == '_');
        
        int isRussian = (c > 127);

        if (!isLetter && !isRussian) {
            return 0;  
        }
    }

    return 1;  
}

int auth_validate_password(const char* password) {
    int len = strlen(password);
    return (len >= 3 && len <= 30) ? 1 : 0;
}

void auth_build_hash_table() {
    
    hashTableInit(&authHashTable);

    
    Account accounts[MAX_ACCOUNTS];
    int count = db_select_all_accounts(accounts, MAX_ACCOUNTS);

    
    for (int i = 0; i < count; i++) {
        hashTableInsert(&authHashTable, accounts[i].login, accounts[i].id);
    }

}

int auth_fast_search(const char* login) {
    return hashTableSearch(&authHashTable, login);
}
