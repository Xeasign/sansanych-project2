#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {
        /* TODO: написать обработку команд*/
        if(strcmp(cmd,"INSERT")==0)
        {
            int x;
            scanf("%d",&x);
            avlset_insert(set,x);
        }
        if(strcmp(cmd,"DELETE")==0)
        {
            int x;
            scanf("%d",&x);
            avlset_delete(set,x);
        }
        if(strcmp(cmd,"EXISTS")==0)
        {
            int x;
            scanf("%d",&x);
            if(avlset_exists(set,x))
            puts("true");
            else
            puts("false");
            
        }
        if(strcmp(cmd,"NEXT")==0)
        {
            int32_t r;
            int x;
            scanf("%d",&x);
            if(avlset_next(set,x,&r))
            printf("%d\n",r);
            else
            puts("none");
        }
        if(strcmp(cmd,"PREV")==0)
        {
            int32_t r;
            int x;
            scanf("%d",&x);
            if(avlset_prev(set,x,&r))
            printf("%d\n",r);
            else
            puts("none");
        }
        if(strcmp(cmd,"KTH")==0)
        {
            int32_t r;
            unsigned int x;
            scanf("%u",&x);
            if(avlset_kth(set,x,&r))
            printf("%d\n",r);
            else
            puts("none");
        }
        if(strcmp(cmd,"RANK")==0)
        {
            int x;
            scanf("%d",&x);
            unsigned int a=(avlset_rank(set,x));
            printf("%u\n",a);
        }
        if(strcmp(cmd,"RANGE_COUNT")==0)
        {
            int x;
            int y;
            scanf("%d",&x);
            scanf("%d",&y);
            unsigned int a=(avlset_range_count(set,x,y));
            printf("%u\n",a);
        }
        if(strcmp(cmd,"RANGE_SUM")==0)
        {
            int x;
            int y;
            scanf("%d",&x);
            scanf("%d",&y);
            int64_t a=(avlset_range_sum(set,x,y));
            printf("%ld\n",a);
        }
    }
    avlset_destroy(set);
    return status;
}
