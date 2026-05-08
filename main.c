#include <stdio.h>
#include "data_structures.h"
#include "hash_table.h"
#include "graph.h"

int main() {
    Package h_table[TABLE_SIZE];
    Graph logistik_graf;

    init_hash_table(h_table);
    init_graph(&logistik_graf);

    // 2. Graf Verilerini Girme (Şehirler ve Bağlantılar)
    add_city(&logistik_graf, "Istanbul");
    add_city(&logistik_graf, "Ankara");
    add_city(&logistik_graf, "Izmir");
    add_city(&logistik_graf, "Bursa");
    add_city(&logistik_graf, "Antalya");

    add_edge(&logistik_graf, "Istanbul", "Ankara");
    add_edge(&logistik_graf, "Istanbul", "Bursa");
    add_edge(&logistik_graf, "Ankara", "Izmir");
    add_edge(&logistik_graf, "Bursa", "Antalya");

    // 3. Paket Verilerini Girme (Hash Tablosu)
    printf("--- Paket Girisleri ---\n");
    insert_package(h_table, "PKG101", "Istanbul", 5.2);
    insert_package(h_table, "PKG202", "Ankara", 1.5);
    insert_package(h_table, "PKG303", "Izmir", 3.0);
    insert_package(h_table, "PKG404", "Bursa", 0.7);
    insert_package(h_table, "PKG505", "Antalya", 12.0);

    // 4. BELLEK IZLEME RAPORU (Ödevdeki Tablo Şartı)
    printf("\n--- Bellek Izleme Raporu (RAM Durumu) ---\n");
    printf("%-15s %-20s %-15s\n", "Paket ID", "Bellek Adresi", "Hash Index");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (h_table[i].is_occupied) {
            // (void*)&h_table[i] ile paket nesnesinin RAM'deki fiziksel adresini yazdırıyoruz
            printf("%-15s 0x%p     %-15d\n", h_table[i].id, (void*)&h_table[i], i);
        }
    }

    // 5. BFS Gezinmesi Çalıştırma
    printf("\n--- Lojistik Ag Analizi ---\n");
    BFS(&logistik_graf, "Istanbul");

    return 0;
}