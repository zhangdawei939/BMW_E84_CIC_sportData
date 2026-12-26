#ifndef E84_F1_FONT_H
#define E84_F1_FONT_H

#include <stdint.h>

int32_t f1_text_width(const char *s, int32_t scale);
void    f1_draw_text(int32_t x, int32_t y, const char *s, int32_t scale, uint32_t argb);
void    f1_draw_text_right(int32_t rx, int32_t y, const char *s, int32_t scale, uint32_t argb);
void    f1_draw_text_center(int32_t cx, int32_t y, const char *s, int32_t scale, uint32_t argb);

int32_t f1_hero_width(const char *s, int32_t gw, int32_t gap);
void    f1_draw_hero(int32_t x, int32_t y, const char *s,
                     int32_t gw, int32_t gh, int32_t stroke, int32_t gap, uint32_t argb);

#endif /* E84_F1_FONT_H */
