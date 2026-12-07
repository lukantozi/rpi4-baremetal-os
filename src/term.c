#include "term.h"

#include "fb.h"
#include "rect.h"
#include "font.h"
#include "info.h"
#include "timer.h"
#include "utils.h"

int cursor_row = 0;
int cursor_col = 0;
int line_end[128] = {0};
int symb_xn = 0;
int symb_yn = 0;

void term_init(void)
{
    term_puts("> ");
    // term_puts("[MOS] Init");
    // term_newline_cli();
}

void term_cursor_blink(void)
{
    draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
    delay(400);
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BLACK);
    delay(300);
}

void term_backspace(void)
{
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BLACK);
    if (cursor_col > 0) {
        symb_xn -= XSTEP;
        cursor_col--;
        draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
    } else if (cursor_row > 0) {
        symb_yn -= YSTEP;
        int col = line_end[cursor_row-1];
        line_end[cursor_row--] = cursor_col;
        symb_xn = col * XSTEP;
        cursor_col = col;
        draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
    } else {
        draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
    }
}

void term_putc(unsigned char c)
{
    if (XSTART + symb_xn >= display.width - 15)
        term_newline();
    draw_char(XSTART+symb_xn, YSTART+symb_yn, c, WHITE);
    symb_xn += XSTEP;
    draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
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
    if (cursor_row >= LINES_LIMIT) {
        term_scroll();
        cursor_row--;
    }
    // if (symb_yn >= display.height) {
    //     term_scroll();
    //     symb_yn -= YSTEP;
    // }
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BLACK);
    int col = line_end[cursor_row+1];
    line_end[cursor_row++] = cursor_col;
    cursor_col = col;
    symb_xn = col * XSTEP;
    symb_yn += YSTEP;
    draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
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
      color = BLACK;
  } else {
      return -1;
  }

  return draw_rect_frame(0, 0, display.width, display.height, color);
}

void term_clear(void)
{
    for (unsigned int y = 0; y < display.height; y++) {
        for (unsigned int x = 0; x < display.width; x++) {
            draw_pixel(x, y, 0x0);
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
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BLACK);
    cursor_row = LINES_LIMIT;
    line_end[cursor_row] = cursor_col;
    cursor_col = 0;
    symb_xn = cursor_col * XSTEP;
    symb_yn = YSTEP * LINES_LIMIT;
    term_puts("> ");
    draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
}

void term_cursor_top(void)
{
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BLACK);
    cursor_row = 0;
    line_end[cursor_row] = cursor_col;
    cursor_col = 0;
    symb_xn = cursor_col * XSTEP;
    symb_yn = 0;
    term_puts("> ");
    draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
}

void term_cursor_up(void)
{
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BLACK);
    if (cursor_row > 0) {
        line_end[cursor_row--] = cursor_col;
        cursor_col = 0;
        symb_xn = 0;
        symb_yn -= YSTEP;
        term_puts("> ");
        draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
    } else {
        draw_block(XSTART+symb_xn, YSTART+symb_yn, WHITE);
    }
}

#define BUFF_LOC(x, y) ((y) * (display.pitch)) + ((x) * (32 / 8))

void term_scroll(void)
{
    draw_block(XSTART+symb_xn, YSTART+symb_yn, BLACK);
    for (int y = 2 * YSTART; y < display.height; y++) {
        int yd = y * display.pitch;
        for (int x = XSTART; x < display.width; x++) {
            int loc = yd + x * (32 / 8);
            int gap = YSTEP / 2 * GLYPH_HEIGHT * display.width;
            *((unsigned int *)(display.buffer + loc - gap)) = *((unsigned int *)(display.buffer + loc));
        }
    }

    int y = YSTART + LINES_LIMIT * YSTEP;
    for (int i = XSTART; i < LINE_EDGE + 4; i += GLYPH_WIDTH) {
        draw_block(i, y, BLACK);
    }
    symb_yn -= YSTEP;
    // term_newline_cli();
}

void term_put_mac_address(void)
{
    char hex[] = "0123456789abcdef";
    term_putc(hex[board.mac & WHITE]);
    term_putc(hex[(board.mac >> 4) & WHITE]);
    term_putc(':');
    term_putc(hex[(board.mac >> 8) & WHITE]);
    term_putc(hex[(board.mac >> 12) & WHITE]);
    term_putc(':');
    term_putc(hex[(board.mac >> 16) & WHITE]);
    term_putc(hex[(board.mac >> 20) & WHITE]);
    term_putc(':');
    term_putc(hex[(board.mac >> 24) & WHITE]);
    term_putc(hex[(board.mac >> 28) & WHITE]);
    term_putc(':');
    term_putc(hex[(board.mac >> 32) & WHITE]);
    term_putc(hex[(board.mac >> 36) & WHITE]);
}

void term_put_uint32(unsigned int data)
{
    char hex[] = "0123456789abcdef";
    term_putc(hex[(data >> 28) & WHITE]);
    term_putc(hex[(data >> 24) & WHITE]);
    term_putc(hex[(data >> 20) & WHITE]);
    term_putc(hex[(data >> 16) & WHITE]);
    term_putc(hex[(data >> 12) & WHITE]);
    term_putc(hex[(data >> 8)  & WHITE]);
    term_putc(hex[(data >> 4)  & WHITE]);
    term_putc(hex[(data >> 0)  & WHITE]);
}
