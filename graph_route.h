#ifndef GRAPH_ROUTE_H
#define GRAPH_ROUTE_H

#define MAX_NODES 50
#define INF 2147483647

void init_graph(int n);
void add_edge(int u, int v, int w);
void dijkstra(int src, int dist[], int prev[]);
void print_path(int prev[], int dest);
void show_routes(int start_node);

void set_graph_size(int size);

#endif
