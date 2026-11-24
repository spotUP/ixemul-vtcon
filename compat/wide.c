/* Byte-wide stdio wide-character stubs: ixemul's one locale is C
 * (ISO 8859-1), so one byte is one wide character. (UP-Term) */
#include <stdio.h>
#include <wchar.h>

wint_t fgetwc(FILE *f)         { int c = getc(f); return c == EOF ? WEOF : (wint_t) c; }
wint_t getwc(FILE *f)          { return fgetwc(f); }
wint_t ungetwc(wint_t c, FILE *f) { return c == WEOF ? WEOF : (ungetc((int) (c & 0xff), f) == EOF ? WEOF : c); }
wint_t fputwc(wchar_t c, FILE *f) { return putc((int) (c & 0xff), f) == EOF ? WEOF : (wint_t) c; }
wint_t putwc(wchar_t c, FILE *f)  { return fputwc(c, f); }
