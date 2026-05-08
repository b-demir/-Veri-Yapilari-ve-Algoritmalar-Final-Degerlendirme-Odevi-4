#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

/**
 * Grafı Başlatma
 */
void init_graph(Graph* g) {
    g->city_count = 0;
}

/**
 * Yeni Şehir Ekleme
 */
void add_city(Graph* g, char* name) {
    if (g->city_count < MAX_CITIES) {
        strcpy(g->cities[g->city_count].name, name);
        g->cities[g->city_count].head = NULL; // Şehrin henüz komşusu yok
        g->city_count++;
    }
}

/**
 * Yardımcı Fonksiyon: Şehir isminden dizideki index'e ulaşma
 */
int get_city_index(Graph* g, char* name) {
    for (int i = 0; i < g->city_count; i++) {
        if (strcmp(g->cities[i].name, name) == 0) return i;
    }
    return -1; // Bulunamadı
}

/**
 * Yol (Kenar/Edge) Ekleme
 * Dinamik bellek tahsisi (malloc) ile komşuluk listesine ekleme yapar.
 */
void add_edge(Graph* g, char* src, char* dest) {
    int src_idx = get_city_index(g, src);
    int dest_idx = get_city_index(g, dest);

    if (src_idx != -1 && dest_idx != -1) {
        // Yeni bir komşu düğümü oluştur
        struct AdjNode* newNode = (struct AdjNode*)malloc(sizeof(struct AdjNode));
        newNode->city_index = dest_idx;
        
        // Yeni düğümü listenin başına ekle (Pointer bağlantısı)
        newNode->next = g->cities[src_idx].head;
        g->cities[src_idx].head = newNode;
    }
}

/**
 * BFS (Genişlik Öncelikli Arama) GEZİNMESİ
 * Katman katman şehirlere yayılır.
 */
void BFS(Graph* g, char* start_city_name) {
    int start_idx = get_city_index(g, start_city_name);
    if (start_idx == -1) return;

    int visited[MAX_CITIES] = {0}; // Ziyaret edilen şehirleri takip et
    int queue[MAX_CITIES];        // BFS için gerekli KUYRUK (Queue) yapısı
    int front = 0, rear = 0;

    visited[start_idx] = 1;       // Başlangıç şehrini işaretle
    queue[rear++] = start_idx;    // Kuyruğa ekle

    printf("BFS Gezinmesi (%s merkezli): ", start_city_name);

    while (front < rear) {
        int current_idx = queue[front++]; // Kuyruğun başından şehir al
        printf("%s -> ", g->cities[current_idx].name);

        // Şehrin tüm komşularını gez
        struct AdjNode* temp = g->cities[current_idx].head;
        while (temp) {
            if (!visited[temp->city_index]) {
                visited[temp->city_index] = 1; // Ziyaret edilmediyse işaretle
                queue[rear++] = temp->city_index; // Kuyruğa ekle
            }
            temp = temp->next;
        }
    }
    printf("BITIS\n");
}