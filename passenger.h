

#ifndef PASSENGER_H
#define PASSENGER_H

#include "structures.h"

void passenger_menu(Account acc);

void passenger_create_order(Account acc);

void passenger_repeat_order(Account acc);

void passenger_favorites(Account acc);

void passenger_add_favorite(Account acc);

void passenger_remove_favorite(Account acc);

void passenger_quick_favorite(Account acc);

void passenger_trip_history(Account acc);

void passenger_rate_driver(Account acc);

void passenger_apply_promo(Account acc);

void passenger_payment_history(Account acc);

void passenger_send_complaint(Account acc);

void passenger_edit_profile(Account acc);

void passenger_calc_price();

void passenger_wait_for_driver(Account acc, int orderId,
                                const char* from, const char* to,
                                double price, double distance);

void passenger_check_order_status(Account acc);

#endif 
