

#include "dispatcher.h"
#include "database.h"
#include "algorithms.h"
#include "utils.h"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <unistd.h>
using namespace std;

int g_dispatchMode = MODE_AUTO;

void dispatcher_menu(Account acc) {
    int choice;

    // Инициализация автообновления
    OrderSnapshot oldSnap, newSnap;
    snapshotOrders(&oldSnap, acc.id, ROLE_DISPATCHER);
    long long lastCheck = currentTimeMillis();
    const long long refreshInterval = 500; // миллисекунды

    printf("\n   МЕНЮ ДИСПЕТЧЕРА\n");
    printf("   Диспетчер: %s\n", acc.name);
    printf("\n  Выберите режим подбора водителя:\n");
    printf("  1. Автоматический\n");
    printf("  2. Ручной\n");
    printf("  Ваш выбор: ");

    g_dispatchMode = readInt(1, 2);

    const char* modeNames[] = {"", "АВТО", "РУЧНОЙ"};
    printf("  Выбран режим: %s\n", modeNames[g_dispatchMode]);

    log_action("dispatcher_login", acc.login);

    while (1) {
        bool hasNewNotifications = false;

        // Опрос БД каждые 500мс
        long long now = currentTimeMillis();
        if ((now - lastCheck) >= refreshInterval) {
            if (checkOrderChanges(&oldSnap, acc.id, ROLE_DISPATCHER, &newSnap)) {
                hasNewNotifications = true;
                oldSnap = newSnap;

                // АВТО режим — автоматически назначаем водителя
                if (g_dispatchMode == MODE_AUTO) {
                    dispatcher_auto_search();
                }
            }
            lastCheck = now;
        }

        clearScreen();

        // Показываем уведомления после очистки экрана
        if (hasNewNotifications) {
            printNewOrders(acc.id, ROLE_DISPATCHER, &oldSnap, &newSnap);
            printf("\n");
        }

        dispatcher_check_notifications(acc);

        printf("\n   МЕНЮ ДИСПЕТЧЕРА [%s]\n", modeNames[g_dispatchMode]);
        printf("  1. Просмотр всех заказов\n");
        printf("  2. Добавить новый заказ\n");
        printf("  3. Редактировать заказ\n");
        printf("  4. Удалить заказ\n");
        printf("  5. Назначить водителя на заказ\n");
        printf("  6. Статистика\n");
        printf("  7. Управление водителями\n");
        printf("  8. Расчёт зарплаты водителю\n");
        printf("  9. Просмотр очереди заказов\n");
        printf("  10. Сортировка заказов\n");
        printf("  11. Поиск заказов\n");
        printf("  12. Редактировать свой профиль\n");
        printf("  13. Сменить режим подбора\n");
        printf("  14. Обновить заказы\n");
        printf("  0. Выход\n");
        printf("  Ваш выбор: ");

        // Неблокирующий ввод: ждём 400мс, потом проверяем БД
        choice = readIntNonBlocking(0, 14, 400);
        if (choice == -1) continue;

        switch (choice) {
            case 1:  dispatcher_view_orders(); waitEnter(); break;
            case 2:  dispatcher_add_order(); waitEnter(); break;
            case 3:  dispatcher_edit_order(); waitEnter(); break;
            case 4:  dispatcher_delete_order(); waitEnter(); break;
            case 5:  dispatcher_assign_driver(); waitEnter(); break;
            case 6:  dispatcher_statistics(); waitEnter(); break;
            case 7:  dispatcher_manage_drivers(); waitEnter(); break;
            case 8:  dispatcher_calc_salary(); waitEnter(); break;
            case 9:  dispatcher_view_queue(); waitEnter(); break;
            case 10: dispatcher_sort_orders(); waitEnter(); break;
            case 11: dispatcher_search_orders(); waitEnter(); break;
            case 12: dispatcher_edit_profile(acc); waitEnter(); break;
            case 13:
                printf("\n  Выберите режим:\n");
                printf("  1. Автоматический\n  2. Ручной\n  Выбор: ");
                g_dispatchMode = readInt(1, 2);
                printf("  Режим: %s\n", modeNames[g_dispatchMode]);
                waitEnter();
                break;
            case 14:
                dispatcher_check_notifications(acc);
                waitEnter();
                break;
            case 0:
                log_action("dispatcher_logout", acc.login);
                return;
            default:
                printf("  Неверный пункт!\n");
                waitEnter();
        }
    }
}


