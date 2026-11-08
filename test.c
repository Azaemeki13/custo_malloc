#include "ft_malloc.h"
#include "./libft/libft.h"
#include <stdio.h>
#include <string.h>

int main() {
       int *test;
       printf("Test adress is the following %p\n", test);
       printf("If I increment it it becomes %p\n", test);
       test = (char *)test;
       printf ("If i try wonky stuff it becomes %p\n", ++test);
        
}