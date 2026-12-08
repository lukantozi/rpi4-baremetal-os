#ifndef TERM_H
#define TERM_H

void term_init(void);
void term_cursor_blink(void);
void term_backspace(void);
void term_backspace_last(void);
void term_putc(unsigned char c);
void term_puts(const char *str);
void term_newline(void);
void term_newline_cli(void);
int term_set_border(const char *c);
void term_clear(void);
void term_cursor_end(void);
void term_cursor_top(void);
void term_cursor_up(void);
void term_scroll(void);
void term_put_uint32(unsigned int data);
void term_put_mac_address(void);

extern int symb_xn;
extern int symb_yn;
extern int line_end[];

/* TODO: do proper scaling */
#define YSCALE (display.height / 600)
#define XSCALE (display.width / 800)
#define SCALE ((XSCALE) < (YSCALE) ? (XSCALE) : (YSCALE))
#define XSTEP (8 * (SCALE))
#define YSTEP (12 * (SCALE))
#define XSTART (5 * (SCALE))
#define YSTART (5 * (SCALE))
#define NEWLINE 0
#define LINES_MAX ((display.height) / (YSTEP))
#define LINES_LIMIT ((LINES_MAX) - 2)
#define LINE_EDGE ((display.width) - (display.width / 128))

#endif
