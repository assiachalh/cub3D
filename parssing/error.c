#include "../cub3d.h"

void error_exit(char *msg)
{
    printf("Error\n");
    if (msg)
        printf("%s\n", msg);
    exit(1);
}
//comlete