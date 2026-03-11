#ifndef STL_BASE_H
#define STL_BASE_H




#include <stdio.h>
#include <stdlib.h>




#ifdef __cplusplus
#define STL_BEGIN_C_DECLS extern "C" {
#define STL_END_C_DECLS   }

#else
#define STL_BEGIN_C_DECLS
#define STL_END_C_DECLS

#endif




//断言宏//
#ifndef CSTL_NDEBUG

#define CSTL_ASSERT(condition, message) \
do { \
    if (!(condition)) { \
    fprintf(stderr, "\n\033[1;31m[CSTL-%s Runtime Error]\033[0m\n", CSTL_TYPE); \
    fprintf(stderr, "Condition: %s\n", #condition); \
    fprintf(stderr, "Message:   %s\n", message); \
    fprintf(stderr, "Location:  %s (%s:%d)\n", __func__, __FILE__, __LINE__); \
    abort(); \
} \
} while(0)

#else
#define VECTOR_ASSERT(condition, message) \
((void)0)

#endif




static void swap(void* a, void* b, size_t size){
    char tmp, *p=(char*)a, *q=(char*)b;
    for(size_t i=0; i<size; i++){
        tmp=p[i]; p[i]=q[i]; q[i]=tmp;
    }
}




#endif