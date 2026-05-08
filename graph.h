#ifndef GRAPH_H
#define GRAPH_H
#include "data_structures.h"

#define MAX_CITIES 20

typedef struct {
    City cities[MAX_CITIES]; // Şehirleri tutan dizi
    int city_count;          // Eklenen şehir sayısı
} Graph;

void init_graph(Graph* g);
void add_city(Graph* g, char* name);
void add_edge(Graph* g, char* src, char* dest);
void BFS(Graph* g, char* start_city_name);

#endif