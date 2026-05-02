/*
 * driver.cpp — Реализация функций для роли «Водитель»
 * Логика как в Яндекс Про
 */

#include "driver.h"
#include "database.h"
#include "algorithms.h"
#include "utils.h"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <unistd.h>
using namespace std;

// ============================================================
// [Водитель: Главное меню]
// ============================================================
void driver_menu(Account acc) {
    int choice;

    // Инициализация автообновления
    OrderSnapshot oldSnap, newSnap;
    snapshotOrders(&oldSnap, acc.id, ROLE_DRIVER);
    long long lastCheck = currentTimeMillis();
    const long long refreshInterval = 500; // миллисекунды

    log_action("driver_login", acc.login);

    while (1) {
        bool hasNewNotifications = false;

        // Опрос БД каждые 500мс
        long long now = currentTimeMillis();
        if ((now - lastCheck) >= refreshInterval) {
            if (checkOrderChanges(&oldSnap, acc.id, ROLE_DRIVER, &newSnap)) {
                hasNewNotifications = true;
                oldSnap = newSnap;
            }
            lastCheck = now;
        }

        clearScreen();

        if (hasNewNotifications) {
            printNewOrders(acc.id, ROLE_DRIVER, &oldSnap, &newSnap);
            printf("\n");
        }

        driver_check_notifications(acc);

        printf("\n   МЕНЮ ВОДИТЕЛЯ\n");
        printf("   %s | Рейтинг: %.1f\n", acc.name, acc.rating);
        printf("  1. Просмотр доступных заказов\n");
        printf("  2. Принять заказ\n");
        printf("  3. Отклонить заказ\n");
        printf("  4. Завершить заказ\n");
        printf("  5. История поездок\n");
        printf("  6. Мой рейтинг\n");
        printf("  7. Мой заработок\n");
        printf("  8. Статистика поездок\n");
        printf("  9. Редактировать профиль\n");
        printf("  10. Обновить заказы\n");
        printf("  0. Выход\n");
        printf("  Ваш выбор: ");

        // Неблокирующий ввод: ждём 400мс, потом проверяем БД
        choice = readIntNonBlocking(0, 10, 400);
        if (choice == -1) continue;

        switch (choice) {
            case 1: driver_view_orders(acc); waitEnter(); break;
            case 2: driver_accept_order(acc); waitEnter(); break;
            case 3: driver_reject_order(acc); waitEnter(); break;
            case 4: driver_complete_order(acc); waitEnter(); break;
            case 5: driver_trip_history(acc); waitEnter(); break;
            case 6: driver_my_rating(acc); waitEnter(); break;
            case 7: driver_my_earnings(acc); waitEnter(); break;
            case 8: driver_trip_stats(acc); waitEnter(); break;
            case 9: driver_edit_profile(acc); waitEnter(); break;
            case 10: driver_check_notifications(acc); waitEnter(); break;
            case 0:
                log_action("driver_logout", acc.login);
                return;
            default:
                printf("  Неверный пункт!\n");
                waitEnter();
        }
    }
}

// ============================================================
// [Водитель: Просмотр доступных заказов]
// ============================================================
void driver_view_orders(Account acc) {
    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_driver(orders, MAX_ORDERS, acc.id);

    printf("\n   МОИ ЗАКАЗЫ (%d)\n", count);

    if (count == 0) {
        printf("  У вас пока нет заказов.\n");
        return;
    }

    const char* statusNames[] = {"Поиск водителя", "Водитель найден", "В пути", "Завершён", "Отменён"};

    for (int i = 0; i < count; i++) {
        printf("  Заказ #%d\n", orders[i].id);
        printf("  Пассажир ID: %d\n", orders[i].passenger_id);
        printf("  %s -> %s\n", orders[i].from_addr, orders[i].to_addr);
        printf("  Цена: %.2f руб | Расст.: %.1f км\n", orders[i].price, orders[i].distance);
        printf("  Статус: %s\n", statusNames[orders[i].status]);
        printf("  ----------------------------------------\n");
    }
}

// ============================================================
// [Водитель: Принять заказ]
// ============================================================
void driver_accept_order(Account acc) {
    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_driver(orders, MAX_ORDERS, acc.id);

    int assignedCount = 0;
    printf("\n  Заказы, готовые к принятию:\n");

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_ASSIGNED) {
            assignedCount++;
            printf("  %d. Заказ #%d: %s -> %s | %.2f руб\n",
                   assignedCount, orders[i].id,
                   orders[i].from_addr, orders[i].to_addr,
                   orders[i].price);
        }
    }

    if (assignedCount == 0) {
        printf("  Нет заказов для принятия.\n");
        return;
    }

    int accepted = 0;
    for (int i = 0; i < count; i++) {
        if (orders[i].status != STATUS_ASSIGNED) continue;

        printf("\n  ----------------------------------------\n");
        printf("  Заказ #%d\n", orders[i].id);
        printf("  %s -> %s\n", orders[i].from_addr, orders[i].to_addr);
        printf("  Цена: %.2f руб | Расст.: %.1f км\n",
               orders[i].price, orders[i].distance);
        printf("\n  Принять этот заказ? (1=Да, 0=Нет): ");
        int choice = readInt(0, 1);

        if (choice == 1) {
            if (updateOrderStatus(orders[i].id, STATUS_IN_PROGRESS)) {
                printf("  Заказ #%d принят! Поездка началась.\n", orders[i].id);
                log_action("driver_accept_order", orders[i].from_addr);
                accepted++;
            } else {
                printf("  Ошибка при принятии заказа.\n");
            }
            break;
        }
    }

    if (!accepted) {
        printf("  Вы не приняли ни одного заказа.\n");
    }
}

