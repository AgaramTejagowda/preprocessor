#include <stdio.h>
#include <string.h>

#define abc 3456
#define pf printf
#define coding 65

int main()
{
    // delete single line comment

    int k = abc;

    /* remove multi line comment
       another comment
    */

    pf("%d %d\n", k, coding);

    return 0;
}
