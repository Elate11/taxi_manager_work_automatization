

#include "database.h"
#include <cstdio>
#include <cstring>
#include <iostream>
using namespace std;

sqlite3* db = NULL;

int db_init() {
    
    int rc = sqlite3_open("taxi.db", &db);
    if (rc != SQLITE_OK) {
        printf("  Ошибка открытия БД: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    
    const char* sql_accounts =
        "CREATE TABLE IF NOT EXISTS accounts ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  login TEXT UNIQUE,"
        "  password TEXT,"
        "  role INTEGER,"
        "  name TEXT,"
        "  phone TEXT,"
        "  rating REAL DEFAULT 0.0,"
        "  total_trips INTEGER DEFAULT 0,"
        "  total_earnings REAL DEFAULT 0.0"
        ");";

    char* errMsg = NULL;
    rc = sqlite3_exec(db, sql_accounts, NULL, NULL, &errMsg);
    if (rc != SQLITE_OK) {
        printf("  Ошибка создания таблицы accounts: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    
    const char* sql_orders =
        "CREATE TABLE IF NOT EXISTS orders ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  passenger_id INTEGER,"
        "  driver_id INTEGER DEFAULT 0,"
        "  from_addr TEXT,"
        "  to_addr TEXT,"
        "  status TEXT DEFAULT 'pending',"
        "  price REAL DEFAULT 0.0,"
        "  distance REAL DEFAULT 0.0,"
        "  date TEXT,"
        "  rating INTEGER DEFAULT 0,"
        "  promo_code TEXT DEFAULT '',"
        "  discount REAL DEFAULT 0.0"
        ");";

    rc = sqlite3_exec(db, sql_orders, NULL, NULL, &errMsg);
    if (rc != SQLITE_OK) {
        printf("  Ошибка создания таблицы orders: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    
    const char* sql_ratings =
        "CREATE TABLE IF NOT EXISTS ratings ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  order_id INTEGER,"
        "  driver_id INTEGER,"
        "  passenger_id INTEGER,"
        "  value INTEGER,"
        "  comment TEXT,"
        "  date TEXT"
        ");";

    rc = sqlite3_exec(db, sql_ratings, NULL, NULL, &errMsg);
    if (rc != SQLITE_OK) {
        printf("  Ошибка создания таблицы ratings: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    
    const char* sql_favorites =
        "CREATE TABLE IF NOT EXISTS favorite_addresses ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  passenger_id INTEGER,"
        "  name TEXT,"
        "  address TEXT"
        ");";

    rc = sqlite3_exec(db, sql_favorites, NULL, NULL, &errMsg);
    if (rc != SQLITE_OK) {
        printf("  Ошибка создания таблицы favorite_addresses: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    
    const char* sql_promos =
        "CREATE TABLE IF NOT EXISTS promo_codes ("
        "  code TEXT PRIMARY KEY,"
        "  discount REAL,"
        "  valid_until TEXT,"
        "  is_active INTEGER DEFAULT 1"
        ");";

    rc = sqlite3_exec(db, sql_promos, NULL, NULL, &errMsg);
    if (rc != SQLITE_OK) {
        printf("  Ошибка создания таблицы promo_codes: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    
    const char* sql_queue =
        "CREATE TABLE IF NOT EXISTS waiting_queue ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  order_data TEXT,"
        "  added_time TEXT"
        ");";

    rc = sqlite3_exec(db, sql_queue, NULL, NULL, &errMsg);
    if (rc != SQLITE_OK) {
        printf("  Ошибка создания таблицы waiting_queue: %s\n", errMsg);
        sqlite3_free(errMsg);
    }

    
    const char* sql_count = "SELECT COUNT(*) FROM accounts;";
    sqlite3_stmt* stmt;
    int count = 0;

    if (sqlite3_prepare_v2(db, sql_count, -1, &stmt, NULL) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            count = sqlite3_column_int(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    if (count == 0) {

        
        sqlite3_exec(db,
            "INSERT INTO accounts (login, password, role, name, phone) "
            "VALUES ('admin', '123', 0, 'Иванов Иван Иванович', '+7-900-111-11-11');",
            NULL, NULL, &errMsg);

        
        sqlite3_exec(db,
            "INSERT INTO accounts (login, password, role, name, phone) "
            "VALUES ('driver', '123', 1, 'Петров Пётр Петрович', '+7-900-222-22-22');",
            NULL, NULL, &errMsg);

        
        sqlite3_exec(db,
            "INSERT INTO accounts (login, password, role, name, phone) "
            "VALUES ('user', '123', 2, 'Сидоров Алексей Николаевич', '+7-900-333-33-33');",
            NULL, NULL, &errMsg);

        
        sqlite3_exec(db,
            "INSERT INTO accounts (login, password, role, name, phone) "
            "VALUES ('driver2', '123', 1, 'Козлов Дмитрий Сергеевич', '+7-900-444-44-44');",
            NULL, NULL, &errMsg);

        
        sqlite3_exec(db,
            "INSERT INTO accounts (login, password, role, name, phone) "
            "VALUES ('user2', '123', 2, 'Морозова Елена Викторовна', '+7-900-555-55-55');",
            NULL, NULL, &errMsg);

        
        sqlite3_exec(db,
            "INSERT INTO promo_codes (code, discount, valid_until, is_active) "
            "VALUES ('TAXI10', 10.0, '2026-12-31', 1);",
            NULL, NULL, &errMsg);

        sqlite3_exec(db,
            "INSERT INTO promo_codes (code, discount, valid_until, is_active) "
            "VALUES ('NEW20', 20.0, '2026-06-30', 1);",
            NULL, NULL, &errMsg);

        
        sqlite3_exec(db,
            "INSERT INTO orders (passenger_id, driver_id, from_addr, to_addr, status, price, distance, date) "
            "VALUES (3, 2, 'ул. Ленина 10', 'ул. Мира 25', 'completed', 350.0, 20.0, '2026-04-01');",
            NULL, NULL, &errMsg);

        sqlite3_exec(db,
            "INSERT INTO orders (passenger_id, driver_id, from_addr, to_addr, status, price, distance, date) "
            "VALUES (5, 0, 'пр. Победы 5', 'ул. Гагарина 12', 'pending', 200.0, 10.0, '2026-04-03');",
            NULL, NULL, &errMsg);

        printf("  Тестовые аккаунты и данные добавлены!\n");
        printf("  Диспетчер: login=admin, pass=123\n");
        printf("  Водитель:  login=driver, pass=123\n");
        printf("  Пассажир:  login=user, pass=123\n");
    }

    return 1;
}

int db_auth(const char* login, const char* password, Account* acc) {
    const char* sql = "SELECT id, login, password, role, name, phone, rating, total_trips, total_earnings "
                      "FROM accounts WHERE login = ? AND password = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        printf("  Ошибка подготовки запроса: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    
    sqlite3_bind_text(stmt, 1, login, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_STATIC);

    int found = 0;

    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        acc->id = sqlite3_column_int(stmt, 0);
        strcpy(acc->login, (const char*)sqlite3_column_text(stmt, 1));
        strcpy(acc->password, (const char*)sqlite3_column_text(stmt, 2));
        acc->role = sqlite3_column_int(stmt, 3);
        strcpy(acc->name, (const char*)sqlite3_column_text(stmt, 4));
        strcpy(acc->phone, (const char*)sqlite3_column_text(stmt, 5));
        acc->rating = sqlite3_column_double(stmt, 6);
        acc->total_trips = sqlite3_column_int(stmt, 7);
        acc->total_earnings = sqlite3_column_double(stmt, 8);
        found = 1;
    }

    sqlite3_finalize(stmt);
    return found;
}

int db_register(const char* login, const char* password, int role,
                const char* name, const char* phone) {
    
    const char* sql_check = "SELECT COUNT(*) FROM accounts WHERE login = ?;";
    sqlite3_stmt* stmt_check;
    int count = 0;

    if (sqlite3_prepare_v2(db, sql_check, -1, &stmt_check, NULL) == SQLITE_OK) {
        sqlite3_bind_text(stmt_check, 1, login, -1, SQLITE_STATIC);
        if (sqlite3_step(stmt_check) == SQLITE_ROW) {
            count = sqlite3_column_int(stmt_check, 0);
        }
        sqlite3_finalize(stmt_check);
    }

    if (count > 0) {
        return 0;  
    }

    
    const char* sql_insert =
        "INSERT INTO accounts (login, password, role, name, phone) VALUES (?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql_insert, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        printf("  Ошибка подготовки запроса: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    sqlite3_bind_text(stmt, 1, login, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, role);
    sqlite3_bind_text(stmt, 4, name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, phone, -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? 1 : 0;
}

int db_insert_order(int passenger_id, const char* from_addr,
                    const char* to_addr, double price, double distance,
                    const char* date, const char* promo_code, double discount) {
    const char* sql =
        "INSERT INTO orders (passenger_id, from_addr, to_addr, price, distance, date, promo_code, discount) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        printf("  Ошибка подготовки запроса: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    sqlite3_bind_int(stmt, 1, passenger_id);
    sqlite3_bind_text(stmt, 2, from_addr, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, to_addr, -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 4, price);
    sqlite3_bind_double(stmt, 5, distance);
    sqlite3_bind_text(stmt, 6, date, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 7, promo_code, -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 8, discount);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    
    if (rc == SQLITE_DONE) {
        return (int)sqlite3_last_insert_rowid(db);
    }

    return 0;
}

int db_update_order(int order_id, int driver_id, int status,
                    const char* from_addr, const char* to_addr,
                    double price, double distance) {
    const char* sql =
        "UPDATE orders SET driver_id = ?, status = ?, from_addr = ?, to_addr = ?, price = ?, distance = ? "
        "WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        printf("  Ошибка подготовки запроса: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    sqlite3_bind_int(stmt, 1, driver_id);

    
    const char* statusStr = "pending";
    if (status == 0) statusStr = "pending";
    else if (status == 1) statusStr = "assigned";
    else if (status == 2) statusStr = "in_progress";
    else if (status == 3) statusStr = "completed";
    else if (status == 4) statusStr = "cancelled";

    sqlite3_bind_text(stmt, 2, statusStr, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, from_addr, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, to_addr, -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 5, price);
    sqlite3_bind_double(stmt, 6, distance);
    sqlite3_bind_int(stmt, 7, order_id);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? 1 : 0;
}

int updateOrderStatus(int order_id, int status) {
    const char* statusStr = "pending";
    if (status == 0) statusStr = "pending";
    else if (status == 1) statusStr = "assigned";
    else if (status == 2) statusStr = "in_progress";
    else if (status == 3) statusStr = "completed";
    else if (status == 4) statusStr = "cancelled";

    const char* sql = "UPDATE orders SET status = ? WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        printf("  Ошибка подготовки запроса: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    sqlite3_bind_text(stmt, 1, statusStr, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, order_id);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? 1 : 0;
}

int db_select_orders(Order arr[], int max_count) {
    const char* sql = "SELECT id, passenger_id, driver_id, from_addr, to_addr, status, "
                      "price, distance, date, rating, promo_code, discount FROM orders;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        printf("  Ошибка подготовки запроса: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    int count = 0;

    
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max_count) {
        arr[count].id = sqlite3_column_int(stmt, 0);
        arr[count].passenger_id = sqlite3_column_int(stmt, 1);
        arr[count].driver_id = sqlite3_column_int(stmt, 2);
        strcpy(arr[count].from_addr, (const char*)sqlite3_column_text(stmt, 3));
        strcpy(arr[count].to_addr, (const char*)sqlite3_column_text(stmt, 4));

        
        const char* statusStr = (const char*)sqlite3_column_text(stmt, 5);
        if (strcmp(statusStr, "pending") == 0) arr[count].status = 0;
        else if (strcmp(statusStr, "assigned") == 0) arr[count].status = 1;
        else if (strcmp(statusStr, "in_progress") == 0) arr[count].status = 2;
        else if (strcmp(statusStr, "completed") == 0) arr[count].status = 3;
        else if (strcmp(statusStr, "cancelled") == 0) arr[count].status = 4;

        arr[count].price = sqlite3_column_double(stmt, 6);
        arr[count].distance = sqlite3_column_double(stmt, 7);
        strcpy(arr[count].date, (const char*)sqlite3_column_text(stmt, 8));
        arr[count].rating = sqlite3_column_int(stmt, 9);

        const char* promo = (const char*)sqlite3_column_text(stmt, 10);
        if (promo) strcpy(arr[count].promo_code, promo);
        else arr[count].promo_code[0] = '\0';

        arr[count].discount = sqlite3_column_double(stmt, 11);

        count++;
    }

    sqlite3_finalize(stmt);
    return count;
}

int db_select_orders_by_passenger(Order arr[], int max_count, int passenger_id) {
    const char* sql = "SELECT id, passenger_id, driver_id, from_addr, to_addr, status, "
                      "price, distance, date, rating, promo_code, discount FROM orders "
                      "WHERE passenger_id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, passenger_id);

    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max_count) {
        arr[count].id = sqlite3_column_int(stmt, 0);
        arr[count].passenger_id = sqlite3_column_int(stmt, 1);
        arr[count].driver_id = sqlite3_column_int(stmt, 2);
        strcpy(arr[count].from_addr, (const char*)sqlite3_column_text(stmt, 3));
        strcpy(arr[count].to_addr, (const char*)sqlite3_column_text(stmt, 4));

        const char* statusStr = (const char*)sqlite3_column_text(stmt, 5);
        if (strcmp(statusStr, "pending") == 0) arr[count].status = 0;
        else if (strcmp(statusStr, "assigned") == 0) arr[count].status = 1;
        else if (strcmp(statusStr, "in_progress") == 0) arr[count].status = 2;
        else if (strcmp(statusStr, "completed") == 0) arr[count].status = 3;
        else if (strcmp(statusStr, "cancelled") == 0) arr[count].status = 4;

        arr[count].price = sqlite3_column_double(stmt, 6);
        arr[count].distance = sqlite3_column_double(stmt, 7);
        strcpy(arr[count].date, (const char*)sqlite3_column_text(stmt, 8));
        arr[count].rating = sqlite3_column_int(stmt, 9);

        const char* promo = (const char*)sqlite3_column_text(stmt, 10);
        if (promo) strcpy(arr[count].promo_code, promo);
        else arr[count].promo_code[0] = '\0';

        arr[count].discount = sqlite3_column_double(stmt, 11);
        count++;
    }

    sqlite3_finalize(stmt);
    return count;
}

int db_select_orders_by_driver(Order arr[], int max_count, int driver_id) {
    const char* sql = "SELECT id, passenger_id, driver_id, from_addr, to_addr, status, "
                      "price, distance, date, rating, promo_code, discount FROM orders "
                      "WHERE driver_id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, driver_id);

    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max_count) {
        arr[count].id = sqlite3_column_int(stmt, 0);
        arr[count].passenger_id = sqlite3_column_int(stmt, 1);
        arr[count].driver_id = sqlite3_column_int(stmt, 2);
        strcpy(arr[count].from_addr, (const char*)sqlite3_column_text(stmt, 3));
        strcpy(arr[count].to_addr, (const char*)sqlite3_column_text(stmt, 4));

        const char* statusStr = (const char*)sqlite3_column_text(stmt, 5);
        if (strcmp(statusStr, "pending") == 0) arr[count].status = 0;
        else if (strcmp(statusStr, "assigned") == 0) arr[count].status = 1;
        else if (strcmp(statusStr, "in_progress") == 0) arr[count].status = 2;
        else if (strcmp(statusStr, "completed") == 0) arr[count].status = 3;
        else if (strcmp(statusStr, "cancelled") == 0) arr[count].status = 4;

        arr[count].price = sqlite3_column_double(stmt, 6);
        arr[count].distance = sqlite3_column_double(stmt, 7);
        strcpy(arr[count].date, (const char*)sqlite3_column_text(stmt, 8));
        arr[count].rating = sqlite3_column_int(stmt, 9);

        const char* promo = (const char*)sqlite3_column_text(stmt, 10);
        if (promo) strcpy(arr[count].promo_code, promo);
        else arr[count].promo_code[0] = '\0';

        arr[count].discount = sqlite3_column_double(stmt, 11);
        count++;
    }

    sqlite3_finalize(stmt);
    return count;
}

// Заказы доступные водителю: pending (поиск водителя) + свои заказы
int db_select_orders_available_for_driver(Order arr[], int max_count, int driver_id) {
    const char* sql = "SELECT id, passenger_id, driver_id, from_addr, to_addr, status, "
                      "price, distance, date, rating, promo_code, discount FROM orders "
                      "WHERE status = 'pending' OR driver_id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, driver_id);

    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max_count) {
        arr[count].id = sqlite3_column_int(stmt, 0);
        arr[count].passenger_id = sqlite3_column_int(stmt, 1);
        arr[count].driver_id = sqlite3_column_int(stmt, 2);
        strcpy(arr[count].from_addr, (const char*)sqlite3_column_text(stmt, 3));
        strcpy(arr[count].to_addr, (const char*)sqlite3_column_text(stmt, 4));

        const char* statusStr = (const char*)sqlite3_column_text(stmt, 5);
        if (strcmp(statusStr, "pending") == 0) arr[count].status = 0;
        else if (strcmp(statusStr, "assigned") == 0) arr[count].status = 1;
        else if (strcmp(statusStr, "in_progress") == 0) arr[count].status = 2;
        else if (strcmp(statusStr, "completed") == 0) arr[count].status = 3;
        else if (strcmp(statusStr, "cancelled") == 0) arr[count].status = 4;

        arr[count].price = sqlite3_column_double(stmt, 6);
        arr[count].distance = sqlite3_column_double(stmt, 7);
        strcpy(arr[count].date, (const char*)sqlite3_column_text(stmt, 8));
        arr[count].rating = sqlite3_column_int(stmt, 9);

        const char* promo = (const char*)sqlite3_column_text(stmt, 10);
        if (promo) strcpy(arr[count].promo_code, promo);
        else arr[count].promo_code[0] = '\0';

        arr[count].discount = sqlite3_column_double(stmt, 11);
        count++;
    }

    sqlite3_finalize(stmt);
    return count;
}

int db_select_order_by_id(int order_id, Order* order) {
    const char* sql = "SELECT id, passenger_id, driver_id, from_addr, to_addr, status, "
                      "price, distance, date, rating, promo_code, discount FROM orders WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, order_id);

    int found = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        order->id = sqlite3_column_int(stmt, 0);
        order->passenger_id = sqlite3_column_int(stmt, 1);
        order->driver_id = sqlite3_column_int(stmt, 2);
        strcpy(order->from_addr, (const char*)sqlite3_column_text(stmt, 3));
        strcpy(order->to_addr, (const char*)sqlite3_column_text(stmt, 4));

        const char* statusStr = (const char*)sqlite3_column_text(stmt, 5);
        if (strcmp(statusStr, "pending") == 0) order->status = 0;
        else if (strcmp(statusStr, "assigned") == 0) order->status = 1;
        else if (strcmp(statusStr, "in_progress") == 0) order->status = 2;
        else if (strcmp(statusStr, "completed") == 0) order->status = 3;
        else if (strcmp(statusStr, "cancelled") == 0) order->status = 4;

        order->price = sqlite3_column_double(stmt, 6);
        order->distance = sqlite3_column_double(stmt, 7);
        strcpy(order->date, (const char*)sqlite3_column_text(stmt, 8));
        order->rating = sqlite3_column_int(stmt, 9);

        const char* promo = (const char*)sqlite3_column_text(stmt, 10);
        if (promo) strcpy(order->promo_code, promo);
        else order->promo_code[0] = '\0';

        order->discount = sqlite3_column_double(stmt, 11);
        found = 1;
    }

    sqlite3_finalize(stmt);
    return found;
}

int db_select_all_accounts(Account arr[], int max_count) {
    const char* sql = "SELECT id, login, password, role, name, phone, rating, total_trips, total_earnings "
                      "FROM accounts;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) {
        printf("  Ошибка подготовки запроса: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    int count = 0;

    while (sqlite3_step(stmt) == SQLITE_ROW && count < max_count) {
        arr[count].id = sqlite3_column_int(stmt, 0);
        strcpy(arr[count].login, (const char*)sqlite3_column_text(stmt, 1));
        strcpy(arr[count].password, (const char*)sqlite3_column_text(stmt, 2));
        arr[count].role = sqlite3_column_int(stmt, 3);
        strcpy(arr[count].name, (const char*)sqlite3_column_text(stmt, 4));
        strcpy(arr[count].phone, (const char*)sqlite3_column_text(stmt, 5));
        arr[count].rating = sqlite3_column_double(stmt, 6);
        arr[count].total_trips = sqlite3_column_int(stmt, 7);
        arr[count].total_earnings = sqlite3_column_double(stmt, 8);
        count++;
    }

    sqlite3_finalize(stmt);
    return count;
}

int db_select_account(int account_id, Account* acc) {
    const char* sql = "SELECT id, login, password, role, name, phone, rating, total_trips, total_earnings "
                      "FROM accounts WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, account_id);

    int found = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        acc->id = sqlite3_column_int(stmt, 0);
        strcpy(acc->login, (const char*)sqlite3_column_text(stmt, 1));
        strcpy(acc->password, (const char*)sqlite3_column_text(stmt, 2));
        acc->role = sqlite3_column_int(stmt, 3);
        strcpy(acc->name, (const char*)sqlite3_column_text(stmt, 4));
        strcpy(acc->phone, (const char*)sqlite3_column_text(stmt, 5));
        acc->rating = sqlite3_column_double(stmt, 6);
        acc->total_trips = sqlite3_column_int(stmt, 7);
        acc->total_earnings = sqlite3_column_double(stmt, 8);
        found = 1;
    }

    sqlite3_finalize(stmt);
    return found;
}

int db_update_account(int account_id, const char* name, const char* phone) {
    const char* sql = "UPDATE accounts SET name = ?, phone = ? WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, phone, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, account_id);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? 1 : 0;
}

int db_insert_rating(int order_id, int driver_id, int passenger_id,
                     int value, const char* comment, const char* date) {
    const char* sql = "INSERT INTO ratings (order_id, driver_id, passenger_id, value, comment, date) "
                      "VALUES (?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, order_id);
    sqlite3_bind_int(stmt, 2, driver_id);
    sqlite3_bind_int(stmt, 3, passenger_id);
    sqlite3_bind_int(stmt, 4, value);
    sqlite3_bind_text(stmt, 5, comment, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 6, date, -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? 1 : 0;
}

int db_update_driver_rating(int driver_id) {
    const char* sql_avg = "SELECT AVG(value) FROM ratings WHERE driver_id = ?;";
    sqlite3_stmt* stmt;
    double avg_rating = 0.0;

    if (sqlite3_prepare_v2(db, sql_avg, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, driver_id);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            avg_rating = sqlite3_column_double(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    
    const char* sql_update = "UPDATE accounts SET rating = ? WHERE id = ?;";
    if (sqlite3_prepare_v2(db, sql_update, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_double(stmt, 1, avg_rating);
        sqlite3_bind_int(stmt, 2, driver_id);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        return 1;
    }

    return 0;
}

int db_insert_favorite(int passenger_id, const char* name, const char* address) {
    const char* sql = "INSERT INTO favorite_addresses (passenger_id, name, address) VALUES (?, ?, ?);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, passenger_id);
    sqlite3_bind_text(stmt, 2, name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, address, -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? 1 : 0;
}

int db_select_favorites(FavoriteAddress arr[], int max_count, int passenger_id) {
    const char* sql = "SELECT id, passenger_id, name, address FROM favorite_addresses WHERE passenger_id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, passenger_id);

    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max_count) {
        arr[count].id = sqlite3_column_int(stmt, 0);
        arr[count].passenger_id = sqlite3_column_int(stmt, 1);
        strcpy(arr[count].name, (const char*)sqlite3_column_text(stmt, 2));
        strcpy(arr[count].address, (const char*)sqlite3_column_text(stmt, 3));
        count++;
    }

    sqlite3_finalize(stmt);
    return count;
}

int db_delete_favorite(int fav_id) {
    const char* sql = "DELETE FROM favorite_addresses WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, fav_id);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? 1 : 0;
}

int db_check_promo(const char* code, PromoCode* promo) {
    const char* sql = "SELECT code, discount, valid_until, is_active FROM promo_codes WHERE code = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_text(stmt, 1, code, -1, SQLITE_STATIC);

    int found = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        strcpy(promo->code, (const char*)sqlite3_column_text(stmt, 0));
        promo->discount = sqlite3_column_double(stmt, 1);
        strcpy(promo->valid_until, (const char*)sqlite3_column_text(stmt, 2));
        promo->is_active = sqlite3_column_int(stmt, 3);

        if (promo->is_active == 1) {
            found = 1;
        }
    }

    sqlite3_finalize(stmt);
    return found;
}

double db_select_driver_earnings(int driver_id) {
    const char* sql = "SELECT SUM(price) FROM orders WHERE driver_id = ? AND status = 'completed';";

    sqlite3_stmt* stmt;
    double total = 0.0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, driver_id);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            total = sqlite3_column_double(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    return total;
}

int db_select_free_drivers(DriverInfo arr[], int max_count) {
    const char* sql =
        "SELECT a.id, a.name, a.phone, a.rating "
        "FROM accounts a "
        "WHERE a.role = 1 "
        "AND a.id NOT IN ("
        "  SELECT driver_id FROM orders WHERE status = 'assigned' OR status = 'in_progress'"
        ");";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max_count) {
        arr[count].id = sqlite3_column_int(stmt, 0);
        strcpy(arr[count].name, (const char*)sqlite3_column_text(stmt, 1));
        strcpy(arr[count].phone, (const char*)sqlite3_column_text(stmt, 2));
        arr[count].rating = sqlite3_column_double(stmt, 3);
        arr[count].is_free = true;
        count++;
    }

    sqlite3_finalize(stmt);
    return count;
}

int db_delete_account(int account_id) {
    const char* sql = "DELETE FROM accounts WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK) return 0;

    sqlite3_bind_int(stmt, 1, account_id);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? 1 : 0;
}

int db_add_driver(const char* login, const char* password,
                  const char* name, const char* phone) {
    return db_register(login, password, ROLE_DRIVER, name, phone);
}

double db_select_total_revenue() {
    const char* sql = "SELECT SUM(price) FROM orders WHERE status = 'completed';";

    sqlite3_stmt* stmt;
    double total = 0.0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            total = sqlite3_column_double(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    return total;
}

int db_select_total_orders() {
    const char* sql = "SELECT COUNT(*) FROM orders;";

    sqlite3_stmt* stmt;
    int count = 0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            count = sqlite3_column_int(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    return count;
}

int db_select_active_drivers_count() {
    const char* sql = "SELECT COUNT(*) FROM accounts WHERE role = 1;";

    sqlite3_stmt* stmt;
    int count = 0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            count = sqlite3_column_int(stmt, 0);
        }
        sqlite3_finalize(stmt);
    }

    return count;
}

void db_close() {
    if (db != NULL) {
        sqlite3_close(db);
        db = NULL;
    }
}
