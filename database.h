

#ifndef DATABASE_H
#define DATABASE_H

#include "structures.h"
#include <sqlite3.h>

extern sqlite3* db;

int db_init();

int db_auth(const char* login, const char* password, Account* acc);

int db_register(const char* login, const char* password, int role,
                const char* name, const char* phone);

int db_insert_order(int passenger_id, const char* from_addr,
                    const char* to_addr, double price, double distance,
                    const char* date, const char* promo_code, double discount);

int db_update_order(int order_id, int driver_id, int status,
                    const char* from_addr, const char* to_addr,
                    double price, double distance);

int updateOrderStatus(int order_id, int status);

int db_select_orders(Order arr[], int max_count);

int db_select_orders_by_passenger(Order arr[], int max_count, int passenger_id);

int db_select_orders_by_driver(Order arr[], int max_count, int driver_id);

int db_select_orders_available_for_driver(Order arr[], int max_count, int driver_id);

int db_select_order_by_id(int order_id, Order* order);

int db_select_all_accounts(Account arr[], int max_count);

int db_select_account(int account_id, Account* acc);

int db_update_account(int account_id, const char* name, const char* phone);

int db_insert_rating(int order_id, int driver_id, int passenger_id,
                     int value, const char* comment, const char* date);

int db_update_driver_rating(int driver_id);

int db_insert_favorite(int passenger_id, const char* name, const char* address);

int db_select_favorites(FavoriteAddress arr[], int max_count, int passenger_id);

int db_delete_favorite(int fav_id);

int db_check_promo(const char* code, PromoCode* promo);

double db_select_driver_earnings(int driver_id);

int db_select_free_drivers(DriverInfo arr[], int max_count);

int db_delete_account(int account_id);

int db_add_driver(const char* login, const char* password,
                  const char* name, const char* phone);

double db_select_total_revenue();

int db_select_total_orders();

int db_select_active_drivers_count();

void db_close();

#endif 
