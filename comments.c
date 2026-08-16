#include <stdio.h>
#include "comments.h"

void remove_comments(const char *input_file, const char *temp_file)
{
    FILE *src, *dest;
    int ch, next;

    src = fopen(input_file, "r");
    if (src == NULL)
    {
        perror("Input file");
        return;
    }

    dest = fopen(temp_file, "w");
    if (dest == NULL)
    {
        perror("Temporary file");
        fclose(src);
        return;
    }

    while ((ch = fgetc(src)) != EOF)
    {
        if (ch == '/')
        {
            next = fgetc(src);

            /* Single line comment */
            if (next == '/')
            {
                while ((ch = fgetc(src)) != EOF && ch != '\n')
                    ;

                if (ch == '\n')
                    fputc('\n', dest);
            }

            /* Multi line comment */
            else if (next == '*')
            {
                while ((ch = fgetc(src)) != EOF)
                {
                    if (ch == '*')
                    {
                        next = fgetc(src);

                        if (next == '/')
                            break;

                        if (next != EOF)
                            ungetc(next, src);
                    }
                }
            }
            else
            {
                fputc('/', dest);

                if (next != EOF)
                    fputc(next, dest);
            }
        }
        else
        {
            fputc(ch, dest);
        }
    }

    fclose(src);
    fclose(dest);
}
