#include <stdio.h>
#include <string.h>
#include "truck_simulation.h"
#include "bin_management.h" // For bin access and modification

void truck_init(Truck* truck, int start_node) {
    truck->current_location = start_node;
    truck->collected_count = 0;
    strcpy(truck->status, "Idle");
}

void truck_move_to(Truck* truck, int node) {
    printf("Truck moving from node %d to node %d\n", truck->current_location, node);
    truck->current_location = node;
    strcpy(truck->status, "En Route");
}

void truck_collect_bin(Truck* truck, int bin_id) {
    Bin* b = find_bin(bin_id);
    if (b) {
        b->fill_level = 0; // Empty bin after collection
        truck->collected_bins[truck->collected_count++] = bin_id;
        printf("Truck collected bin %d and emptied it.\n", bin_id);
    } else {
        printf("Bin %d not found for collection.\n", bin_id);
    }
}

void truck_show_status(Truck* truck) {
    printf("Truck status: %s\n", truck->status);
    printf("Current location: %d\n", truck->current_location);
    printf("Bins collected in this trip: ");
    for (int i = 0; i < truck->collected_count; i++) {
        printf("%d ", truck->collected_bins[i]);
    }
    printf("\n");
}
