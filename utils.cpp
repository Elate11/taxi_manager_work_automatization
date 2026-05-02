

#include "utils.h"
#include "database.h"
#include "structures.h"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <sys/select.h>
#include <sys/time.h>
#include <termios.h>
using namespace std;

int readInt(int min, int max) {
    int value;

    while (1) {
        cin >> value;


        if (cin.fail()) {
            cin.clear();

            char dummy[100];
            cin.getline(dummy, 100);
            printf("  Ошибка: введите целое число от %d до %d: ", min, max);
            continue;
        }


        if (value < min || value > max) {
            printf("  Ошибка: введите число от %d до %d: ", min, max);
            continue;
        }


        return value;
    }
}

// Неблокирующий ввод: ждёт ввод timeout_ms мс, возвращает -1 если ничего не введено
// Использует termios для raw mode — работает на macOS/Linux
int readIntNonBlocking(int min, int max, int timeout_ms) {
    struct termios oldt, newt;
    int value = -1;
    char buf[16];
    int pos = 0;
    fd_set readfds;
    struct timeval tv;

    // Переключаем терминал в raw mode
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    // Очищаем буфер stdin
    while (1) {
        struct timeval tv0 = {0, 0};
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv0) <= 0) break;
        char c;
        read(STDIN_FILENO, &c, 1);
    }

    printf("\r  Ваш выбор: ");
    fflush(stdout);

    long long start = currentTimeMillis();
    while (1) {
        long long elapsed = currentTimeMillis() - start;
        int remaining = timeout_ms - elapsed;
        if (remaining <= 0) break;

        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        tv.tv_sec = remaining / 1000;
        tv.tv_usec = (remaining % 1000) * 1000;

        int ret = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);
        if (ret > 0 && FD_ISSET(STDIN_FILENO, &readfds)) {
            char c;
            if (read(STDIN_FILENO, &c, 1) > 0) {
                if (c >= '0' && c <= '9') {
                    if (pos < 15) {
                        buf[pos++] = c;
                        buf[pos] = '\0';
                        printf("%c", c);
                        fflush(stdout);
                    }
                } else if (c == '\n' || c == '\r') {
                    if (pos > 0) {
                        value = atoi(buf);
                        if (value >= min && value <= max) {
                            break;
                        }
                    }
                    pos = 0;
                    buf[0] = '\0';
                    printf("\r  Ваш выбор: ");
                    fflush(stdout);
                } else if (c == 127 || c == 8) {
                    if (pos > 0) {
                        pos--;
                        buf[pos] = '\0';
                        printf("\b \b");
                        fflush(stdout);
                    }
                }
            }
        }
    }

    // Восстанавливаем терминал
    printf("\n");
    fflush(stdout);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    if (pos > 0 && value >= min && value <= max) {
        return value;
    }
    return -1;
}

double readDouble() {
    double value;

    while (1) {
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            char dummy[100];
            cin.getline(dummy, 100);
            printf("  Ошибка: введите число: ");
            continue;
        }

        if (value < 0) {
            printf("  Ошибка: число должно быть >= 0: ");
            continue;
        }

        return value;
    }
}

void readString(char* buffer, int maxSize) {
    cin.ignore();  
    cin.getline(buffer, maxSize);

    
    if (strlen(buffer) == 0) {
        strcpy(buffer, "Не указано");
    }
}

void clearScreen() {
#ifdef _WIN32
    system("cls");  
#else
    system("clear");  
#endif
}

void waitEnter() {
    printf("\n  Нажмите Enter для продолжения...");
    cin.ignore();
    cin.get();
}

void waitEnterWithTimeout(int timeout_sec) {
    printf("\n  Нажмите Enter для продолжения...");

    fd_set readfds;
    struct timeval tv;

    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    tv.tv_sec = timeout_sec;
    tv.tv_usec = 0;

    int ret = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);

    if (ret > 0 && FD_ISSET(STDIN_FILENO, &readfds)) {
        char c;
        read(STDIN_FILENO, &c, 1);
    }
}

void log_action(const char* action, const char* details) {
    FILE* f = fopen("log.txt", "a");  

    if (f != NULL) {
        
        time_t now = time(NULL);
        struct tm* t = localtime(&now);

        
        fprintf(f, "[%04d-%02d-%02d %02d:%02d:%02d] %s: %s\n",
                t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
                t->tm_hour, t->tm_min, t->tm_sec,
                action, details);

        fclose(f);  
    }
}