void dispatcher_view_orders() {
    Order orders[MAX_ORDERS];
    int count = db_select_orders(orders, MAX_ORDERS);

    printf("\n   ВСЕ ЗАКАЗЫ (%d)\n", count);

    if (count == 0) {
        printf("  Заказов пока нет.\n");
        return;
    }

    const char* statusNames[] = {"Поиск водителя", "Водитель найден", "В пути", "Завершён", "Отменён"};

    for (int i = 0; i < count; i++) {
        printf("  #%d | Пассажир ID: %d | Водитель ID: %d\n",
               orders[i].id, orders[i].passenger_id, orders[i].driver_id);
        printf("     %s -> %s\n", orders[i].from_addr, orders[i].to_addr);
        printf("     Цена: %.2f руб | Расст.: %.1f км | Дата: %s\n",
               orders[i].price, orders[i].distance, orders[i].date);
        printf("     Статус: %s | Оценка: %d\n",
               statusNames[orders[i].status], orders[i].rating);
        printf("  ----------------------------------------\n");
    }
}

// ============================================================
// [Диспетчер: Добавление заказа]
// ============================================================
void dispatcher_add_order() {
    char from[200], to[200];
    int passenger_id;

    printf("\n   СОЗДАНИЕ НОВОГО ЗАКАЗА\n");

    printf("\n  Введите ID пассажира: ");
    passenger_id = readInt(1, 9999);

    printf("  Адрес отправления: ");
    cin.ignore();
    cin.getline(from, 200);

    printf("  Адрес назначения: ");
    cin.getline(to, 200);

    double distance = calculateDistance(from, to);
    double price = calculatePrice(distance);

    char date[20];
    get_current_date(date, 20);

    int orderId = db_insert_order(passenger_id, from, to, price, distance, date, "", 0.0);

    if (orderId > 0) {
        printf("  Заказ #%d успешно создан!\n", orderId);
        log_action("add_order", from);
    } else {
        printf("  Ошибка при создании заказа.\n");
    }
}

// ============================================================
// [Диспетчер: Редактирование заказа]
// ============================================================
void dispatcher_edit_order() {
    int order_id;
    printf("\n  Введите ID заказа для редактирования: ");
    order_id = readInt(1, 9999);

    Order order;
    if (!db_select_order_by_id(order_id, &order)) {
        printf("  Заказ #%d не найден!\n", order_id);
        return;
    }

    printf("  Текущий заказ: %s -> %s\n", order.from_addr, order.to_addr);

    char from[200], to[200];
    printf("  Новый адрес отправления (Enter — без изменений): ");
    cin.ignore();
    cin.getline(from, 200);

    printf("  Новый адрес назначения (Enter — без изменений): ");
    cin.getline(to, 200);

    if (strlen(from) == 0) strcpy(from, order.from_addr);
    if (strlen(to) == 0) strcpy(to, order.to_addr);

    double distance = calculateDistance(from, to);
    double price = calculatePrice(distance);

    if (db_update_order(order_id, order.driver_id, order.status, from, to, price, distance)) {
        printf("  Заказ #%d обновлён!\n", order_id);
        log_action("edit_order", from);
    } else {
        printf("  Ошибка при обновлении заказа.\n");
    }
}


void dispatcher_delete_order() {
    int order_id;
    printf("\n  Введите ID заказа для удаления: ");
    order_id = readInt(1, 9999);

    Order order;
    if (!db_select_order_by_id(order_id, &order)) {
        printf("  Заказ #%d не найден!\n", order_id);
        return;
    }

    printf("  Заказ: %s -> %s\n", order.from_addr, order.to_addr);
    printf("  Удалить? (1=Да, 0=Нет): ");
    int confirm = readInt(0, 1);

    if (confirm == 1) {
        updateOrderStatus(order_id, STATUS_CANCELLED);
        printf("  Заказ #%d отменён.\n", order_id);
        log_action("delete_order", order.from_addr);
    } else {
        printf("  Удаление отменено.\n");
    }
}


void dispatcher_assign_driver() {
    if (g_dispatchMode == MODE_AUTO) {
        dispatcher_auto_search();
    } else {
        dispatcher_manual_select();
    }
}


