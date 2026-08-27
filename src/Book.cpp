#include "../include/Book.h"

Book::Book(){
    orders.resize(POOL_SIZE);

    for(int i=1; i<POOL_SIZE; ++i){
        orders[i-1].next = &orders[i];
    }

    free_list_head = &orders[0];
}