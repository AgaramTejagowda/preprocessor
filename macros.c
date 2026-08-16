#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "macros.h"

#define MAX_MACROS 100
#define MAX_NAME   100
#define MAX_VALUE  500

typedef struct
{
    char name[MAX_NAME];
    char value[MAX_VALUE];
} Macro;

static Macro macros[MAX_MACROS];
static int macro_count = 0;

static int is_word_char(char ch)
{
    return isalnum((unsigned char)ch) || ch == '_';
}

static void add_macro(char *name, char *value)
{
    if (macro_count >= MAX_MACROS)
        return;

    strcpy(macros[macro_count].name, name);
    strcpy(macros[macro_count].value, value);

    macro_count++;
}

static void read_macros(const char *input_file)
{
    FILE *fp;
    char line[1024];

    fp = fopen(input_file, "r");

    if (fp == NULL)
        return;

    while (fgets(line, sizeof(line), fp))
    {
        char name[MAX_NAME];
        char value[MAX_VALUE];

        if (sscanf(line, "#define %99s %499[^\n]", name, value) == 2)
        {
            add_macro(name, value);
        }
    }

    fclose(fp);
}

static void replace_macros(char *line)
{
    char result[2048];
    char word[MAX_NAME];

    int i = 0;
    int j = 0;

    while (line[i] != '\0')
    {
        if (is_word_char(line[i]))
        {
            int k = 0;

            while (is_word_char(line[i]) && k < MAX_NAME - 1)
            {
                word[k++] = line[i++];
            }

            word[k] = '\0';

            int found = 0;

            for (int m = 0; m < macro_count; m++)
            {
                if (strcmp(word, macros[m].name) == 0)
                {
                    int len = strlen(macros[m].value);

                    if (j + len < (int)sizeof(result))
                    {
                        strcpy(&result[j], macros[m].value);
                        j += len;
                    }

                    found = 1;
                    break;
                }
            }

            if (!found)
            {
                int len = strlen(word);

                if (j + len < (int)sizeof(result))
                {
                    strcpy(&result[j], word);
                    j += len;
                }
            }
        }
        else
        {
            result[j++] = line[i++];
        }

        if (j >= (int)sizeof(result) - 1)
            break;
    }

    result[j] = '\0';

    strcpy(line, result);
}

void macro_substitution(const char *input_file, const char *output_file)
{
    FILE *src, *dest;
    char line[2048];

    macro_count = 0;

    read_macros(input_file);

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
        /* Remove #define lines */
        if (strncmp(line, "#define", 7) == 0)
            continue;

        replace_macros(line);

        fputs(line, dest);
    }

    fclose(src);
    fclose(dest);
}
