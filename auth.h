

#ifndef AUTH_H
#define AUTH_H

#include "structures.h"
#include "algorithms.h"

extern HashTable authHashTable;

int login(Account* acc);

int auth_register();

int auth_validate_login(const char* login);

int auth_validate_password(const char* password);

void auth_build_hash_table();

int auth_fast_search(const char* login);

#endif 
