
#ifndef DARRAY_H
#define DARRAY_H

//
// NOTE: Darray with shadowdata
//

#include <types.h>

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define DARRAY_MAGIC 0x6767187F

typedef void * Darray;

typedef struct
{
    u32 capacity;
    u32 length;
    u32 element_size;
} DarrayHeader;

static inline void *darray_malloc(u32 element_size, u32 capacity) {
    DarrayHeader *header = malloc(element_size * capacity + sizeof(DarrayHeader));

    header->length = 0;
    header->capacity = capacity;
    header->element_size = element_size;

    return (void *)(header + 1);
}

static inline DarrayHeader *darray_base(void *darray) {
    return ((DarrayHeader *)darray) - 1;
}

static inline void darray_free(void *darray) {
    if (!darray) {
    	fprintf(stderr, "[DARRAY] Array ptr is NULL.");
        return;
    }

    DarrayHeader *header = darray_base(darray);

    free(header);
}

static inline u32 darray_element_size(void *darray) {
    return darray_base(darray)->element_size;
}

static inline u32 darray_len(void *darray) {
    return darray_base(darray)->length;
}

static inline u32 darray_capacity(void *darray) {
    return darray_base(darray)->capacity;
}

static inline void darray_len_set(void *darray, u32 len) {
    darray_base(darray)->length = len;
}

// NOTE: Returns pointer to pushed element in the array and NULL on error
static inline void *darray_push(void **darray_ptr, void *element) {
    void *darray = *darray_ptr;
    DarrayHeader *header = darray_base(darray);

    if (header->length + 1 > header->capacity) {
        u32 new_capacity = header->capacity * 2;
        DarrayHeader *new_header = realloc(header, header->element_size * new_capacity + sizeof(DarrayHeader));
        if (!new_header) {
            fprintf(stderr, "[DARRAY] Out of memory.");
            return NULL;
        }

        new_header->capacity = new_capacity;
        header = new_header;

        *darray_ptr = (void *)(new_header + 1);
        darray = *darray_ptr;
    }

    u8 *data = darray;
    void *pos = data + header->element_size * header->length;

    memcpy(pos, element, header->element_size);

    header->length++;
    return pos;
}

static inline bool darray_pop(void *darray, void *out) {
    DarrayHeader *header = darray_base(darray);

    if (header->length == 0) {
        return false;
    }
    
    --header->length;
    memcpy(out, (u8 *)darray + header->length * header->element_size, header->element_size);
    return true;
}

#endif // DARRAY_H
