#ifndef BIN_MANAGEMENT_H
#define BIN_MANAGEMENT_H

#define HASH_SIZE 10
#define FILL_THRESHOLD 80
#define MAX_BINS 50

typedef struct Bin {
    int id;
    char location[50];
    int fill_level;
    struct Bin *next;
    int graph_index;
} Bin;

typedef struct QueueNode {
    int bin_id;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    int bin_id;
    int priority; // For priority queue
} PQNode;

typedef struct {
    PQNode heap[MAX_BINS];
    int size;
} PriorityQueue;

extern QueueNode *front;
extern QueueNode *rear;
extern PriorityQueue overflow_pq;

// Bin management functions
void add_bin(int id, const char* location, int graph_index);
Bin* find_bin(int id);
void update_fill_level();
void request_pickup(int bin_id);
int is_in_queue(int bin_id);
void collect_next_bin();
void view_next_pickup();
void initialize_hash();

// Priority Queue functions
void pq_init(PriorityQueue *pq);
int pq_insert(PriorityQueue *pq, int bin_id, int priority);
int pq_extract_max(PriorityQueue *pq, int *bin_id);
int pq_is_empty(PriorityQueue *pq);

#endif
