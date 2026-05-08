#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include "data_structures.h"

// Tablo boyutu (Örnek olarak 10 seçildi)
#define TABLE_SIZE 10

// Fonksiyon prototipleri (Sözleşmeler)
void init_hash_table(Package table[]);
unsigned int hash_function_type_b(char *str);
void insert_package(Package table[], char *id, char *city, float weight);

#endif