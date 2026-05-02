

#ifndef DRIVER_H
#define DRIVER_H

#include "structures.h"

void driver_menu(Account acc);

void driver_view_orders(Account acc);

void driver_accept_order(Account acc);

void driver_reject_order(Account acc);

void driver_update_status(Account acc);

void driver_complete_order(Account acc);

void driver_trip_history(Account acc);

void driver_my_rating(Account acc);

void driver_my_earnings(Account acc);

void driver_trip_stats(Account acc);

void driver_edit_profile(Account acc);

void driver_check_notifications(Account acc);

#endif 
