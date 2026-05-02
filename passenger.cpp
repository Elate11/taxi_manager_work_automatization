/*
 * passenger.cpp — Реализация функций для роли «Пассажир»
 * Логика работы как в Яндекс Такси
 */

#include "passenger.h"
#include "database.h"
#include "algorithms.h"
#include "utils.h"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include <sqlite3.h>
using namespace std;


void passenger_menu(Account acc) {
    int choice;

    // Инициализация автообновления
    OrderSnapshot oldSnap, newSnap;
    snapshotOrders(&oldSnap, acc.id, ROLE_PASSENGER);
    long long lastCheck = currentTimeMillis();
    const long long refreshInterval = 500; // миллисекунды

    log_action("passenger_login", acc.login);

    while (1) {
        bool hasNewNotifications = false;

        // Опрос БД каждые 500мс
        long long now = currentTimeMillis();
        if ((now - lastCheck) >= refreshInterval) {
            if (checkOrderChanges(&oldSnap, acc.id, ROLE_PASSENGER, &newSnap)) {
                hasNewNotifications = true;
                oldSnap = newSnap;
            }
            lastCheck = now;
        }

        clearScreen();

        if (hasNewNotifications) {
            printNewOrders(acc.id, ROLE_PASSENGER, &oldSnap, &newSnap);
            printf("\n");
        }

        passenger_check_order_status(acc);

        printf("\n   МЕНЮ ПАССАЖИРА\n");
        printf("   %s\n", acc.name);
        printf("  1. Создать новый заказ\n");
        printf("  2. Повторить заказ\n");
        printf("  3. Избранные адреса\n");
        printf("  4. История поездок\n");
        printf("  5. Оценить водителя\n");
        printf("  6. Применить промокод\n");
        printf("  7. История платежей\n");
        printf("  8. Отправить жалобу/предложение\n");
        printf("  9. Редактировать профиль\n");
        printf("  10. Калькулятор стоимости\n");
        printf("  11. Обновить заказы\n");
        printf("  0. Выход\n");
        printf("  Ваш выбор: ");

        // Неблокирующий ввод: ждём 400мс, потом проверяем БД
        choice = readIntNonBlocking(0, 11, 400);
        if (choice == -1) {
            continue;
        }

        switch (choice) {
            case 1:  passenger_create_order(acc); waitEnter(); break;
            case 2:  passenger_repeat_order(acc); waitEnter(); break;
            case 3:  passenger_favorites(acc); waitEnter(); break;
            case 4:  passenger_trip_history(acc); waitEnter(); break;
            case 5:  passenger_rate_driver(acc); waitEnter(); break;
            case 6:  passenger_apply_promo(acc); waitEnter(); break;
            case 7:  passenger_payment_history(acc); waitEnter(); break;
            case 8:  passenger_send_complaint(acc); waitEnter(); break;
            case 9:  passenger_edit_profile(acc); waitEnter(); break;
            case 10: passenger_calc_price(); waitEnter(); break;
            case 11: passenger_check_order_status(acc); waitEnter(); break;
            case 0:
                log_action("passenger_logout", acc.login);
                return;
            default:
                printf("  Неверный пункт!\n");
                waitEnter();
        }
    }
}


void passenger_check_order_status(Account acc) {
    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_passenger(orders, MAX_ORDERS, acc.id);

    int searchingIdx = -1;
    int assignedIdx = -1;
    int inProgressIdx = -1;

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_PENDING) searchingIdx = i;
        if (orders[i].status == STATUS_ASSIGNED) assignedIdx = i;
        if (orders[i].status == STATUS_IN_PROGRESS) inProgressIdx = i;
    }

    // Поиск водителя
    if (searchingIdx != -1) {
        Order order = orders[searchingIdx];
        printf("\n  *** ПОИСК ВОДИТЕЛЯ ***\n");
        printf("  Заказ #%d: %s -> %s\n", order.id, order.from_addr, order.to_addr);
        printf("  Статус: Ищем водителя...\n");
        printf("\n");
    }

    // Водитель найден / едет к пассажиру
    if (assignedIdx != -1) {
        Order order = orders[assignedIdx];
        Account driverAcc;
        db_select_account(order.driver_id, &driverAcc);

        printf("\n  *** ВОДИТЕЛЬ НАЙДЕН ***\n");
        printf("  Заказ #%d: %s -> %s\n", order.id, order.from_addr, order.to_addr);
        printf("  Водитель: %s | Рейтинг: %.1f\n", driverAcc.name, driverAcc.rating);
        printf("  Статус: Водитель едет к вам\n");
        printf("\n");
    }

    // Поездка в процессе
    if (inProgressIdx != -1) {
        Order order = orders[inProgressIdx];
        printf("\n  *** ПОЕЗДКА В ПРОЦЕССЕ ***\n");
        printf("  Заказ #%d: %s -> %s\n", order.id, order.from_addr, order.to_addr);
        printf("  Статус: В пути | Стоимость: %.2f руб\n", order.price);
        printf("\n");
    }
}


