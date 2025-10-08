#include <stdio.h>
#include "graph_route.h"

static int graph[MAX_NODES][MAX_NODES];
static int num_nodes;

void set_graph_size(int size) {
    num_nodes = size;
}

void init_graph(int n) {
    num_nodes = n;
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            graph[i][j] = (i == j) ? 0 : INF;
        }
    }
}

void add_edge(int u, int v, int w) {
    graph[u][v] = w;
    graph[v][u] = w;
}

void dijkstra(int src, int dist[], int prev[]) {
    int visited[MAX_NODES] = {0};

    for(int i=0; i<num_nodes; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[src] = 0;

    for(int count=0; count < num_nodes - 1; count++) {
        int u = -1;
        int min_dist = INF;

        for(int i=0; i<num_nodes; i++) {
            if(!visited[i] && dist[i]<min_dist) {
                u = i;
                min_dist = dist[i];
            }
        }

        if(u == -1) break;
        visited[u] = 1;

        for(int v=0; v<num_nodes; v++) {
            if(!visited[v] && graph[u][v]!=INF && dist[u]!=INF){
                int alt = dist[u] + graph[u][v];
                if(alt < dist[v]) {
                    dist[v] = alt;
                    prev[v] = u;
                }
            }
        }
    }
}

void print_path(int prev[], int dest) {
    if(dest < 0) return;
    if(prev[dest] == -1) {
        printf("%d", dest);
        return;
    }
    print_path(prev, prev[dest]);
    printf(" -> %d", dest);
}
