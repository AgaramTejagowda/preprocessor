#include <stdio.h>
#include <string.h>
#include "headers.h"

static void copy_file(FILE *out, const char *filename)
{
    FILE *fp;
    int ch;

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        return;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        fputc(ch, out);
    }

    fclose(fp);
}

void process_headers(const char *input_file, const char *output_file)
{
    FILE *src, *dest;
    char line[1024];

    src = fopen(input_file, "r");

    if (src == NULL)
    {
        perror("Input file");
        return;
    }

    dest = fopen(output_file, "w");

    if (dest == NULL)
    {
        perror("Output file");
        fclose(src);
        return;
    }

    while (fgets(line, sizeof(line), src))
    {
        char filename[256];

        /* #include "file.h" */
        if (sscanf(line, "#include \"%255[^\"]\"", filename) == 1)
        {
            copy_file(dest, filename);
        }

        /* #include <stdio.h> */
        else if (strncmp(line, "#include <", 10) == 0)
        {
            /*
             * System headers are not expanded.
             * They are simply removed from the output.
             */
            continue;
        }
        else
        {
            fputs(line, dest);
        }
    }

    fclose(src);
    fclose(dest);
}