void passenger_wait_for_driver(Account acc, int orderId,
                                const char* from, const char* to,
                                double price, double distance) {
    printf("\n  Заказ #%d успешно создан!\n", orderId);
    printf("  Ожидайте назначения водителя...\n");
    log_action("create_order", from);
}


void passenger_create_order(Account acc) {
    char from[200], to[200];

    printf("\n   СОЗДАНИЕ НОВОГО ЗАКАЗА\n");

    printf("\n  Адрес отправления: ");
    cin.ignore();
    cin.getline(from, 200);

    printf("  Адрес назначения: ");
    cin.getline(to, 200);

    double distance = calculateDistance(from, to);
    double price = calculatePrice(distance);

    printf("  Расстояние: %.1f км\n", distance);
    printf("  Стоимость: %.2f руб\n", price);

    printf("\n  Подтвердить заказ? (1=Да, 0=Нет): ");
    int confirm = readInt(0, 1);

    if (confirm == 1) {
        char date[20];
        get_current_date(date, 20);

        int orderId = db_insert_order(acc.id, from, to, price, distance, date, "", 0.0);

        if (orderId > 0) {
            printf("  Заказ #%d создан!\n", orderId);
            log_action("create_order", from);

            passenger_wait_for_driver(acc, orderId, from, to, price, distance);
        } else {
            printf("  Ошибка при создании заказа.\n");
        }
    } else {
        printf("  Заказ отменён.\n");
    }
}


void passenger_repeat_order(Account acc) {
    printf("   ПОВТОР ЗАКАЗА\n");

    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_passenger(orders, MAX_ORDERS, acc.id);

    if (count == 0) {
        printf("  У вас пока нет заказов в истории.\n");
        return;
    }

    int lastCompletedIdx = -1;
    for (int i = count - 1; i >= 0; i--) {
        if (orders[i].status == STATUS_COMPLETED) {
            lastCompletedIdx = i;
            break;
        }
    }

    if (lastCompletedIdx == -1) {
        printf("  Нет завершённых заказов для повтора.\n");
        return;
    }

    Order lastOrder = orders[lastCompletedIdx];

    printf("  Последний завершённый заказ:\n");
    printf("  %s -> %s\n", lastOrder.from_addr, lastOrder.to_addr);
    printf("  Стоимость: %.2f руб\n", lastOrder.price);

    printf("\n  Повторить этот заказ? (1=Да, 0=Нет): ");
    int confirm = readInt(0, 1);

    if (confirm == 1) {
        char date[20];
        get_current_date(date, 20);

        int orderId = db_insert_order(acc.id, lastOrder.from_addr, lastOrder.to_addr,
                                       lastOrder.price, lastOrder.distance, date, "", 0.0);

        if (orderId > 0) {
            printf("  Заказ #%d создан с теми же адресами!\n", orderId);
            log_action("repeat_order", lastOrder.from_addr);

            passenger_wait_for_driver(acc, orderId, lastOrder.from_addr,
                                       lastOrder.to_addr, lastOrder.price, lastOrder.distance);
        } else {
            printf("  Ошибка при создании заказа.\n");
        }
    } else {
        printf("  Повтор отменён.\n");
    }
}


void passenger_favorites(Account acc) {
    int choice;

    while (1) {
        printf("   ИЗБРАННЫЕ АДРЕСА\n");
        printf("  1. Добавить адрес\n");
        printf("  2. Удалить адрес\n");
        printf("  3. Быстрый выбор\n");
        printf("  0. Назад\n");
        printf("  Ваш выбор: ");

        choice = readInt(0, 3);

        switch (choice) {
            case 1: passenger_add_favorite(acc); break;
            case 2: passenger_remove_favorite(acc); break;
            case 3: passenger_quick_favorite(acc); break;
            case 0: return;
        }
    }
}


void passenger_add_favorite(Account acc) {
    char name[50], address[200];

    printf("\n  Название адреса (например «Дом»): ");
    cin.ignore();
    cin.getline(name, 50);

    printf("  Адрес: ");
    cin.getline(address, 200);

    if (db_insert_favorite(acc.id, name, address)) {
        printf("  Адрес «%s» добавлен в избранное!\n", name);
        log_action("add_favorite", name);
    } else {
        printf("  Ошибка при добавлении адреса.\n");
    }
}



