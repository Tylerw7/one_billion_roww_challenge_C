#include <stdio.h>
#include "includes/hashmap.h"
#include <string.h>
#include <stdlib.h>



static uint64_t hash(const char *key)
{
    uint64_t hash = 5381;

    while (*key)
    {
        hash = ((hash << 5) + hash) + (unsigned char)*key;
        key++;
    }

    return hash;
}

void hashmap_init(HashMap *map)
{
    for (int i = 0; i < SIZE; i++)
    {
        map->buckets[i] = NULL;
    }
}

void hashmap_set(HashMap *map,const char *key, Station value)
{
    // Hash key
    uint64_t hashed_key = hash(key) % SIZE;

    // Search for existing Node
    Node *current = map->buckets[hashed_key];

    while(current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            current->value = value;
            return;
        }

        current = current->next;
    }

    // If the Key doesn't exist
    Node *new_node = malloc(sizeof(Node));

    if (new_node == NULL)
    {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    // Allocate memory for the key
    new_node->key = malloc(strlen(key) + 1);


    if (new_node->key == NULL)
    {
        free(new_node);
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    // Assign the key
    strcpy(new_node->key, key);

    // Assign the value
    new_node->value = value;

    // Insert at the beginning of the linked list
    new_node->next = map->buckets[hashed_key];

    map->buckets[hashed_key] = new_node;

}



void hashmap_print(HashMap *map)
{
    for (int i = 0; i < SIZE; i++)
    {
        Node *current = map->buckets[i];

        while (current != NULL)
        {
            printf(
                "%s: min=%d, max=%d, sum=%lld, count=%lld\n",
                current->key,
                current->value.min,
                current->value.max,
                (long long)current->value.sum,
                (long long)current->value.count
            );

            current = current->next;
        }
    }
}

Station *hashmap_get(HashMap *map, const char *key)
{
    uint64_t hashed_key = hash(key) % SIZE;

    Node *current = map->buckets[hashed_key];

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            return &current->value;
        }

        current = current->next;
    }

    return NULL;
}

void hashmap_remove(HashMap *map, const char *key)
{
    uint64_t hashed_key = hash(key) % SIZE;

    Node *current = map->buckets[hashed_key];
    Node *previous = NULL;;

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0) // If two strings equal
        {
            // remove the first node
            if (previous == NULL)
            {
                map->buckets[hashed_key] = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            free(current->key);
            free(current);

            return;
        }

        previous = current;
        current = current->next;
    }
}


void hashmap_free(HashMap *map)
{
    for (int i = 0; i < SIZE; i++)
    {
        Node *current = map->buckets[i];

        while (current != NULL)
        {
            Node *next = current->next;

            free(current->key);
            free(current);

            current = next;
        }

        map->buckets[i] = NULL;
    }
}