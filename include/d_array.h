
#ifndef D_ARR
#define D_ARR
#include<stdlib.h>


#ifndef type_checker_ptr 
#define type_of(ptr) typeof(*ptr)
#endif 
/* get_size_ptr(ptr) points to the current size; get_cap_ptr(ptr) points to capacity. */
#define get_cap_ptr(ptr)({\
size_t* cap_header=(size_t *)ptr-2; \
cap_header; \
})
#define get_size_ptr(ptr)({\
size_t* size_header=(size_t *)ptr-1; \
size_header; \
})
#define get_cap_ptr_val(ptr)({\
size_t* cap_header=(size_t *)ptr-2; \
*cap_header; \
})
#define get_size_ptr_val(ptr)({\
size_t* size_header=(size_t *)ptr-1; \
*size_header; \
})


#define vec_push_back(ptr,val) do{\
    if(get_size_ptr_val(ptr)==get_cap_ptr_val(ptr)){\
        size_t* header=(size_t*)ptr-2; \
        size_t new_cap=get_cap_ptr_val(ptr)*2; \
        size_t* new_header=(size_t*)realloc(header,2*sizeof(size_t)+sizeof(typeof(*ptr))*new_cap); \
        if(new_header==NULL){abort();} \
        header=new_header; \
        header[0]=new_cap; \
        ptr=(typeof(ptr))((size_t *)header+2);\
    }\
    ptr[get_size_ptr_val(ptr)]=val; \
    (*(get_size_ptr(ptr)))++;\
}while(0); 

#define vec_pop_back(ptr)\
do{\
    (*get_size_ptr(ptr))--; \
    if(get_size_ptr_val(ptr)==0){\
        ptr=ptr-2;\
        free(ptr); \
    }\
}while(0); 
 
 
#define front(ptr) ptr[0]

#define back(ptr) ptr[get_size_ptr_val(ptr)-1]


#define vec_init(type,capacity)({\
    size_t cap=capacity;\
    if (cap<0){cap=50;}\
    size_t total_size=2*sizeof(size_t)+cap*sizeof(type);\
    size_t* init=(size_t *)(malloc(total_size));\
    type* returner_ptr=(type*)(init+2); \
    *get_cap_ptr(returner_ptr)=cap; \
    *get_size_ptr(returner_ptr)=0; \
    returner_ptr; \
})
#endif 
