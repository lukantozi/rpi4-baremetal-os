#include "term.h"

#include "fb.h"
#include "rect.h"
#include "font.h"
#include "info.h"
#include "timer.h"
#include "utils.h"

int cursor_row = 0;
int cursor_col = 0;
int line_end[1000] = {};
int symb_xn = 0;
int symb_yn = 0;

void term_init(void)
{
    term_clear();
    term_puts("> ");
    term_puts("[MOS] Init");
    term_newline_cli();
}

void term_cursor_blink(void)
{
    draw_block(XSTART+symb_xn, YSTART+symb_yn, FOREGND);
    delay(400);
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BACKGND);
    delay(300);
}

void term_backspace(void)
{
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BACKGND);
    if (cursor_col > 0) {
        symb_xn -= XSTEP;
        cursor_col--;
        draw_block(XSTART+symb_xn, YSTART+symb_yn, FOREGND);
    } else if (cursor_row > 0) {
        symb_yn -= YSTEP;
        int col = line_end[cursor_row-1];
        line_end[cursor_row--] = cursor_col;
        symb_xn = col * XSTEP;
        cursor_col = col;
        draw_block(XSTART+symb_xn, YSTART+symb_yn, FOREGND);
    } else {
        draw_block(XSTART+symb_xn, YSTART+symb_yn, FOREGND);
    }
}

void term_putc(unsigned char c)
{
    if (XSTART + symb_xn >= display.width - 15)
        term_newline();
    draw_char(XSTART+symb_xn, YSTART+symb_yn, c, FOREGND);
    symb_xn += XSTEP;
    draw_block(XSTART+symb_xn, YSTART+symb_yn, FOREGND);
    cursor_col++;
}

void term_puts(const char *str)
{
    while (*str) {
        term_putc((unsigned char)*str++);
    }
}

void term_newline()
{
    /* TODO: needs proper detection */
    if (symb_yn >= display.height - (YSTEP + GLYPH_HEIGHT + YSTEP)) {
        term_scroll();
    }
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BACKGND);
    int col = line_end[cursor_row+1];
    line_end[cursor_row++] = cursor_col;
    cursor_col = col;
    symb_xn = col * XSTEP;
    symb_yn += YSTEP;
    draw_block(XSTART+symb_xn, YSTART+symb_yn, FOREGND);
}

void term_newline_cli()
{
    term_newline();
    term_puts("> ");
}

int term_set_border(const char *c)
{
  int color;

  if (0 == strcmp(c, "on")) {
      color = RED;
  } else if (0 == strcmp(c, "off")) {
      color = BACKGND;
  } else {
      return -1;
  }

  return draw_rect_frame(0, 0, display.width, display.height, color);
}

void term_clear(void)
{
    for (unsigned int y = 0; y < display.height; y++) {
        for (unsigned int x = 0; x < display.width; x++) {
            draw_pixel(x, y, BACKGND);
        }
    }
    symb_xn = 0;
    symb_yn = 0;

    for (unsigned int i = 0; i < 128; i++) {
        line_end[i] = 0;
    }
    cursor_row = 0;
    cursor_col = 0;
}

void term_cursor_end(void)
{
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BACKGND);
    cursor_row = LINES_LIMIT;
    line_end[cursor_row] = cursor_col;
    cursor_col = 0;
    symb_xn = cursor_col * XSTEP;
    symb_yn = YSTEP * LINES_LIMIT;
    term_puts("> ");
    draw_block(XSTART+symb_xn, YSTART+symb_yn, FOREGND);
}

#define BUFF_LOC(x, y) ((y) * (display.pitch)) + ((x) * (32 / 8))

void term_scroll(void)
{
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BACKGND);
    for (int y = 2 * YSTART; y < display.height; y++) {
        int p = y * display.pitch;
        for (int x = 0; x < display.width; x++) {
            int loc = p + x * (32 / 8);
            int gap = YSTEP / 2 * GLYPH_HEIGHT * display.width;
            *((unsigned int *)(display.buffer + loc - gap)) = *((unsigned int *)(display.buffer + loc));
        }
    }

    int y = YSTART + LINES_LIMIT * YSTEP;
    int x_edge = display.width - 1;
    int y_edge = y + GLYPH_HEIGHT;
    for (; y < y_edge; y++) {
        for (int i = 1; i < x_edge; i += 1) {
            draw_pixel(i, y, BACKGND);
        }
    }
    symb_yn -= YSTEP;
}

void term_put_mac_address(void)
{
    char hex[] = "0123456789abcdef";
    term_putc(hex[board.mac & FOREGND]);
    term_putc(hex[(board.mac >> 4) & FOREGND]);
    term_putc(':');
    term_putc(hex[(board.mac >> 8) & FOREGND]);
    term_putc(hex[(board.mac >> 12) & FOREGND]);
    term_putc(':');
    term_putc(hex[(board.mac >> 16) & FOREGND]);
    term_putc(hex[(board.mac >> 20) & FOREGND]);
    term_putc(':');
    term_putc(hex[(board.mac >> 24) & FOREGND]);
    term_putc(hex[(board.mac >> 28) & FOREGND]);
    term_putc(':');
    term_putc(hex[(board.mac >> 32) & FOREGND]);
    term_putc(hex[(board.mac >> 36) & FOREGND]);
}

void term_put_uint32(unsigned int data)
{
    char hex[] = "0123456789abcdef";
    term_putc(hex[(data >> 28) & FOREGND]);
    term_putc(hex[(data >> 24) & FOREGND]);
    term_putc(hex[(data >> 20) & FOREGND]);
    term_putc(hex[(data >> 16) & FOREGND]);
    term_putc(hex[(data >> 12) & FOREGND]);
    term_putc(hex[(data >> 8)  & FOREGND]);
    term_putc(hex[(data >> 4)  & FOREGND]);
    term_putc(hex[(data >> 0)  & FOREGND]);
}
