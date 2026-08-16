#include <stdio.h>
#include <stdlib.h>

#include "preprocessor.h"
#include "comments.h"
#include "headers.h"
#include "macros.h"

int process_file(const char *input_file, const char *output_file)
{
    printf("=====================================\n");
    printf("      MINI C PREPROCESSOR\n");
    printf("=====================================\n");

    printf("\n[Task 1] Removing comments...\n");

    remove_comments(input_file, "temp_comments.c");

    printf("[Task 1] Completed.\n");

    printf("\n[Task 2] Processing header files...\n");

    process_headers("temp_comments.c", "temp_headers.c");

    printf("[Task 2] Completed.\n");

    printf("\n[Task 3] Macro substitution...\n");

    macro_substitution("temp_headers.c", output_file);

    printf("[Task 3] Completed.\n");

    remove("temp_comments.c");
    remove("temp_headers.c");

    printf("\nOutput generated successfully: %s\n", output_file);

    return 0;
}