// ============================================================
// [Водитель: Отклонить заказ]
// ============================================================
void driver_reject_order(Account acc) {
    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_driver(orders, MAX_ORDERS, acc.id);

    int assignedCount = 0;
    printf("\n  Заказы для отклонения:\n");

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_ASSIGNED) {
            assignedCount++;
            printf("  %d. Заказ #%d: %s -> %s\n",
                   assignedCount, orders[i].id,
                   orders[i].from_addr, orders[i].to_addr);
        }
    }

    if (assignedCount == 0) {
        printf("  Нет заказов для отклонения.\n");
        return;
    }

    printf("\n  Введите ID заказа для отклонения: ");
    int orderId = readInt(1, 9999);

    Order order;
    if (!db_select_order_by_id(orderId, &order) || order.driver_id != acc.id) {
        printf("  Заказ не найден или не назначен вам!\n");
        return;
    }

    if (updateOrderStatus(orderId, STATUS_PENDING)) {
        printf("  Заказ #%d возвращён в очередь.\n", orderId);
        log_action("driver_reject_order", order.from_addr);
    } else {
        printf("  Ошибка при отклонении заказа.\n");
    }
}

// ============================================================
// [Водитель: Завершить заказ]
// ============================================================
void driver_complete_order(Account acc) {
    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_driver(orders, MAX_ORDERS, acc.id);

    int inProgressCount = 0;
    printf("\n  Заказы в работе:\n");

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_IN_PROGRESS) {
            inProgressCount++;
            printf("  %d. Заказ #%d: %s -> %s | %.2f руб\n",
                   inProgressCount, orders[i].id,
                   orders[i].from_addr, orders[i].to_addr,
                   orders[i].price);
        }
    }

    if (inProgressCount == 0) {
        printf("  Нет заказов в работе.\n");
        return;
    }

    int completed = 0;
    for (int i = 0; i < count; i++) {
        if (orders[i].status != STATUS_IN_PROGRESS) continue;

        printf("\n  ----------------------------------------\n");
        printf("  Заказ #%d\n", orders[i].id);
        printf("  %s -> %s\n", orders[i].from_addr, orders[i].to_addr);
        printf("  Цена: %.2f руб | Расст.: %.1f км\n",
               orders[i].price, orders[i].distance);
        printf("\n  Завершить этот заказ? (1=Да, 0=Нет): ");
        int choice = readInt(0, 1);

        if (choice == 1) {
            if (updateOrderStatus(orders[i].id, STATUS_COMPLETED)) {
                printf("  Заказ #%d завершён!\n", orders[i].id);
                log_action("driver_complete_order", orders[i].from_addr);
                completed++;
            } else {
                printf("  Ошибка при завершении заказа.\n");
            }
            break;
        }
    }

    if (!completed) {
        printf("  Вы не завершили ни одного заказа.\n");
    }
}

// ============================================================
// [Водитель: Обновить статус поездки]
// ============================================================
void driver_update_status(Account acc) {
    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_driver(orders, MAX_ORDERS, acc.id);

    int inProgressCount = 0;
    printf("\n  Заказы в работе:\n");

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_IN_PROGRESS) {
            inProgressCount++;
            printf("  %d. Заказ #%d: %s -> %s\n",
                   inProgressCount, orders[i].id,
                   orders[i].from_addr, orders[i].to_addr);
        }
    }

    if (inProgressCount == 0) {
        printf("  Нет заказов в работе.\n");
        return;
    }

    printf("\n  Введите ID заказа для завершения: ");
    int orderId = readInt(1, 9999);

    Order order;
    if (!db_select_order_by_id(orderId, &order) || order.driver_id != acc.id) {
        printf("  Заказ не найден или не назначен вам!\n");
        return;
    }

    if (order.status != STATUS_IN_PROGRESS) {
        printf("  Заказ не в статусе «В пути»!\n");
        return;
    }

    printf("  Завершить поездку? (1=Да, 0=Нет): ");
    int confirm = readInt(0, 1);

    if (confirm == 1) {
        if (updateOrderStatus(orderId, STATUS_COMPLETED)) {
            printf("  Заказ #%d завершён!\n", orderId);
            log_action("driver_complete_order", order.from_addr);
        } else {
            printf("  Ошибка при завершении заказа.\n");
        }
    }
}

