#include <stdio.h>
#include "includes/hashmap.h"


int main()
{
    Station user =
    {
        .min = 10,
        .max = 20,
        .sum = 20,
        .count = 1,
    }; 

    HashMap map;
    hashmap_init(&map);
    hashmap_set(&map,"Tyler", user);
    hashmap_print(&map);
    Station *item = hashmap_get(&map, "Tyler");

    if (item != NULL) {
    printf("Max: %d\n", item->max);
    }
    else {
        printf("Key not found!\n");
    }

    return 0;
}