void dispatcher_auto_search() {
    printf("\n  [АВТОМАТИЧЕСКИЙ ПОДБОР]\n");

    Order orders[MAX_ORDERS];
    int count = db_select_orders(orders, MAX_ORDERS);

    int pendingOrderId = -1;

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_PENDING) {
            pendingOrderId = orders[i].id;
            break;
        }
    }

    if (pendingOrderId == -1) {
        printf("  Нет заказов, ожидающих водителя.\n");
        return;
    }

    printf("  Найден заказ #%d, ищем водителя...\n", pendingOrderId);

    DriverInfo drivers[100];
    int driverCount = db_select_free_drivers(drivers, 100);

    if (driverCount == 0) {
        printf("  Нет свободных водителей. Заказ в очереди.\n");
        log_action("auto_search_no_drivers", "нет свободных");
        return;
    }

    int driverId = drivers[0].id;

    if (db_update_order(pendingOrderId, driverId, STATUS_ASSIGNED,
                        orders[0].from_addr, orders[0].to_addr,
                        orders[0].price, orders[0].distance)) {
        printf("  Водитель #%d (%s) назначен на заказ #%d!\n",
               driverId, drivers[0].name, pendingOrderId);
        log_action("auto_assign", drivers[0].name);
    } else {
        printf("  Ошибка при назначении водителя.\n");
    }
}


void dispatcher_manual_select() {
    printf("\n  [РУЧНОЙ ПОДБОР]\n");

    // Показываем заказы без водителя
    Order orders[MAX_ORDERS];
    int orderCount = db_select_orders(orders, MAX_ORDERS);

    printf("\n  Заказы без водителя:\n");
    int pendingCount = 0;

    for (int i = 0; i < orderCount; i++) {
        if (orders[i].status == STATUS_PENDING) {
            pendingCount++;
            printf("  %d. Заказ #%d | Пассажир ID: %d\n",
                   pendingCount, orders[i].id, orders[i].passenger_id);
            printf("     %s -> %s | %.2f руб | %.1f км\n",
                   orders[i].from_addr, orders[i].to_addr,
                   orders[i].price, orders[i].distance);
        }
    }

    if (pendingCount == 0) {
        printf("  Нет заказов, ожидающих водителя.\n");
        return;
    }

    // Показываем свободных водителей
    DriverInfo drivers[100];
    int driverCount = db_select_free_drivers(drivers, 100);

    if (driverCount == 0) {
        printf("\n  Нет свободных водителей!\n");
        return;
    }

    printf("\n  Свободные водители:\n");
    for (int i = 0; i < driverCount; i++) {
        printf("  %d. ID=%d | %s | Рейтинг: %.1f | Тел: %s\n",
               i + 1, drivers[i].id, drivers[i].name,
               drivers[i].rating, drivers[i].phone);
    }

    // Диспетчер выбирает пару
    printf("\n  Введите ID заказа: ");
    int orderId = readInt(1, 9999);

    Order order;
    if (!db_select_order_by_id(orderId, &order) || order.status != STATUS_PENDING) {
        printf("  Заказ #%d не найден или уже назначен!\n", orderId);
        return;
    }

    printf("  Введите ID водителя: ");
    int driverId = readInt(1, 9999);

    // Проверяем что водитель свободен
    bool driverFree = false;
    for (int i = 0; i < driverCount; i++) {
        if (drivers[i].id == driverId) {
            driverFree = true;
            break;
        }
    }

    if (!driverFree) {
        printf("  Водитель #%d занят или не найден!\n", driverId);
        return;
    }

    if (db_update_order(orderId, driverId, STATUS_ASSIGNED,
                        order.from_addr, order.to_addr,
                        order.price, order.distance)) {
        printf("  Водитель #%d назначен на заказ #%d!\n", driverId, orderId);
        log_action("manual_assign", "заказ назначен");
    } else {
        printf("  Ошибка при назначении.\n");
    }
}


void dispatcher_statistics() {
    printf("\n   СТАТИСТИКА\n");

    double revenue = db_select_total_revenue();
    int totalOrders = db_select_total_orders();
    int activeDrivers = db_select_active_drivers_count();

    printf("  Общая выручка: %.2f руб\n", revenue);
    printf("  Всего заказов: %d\n", totalOrders);
    printf("  Активных водителей: %d\n", activeDrivers);

    log_action("view_statistics", "просмотр статистики");
}


