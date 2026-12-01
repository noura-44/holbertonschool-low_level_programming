#include <stdio.h>

/**
 * text - prints a message before main
 */
void __attribute__((constructor)) text(void)
{
    printf("You're beat! and yet, you must allow,\n");
    printf("I bore my house upon my back!\n");
}
