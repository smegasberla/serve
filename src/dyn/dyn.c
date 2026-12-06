//
// Created by smegasberla on 12/09/26.
//

#include "dyn.h"

#include <stdlib.h>
#include <memory.h>

DynArray* dyn_array_new(void) {

    DynArray* dyn_array = malloc(sizeof(DynArray));
    if (dyn_array == NULL) {
        return NULL;
    }

    size_t capacity = 4;
    size_t size = 0;

    void** array = malloc(capacity * sizeof(void*));
    if (array == NULL) {
        return NULL;
    }

    dyn_array->size = size;
    dyn_array->capacity = capacity;
    dyn_array->array = array;

    return dyn_array;

}

void dyn_array_push(DynArray* dyn_array, void* element) {

    if (dyn_array->size < dyn_array->capacity) {

        dyn_array->array[dyn_array->size] = element;
        dyn_array->size++;

    } else {

        dyn_array->capacity *= 2;
        void** new_cap = realloc(dyn_array->array, dyn_array->capacity * sizeof(void*));
        if (new_cap == NULL) {
            return;
        }
        dyn_array->array = new_cap;

        dyn_array->array[dyn_array->size] = element;
        dyn_array->size++;

    }

}
void dyn_array_push_bytes(DynArray *d, const void *data, size_t n) {
    
   if (d->size + n > d->capacity) {
        size_t new_cap = d->capacity ? d->capacity * 2 : 64;
        while (new_cap < d->size + n) {
            new_cap *= 2;
        }

        void *new_block = realloc(d->array, new_cap);
        if (new_block == NULL) {
            return;  // allocation failed; existing data untouched
        }

        d->array = new_block;
        d->capacity = new_cap;
    }

    memcpy((char *)d->array + d->size, data, n);
    d->size += n;
    
}

void* dyn_array_get(DynArray* dyn_array, size_t index) {
    if (index >= dyn_array->size) {
        return NULL;
    }
    return dyn_array->array[index];
}

void dyn_array_free(DynArray* dyn_array) {

    free(dyn_array->array);
    free(dyn_array);

}

char *dyn_array_bytes(DynArray *d) {
    
    return (char *)d->array;
    
}
