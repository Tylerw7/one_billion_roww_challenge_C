#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdint.h>

#define SIZE 16381 // address space should be a prime number

typedef struct Station
{
    int min;
    int max;
    int64_t sum;
    int64_t count;
} Station;


typedef struct Node
{
    char *key;
    Station value;
    struct Node *next;
} Node;


typedef struct 
{
    Node *buckets[SIZE];
} HashMap;

void hashmap_init(HashMap *map);

void hashmap_set(HashMap *map,const char *key, Station value);

Station *hashmap_get(HashMap *map, const char *key);

void hashmap_remove(HashMap *map, const char *key);

void hashmap_free(HashMap *map);

void hashmap_print(HashMap *map);







#endif 