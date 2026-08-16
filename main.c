#include <stdio.h>
#include <string.h>

#include "preprocessor.h"

int main(int argc, char *argv[])
{
    char output_file[256];

    if (argc != 2)
    {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    strcpy(output_file, argv[1]);

    char *dot = strrchr(output_file, '.');

    if (dot != NULL)
        strcpy(dot, ".i");
    else
        strcat(output_file, ".i");

    process_file(argv[1], output_file);

    return 0;
}
