/***********************************************************************
 * 中文工具栏标签位图生成
 *
 * 保留 toolbar-bmp.c 中原有的图标，只重绘按钮位图最下方 16 行标签区。
 * state: 0=通常, 1=按下/高亮, 2=禁用。
 ************************************************************************/

#include <string.h>

#include "toolbar_zh.h"
#include "zh_font.h"


static unsigned short next_utf8(const unsigned char **str)
{
	const unsigned char *p = *str;
	unsigned short c;

	if (*p < 0x80) {
		c = *p++;
	} else if (*p < 0xe0) {
		c = (unsigned short)((p[0] & 0x1f) << 6);
		c |= (unsigned short)(p[1] & 0x3f);
		p += 2;
	} else {
		c = (unsigned short)((p[0] & 0x0f) << 12);
		c |= (unsigned short)((p[1] & 0x3f) << 6);
		c |= (unsigned short)(p[2] & 0x3f);
		p += 3;
	}
	*str = p;
	return c;
}


static int find_glyph(unsigned short c)
{
	int i;
	for (i = 0; i < zh_font_count; i++) {
		if (zh_font_chars[i] == c) {
			return i;
		}
	}
	return -1;
}


void toolbar_zh_render(unsigned char *dst,
					   const unsigned char *src,
					   int width, int height,
					   const char *label, int state)
{
	const unsigned char *p;
	const unsigned char *glyph;
	int bytes = width * height / 8;
	int rowbytes = width / 8;
	int top = height - 16;
	int count = 0;
	int text_width, x, y, gx, gy, index, px;
	unsigned short c;
	unsigned char bit;

	memcpy(dst, src, (size_t)bytes);

	/* 抹去旧英文标签区；高亮态使用反白背景。 */
	memset(dst + top * rowbytes, (state == 1) ? 0xff : 0x00,
		   (size_t)(16 * rowbytes));

	p = (const unsigned char *)label;
	while (*p) {
		(void)next_utf8(&p);
		count++;
	}
	text_width = count * 16;
	x = (width - text_width) / 2;
	if (x < 0) {
		x = 0;
	}

	p = (const unsigned char *)label;
	while (*p) {
		c = next_utf8(&p);
		index = find_glyph(c);
		if (index < 0) {
			x += 16;
			continue;
		}
		glyph = zh_font_data[index];
		for (gy = 0; gy < 16; gy++) {
			for (gx = 0; gx < 16; gx++) {
				bit = (unsigned char)(0x80U >> (gx & 7));
				if ((glyph[gy * 2 + (gx >> 3)] & bit) == 0) {
					continue;
				}
				/* 禁用态使用 2x2 点阵，保留可辨识字形。 */
				if (state == 2 && ((((gx >> 1) + (gy >> 1)) & 1) != 0)) {
					continue;
				}
				px = x + gx;
				if (px < 0 || px >= width) {
					continue;
				}
				y = top + gy;
				bit = (unsigned char)(0x80U >> (px & 7));
				if (state == 1) {
					dst[y * rowbytes + (px >> 3)] &= (unsigned char)~bit;
				} else {
					dst[y * rowbytes + (px >> 3)] |= bit;
				}
			}
		}
		x += 16;
	}
}
