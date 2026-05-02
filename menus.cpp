

#include "menus.h"
#include "database.h"
#include "auth.h"
#include "dispatcher.h"
#include "driver.h"
#include "passenger.h"
#include "algorithms.h"
#include "utils.h"
#include <cstdio>
#include <iostream>
using namespace std;

 
 
 
 
 
 
 
 
 
 

int main_menu(Account* acc) {
    int choice;

    while (1) {
        clearScreen();
        print_header();

        printf("\n  ГЛАВНОЕ МЕНЮ\n");
        printf("  1. Вход в учётную запись\n");
        printf("  2. Регистрация нового аккаунта\n");
        printf("  3. Выход из программы\n");
        printf("  Ваш выбор: ");

        choice = readInt(1, 3);

        
        switch (choice) {
            case 1: {


                if (login(acc)) {

                    return 1;
                }

                waitEnter();
                break;
            }
            case 2: {

                if (auth_register()) {

                    printf("\n  Выполняем автоматический вход...\n");


                    if (login(acc)) {
                        return 1;
                    }
                }
                waitEnter();
                break;
            }
            case 3: {
                log_action("app_exit", "выход из программы");
                return 0;
            }
            default: {
                printf("  Неверный пункт!\n");
                waitEnter();
                break;
            }
        }
    }
}

 
 
 
 
 
 

void role_router(Account acc) {
    printf("  Роль: ");

    
    if (acc.role == ROLE_DISPATCHER) {
        
        printf("ДИСПЕТЧЕР\n");
        waitEnter();

        
        dispatcher_menu(acc);

    } else if (acc.role == ROLE_DRIVER) {
        
        printf("ВОДИТЕЛЬ\n");
        waitEnter();

        
        driver_menu(acc);

    } else if (acc.role == ROLE_PASSENGER) {
        
        printf("ПАССАЖИР\n");
        waitEnter();

        
        passenger_menu(acc);

    } else {
        
        printf("НЕИЗВЕСТНАЯ РОЛЬ (id=%d)\n", acc.role);
        waitEnter();
    }
}

 
 
 
 
 
 
 

void run_app() {
    Account acc;  
    Stack navStack;  

    
    stackInit(&navStack);

    
    if (!db_init()) {
        printf("  Критическая ошибка! Невозможно открыть БД.\n");
        printf("  Нажмите Enter для выхода...\n");
        cin.get();
        return;
    }

    
    auth_build_hash_table();

    
    printf("\n  [Рекурсия] Число Фибоначчи F(7) = %d\n", fibonacci(7));
    printf("  [Рекурсия] Факториал 5! = %d\n", factorial(5));

    
    log_action("app_start", "запуск приложения");

    while (1) {
        
        if (main_menu(&acc)) {
            
            
            stackPush(&navStack, acc.role);

            role_router(acc);

            
            int poppedRole = stackPop(&navStack);
        } else {
            
            break;
        }
    }

    
    db_close();
    hashTableFree(&authHashTable);
}
