#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#define MAX_CITY_NAME 50
#define MAX_PACKAGE_ID 20

/**
 * PAKET YAPISI (Hash Tablosu için)
 * Lojistik sistemindeki her bir kargoyu temsil eder.
 */
typedef struct {
    char id[MAX_PACKAGE_ID];           // Paketin benzersiz kodu (Örn: PKG101)
    char destination_city[MAX_CITY_NAME]; // Paketin gideceği şehir
    float weight;                      // Paketin ağırlığı
    int is_occupied;                   // Açık adresleme için: 1 ise dolu, 0 ise boş
} Package;

/**
 * KOMŞULUK LİSTESİ DÜĞÜMÜ (Graf için)
 * Bir şehrin hangi şehirlere bağlı olduğunu tutan bağlı liste yapısı.
 */
struct AdjNode {
    int city_index;            // Bağlı olunan şehrin dizideki numarası
    struct AdjNode* next;      // Bir sonraki komşu düğümün adresi
};

/**
 * ŞEHİR YAPISI (Graf Düğümü)
 */
typedef struct {
    char name[MAX_CITY_NAME];  // Şehrin ismi
    struct AdjNode* head;      // Komşuluk listesinin (bağlı liste) başlangıcı
} City;

#endif