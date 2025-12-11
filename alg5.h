#pragma once

#include <stdio.h>
#include <limits.h>
#include <stdbool.h> 
#include "alg5.h"

#define V 9 

struct Edge {
    int start, end, weight;
} edges[] = {
    {1,7,1},{1,8,3},{1,9,20},
    {2,1,5},{2,3,5},{2,4,6},{2,8,3},
    {3,7,2}, 
    {4,5,2},{4,9,6},
    {5,2,14},{5,6,9},{5,7,6},
    {7,9,1},
    {8,5,4},{8,7,4}
};

int E = sizeof(edges)/sizeof(edges[0]); 

int findMinDistanceVertex(int dist[], bool visited[]) {
    int min_dist = INT_MAX;
    int min_index = -1;

    for (int v = 0; v < V; v++) {
        if (visited[v] == false && dist[v] <= min_dist) {
            min_dist = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Функция, реализующая алгоритм Дейкстры
void dijkstra(int graph[V][V], int start_node) {
    int dist[V];
    bool visited[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
    }

    dist[start_node] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = findMinDistanceVertex(dist, visited);
        if (u == -1 || dist[u] == INT_MAX) {
            break;
        }

        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] != 0 &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printf("Кратчайшие расстояния от вершины %d:\n", start_node+1);
    for (int i = 0; i < V; i++) {
        if (dist[i] == INT_MAX) {
            printf("  До вершины %d: Недоступно\n", i+1);
        } else {
            printf("  До вершины %d: %d\n", i+1, dist[i]);
        }
    }
    int target_node_indexed = 6; 

    printf("\nОтвет: путь от %d до %d равен ", start_node + 1, target_node_indexed + 1);
    if (dist[target_node_indexed] == INT_MAX) {
        printf("Недоступно\n");
    } else {
        printf("%d\n", dist[target_node_indexed]);
    }
}



void run_alg5() {

    int start_node = 1; 

    int graph[V][V];

    for(int i = 0; i < V; i++) {
        for(int j = 0; j < V; j++) {
            graph[i][j] = 0; 
        }
    }

    for(int i = 0; i < E; i++) {
        graph[edges[i].start-1][edges[i].end-1] = edges[i].weight;
        
    }

    dijkstra(graph, start_node);

    return;
}
