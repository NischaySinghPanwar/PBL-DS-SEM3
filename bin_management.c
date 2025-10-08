#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bin_management.h"

// Hash Map for bins
static Bin* hash_table[HASH_SIZE];
QueueNode *front = NULL, *rear = NULL;

// Priority Queue for overflow bins
PriorityQueue overflow_pq;

static void swap(PQNode *a, PQNode *b) {
    PQNode temp = *a;
    *a = *b;
    *b = temp;
}

void pq_init(PriorityQueue *pq) {
    pq->size = 0;
}

int pq_parent(int i) { return (i - 1) / 2; }
int pq_left(int i) { return 2 * i + 1; }
int pq_right(int i) { return 2 * i + 2; }

void pq_heapify_down(PriorityQueue *pq, int i) {
    int largest = i;
    int left = pq_left(i);
    int right = pq_right(i);

    if (left < pq->size && pq->heap[left].priority > pq->heap[largest].priority)
        largest = left;
    if (right < pq->size && pq->heap[right].priority > pq->heap[largest].priority)
        largest = right;

    if (largest != i) {
        swap(&pq->heap[i], &pq->heap[largest]);
        pq_heapify_down(pq, largest);
    }
}

void pq_heapify_up(PriorityQueue *pq, int i) {
    while (i != 0 && pq->heap[pq_parent(i)].priority < pq->heap[i].priority) {
        swap(&pq->heap[i], &pq->heap[pq_parent(i)]);
        i = pq_parent(i);
    }
}

int pq_insert(PriorityQueue *pq, int bin_id, int priority) {
    if (pq->size == MAX_BINS) {
        printf("Priority queue is full\n");
        return -1;
    }
    pq->heap[pq->size].bin_id = bin_id;
    pq->heap[pq->size].priority = priority;
    pq_heapify_up(pq, pq->size);
    pq->size++;
    return 0;
}

int pq_extract_max(PriorityQueue *pq, int *bin_id) {
    if (pq->size <= 0) {
        return -1;
    }
    *bin_id = pq->heap[0].bin_id;
    pq->heap[0] = pq->heap[pq->size - 1];
    pq->size--;
    pq_heapify_down(pq, 0);
    return 0;
}

int pq_is_empty(PriorityQueue *pq) {
    return pq->size == 0;
}

// Hash and queue functions remain the same as before
int hash(int bin_id) {
    return bin_id % HASH_SIZE;
}

void initialize_hash() {
    for (int i = 0; i < HASH_SIZE; i++) hash_table[i] = NULL;
    pq_init(&overflow_pq);
}

void add_bin(int id, const char* location, int graph_index) {
    Bin* new_bin = (Bin*) malloc(sizeof(Bin));
    new_bin->id = id;
    strcpy(new_bin->location, location);
    new_bin->fill_level = 0;
    new_bin->graph_index = graph_index;
    int h = hash(id);
    new_bin->next = hash_table[h];
    hash_table[h] = new_bin;
    printf("Bin %d ('%s') added at graph index %d\n", id, location, graph_index);
}

Bin* find_bin(int id) {
    int h = hash(id);
    Bin* temp = hash_table[h];
    while (temp) {
        if (temp->id == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

int is_in_queue(int bin_id) {
    QueueNode* temp = front;
    while (temp) {
        if (temp->bin_id == bin_id)
            return 1;
        temp = temp->next;
    }
    return 0;
}

void request_pickup(int bin_id) {
    if (!find_bin(bin_id)) {
        printf("Bin ID %d not found.\n", bin_id);
        return;
    }
    if (is_in_queue(bin_id)) {
        printf("Pickup already requested for Bin %d.\n", bin_id);
        return;
    }
    QueueNode* new_node = (QueueNode*) malloc(sizeof(QueueNode));
    new_node->bin_id = bin_id;
    new_node->next = NULL;
    if (!rear) {
        front = rear = new_node;
    } else {
        rear->next = new_node;
        rear = new_node;
    }
    printf("Pickup requested for Bin %d.\n", bin_id);
}

void update_fill_level() {
    int id, level;
    printf("Enter Bin ID to update fill level: ");
    scanf("%d", &id);
    Bin* b = find_bin(id);
    if (!b) {
        printf("Bin not found.\n");
        return;
    }
    printf("Enter new fill level (0-100): ");
    scanf("%d", &level);
    if (level < 0 || level > 100) {
        printf("Invalid fill level.\n");
        return;
    }
    b->fill_level = level;
    printf("Updated Bin %d fill level to %d%%\n", id, level);

    if (level == 100) {
        // Insert into priority queue for overflow bins
        if(pq_insert(&overflow_pq, id, level) == 0) {
            printf("Bin %d added to overflow priority queue.\n", id);
        }
    } else if (level >= FILL_THRESHOLD) {
        request_pickup(id);
    }
}

void collect_next_bin() {
    int bin_id;
    // Priority queue bins handled first
    if (!pq_is_empty(&overflow_pq)) {
        pq_extract_max(&overflow_pq, &bin_id);
        Bin* b = find_bin(bin_id);
        if (b) b->fill_level = 0;
        printf("Collected priority bin %d and reset fill level.\n", bin_id);
        return;
    }
    // Otherwise normal queue
    if (!front) {
        printf("No pickups in queue.\n");
        return;
    }
    QueueNode* temp = front;
    front = front->next;
    if (!front) rear = NULL;

    Bin* b = find_bin(temp->bin_id);
    if (b) b->fill_level = 0;

    printf("Collected Bin ID %d and reset fill level.\n", temp->bin_id);
    free(temp);
}

void view_next_pickup() {
    int bin_id;
    // Priority bin next
    if (!pq_is_empty(&overflow_pq)) {
        bin_id = overflow_pq.heap[0].bin_id;
        Bin* b = find_bin(bin_id);
        if (b)
            printf("Next priority bin to collect: ID %d, Location '%s', Fill Level %d%%\n", b->id, b->location, b->fill_level);
        return;
    }
    // Otherwise normal next
    if (!front) {
        printf("No pending pickups.\n");
        return;
    }
    Bin* b = find_bin(front->bin_id);
    if (b)
        printf("Next bin to collect: ID %d, Location '%s', Fill Level %d%%\n", b->id, b->location, b->fill_level);
    else
        printf("Next pickup bin not found.\n");
}
