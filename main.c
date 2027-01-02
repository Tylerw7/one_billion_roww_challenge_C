#include <stdio.h>
#include "includes/hashmap.h"
#include <string.h>
#include <stdlib.h>


int main()
{
    // HASH MAP
    HashMap map;
    hashmap_init(&map);


    FILE *file = fopen("scripts/1brc/data/measurements.txt", "r");
    FILE *output = fopen("test_output.txt", "w");

    if (file == NULL)
    {
        perror("There was an error with the file");
        return 1;
    }

    if (output == NULL)
    {
        perror("There was a problem openning test_output.txt");
        fclose(output);
        return 1;
    }

    char buffer[256];
    int line_count = 0;

    // int min;
    // int max;
    // int64_t sum;
    // int64_t count;

    while (line_count < 100 && fgets(buffer, sizeof(buffer), file) != NULL)
    {
        // After the ;
        char *seperator = strchr(buffer, ';');

        if (seperator == NULL)
        continue;
        // Replace whats after the ; with terminator character to access everything before ;
        *seperator = '\0';
        
        char *city = buffer;
        int temperature = (int)(*seperator * 10);

        // Values for Station struc
        int min = temperature;
        int max = temperature;
        int64_t sum = temperature;
        int64_t count = 0;

        // Grab the station
        Station *station = hashmap_get(&map, city);

        // SET MIN
        if (station != NULL && station->min > temperature)
        {
            min = temperature;
        }
        else
        {
            min = station->min;
        }

        // SET MAX
        if (station != NULL && station->max < temperature)
        {
            max = temperature;
        }
        else
        {
            max = station->max;
        }

        // SET SUM
        if (station == NULL)
        {
            sum = temperature;
            count = 1;
        }
        else
        {
            sum = station->sum += temperature;
            count = station->count++;
        }

        // STATION DATA
        Station station_data = {
            .min = min,
            .max = max,
            .sum = sum,
            .count = count,
        };


        hashmap_set(&map, city, station_data);

        
        line_count++;
    }

    

    fclose(file);

    return 0;
}