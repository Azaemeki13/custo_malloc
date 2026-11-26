#include "ft_malloc.h"
#include "./libft/libft.h"
#include <stdio.h>
#include <string.h>

// mmap maps memory in the virtual adress space of the calling process ?
// need to check rlimit further more 

/* Quelle est la différence entre mapper une région mémoire et allouer de la mémoire ?
Quel est exactement le rôle de l'adresse retournée par mmap ?
Quel rapport existe-t-il entre cette adresse et la taille demandée ?
Et qu'est-ce qui peut provoquer une segfault lorsqu'on accède à de la mémoire virtuelle ?*/

struct memory phonebook;

void *fetch_tiny() {
    void *starter;
    starter = mmap(NULL, TINY , PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    if (starter == MAP_FAILED) {
        perror("mmap");
        return NULL;
    }
    printf("starting adress: %p\n", starter);
    return starter;
}
enum warning verify_tiny(d_block *tiny) { // need to do verify small with different max size and block stride
    enum warning level;
    size_t max_size = TINY;
    size_t current_size = 0;
    if (!tiny)
        return (level = NOEXIST);
    d_block *nav = tiny;
    while (nav) {
        if (!nav->free)
            current_size += 48; // my block stride, obtained by doing n+1 - n on memory adresses. (let's see if its OK or not later)
        nav = nav->next_block;
    }
    if (current_size >= TINY)
        return (level = FULL);
    return (level = OK);
}

d_block *find_last_block(d_block *block) {
    d_block *nav = block;
    while (nav->next_block) {
        nav = nav->next_block;
    }
    return nav;
}
void *ft_malloc(size_t size)
{
    if (size <= 16) {
        d_block *result;
            enum warning level = verify_tiny(phonebook.tiny);
            if (level == NOEXIST) {
                phonebook.tiny = fetch_tiny(); // need error control here
                d_block *nav = phonebook.tiny;
                d_block new_block = {16, false, NULL};
                while (((uptr) nav % alignof(d_block)) != 0)
                    nav = (d_block*)(((char*)nav) + 1);
                *nav = new_block;
                nav ++; 
                while(((uptr) nav % alignof(max_align_t)) != 0)
                    nav = (d_block *)((char *)nav + 1);
                result = nav;
                nav = (d_block *)((char *) nav + 16);
                phonebook.tiny->next_block = nav;
                printf("Next block: %p\n", nav);
            }
            else if (level == OK) {
                d_block *nav = find_last_block(phonebook.tiny);
                d_block *begin = nav;
                d_block new_block = {16, false, NULL, NULL};
                while(((uptr) nav % alignof(d_block)) != 0)
                    nav = (d_block*)(((char*)nav) + 1);
                *nav = new_block;
                nav++;
                while(((uptr)nav % alignof(max_align_t)) != 0)
                    nav = (d_block *)((char *)nav + 1);
                result = nav;
                nav = (d_block *)((char *) nav + 16);
                begin->next_block = nav;
            }
            else if (level == FULL) {
                write (2, "ft_malloc: Zone is exhausted !\n", 32);
                return NULL;
            }
            return result;
    }
    /*else if (size > 16 && size <= 32) {
        enum warning level = verify
    }*/
}
//void free(void *ptr);
//void *realloc(void *ptr, size_t size);

int main (int argc, char **argv)
{
    char *var1 = ft_malloc(16);
    char *var2 = ft_malloc(16);
    char *var3 = ft_malloc(16);
    printf("Var 1 is: %p\n \
        Var 2 is: %p\n \
        Var 3 is: %p\n", var1, var2, var3);
}