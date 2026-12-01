/*
 * Copyright (C) 2026 spotUP.
 * This file is part of ixemul-vtcon, a modified ixemul.library. It is free
 * software; you can redistribute it and/or modify it under the terms of the
 * GNU Lesser General Public License as published by the Free Software
 * Foundation; either version 2 of the License, or (at your option) any later
 * version. See LICENSES.README and COPYING.LIB.
 */
/* Wide-character output on ixemul's byte stdio (UP-Term): the character in
 * the encoding setlocale's LC_CTYPE selects (wcrtomb), byte by byte through
 * putc. mandoc 1.14.6's -T utf8 needs putwchar (its configure test failed
 * to compile on it). No orientation is kept: byte and wide output mix. */
#include <stdio.h>
#include <limits.h>
#include <wchar.h>
#include <errno.h>

wint_t
fputwc(wchar_t wc, FILE *f)
{
	char buf[8];
	mbstate_t st = { 0, 0, 0, 0 };
	size_t n = wcrtomb(buf, wc, &st), i;

	if (n == (size_t)-1)
		return WEOF;		/* EILSEQ from wcrtomb */
	for (i = 0; i < n; i++)
		if (putc((unsigned char)buf[i], f) == EOF)
			return WEOF;
	return (wint_t)wc;
}

wint_t
putwc(wchar_t wc, FILE *f)
{
	return fputwc(wc, f);
}

wint_t
putwchar(wchar_t wc)
{
	return fputwc(wc, stdout);
}

/* Wide input: getc a byte at a time until mbrtowc completes a character.
 * mutt 2.2's pager and editor need fgetwc/ungetwc. */
wint_t
fgetwc(FILE *f)
{
	mbstate_t st = { 0, 0, 0, 0 };
	wchar_t wc;
	char b;
	int c;
	size_t n;

	for (;;) {
		if ((c = getc(f)) == EOF)
			return WEOF;	/* a truncated sequence at EOF is dropped */
		b = (char)c;
		n = mbrtowc(&wc, &b, 1, &st);
		if (n == (size_t)-2)
			continue;	/* incomplete: read the next byte */
		if (n == (size_t)-1)
			return WEOF;	/* EILSEQ from mbrtowc */
		return (wint_t)wc;
	}
}

wint_t
getwc(FILE *f)
{
	return fgetwc(f);
}

wint_t
getwchar(void)
{
	return fgetwc(stdin);
}

/* BSD stdio's ungetc grows its pushback buffer, so a multibyte character
 * goes back last byte first. */
wint_t
ungetwc(wint_t wc, FILE *f)
{
	char buf[8];
	mbstate_t st = { 0, 0, 0, 0 };
	size_t n;

	if (wc == WEOF || (n = wcrtomb(buf, (wchar_t)wc, &st)) == (size_t)-1)
		return WEOF;
	while (n > 0)
		if (ungetc((unsigned char)buf[--n], f) == EOF)
			return WEOF;
	return wc;
}
