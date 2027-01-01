#include <stdio.h>
#include "includes/hashmap.h"
#include <string.h>
#include <stdlib.h>


int main()
{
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
    int count = 0;

    while (count < 10 && fgets(buffer, sizeof(buffer), file) != NULL)
    {
        char *seperator = strchr(buffer, ';');

        if (seperator == NULL)
        continue;

        *seperator = '\0';
        
        char *city = buffer;
        double temperature = strtod(seperator + 1, NULL);

        fprintf(output,"City: %s , Temp: %.1f\n", city, temperature);

        
        count++;
    }

    fclose(file);

    return 0;
}