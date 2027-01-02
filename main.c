#include <stdio.h>
#include "includes/hashmap.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>




int main()
{
    // SET CLOCK
    clock_t start = clock();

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
        fclose(file);
        return 1;
    }

    char buffer[256];
    // int line_count = 0;

    

    while (fgets(buffer, sizeof(buffer), file) != NULL) // line_count < 100 &&   ----- for specific count
    {
        // After the ;
        char *seperator = strchr(buffer, ';');

        if (seperator == NULL)
        continue;
        // Replace whats after the ; with terminator character to access everything before ;
        *seperator = '\0';
        
        char *city = buffer;
        int temperature = (int)(strtod(seperator + 1, NULL) * 10);

        

        // Grab the station
        Station *station = hashmap_get(&map, city);

        if (station == NULL)
        {
            Station station_data = {
                .min = temperature,
                .max = temperature,
                .sum = temperature,
                .count = 1,
            };

            hashmap_set(&map,city, station_data);
        }
        else
        {
            if (temperature < station->min)
                station->min = temperature;

            if (temperature > station->max)
                station->max = temperature;

            station->sum += temperature;
            station->count++;
        }

        
        // line_count++;
    }

    // LOAD HASMAP VALUES INTO NEW TEXT FILE
    for (int i = 0; i < SIZE; i++)
    {
        Node *current = map.buckets[i];

        while (current != NULL)
        {
            Station station = current->value;

            double min = station.min / 10.0;
            double max = station.max / 10.0;
            double avg = (double)station.sum / station.count / 10.0;

            fprintf(output, "%s=%.1f/%.1f/%.1f\n", current->key,min,avg,max);

            current = current->next;
        }
    }

    
    // CLOSE READ FILE
    fclose(file);
    // CLOSE OUTPUT FILE
    fclose(output);

    // FREE HASHMAP
    hashmap_free(&map);

    // TIME TAKEN
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Execution time: %.3f seconds\n", time_taken);

    return 0;
}