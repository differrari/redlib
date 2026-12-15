#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "types.h"
#include "graphic_types.h"
#include "string/slice.h"
#include "point_graph.h"
#include "textdraw.h"
#include "rects.h"

typedef struct {
    gpu_rect rect;
    bool flip_x;
    bool flip_y;
} image_transform;

//TODO: all functions should include this with the (if alpha < 0xFF) check
static inline color pixel_blend(color p1, color p2){
    u16 a1 = p1 >> 24;
    if (!a1) return p2;
    u16 a2 = p2 >> 24;
    if (a2 == 0) return p1;
    if (a1 == 0) return p2;

    u16 r1 = (p1 >> 16) & 0xFF;
    u16 r2 = (p2 >> 16) & 0xFF;

    u16 g1 = (p1 >> 8) & 0xFF;
    u16 g2 = (p2 >> 8) & 0xFF;

    u16 b1 = p1        & 0xFF;
    u16 b2 = p2        & 0xFF;

    u8 a = a1 + ((255 - a1) * a2)/255;
    u32 ab = (a2 * (255 - a1))/255;

    u8 r = ((r1 * a1) + (r2 * ab))/a;
    u8 g = ((g1 * a1) + (g2 * ab))/a;
    u8 b = ((b1 * a1) + (b2 * ab))/a;

    return (a << 24) | (r << 16) | (g << 8) | (b);
}

//TODO: just use the types i provide in these functions to make them more readable
void fb_clear(draw_ctx *ctx, uint32_t color);
void fb_draw_pixel(draw_ctx *ctx, uint32_t x, uint32_t y, color color);
void fb_fill_rect(draw_ctx *ctx, int32_t x, int32_t y, uint32_t width, uint32_t height, color color);
void fb_outline_rect(draw_ctx *ctx, i32 x, i32 y, u32 width, u32 height, u32 size, color color);
void fb_fill_partial_rect(draw_ctx *ctx, uint32_t x, uint32_t y, uint32_t width, uint32_t height, color color, uint32_t start_x, uint32_t start_y, uint32_t full_width);
void fb_draw_img(draw_ctx *ctx, uint32_t x, uint32_t y, uint32_t *img, uint32_t img_width, uint32_t img_height);
void fb_draw_partial_img(draw_ctx *ctx, uint32_t *img, uint32_t x, uint32_t y, uint32_t full_width, uint32_t full_height, image_transform transform);
gpu_rect fb_draw_line(draw_ctx *ctx, i32 x0, i32 y0, i32 x1, i32 y1, color color);

uint32_t fb_get_char_size(uint32_t scale);//DEPRECATED

void fb_draw_cursor(draw_ctx *ctx, uint32_t color);

#ifdef __cplusplus
}
#endif