void dispatcher_manage_drivers() {
    int choice;

    while (1) {
        printf("\n   УПРАВЛЕНИЕ ВОДИТЕЛЯМИ\n");
        printf("  1. Добавить водителя\n");
        printf("  2. Удалить водителя\n");
        printf("  3. Изменить данные водителя\n");
        printf("  0. Назад\n");
        printf("  Ваш выбор: ");

        choice = readInt(0, 3);

        switch (choice) {
            case 1: {
                char login[50], password[50], name[100], phone[20];
                printf("\n  Логин водителя: ");
                cin >> login;
                printf("  Пароль: ");
                cin >> password;
                printf("  ФИО: ");
                cin.ignore();
                cin.getline(name, 100);
                printf("  Телефон: ");
                cin.getline(phone, 20);

                if (db_add_driver(login, password, name, phone)) {
                    printf("  Водитель %s добавлен!\n", name);
                    log_action("add_driver", name);
                } else {
                    printf("  Ошибка: логин занят или ошибка ввода.\n");
                }
                break;
            }
            case 2: {
                int driverId;
                printf("\n  ID водителя для удаления: ");
                driverId = readInt(1, 9999);

                Account acc;
                if (db_select_account(driverId, &acc) && acc.role == ROLE_DRIVER) {
                    printf("  Удалить водителя %s? (1=Да, 0=Нет): ", acc.name);
                    int confirm = readInt(0, 1);
                    if (confirm == 1) {
                        db_delete_account(driverId);
                        printf("  Водитель удалён.\n");
                        log_action("delete_driver", acc.name);
                    }
                } else {
                    printf("  Водитель с ID=%d не найден!\n", driverId);
                }
                break;
            }
            case 3: {
                int driverId;
                printf("\n  ID водителя для изменения: ");
                driverId = readInt(1, 9999);

                Account acc;
                if (db_select_account(driverId, &acc) && acc.role == ROLE_DRIVER) {
                    char name[100], phone[20];
                    printf("  Текущее ФИО: %s\n", acc.name);
                    printf("  Новое ФИО (Enter — без изменений): ");
                    cin.ignore();
                    cin.getline(name, 100);
                    if (strlen(name) == 0) strcpy(name, acc.name);

                    printf("  Текущий телефон: %s\n", acc.phone);
                    printf("  Новый телефон (Enter — без изменений): ");
                    cin.getline(phone, 20);
                    if (strlen(phone) == 0) strcpy(phone, acc.phone);

                    db_update_account(driverId, name, phone);
                    printf("  Данные водителя обновлены!\n");
                    log_action("edit_driver", name);
                } else {
                    printf("  Водитель с ID=%d не найден!\n", driverId);
                }
                break;
            }
            case 0:
                return;
        }
    }
}


void dispatcher_calc_salary() {
    int driverId;
    printf("\n  Введите ID водителя для расчёта зарплаты: ");
    driverId = readInt(1, 9999);

    Account acc;
    if (!db_select_account(driverId, &acc) || acc.role != ROLE_DRIVER) {
        printf("  Водитель с ID=%d не найден!\n", driverId);
        return;
    }

    double earnings = db_select_driver_earnings(driverId);
    double salary = earnings * 0.8;

    printf("\n  Водитель: %s\n", acc.name);
    printf("  Общий заработок от заказов: %.2f руб\n", earnings);
    printf("  Зарплата (80%%): %.2f руб\n", salary);
    printf("  Комиссия такси (20%%): %.2f руб\n", earnings - salary);

    log_action("calc_salary", acc.name);
}


void dispatcher_view_queue() {
    printf("\n   ОЧЕРЕДЬ ЗАКАЗОВ\n");

    Order orders[MAX_ORDERS];
    int count = db_select_orders(orders, MAX_ORDERS);

    int queueCount = 0;

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_PENDING) {
            queueCount++;
            printf("  %d. Заказ #%d: %s -> %s | %.2f руб | %s\n",
                   queueCount, orders[i].id,
                   orders[i].from_addr, orders[i].to_addr,
                   orders[i].price, orders[i].date);
        }
    }

    if (queueCount == 0) {
        printf("  Очередь пуста.\n");
    } else {
        printf("\n  Всего в очереди: %d заказов\n", queueCount);
    }
}

void dispatcher_edit_profile(Account acc) {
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
        log_action("edit_profile", name);
    } else {
        printf("  Ошибка при обновлении профиля.\n");
    }
}