void passenger_remove_favorite(Account acc) {
    FavoriteAddress favs[100];
    int count = db_select_favorites(favs, 100, acc.id);

    if (count == 0) {
        printf("\n  Список избранных адресов пуст.\n");
        return;
    }

    printf("\n  Избранные адреса:\n");
    for (int i = 0; i < count; i++) {
        printf("  %d. ID=%d | %s — %s\n",
               i + 1, favs[i].id, favs[i].name, favs[i].address);
    }

    printf("\n  Введите ID адреса для удаления: ");
    int favId = readInt(1, 9999);

    if (db_delete_favorite(favId)) {
        printf("  Адрес удалён из избранного.\n");
        log_action("remove_favorite", "удалён");
    } else {
        printf("  Адрес с ID=%d не найден.\n", favId);
    }
}


void passenger_quick_favorite(Account acc) {
    FavoriteAddress favs[100];
    int count = db_select_favorites(favs, 100, acc.id);

    if (count == 0) {
        printf("\n  Список избранных адресов пуст. Добавьте адреса сначала.\n");
        return;
    }

    printf("\n  Избранные адреса:\n");
    for (int i = 0; i < count; i++) {
        printf("  %d. %s — %s\n", i + 1, favs[i].name, favs[i].address);
    }

    printf("\n  Выберите адрес для заказа (1-%d): ", count);
    int choice = readInt(1, count);

    printf("  Вы выбрали: %s — %s\n", favs[choice - 1].name, favs[choice - 1].address);
    printf("  Теперь создайте заказ с этим адресом.\n");
}


void passenger_trip_history(Account acc) {
    printf("\n   ИСТОРИЯ ПОЕЗДОК\n");

    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_passenger(orders, MAX_ORDERS, acc.id);

    if (count == 0) {
        printf("  У вас пока нет заказов.\n");
        return;
    }

    const char* statusNames[] = {"Поиск водителя", "Водитель найден", "В пути", "Завершён", "Отменён"};

    for (int i = 0; i < count; i++) {
        printf("  Заказ #%d | %s\n", orders[i].id, statusNames[orders[i].status]);
        printf("  %s -> %s\n", orders[i].from_addr, orders[i].to_addr);
        printf("  Цена: %.2f руб | Расст.: %.1f км | Дата: %s\n",
               orders[i].price, orders[i].distance, orders[i].date);
        printf("  ----------------------------------------\n");
    }

    printf("  Всего заказов: %d\n", count);
}


void passenger_rate_driver(Account acc) {
    printf("\n   ОЦЕНИТЬ ВОДИТЕЛЯ\n");

    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_passenger(orders, MAX_ORDERS, acc.id);

    int completedCount = 0;
    printf("\n  ID  | Маршрут                     | Водитель\n");
    printf("  ----+-----------------------------+---------------------------\n");

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_COMPLETED && orders[i].rating <= 0) {
            Account driverAcc;
            db_select_account(orders[i].driver_id, &driverAcc);

            completedCount++;
            printf("  %-3d | %-27s | %s\n",
                   orders[i].id, orders[i].to_addr, driverAcc.name);
        }
    }

    if (completedCount == 0) {
        printf("  Нет поездок для оценки.\n");
        return;
    }

    printf("\n  Введите ID заказа для оценки: ");
    int orderId = readInt(1, 9999);

    Order order;
    if (!db_select_order_by_id(orderId, &order) || order.passenger_id != acc.id) {
        printf("  Заказ не найден!\n");
        return;
    }

    if (order.status != STATUS_COMPLETED) {
        printf("  Заказ ещё не завершён!\n");
        return;
    }

    if (order.rating > 0) {
        printf("  Вы уже оценили этот заказ!\n");
        return;
    }

    Account driverAcc;
    db_select_account(order.driver_id, &driverAcc);

    printf("\n  Водитель: %s\n", driverAcc.name);
    printf("  Маршрут: %s -> %s\n", order.from_addr, order.to_addr);
    printf("\n  Ваша оценка (1-5): ");
    int rating = readInt(1, 5);

    char comment[200];
    printf("  Комментарий (Enter — без комментария): ");
    cin.ignore();
    cin.getline(comment, 200);
    if (strlen(comment) == 0) strcpy(comment, "Без комментария");

    char date[20];
    get_current_date(date, 20);

    if (db_insert_rating(orderId, order.driver_id, acc.id, rating, comment, date)) {
        printf("  Оценка %d сохранена!\n", rating);
        log_action("rate_driver", "оценка сохранена");

        db_update_driver_rating(order.driver_id);
    } else {
        printf("  Ошибка при сохранении оценки.\n");
    }
}