void get_current_date(char* buffer, int maxSize) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);

    
    snprintf(buffer, maxSize, "%04d-%02d-%02d",
             t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
}

void print_header() {
}


int readIntWithTimeout(int min, int max, int timeout_sec) {
    fd_set readfds;
    struct timeval tv;

    // Проверяем есть ли данные в stdin
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    tv.tv_sec = timeout_sec;
    tv.tv_usec = 0;

    int ret = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);

    if (ret > 0 && FD_ISSET(STDIN_FILENO, &readfds)) {
        // Есть данные — читаем число
        int value;
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            char dummy[100];
            cin.getline(dummy, 100);
            return -1;
        }

        if (value >= min && value <= max) {
            return value;
        }
    }

    // Таймаут или некорректный ввод
    return -1;
}


void snapshotOrders(OrderSnapshot* snap, int userId, int role) {
    Order orders[MAX_ORDERS];
    int count = 0;

    if (role == ROLE_DISPATCHER) {
        count = db_select_orders(orders, MAX_ORDERS);
    } else if (role == ROLE_DRIVER) {
        count = db_select_orders_available_for_driver(orders, MAX_ORDERS, userId);
    } else if (role == ROLE_PASSENGER) {
        count = db_select_orders_by_passenger(orders, MAX_ORDERS, userId);
    }

    snap->count = count;
    for (int i = 0; i < count && i < 500; i++) {
        snap->orderIds[i] = orders[i].id;
        snap->orderStatuses[i] = orders[i].status;
    }
}


bool checkOrderChanges(OrderSnapshot* oldSnap, int userId, int role, OrderSnapshot* newSnap) {
    snapshotOrders(newSnap, userId, role);

    // Изменилось количество заказов
    if (oldSnap->count != newSnap->count) {
        return true;
    }

    // Изменились статусы
    for (int i = 0; i < newSnap->count; i++) {
        if (oldSnap->orderStatuses[i] != newSnap->orderStatuses[i]) {
            return true;
        }
    }

    return false;
}


bool showAutoRefreshNotification(int userId, int role, OrderSnapshot* oldSnap, OrderSnapshot* newSnap) {
    const char* statusNames[] = {"Поиск водителя", "Водитель найден", "В пути", "Завершён", "Отменён"};
    bool hasChanges = false;

    // Новые заказы
    for (int i = 0; i < newSnap->count; i++) {
        bool found = false;
        for (int j = 0; j < oldSnap->count; j++) {
            if (newSnap->orderIds[i] == oldSnap->orderIds[j]) {
                found = true;
                break;
            }
        }
        if (!found) {
            Order order;
            if (db_select_order_by_id(newSnap->orderIds[i], &order)) {
                if (!hasChanges) {
                    printf("\n");
                    hasChanges = true;
                }
                printf("  *** Новый заказ #%d ***\n", order.id);
                printf("  %s -> %s | %.2f руб | Статус: %s\n",
                       order.from_addr, order.to_addr, order.price,
                       statusNames[order.status]);
            }
        }
    }

    return hasChanges;
}

// Вывести только НОВЫЕ заказы (которых не было в oldSnap)
void printNewOrders(int userId, int role, OrderSnapshot* oldSnap, OrderSnapshot* newSnap) {
    const char* statusNames[] = {"Поиск водителя", "Водитель найден", "В пути", "Завершён", "Отменён"};

    for (int i = 0; i < newSnap->count; i++) {
        bool found = false;
        for (int j = 0; j < oldSnap->count; j++) {
            if (newSnap->orderIds[i] == oldSnap->orderIds[j]) {
                found = true;
                break;
            }
        }
        if (!found) {
            Order order;
            if (db_select_order_by_id(newSnap->orderIds[i], &order)) {
                printf("  *** Новый заказ #%d ***\n", order.id);
                printf("  %s -> %s | %.2f руб | Статус: %s\n",
                       order.from_addr, order.to_addr, order.price,
                       statusNames[order.status]);
            }
        }
    }
}

long long currentTimeMillis() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

