#include <stdio.h>
#include <stdlib.h>
#include "bin_management.h"
#include "graph_route.h"
#include "truck_simulation.h"

int main() {
    int choice;
    int graph_nodes, edges, u, v, w, start_node;
    char location[50];

    Truck truck;

    initialize_hash();

    printf("Enter number of graph nodes (bins): ");
    scanf("%d", &graph_nodes);
    set_graph_size(graph_nodes);
    init_graph(graph_nodes);

    printf("Enter number of edges (roads): ");
    scanf("%d", &edges);

    printf("Enter edges (u v distance):\n");
    for (int i = 0; i < edges; i++) {
        scanf("%d %d %d", &u, &v, &w);
        add_edge(u, v, w);
    }

    printf("Enter dumpage area (bin 0) location: ");
    scanf(" %[^\n]", location);
    add_bin(0, location, 0);

    for (int i = 1; i < graph_nodes; i++) {
        int id;
        printf("Bin %d ID: ", i);
        scanf("%d", &id);
        printf("Bin %d Location: ", i);
        scanf(" %[^\n]", location);
        add_bin(id, location, i);
    }

    printf("Enter truck start node (graph index): ");
    scanf("%d", &start_node);

    truck_init(&truck, start_node);

    while (1) {
        printf("\n--- Menu ---\n");
        printf("1. Update Bin Fill Level\n");
        printf("2. View Next Pickup Request\n");
        printf("3. Collect Next Bin\n");
        printf("4. Show Optimized Routes\n");
        printf("5. Show Truck Status\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                update_fill_level();
                break;
            case 2:
                view_next_pickup();
                break;
            case 3: {
                int bin_id = -1;
                // Prefer priority queue bins
                if (!pq_is_empty(&overflow_pq)) {
                    pq_extract_max(&overflow_pq, &bin_id);
                } else if (front != NULL) {
                    bin_id = front->bin_id;
                    collect_next_bin();
                }
                if (bin_id != -1) {
                    // Move truck to bin's graph node and collect
                    Bin* b = find_bin(bin_id);
                    if (b) {
                        truck_move_to(&truck, b->graph_index);
                        truck_collect_bin(&truck, bin_id);
                    }
                } else {
                    printf("No bins to collect.\n");
                }
                break;
            }
            case 4: {
                int dist[MAX_NODES], prev[MAX_NODES];
                dijkstra(truck.current_location, dist, prev);

                printf("\nOptimized routes from node %d:\n", start_node);

                QueueNode* temp = front;
                int is_priority_empty = pq_is_empty(&overflow_pq);
                if (!is_priority_empty) {
                    printf("Priority Bins (Overflow):\n");
                    for (int i = 0; i < overflow_pq.size; i++) {
                        int bid = overflow_pq.heap[i].bin_id;
                        Bin* b = find_bin(bid);
                        if (b) {
                            printf("To Bin ID %d (Graph node %d) - Priority: %d, Distance: %d, Path: ",
                                   b->id, b->graph_index, overflow_pq.heap[i].priority, dist[b->graph_index]);
                            print_path(prev, b->graph_index);
                            printf("\n");
                        }
                    }
                } else if (!temp) {
                    printf("No pending pickup requests.\n");
                }

                while (temp) {
                    Bin* b = find_bin(temp->bin_id);
                    if (b) {
                        printf("To Bin ID %d (Graph node %d) - Distance: %d, Path: ",
                               b->id, b->graph_index, dist[b->graph_index]);
                        print_path(prev, b->graph_index);
                        printf("\n");
                    }
                    temp = temp->next;
                }
                break;
            }
            case 5:
                truck_show_status(&truck);
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
                break;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
