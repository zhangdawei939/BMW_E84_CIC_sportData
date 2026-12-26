#ifndef E84_F1_AA_FONT_H
#define E84_F1_AA_FONT_H
#include <stdint.h>
typedef enum {
    AAF_96I = 0,
    AAF_72I = 1,
    AAF_52I = 2,
    AAF_42I = 3,
    AAF_30B = 4,
    AAF_24B = 5,
    AAF_16B = 6,
    AAF_13B = 7,
    AAF_11B = 8,
    AAF_COUNT = 9
} aaf_id_t;
typedef struct { uint32_t offset; uint8_t w, h; int8_t xoff, yoff; uint8_t adv; } aaf_glyph_t;
typedef struct { uint8_t cap_h, line_h; int16_t lut[128]; } aaf_face_t;
int32_t aaf_measure_w(aaf_id_t fid, const char *s);
int32_t aaf_cap_h(aaf_id_t fid);
void aaf_mid_left(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t x, int32_t cy, aaf_id_t fid, const char *s, uint32_t fg_nat);
void aaf_mid_center(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t cx, int32_t cy, aaf_id_t fid, const char *s, uint32_t fg_nat);
void aaf_mid_right(uint32_t *fb, int32_t stride, int32_t fb_w, int32_t fb_h, int32_t rx, int32_t cy, aaf_id_t fid, const char *s, uint32_t fg_nat);
#endif
