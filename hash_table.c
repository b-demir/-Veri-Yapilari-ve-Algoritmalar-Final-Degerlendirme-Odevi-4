#include <stdio.h>
#include <string.h>
#include "hash_table.h"

/**
 * Tabloyu Başlatma
 * Tüm hücrelerin başlangıçta boş (is_occupied = 0) olduğunu işaretler.
 */
void init_hash_table(Package table[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i].is_occupied = 0;
    }
}

/**
 * TIP B HASH FONKSİYONU (Polynomial Rolling Hash)
 * Karakterlerin sadece değerini değil, pozisyonunu da hesaba katar.
 * Formül: (Karakter * 31^i) % TabloBoyutu
 */
unsigned int hash_function_type_b(char *str) {
    unsigned int hash = 0;
    unsigned int p = 31; // Asal çarpan
    for (int i = 0; str[i] != '\0'; i++) {
        // Eski hash değerini p ile çarparak her karakterin konumunu özelleştiririz
        hash = (hash * p) + str[i];
    }
    return hash % TABLE_SIZE; // Sonucu tablo sınırlarına çekiyoruz
}

/**
 * AÇIK ADRESLEME (Linear Probing) ile Paket Ekleme
 * Eğer hesaplanan index doluysa, bir sonraki boş hücreye (index + 1) bakar.
 */
void insert_package(Package table[], char *id, char *city, float weight) {
    unsigned int index = hash_function_type_b(id); // Anahtarın hash'ini hesapla
    unsigned int start_index = index;

    // ÇAKIŞMA (COLLISION) KONTROLÜ: Hücre doluysa dön
    while (table[index].is_occupied) {
        // Çakışma oldu! Bir sonraki hücreye bak (Linear Probing)
        index = (index + 1) % TABLE_SIZE;
        
        // Eğer tüm tabloyu dolaşıp başa döndüysek yer kalmamıştır
        if (index == start_index) {
            printf("HATA: Hash Tablosu dolu, %s eklenemedi!\n", id);
            return;
        }
    }

    // Boş bulunan hücreye verileri kopyala
    strcpy(table[index].id, id);
    strcpy(table[index].destination_city, city);
    table[index].weight = weight;
    table[index].is_occupied = 1; // Hücreyi dolu olarak işaretle
    
    printf("Paket %s, index %d konumuna yerlestirildi.\n", id, index);
}