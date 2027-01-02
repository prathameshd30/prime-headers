/* This implementation of vector does not preallocate memory to save time, as I intend for this to be a simple-to-understand implementation rather than the 'best' one*/
#ifndef VECTOR_H
#define VECTOR_H

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define DEFINE_VECTOR(NAME, TYPE, DELETE_TYPE)\
typedef struct NAME NAME;\
struct NAME{\
    TYPE* data;\
    uint64_t size;\
    bool (*delete_element)(TYPE);\
};\
NAME* new_##NAME(uint64_t size){ /*Size is set only after allocation of vector->data memory, need someone to clarify if this is advised*/ \
    NAME* new_obj = malloc(sizeof(NAME));\
    if(!new_obj){\
        return NULL;\
    }\
    new_obj->delete_element = DELETE_TYPE;\
    if(size == 0){\
        new_obj->data = NULL;\
        new_obj->size = 0;\
        return new_obj;\
    }\
    new_obj->data = calloc(size,sizeof(TYPE));\
    if(!(new_obj->data)){\
        free(new_obj);\
        return NULL;\
    }\
    new_obj->size = size;\
    return new_obj;\
}\
NAME* construct_from_arr_##NAME(TYPE* const arr, uint64_t size){\
    if(!arr){\
        return NULL;\
    }\
    NAME* new_obj = new_##NAME(size);\
    if(!new_obj){\
        return NULL;\
    }\
    if(size == 0){\
        return new_obj;\
    }\
    for(uint64_t index = 0; index < new_obj->size; ++index){\
        new_obj->data[index] = arr[index];\
    }\
    return new_obj;\
}\
bool is_empty_##NAME(const NAME* const obj){\
    if(!obj){\
        return false;\
    }\
    if(obj->size == 0 || obj->data == NULL){\
        return true;\
    }\
    return false;\
}\
bool at_##NAME(const NAME* const obj, uint64_t index, TYPE* const val){\
    if(!obj || !val || !obj->size || !obj->data){\
        return false;\
    }\
    if(index > obj->size - 1){\
        return false;\
    }\
    *val = obj->data[index];\
    return true;\
}\
bool set_at_##NAME(const NAME* const obj, uint64_t index, TYPE val){\
    if(!obj || !obj->data){\
        return false;\
    }\
    if(obj->size == 0){\
        return false;\
    }\
    if(index > obj->size - 1){\
        return false;\
    }\
    obj->data[index] = val;\
    return true;\
}\
bool set_whole_##NAME(const NAME* const obj, TYPE val){\
    if(!obj || !(obj->data) || (obj->size == 0)){\
        return false;\
    }\
    for(uint64_t index = 0; index < obj->size; ++index){\
        obj->data[index] = val;\
    }\
    return true;\
}\
bool add_at_end_##NAME(NAME* const obj, TYPE val){\
    if(!obj){\
        return false;\
    }\
    TYPE* temp = realloc(obj->data, (obj->size + 1)* sizeof(TYPE));\
    if(!temp){\
        return false;\
    }\
    obj->data = temp;\
    ++obj->size;\
    obj->data[obj->size - 1] = val;\
    return true;\
}\
bool add_at_beginning_##NAME(NAME* const obj, TYPE val){\
    if(!obj){\
        return false;\
    }\
    TYPE* temp = realloc(obj->data, (obj->size + 1) * sizeof(TYPE));\
    if(!temp){\
        return false;\
    }\
    obj->data = temp;\
    ++obj->size;\
    for(uint64_t i = obj->size - 1; i>0; --i){\
        obj->data[i] = obj->data[i-1];\
    }\
    obj->data[0] = val;\
    return true;\
}\
bool remove_from_beginning_##NAME(NAME* const obj, TYPE* const val){\
    if(!obj || !obj->data || !obj->size){\
        return false;\
    }\
    if(val){\
        *val = obj->data[0];\
    }\
    else if(obj->delete_element){\
        obj->delete_element(obj->data[0]);\
    }\
    for(uint64_t i = 1; i<obj->size; ++i){\
        obj->data[i-1] = obj->data[i];\
    }\
    TYPE* temp;\
    if(obj->size == 1){\
        free(obj->data);\
        obj->data = NULL;\
        temp = NULL;\
    }\
    else{\
        temp = realloc(obj->data, (obj->size-1) * sizeof(TYPE));\
    }\
    if(!temp && obj->data){\
        return false;\
    }\
    obj->data = temp;\
    --(obj->size);\
    return true;\
}\
bool remove_from_end_##NAME(NAME* const obj, TYPE* const val){\
    if(!obj || !obj->data || obj->size == 0){\
        return false;\
    }\
    if(val){\
        *val = obj->data[obj->size-1];\
    }\
    else if(obj->delete_element){\
        obj->delete_element(obj->data[obj->size-1]);\
    }\
    if(obj->size-1==0){\
        free(obj->data);\
        obj->data = NULL;\
    }\
    else{\
        TYPE* temp = realloc(obj->data, (obj->size-1)*sizeof(TYPE));\
        if(!temp){\
            return false;\
        }\
        obj->data = temp;\
    }\
    --(obj->size);\
    return true;\
}\
void print_##NAME(const NAME* const obj, void (*print_element)(TYPE)){\
    if(!obj || !print_element || !(obj->data)){\
        return;\
    }\
    for(uint64_t i = 0; i < obj->size; ++i){\
        print_element(obj->data[i]);\
    }\
}\
bool linear_search_##NAME(const NAME* const obj, TYPE ref , uint64_t* const index, bool (*comparator_equals) (TYPE,TYPE)){\
    if(!obj || !obj->data || obj->size == 0 || !(comparator_equals)){\
        return false;\
    }\
    for(uint64_t i = 0; i<obj->size; ++i){\
        if(comparator_equals(obj->data[i], ref)){\
            if(index){\
                *index = i;\
            }\
            return true;\
        }\
    }\
    return false;\
}\
bool delete_##NAME(NAME** const obj){\
    if(!obj || !*obj){\
        return false;\
    }\
    if((*obj)->data){\
        if((*obj)->delete_element){\
            for(uint64_t i = 0; i<(*obj)->size; ++i){\
                (*obj)->delete_element((*obj)->data[i]);\
            }\
        }\
        free((*obj)->data);\
    }\
    free(*(obj));\
    *obj = NULL;\
    return true;\
}\
bool clear_##NAME(NAME* const obj){\
    if(!obj){\
        return false;\
    }\
    if(obj->data && obj->delete_element){\
        for(uint64_t i = 0; i<obj->size; ++i){\
            obj->delete_element(obj->data[i]);\
        }\
    }\
    free(obj->data);\
    obj->data = NULL;\
    obj->size = 0;\
    return true;\
}

#endif