#ifndef TRUCK_SIMULATION_H
#define TRUCK_SIMULATION_H

#define MAX_BINS 50

typedef struct {
    int current_location;         // Current graph node index of truck
    int collected_bins[MAX_BINS]; // IDs of bins collected in current route
    int collected_count;          // Number of bins collected
    char status[20];              // e.g., "Idle", "En Route"
} Truck;

void truck_init(Truck* truck, int start_node);
void truck_move_to(Truck* truck, int node);
void truck_collect_bin(Truck* truck, int bin_id);
void truck_show_status(Truck* truck);

#endif
