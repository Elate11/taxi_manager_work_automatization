

#ifndef UTILS_H
#define UTILS_H

int readInt(int min, int max);

int readIntNonBlocking(int min, int max, int timeout_ms);

double readDouble();

void readString(char* buffer, int maxSize);

void clearScreen();

void waitEnter();

void waitEnterWithTimeout(int timeout_sec);

void log_action(const char* action, const char* details);

void get_current_date(char* buffer, int maxSize);

void print_header();

int readIntWithTimeout(int min, int max, int timeout_sec);

// Структура для отслеживания состояния заказов
#include <time.h>

struct OrderSnapshot {
    int count;
    int orderIds[500];
    int orderStatuses[500];
};

void snapshotOrders(OrderSnapshot* snap, int userId, int role);
bool checkOrderChanges(OrderSnapshot* snap, int userId, int role, OrderSnapshot* newSnap);
bool showAutoRefreshNotification(int userId, int role, OrderSnapshot* oldSnap, OrderSnapshot* newSnap);
void printNewOrders(int userId, int role, OrderSnapshot* oldSnap, OrderSnapshot* newSnap);

// Получить текущее время в миллисекундах
long long currentTimeMillis();

#endif 