void passenger_apply_promo(Account acc) {
    printf("\n   ПРИМЕНИТЬ ПРОМОКОД\n");

    char code[20];
    printf("\n  Введите промокод: ");
    cin >> code;

    PromoCode promo;
    if (db_check_promo(code, &promo)) {
        printf("  Промокод найден!\n");
        printf("  Скидка: %.0f%%\n", promo.discount);
        printf("  Действителен до: %s\n", promo.valid_until);

        log_action("apply_promo", code);
    } else {
        printf("  Промокод не найден или не активен.\n");
    }
}


void passenger_payment_history(Account acc) {
    printf("\n   ИСТОРИЯ ПЛАТЕЖЕЙ\n");

    Order orders[MAX_ORDERS];
    int count = db_select_orders_by_passenger(orders, MAX_ORDERS, acc.id);

    double totalSpent = 0.0;
    int paymentCount = 0;

    printf("\n  Завершённые поездки:\n");

    for (int i = 0; i < count; i++) {
        if (orders[i].status == STATUS_COMPLETED) {
            paymentCount++;
            double finalPrice = orders[i].price * (1.0 - orders[i].discount / 100.0);
            totalSpent += finalPrice;

            printf("  %d. Заказ #%d | %s -> %s\n",
                   paymentCount, orders[i].id,
                   orders[i].from_addr, orders[i].to_addr);
            printf("     Базовая цена: %.2f руб | Скидка: %.0f%%\n",
                   orders[i].price, orders[i].discount);
            printf("     Итого: %.2f руб | Дата: %s\n", finalPrice, orders[i].date);
            printf("  ----------------------------------------\n");
        }
    }

    if (paymentCount == 0) {
        printf("  Завершённых поездок пока нет.\n");
    } else {
        printf("\n  Всего поездок: %d\n", paymentCount);
        printf("  Общая сумма: %.2f руб\n", totalSpent);
    }
}


void passenger_send_complaint(Account acc) {
    printf("\n   ЖАЛОБА / ПРЕДЛОЖЕНИЕ\n");

    char text[500];
    printf("\n  Введите текст жалобы или предложения:\n  ");
    cin.ignore();
    cin.getline(text, 500);

    if (strlen(text) == 0) {
        printf("  Текст не введён. Отмена.\n");
        return;
    }

    FILE* f = fopen("complaints.txt", "a");

    if (f != NULL) {
        char date[20];
        get_current_date(date, 20);

        fprintf(f, "[%s] Пассажир (ID=%d, %s): %s\n",
                date, acc.id, acc.name, text);

        fclose(f);
        printf("  Жалоба/предложение отправлены!\n");
        log_action("send_complaint", acc.name);
    } else {
        printf("  Ошибка при сохранении.\n");
    }
}


void passenger_edit_profile(Account acc) {
    printf("\n   РЕДАКТИРОВАНИЕ ПРОФИЛЯ\n");

    // Перечитываем аккаунт из БД чтобы получить актуальные данные
    Account currentAcc;
    db_select_account(acc.id, &currentAcc);

    printf("  Текущее ФИО: %s\n", currentAcc.name);
    printf("  Текущий телефон: %s\n", currentAcc.phone);

    char name[100], phone[20];
    printf("\n  Новое ФИО (Enter — без изменений): ");
    cin.ignore();
    cin.getline(name, 100);
    if (strlen(name) == 0) strcpy(name, currentAcc.name);

    printf("  Новый телефон (Enter — без изменений): ");
    cin.getline(phone, 20);
    if (strlen(phone) == 0) strcpy(phone, currentAcc.phone);

    if (db_update_account(acc.id, name, phone)) {
        printf("  Профиль обновлён!\n");
        log_action("passenger_edit_profile", name);
    } else {
        printf("  Ошибка при обновлении профиля.\n");
    }
}


void passenger_calc_price() {
    char from[200], to[200];

    printf("\n   КАЛЬКУЛЯТОР СТОИМОСТИ\n");

    printf("\n  Адрес отправления: ");
    cin.ignore();
    cin.getline(from, 200);

    printf("  Адрес назначения: ");
    cin.getline(to, 200);

    double distance = calculateDistance(from, to);
    double price = calculatePrice(distance);

    printf("\n  Расстояние: %.1f км\n", distance);
    printf("  Стоимость: %.2f руб\n", price);
    printf("  (Подача: 5.00 руб + 1.80 руб/км)\n");
}