// ============================================================
// [Водитель: История поездок]
// ============================================================
void driver_trip_history(Account acc) {
    printf("\n   ИСТОРИЯ ПОЕЗДОК\n");

    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_driver(orders, MAX_ORDERS, acc.id);

    Node* head = NULL;
    int completedCount = 0;

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_COMPLETED) {
            head = listAddFront(head, orders[i]);
            completedCount++;
        }
    }

    if (completedCount == 0) {
        printf("  Завершённых поездок пока нет.\n");
        return;
    }

    listPrintAll(head);
    printf("\n  Всего завершённых поездок: %d\n", completedCount);

    listFree(head);
}

// ============================================================
// [Водитель: Мой рейтинг]
// ============================================================
void driver_my_rating(Account acc) {
    printf("\n   МОЙ РЕЙТИНГ\n");

    db_update_driver_rating(acc.id);

    Account updatedAcc;
    db_select_account(acc.id, &updatedAcc);

    printf("  Водитель: %s\n", updatedAcc.name);
    printf("  Средний рейтинг: %.1f / 5.0\n", updatedAcc.rating);

    if (updatedAcc.rating >= 4.5) {
        printf("  Отличный рейтинг!\n");
    } else if (updatedAcc.rating >= 3.5) {
        printf("  Хороший рейтинг.\n");
    } else {
        printf("  Стоит улучшить качество работы.\n");
    }
}

// ============================================================
// [Водитель: Мой заработок]
// ============================================================
void driver_my_earnings(Account acc) {
    printf("\n   МОЙ ЗАРАБОТОК\n");

    double earnings = db_select_driver_earnings(acc.id);
    double salary = earnings * 0.8;

    printf("  Водитель: %s\n", acc.name);
    printf("  Сумма всех заказов: %.2f руб\n", earnings);
    printf("  Зарплата (80%%): %.2f руб\n", salary);
    printf("  Комиссия такси (20%%): %.2f руб\n", earnings - salary);
}

// ============================================================
// [Водитель: Статистика поездок]
// ============================================================
void driver_trip_stats(Account acc) {
    printf("\n   СТАТИСТИКА ПОЕЗДОК\n");

    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_driver(orders, MAX_ORDERS, acc.id);

    int completedCount = 0;
    double totalDistance = 0.0;
    double totalEarnings = 0.0;

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_COMPLETED) {
            completedCount++;
            totalDistance += orders[i].distance;
            totalEarnings += orders[i].price;
        }
    }

    printf("  Водитель: %s\n", acc.name);
    printf("  Завершённых поездок: %d\n", completedCount);
    printf("  Общий пробег: %.1f км\n", totalDistance);
    printf("  Общий заработок от заказов: %.2f руб\n", totalEarnings);
    printf("  Зарплата (80%%): %.2f руб\n", totalEarnings * 0.8);
}

// ============================================================
// [Водитель: Редактирование профиля]
// ============================================================
void driver_edit_profile(Account acc) {
    printf("\n   РЕДАКТИРОВАНИЕ ПРОФИЛЯ\n");
    printf("  Текущее ФИО: %s\n", acc.name);
    printf("  Текущий телефон: %s\n", acc.phone);

    char name[100], phone[20];
    printf("\n  Новое ФИО (Enter — без изменений): ");
    cin.ignore();
    cin.getline(name, 100);
    if (strlen(name) == 0) strcpy(name, acc.name);

    printf("  Новый телефон (Enter — без изменений): ");
    cin.getline(phone, 20);
    if (strlen(phone) == 0) strcpy(phone, acc.phone);

    if (db_update_account(acc.id, name, phone)) {
        printf("  Профиль обновлён!\n");
        log_action("driver_edit_profile", name);
    } else {
        printf("  Ошибка при обновлении профиля.\n");
    }
}

// ============================================================
// [Водитель: Проверка новых уведомлений]
// ============================================================
void driver_check_notifications(Account acc) {
    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_driver(orders, MAX_ORDERS, acc.id);

    int assignedCount = 0;
    int inProgressCount = 0;

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_ASSIGNED) assignedCount++;
        if (orders[i].status == STATUS_IN_PROGRESS) inProgressCount++;
    }

    if (assignedCount > 0) {
        printf("\n  *** НОВЫЙ ЗАКАЗ (%d) ***\n", assignedCount);
        for (int i = 0; i < count; i++) {
            if (orders[i].status == STATUS_ASSIGNED) {
                printf("  [!] Заказ #%d: %s -> %s | %.2f руб\n",
                       orders[i].id, orders[i].from_addr,
                       orders[i].to_addr, orders[i].price);
            }
        }
        printf("\n");
    }

    if (inProgressCount > 0) {
        printf("\n  *** В ПУТИ (%d) ***\n", inProgressCount);
        for (int i = 0; i < count; i++) {
            if (orders[i].status == STATUS_IN_PROGRESS) {
                printf("  [~] Заказ #%d: %s -> %s | %.2f руб\n",
                       orders[i].id, orders[i].from_addr,
                       orders[i].to_addr, orders[i].price);
            }
        }
        printf("\n");
    }
}