void dispatcher_sort_orders() {
    int choice;
    printf("\n  Выберите тип сортировки:\n");
    printf("  1. Пузырьком (по цене, возрастание)\n");
    printf("  2. Выбором (по дате, возрастание)\n");
    printf("  Ваш выбор: ");

    choice = readInt(1, 2);

    Order orders[MAX_ORDERS];
    int count = db_select_orders(orders, MAX_ORDERS);

    if (count == 0) {
        printf("  Нет заказов для сортировки.\n");
        return;
    }

    if (choice == 1) {
        printf("\n  Сортировка пузырьком (по цене)...\n");
        bubbleSortByPrice(orders, count);
    } else {
        printf("\n  Сортировка выбором (по дате)...\n");
        selectionSortByDate(orders, count);
    }

    printf("\n  Отсортированный список:\n");
    for (int i = 0; i < count; i++) {
        printf("  %d. Заказ #%d | %.2f руб | %s\n",
               i + 1, orders[i].id, orders[i].price, orders[i].date);
    }
}

void dispatcher_search_orders() {
    int choice;
    printf("\n  Выберите тип поиска:\n");
    printf("  1. Линейный поиск (по адресу)\n");
    printf("  2. Бинарный поиск (по ID)\n");
    printf("  Ваш выбор: ");

    choice = readInt(1, 2);

    if (choice == 1) {
        char searchAddr[200];
        printf("\n  Введите адрес для поиска: ");
        cin.ignore();
        cin.getline(searchAddr, 200);

        Order orders[MAX_ORDERS];
        int count = db_select_orders(orders, MAX_ORDERS);
        int foundCount = 0;

        printf("\n  Результаты поиска:\n");
        for (int i = 0; i < count; i++) {
            if (strstr(orders[i].from_addr, searchAddr) != NULL ||
                strstr(orders[i].to_addr, searchAddr) != NULL) {
                foundCount++;
                printf("  %d. Заказ #%d: %s -> %s\n",
                       foundCount, orders[i].id,
                       orders[i].from_addr, orders[i].to_addr);
            }
        }

        if (foundCount == 0) {
            printf("  Ничего не найдено.\n");
        } else {
            printf("  Найдено заказов: %d\n", foundCount);
        }

    } else {
        Order orders[MAX_ORDERS];
        int count = db_select_orders(orders, MAX_ORDERS);

        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (orders[j].id > orders[j + 1].id) {
                    Order temp = orders[j];
                    orders[j] = orders[j + 1];
                    orders[j + 1] = temp;
                }
            }
        }

        int searchId;
        printf("\n  Введите ID заказа для поиска: ");
        searchId = readInt(1, 9999);

        int idx = binarySearchById(orders, count, searchId);

        if (idx != -1) {
            printf("  Найден: Заказ #%d: %s -> %s | %.2f руб\n",
                   orders[idx].id, orders[idx].from_addr,
                   orders[idx].to_addr, orders[idx].price);
        } else {
            printf("  Заказ с ID=%d не найден.\n", searchId);
        }
    }
}


void dispatcher_check_notifications(Account acc) {
    Order orders[MAX_ORDERS];
    int count = db_select_orders(orders, MAX_ORDERS);

    int pendingCount = 0;
    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_PENDING) {
            pendingCount++;
        }
    }

    if (pendingCount > 0) {
        printf("\n  *** НОВЫЕ ЗАКАЗЫ (%d) ***\n", pendingCount);
        for (int i = 0; i < count; i++) {
            if (orders[i].status == STATUS_PENDING) {
                printf("  [!] Заказ #%d: %s -> %s | %.2f руб\n",
                       orders[i].id, orders[i].from_addr,
                       orders[i].to_addr, orders[i].price);
            }
        }
        printf("\n");

        if (g_dispatchMode == MODE_AUTO) {
            printf("  [АВТО] Назначаем водителя автоматически...\n");

            DriverInfo drivers[100];
            int driverCount = db_select_free_drivers(drivers, 100);

            if (driverCount > 0) {
                int driverId = drivers[0].id;
                for (int i = 0; i < count; i++) {
                    if (orders[i].status == STATUS_PENDING) {
                        db_update_order(orders[i].id, driverId, STATUS_ASSIGNED,
                                        orders[i].from_addr, orders[i].to_addr,
                                        orders[i].price, orders[i].distance);
                        printf("  Водитель #%d (%s) назначен на заказ #%d!\n",
                               driverId, drivers[0].name, orders[i].id);
                        log_action("auto_notify_assign", drivers[0].name);
                        break;
                    }
                }
            } else {
                printf("  Нет свободных водителей. Заказ в очереди.\n");
            }
        }
    }
}
