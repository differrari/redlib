#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "types.h"
#include "args.h"
#include "data_signatures.h"

typedef enum {
    buffer_opt_none =   0,
    buffer_can_grow =   1 << 0,//Once full, expands 
    buffer_circular =   1 << 1,//Once full, loops 
    buffer_static =     1 << 2,//Always read/write starting from 0, ignoring cursor, 
    buffer_read_only =  1 << 3,//Forbid writes 
} buffer_options;

typedef struct {
    void* buffer;
    size_t buffer_size;
    size_t limit;
    buffer_options options;
    uintptr_t cursor;
    data_signature data_type;
} buffer;

buffer buffer_create(size_t size, buffer_options options);
static inline void buffer_map_value(buffer *buf, void* value, size_t size, data_signature signature){
    if (!buf || !value || !size) return;
    buf->buffer = value;
    buf->buffer_size = size;
    buf->limit = size;
    buf->options = buffer_static;
    buf->data_type = signature;
}
size_t buffer_write(buffer *buf, char* fmt, ...);
size_t buffer_write_va(buffer *buf, char* fmt, va_list args);
size_t buffer_write_const(buffer *buf, const char *lit);
size_t buffer_write_lim(buffer *buf, const char *lit, size_t size);
size_t buffer_write_to(buffer *buf, const char *lit, size_t size, uintptr_t cursor);
size_t buffer_write_space(buffer *buf);
size_t buffer_read(buffer *buf, void *into, size_t size, uintptr_t cursor);
size_t buffer_delete(buffer *buf, uptr cursor, size_t amount);

void buffer_wipe(buffer *buf);
void buffer_destroy(buffer *buf);
uptr buffer_seek(buffer *buf, i64 amount, bool absolute);

#include "string/slice.h"

static inline string_slice buffer_write_get_slice(buffer *buf, char *fmt, ...){
    if (!buf || !buf->buffer) return (string_slice){};
    uptr cursor = buf->cursor;
    __attribute__((aligned(16))) va_list args;
    va_start(args, fmt); 
    size_t n = buffer_write_va(buf, fmt, args);
    va_end(args);
    return (string_slice){.data = (char*)((uptr)buf->buffer + cursor), n};
}

static inline string_slice slice_from_buffer(buffer *buf){
    return (string_slice){ .data = (char*)buf->buffer, .length = buf->buffer_size };
}

static inline sizedptr sizedptr_from_buffer(buffer *buf){
    return (sizedptr){ .ptr = (uptr)buf->buffer, .size = buf->buffer_size };
}

bool buffer_test();

#ifdef __cplusplus
}
#endif