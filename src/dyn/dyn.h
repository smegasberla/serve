//
// Created by smegasberla on 12/09/26.
//
#include <stddef.h>
#ifndef DYN_ARRAY_DYN_H
#define DYN_ARRAY_DYN_H

typedef struct DynArray {

    void** array;
    size_t size;
    size_t capacity;

} DynArray;

DynArray* dyn_array_new(void);

void dyn_array_push(DynArray* dyn_array, void* element);
void* dyn_array_get(DynArray* dyn_array, size_t index);
void dyn_array_free(DynArray* dyn_array);
void dyn_array_push_bytes(DynArray *d, const void *data, size_t n);
char *dyn_array_bytes(DynArray *d);

#endif //DYN_ARRAY_DYN_H
