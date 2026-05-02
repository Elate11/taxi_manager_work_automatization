

#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "structures.h"

 
 

void dispatcher_menu(Account acc);

void dispatcher_view_orders();

void dispatcher_add_order();

void dispatcher_edit_order();

void dispatcher_delete_order();

void dispatcher_assign_driver();

void dispatcher_auto_search();

void dispatcher_manual_select();

void dispatcher_hybrid_select();

void dispatcher_statistics();

void dispatcher_manage_drivers();

void dispatcher_calc_salary();

void dispatcher_view_queue();

void dispatcher_edit_profile(Account acc);

void dispatcher_sort_orders();

void dispatcher_search_orders();

void dispatcher_check_notifications(Account acc);

#endif 
