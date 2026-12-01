# Copyright (C) 2026 spotUP.
# This file is part of ixemul-vtcon, a modified ixemul.library. It is free
# software; you can redistribute it and/or modify it under the terms of the
# GNU Lesser General Public License as published by the Free Software
# Foundation; either version 2 of the License, or (at your option) any later
# version. See LICENSES.README and COPYING.LIB.
# libixcompat.a: libc functions ixemul.library 48.2 has no vectors for,
# as a static library the ports link (UP-Term P7). Built with bebbo's gcc
# against the SDK (install the headers first: docker/install-sdk-headers.sh,
# or point CPPFLAGS at an overlay of them, as upterm-ports does).
#   make -C compat            -> compat/libixcompat.a
#   make -C compat install    -> into the SDK's lib directory
#   make -C compat test       -> host tests of the wide-character core, strtonum,
#                                reallocarray, isnormal, strptime, the pthread subset, getline
#   make -C compat spawnprobe -> test/spawnprobe, the posix_spawn rig probe
#   make -C compat tables     -> regenerate uclass_tab.h (gen_uclass.py)
# wcwidth includes vtcon's engine/vtwidth.h (VTCON), the terminal's table.
AGCC ?= $(HOME)/opt/amiga/bin/m68k-amigaos-gcc
XAR  ?= $(HOME)/opt/amiga/bin/m68k-amigaos-ar
SDK  ?= $(HOME)/opt/amiga/m68k-amigaos/ixemul
UPTERM_ROOT ?= $(abspath $(CURDIR)/../..)
VTCON ?= $(UPTERM_ROOT)/vtcon
CPPFLAGS ?=
# the tree's headers; the FPU build (below) runs this Makefile from a subdirectory
INCDIR ?= ../include
# ... with SRCDIR set: sources come from there, objects and archives stay in
# the subdirectory (VPATH would also find the soft archives as up to date)
ifdef SRCDIR
vpath %.c $(SRCDIR)
vpath %.h $(SRCDIR)
endif
# these files implement functions gcc knows as builtins: without -fno-builtin
# gcc folds an implementation into a call to itself (libm.c's sqrtf, return
# (float)sqrt(x), became `jsr _sqrtf`: endless recursion that overran the
# stack and hung the Amiga). test/selfcall checks the archives for it.
LIBFLAGS = -fno-builtin
HOSTCC ?= cc
OBJS = poll.o realpath.o time_r.o if_nametoindex.o libgen.o $(C99_OBJS) selfpath.o langinfo.o \
       getopt_long.o pselect.o pty.o eprintf.o spawn.o locale.o utf8.o uclass.o wchar.o wctype.o wcwidth.o strbuiltin.o math.o bswap.o wstdio.o nanosleep.o getpgid.o lchown.o stat50.o clock_gettime.o atomic8.o fstat50.o lstat50.o fstatat50.o lockf.o mkdtemp.o statvfs.o memstream.o \
       strtonum.o reallocarray.o isnormal.o strptime.o pthread.o getline.o inet_pton.o inet_ntop.o \
       stralloc.o strlcpy.o gai.o

# c99.c, one archive member per function (c99.c says why)
C99_FUNCS = strtoll strtoull ftello fseeko ctime_r strsignal fmod round log2 exp2 lldiv llabs strtoimax strtoumax
C99_OBJS  = $(addprefix c99_,$(addsuffix .o,$(C99_FUNCS)))

# C95's wide string functions, which gnulib takes for granted (GNU grep
# 3.12 failed to link on wcscat, wmemcpy): the self-contained members of the
# toolchain's newlib libc.a, as cpython-amiga's libnewlibwcs.a has them
# (their only references are memcpy/memmove, ixemul's; checked with nm -u)
NEWLIBC   ?= $(dir $(AGCC))../m68k-amigaos/lib/libc.a
WCS_FUNCS  = wcscat wcschr wcscmp wcscoll wcscpy wcscspn wcslcpy wcslen wcsncat \
             wcsncmp wcsncpy wcsnlen wcspbrk wcsrchr wcsspn wcsstr wcstok wcsxfrm \
             wmemchr wmemcmp wmemcpy wmemmove wmemset
# POSIX tsearch/tfind/tdelete/twalk the same way (ncurses 6.6's colour pairs
# failed to link on them under less 710; references: malloc, free)
SEARCH_FUNCS = tsearch tfind tdelete twalk
# POSIX.1-2008 strnlen: the SDK's string.h declares it, so gnulib (nano 9.2's
# fnmatch) took it as present and the link failed (no references); POSIX
# strtok_r, which findutils 4.11 calls (no references)
STR_FUNCS  = strnlen strtok_r
WCS_OBJS   = $(addprefix newlibwcs/lib_a-,$(addsuffix .o,$(WCS_FUNCS) $(SEARCH_FUNCS) $(STR_FUNCS)))

# libm.a: what "-lm" must find in ixemul's library directory. The toolchain's
# m68k-amigaos/lib/libm.a is newlib's: its errno goes through _impure_ptr,
# which ixemul.library does not export, so every "-lm" link failed on
# _impure_ptr (jq's configure, Lua's log2). ixemul's libc.a already holds
# the classic functions (sqrt pow sin ... 27 of them); this archive holds the
# C99 math functions it lacks. ixemul/lib is searched before m68k-amigaos/lib,
# so installing this shadows newlib's.
# The double/float/long double functions of libm.c (one member each), and the
# members of newlib's libm.a that need no errno (fdlibm: no w_ wrappers; found
# by closing the undefined symbols of each wanted function over that archive
# and rejecting any that reach _impure_ptr, __fdlib_version or matherr).
# cexp/cimag/creal (and f, l): gcc -O2 turns sin(x) and cos(x) of one argument into a call
# to cexp (sincos -> cexpi -> cexp); their only references are exp, sin, cos, cimag, creal
# (ixemul's libc.a and this archive), no errno.
LIBM_FUNCS = fmod round log2 exp2 \
  hypot acosh atanh remainder lgamma tgamma nexttoward nexttowardf atan2f \
  acosf asinf coshf expf exp2f logf log10f log2f sinhf sqrtf acoshf atanhf lgammaf tgammaf \
  pow powf fdim fdimf sqrtl fmodf remainderf hypotf ldexpf \
  acosl acoshl asinl asinhl atanl atanhl cbrtl ceill cosl coshl erfl erfcl expl exp2l expm1l \
  floorl lgammal logl log10l log1pl log2l logbl nearbyintl rintl roundl sinl sinhl tanl tanhl \
  tgammal truncl fabsl copysignl atan2l fdiml fmaxl fminl fmodl hypotl nextafterl powl \
  remainderl fmal nexttowardl ilogbl lrintl lroundl llrintl llroundl ldexpl scalbnl scalblnl \
  frexpl modfl remquol nanl
LIBM_C99   = fmod round log2 exp2
LIBM_NEWLIB = e_acosh e_atanh e_exp e_fmod e_hypot e_log e_pow e_remainder e_sqrt ef_exp ef_log ef_pow \
  ef_rem_pio2 ef_sqrt er_gamma er_lgamma k_cos k_sin kf_cos kf_rem_pio2 kf_sin kf_tan \
  s_asinh s_cbrt s_copysign s_erf s_expm1 s_fma s_fmax s_fmin s_fpclassify s_ilogb \
  s_llrint s_llround s_log1p s_logb s_lrint s_lround s_nan s_nearbyint s_nextafter s_remquo \
  s_rint s_scalbln s_scalbn s_trunc sf_asinh sf_atan sf_cbrt sf_ceil sf_copysign sf_cos \
  sf_erf sf_expm1 sf_fabs sf_floor sf_fma sf_fmax sf_fmin sf_fpclassify sf_frexp \
  sf_ilogb sf_llrint sf_llround sf_log1p sf_logb sf_lrint sf_lround sf_modf sf_nan \
  sf_nearbyint sf_nextafter sf_remquo sf_rint sf_round sf_scalbln sf_scalbn sf_sin sf_tan \
  sf_tanh sf_trunc \
  cexp cexpf cexpl cimag cimagf cimagl creal crealf creall
NEWLIBM    ?= $(dir $(AGCC))../m68k-amigaos/lib/libm.a
LIBM_OBJS  = $(addprefix c99_,$(addsuffix .o,$(LIBM_C99))) \
             $(addprefix libm_,$(addsuffix .o,$(filter-out $(LIBM_C99),$(LIBM_FUNCS)))) math.o
NEWLIBM_OBJS = $(addprefix newlibm/lib_a-,$(addsuffix .o,$(LIBM_NEWLIB)))
libm.a: $(LIBM_OBJS) $(NEWLIBM_OBJS)
	rm -f $@
	$(XAR) rcs $@ $(LIBM_OBJS) $(NEWLIBM_OBJS)

# One extraction for all members: a multi-target rule runs its recipe once per
# target, and under -j the parallel rm -rf calls delete each other's files.
$(NEWLIBM_OBJS): newlibm/.extracted ;
newlibm/.extracted: $(NEWLIBM)
	rm -rf newlibm && mkdir -p newlibm
	cd newlibm && $(XAR) x $(NEWLIBM) $(notdir $(NEWLIBM_OBJS))
	touch $@ && touch $(NEWLIBM_OBJS)

libm_%.o: libm.c
	$(AGCC) -mcrt=ixemul -O2 -Wall $(LIBFLAGS) $(CPPFLAGS) -DLIBM_$* -c -o $@ $<

libixcompat.a: $(OBJS) $(WCS_OBJS)
	rm -f $@
	$(XAR) rcs $@ $(OBJS) $(WCS_OBJS)

# One extraction, as for newlibm above.
$(WCS_OBJS): newlibwcs/.extracted ;
newlibwcs/.extracted: $(NEWLIBC)
	rm -rf newlibwcs && mkdir -p newlibwcs
	cd newlibwcs && $(XAR) x $(NEWLIBC) $(notdir $(WCS_OBJS))
	touch $@ && touch $(WCS_OBJS)

%.o: %.c
	$(AGCC) -mcrt=ixemul -O2 -Wall $(LIBFLAGS) $(CPPFLAGS) -c -o $@ $<

c99_%.o: c99.c
	$(AGCC) -mcrt=ixemul -O2 -Wall $(LIBFLAGS) $(CPPFLAGS) -DC99_$* -c -o $@ $<

uclass.o: uclass_tab.h ixc_wide.h
utf8.o locale.o wchar.o wctype.o: ixc_wide.h
# the toolchain ships newlib's <pthread.h>, which shadows ixemul's until the SDK headers are
# reinstalled; build against the tree's own header so the struct layout matches
pthread.o: pthread.c $(INCDIR)/pthread.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -I$(INCDIR) $(CPPFLAGS) -c -o $@ $<

# F_LOCK and friends are in the tree's <unistd.h>, not yet the installed one
mkdtemp.o: mkdtemp.c
	$(AGCC) -mcrt=ixemul -O2 -Wall $(LIBFLAGS) $(CPPFLAGS) -c -o $@ $<

lockf.o: lockf.c $(INCDIR)/unistd.h
	$(AGCC) -mcrt=ixemul -O2 -Wall $(LIBFLAGS) -I$(INCDIR) $(CPPFLAGS) -c -o $@ $<

# statvfs.h and the stdio prototypes are in the tree's headers, not yet the installed ones
statvfs.o: statvfs.c $(INCDIR)/sys/statvfs.h
	$(AGCC) -mcrt=ixemul -O2 -Wall $(LIBFLAGS) -I$(INCDIR) $(CPPFLAGS) -c -o $@ $<
memstream.o: memstream.c $(INCDIR)/stdio.h
	$(AGCC) -mcrt=ixemul -O2 -Wall $(LIBFLAGS) -I$(INCDIR) $(CPPFLAGS) -c -o $@ $<

# AF_INET6 and INET6_ADDRSTRLEN are in the tree's headers, not yet the installed ones
gai.o inet_pton.o inet_ntop.o: %.o: %.c $(INCDIR)/sys/socket.h $(INCDIR)/arpa/inet.h $(INCDIR)/netinet/in.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -I$(INCDIR) $(CPPFLAGS) -c -o $@ $<

wcwidth.o: wcwidth.c $(VTCON)/engine/vtwidth.h
	$(AGCC) -mcrt=ixemul -O2 -Wall $(CPPFLAGS) -I$(VTCON)/engine -c -o $@ $<

tables:
	python3 gen_uclass.py $(VTCON)/engine/vtwidth.h

# host: the codec and the classes (against Python's unicodedata), wcwidth
test: test/wide_test test/wcwidth_test test/math_test test/getopt_test test/getopt_bsd_test test/nums_test test/strptime_test test/pthread_test test/getline_test test/getopt_bsd_test test/inet_test test/libc_gaps_test test/libc_gaps_link test/fstatat_probe test/lockf_test test/lockf_link test/mkdtemp_test test/mkdtemp_link test/statvfs_test test/statvfs_link test/memstream_test test/memstream_link test/inet_link test/own_c99_link test/ixc_link test/math_header.o test/math_68881_order.o test/inttypes_header.o test/libm_link test/math_c99.o test/math_c99_gnu89.o selfcall test/fpret_test
	./test/wide_test
	./test/wide_test dump | python3 test/check_uclass.py \
	  $$(sed -n 's/^#define IXC_UNICODE_VERSION "\(.*\)"/\1/p' uclass_tab.h)
	./test/wcwidth_test
	./test/math_test
	./test/getopt_test
	./test/getopt_bsd_test
	./test/nums_test
	./test/strptime_test
	./test/pthread_test
	./test/getline_test
	./test/inet_test
	./test/libc_gaps_test
	./test/lockf_test
	./test/mkdtemp_test
	./test/statvfs_test
	./test/memstream_test
test/wide_test: test/wide_test.c utf8.c uclass.c uclass_tab.h ixc_wide.h
	$(HOSTCC) -Wall -O2 -o $@ test/wide_test.c utf8.c uclass.c
test/math_test: test/math_test.c math.c
	$(HOSTCC) -Wall -O2 -Datan2=ixc_atan2 -c -o test/math_ixc.o math.c
	$(HOSTCC) -Wall -O2 -o $@ test/math_test.c test/math_ixc.o
test/getopt_test: test/getopt_test.c getopt_long.c $(INCDIR)/getopt.h
	$(HOSTCC) -Wall -O2 -Dgetopt_long=ixc_getopt_long -Dgetopt_long_only=ixc_getopt_long_only -c -o test/getopt_ixc.o getopt_long.c
	$(HOSTCC) -Wall -O2 -o $@ test/getopt_test.c test/getopt_ixc.o
test/getopt_bsd_test: test/getopt_bsd_test.c ../static/getopt.c
	$(HOSTCC) -Wall -O2 -Dgetopt=ixc_bsd_getopt -Doptind=ixc_bsd_optind -Dopterr=ixc_bsd_opterr -Doptopt=ixc_bsd_optopt -Doptarg=ixc_bsd_optarg -c -o test/getopt_bsd_ixc.o ../static/getopt.c
	$(HOSTCC) -Wall -O2 -o $@ test/getopt_bsd_test.c test/getopt_bsd_ixc.o
test/nums_test: test/nums_test.c strtonum.c reallocarray.c isnormal.c
	$(HOSTCC) -Wall -O2 -DIXC_STRTONUM=ixc_strtonum -c -o test/strtonum_ixc.o strtonum.c
	$(HOSTCC) -Wall -O2 -DIXC_REALLOCARRAY=ixc_reallocarray -c -o test/reallocarray_ixc.o reallocarray.c
	$(HOSTCC) -Wall -O2 -DIXC_ISNORMAL=ixc_isnormal -c -o test/isnormal_ixc.o isnormal.c
	$(HOSTCC) -Wall -O2 -o $@ test/nums_test.c test/strtonum_ixc.o test/reallocarray_ixc.o test/isnormal_ixc.o
test/strptime_test: test/strptime_test.c strptime.c
	$(HOSTCC) -Wall -O2 -DIXC_STRPTIME=ixc_strptime -c -o test/strptime_ixc.o strptime.c
	$(HOSTCC) -Wall -O2 -o $@ test/strptime_test.c test/strptime_ixc.o
# the host's <pthread.h> would be found first without ../include; the rename header keeps the two apart
test/getline_test: test/getline_test.c getline.c
	$(HOSTCC) -Wall -O2 -DIXC_GETDELIM=ixc_getdelim -DIXC_GETLINE=ixc_getline -c -o test/getline_ixc.o getline.c
	$(HOSTCC) -Wall -O2 -o $@ test/getline_test.c test/getline_ixc.o
# inet_pton/inet_ntop (AF_INET, AF_INET6): compat's code under ixc_ names against
# the vectors; test/inet_host is the same vectors against this machine's libc
test/inet_test: test/inet_test.c inet_pton.c inet_ntop.c
	$(HOSTCC) -Wall -O2 -Dinet_pton=ixc_inet_pton -Dinet_ntop=ixc_inet_ntop -c -o test/inet_pton_ixc.o inet_pton.c
	$(HOSTCC) -Wall -O2 -Dinet_pton=ixc_inet_pton -Dinet_ntop=ixc_inet_ntop -c -o test/inet_ntop_ixc.o inet_ntop.c
	$(HOSTCC) -Wall -O2 -Dinet_pton=ixc_inet_pton -Dinet_ntop=ixc_inet_ntop -o $@ test/inet_test.c test/inet_pton_ixc.o test/inet_ntop_ixc.o
# asprintf vasprintf strndup strlcpy strlcat and getaddrinfo & co: compat's code under ixc_
# names, on the host. gai.c on the Amiga also needs the tree's <netinet/in.h> (sockaddr_in6)
GAPS_REN = -D_FORTIFY_SOURCE=0 -Dasprintf=ixc_asprintf -Dvasprintf=ixc_vasprintf -Dstrndup=ixc_strndup \
  -Dstrlcpy=ixc_strlcpy -Dstrlcat=ixc_strlcat -Dgetaddrinfo=ixc_getaddrinfo \
  -Dfreeaddrinfo=ixc_freeaddrinfo -Dgetnameinfo=ixc_getnameinfo -Dgai_strerror=ixc_gai_strerror \
  -Dinet_pton=ixc_inet_pton -Dinet_ntop=ixc_inet_ntop
test/libc_gaps_test: test/libc_gaps_test.c stralloc.c strlcpy.c gai.c inet_pton.c inet_ntop.c
	$(HOSTCC) -Wall -O2 $(GAPS_REN) -c -o test/stralloc_ixc.o stralloc.c
	$(HOSTCC) -Wall -O2 $(GAPS_REN) -c -o test/strlcpy_ixc.o strlcpy.c
	$(HOSTCC) -Wall -O2 $(GAPS_REN) -c -o test/gai_ixc.o gai.c
	$(HOSTCC) -Wall -O2 $(GAPS_REN) -c -o test/inet_pton_ixc.o inet_pton.c
	$(HOSTCC) -Wall -O2 $(GAPS_REN) -c -o test/inet_ntop_ixc.o inet_ntop.c
	$(HOSTCC) -Wall -O2 $(GAPS_REN) -o $@ test/libc_gaps_test.c test/stralloc_ixc.o \
	  test/strlcpy_ixc.o test/gai_ixc.o test/inet_pton_ixc.o test/inet_ntop_ixc.o

# the same test built for the Amiga against the repo's headers, no implicit declaration
# allowed, linked with libixcompat.a (link only; no rig)
test/libc_gaps_link: test/libc_gaps_test.c libixcompat.a $(INCDIR)/netdb.h $(INCDIR)/string.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -Werror=implicit-function-declaration -I$(INCDIR) $(CPPFLAGS) -o $@ test/libc_gaps_test.c libixcompat.a

# lockf on flock: compat's code under the ixc_ name against the host's flock (two
# descriptors of one file conflict on the host as on the Amiga)
test/lockf_test: test/lockf_test.c lockf.c
	$(HOSTCC) -Wall -O2 -DIXC_LOCKF=ixc_lockf -c -o test/lockf_ixc.o lockf.c
	$(HOSTCC) -Wall -O2 -o $@ test/lockf_test.c test/lockf_ixc.o

# the same test for the Amiga (-Dixc_lockf=lockf), repo headers, no implicit declaration
# allowed: fails to compile without the prototype, to link without libixcompat.a's lockf
test/lockf_link: test/lockf_test.c libixcompat.a $(INCDIR)/unistd.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -Werror=implicit-function-declaration -Dixc_lockf=lockf -I$(INCDIR) $(CPPFLAGS) -o $@ test/lockf_test.c libixcompat.a

# mkdtemp, statvfs and memstream (fmemopen, open_memstream): host builds compile the
# compat code under ixc_ names; the *_link builds are the Amiga tests against the repo
# headers and libixcompat.a (no implicit declarations, so a missing prototype or symbol fails)
test/mkdtemp_test: test/mkdtemp_test.c mkdtemp.c
	$(HOSTCC) -Wall -O2 -DIXC_MKDTEMP=ixc_mkdtemp -c -o test/mkdtemp_ixc.o mkdtemp.c
	$(HOSTCC) -Wall -O2 -o $@ test/mkdtemp_test.c test/mkdtemp_ixc.o
test/mkdtemp_link: test/mkdtemp_test.c libixcompat.a $(INCDIR)/stdlib.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -Werror=implicit-function-declaration -Dixc_mkdtemp=mkdtemp -I$(INCDIR) $(CPPFLAGS) -o $@ test/mkdtemp_test.c libixcompat.a
test/statvfs_test: test/statvfs_test.c statvfs.c
	$(HOSTCC) -Wall -O2 -DIXC_HOST -DIXC_STATVFS=ixc_statvfs -DIXC_FSTATVFS=ixc_fstatvfs -c -o test/statvfs_ixc.o statvfs.c
	$(HOSTCC) -Wall -O2 -DIXC_HOST -o $@ test/statvfs_test.c test/statvfs_ixc.o
test/statvfs_link: test/statvfs_test.c libixcompat.a $(INCDIR)/sys/statvfs.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -Werror=implicit-function-declaration -Dixc_statvfs=statvfs -Dixc_fstatvfs=fstatvfs -I$(INCDIR) $(CPPFLAGS) -o $@ test/statvfs_test.c libixcompat.a
test/memstream_test: test/memstream_test.c memstream.c
	$(HOSTCC) -Wall -O2 -DIXC_MEMSTREAM -c -o test/memstream_ixc.o memstream.c
	$(HOSTCC) -Wall -O2 -DIXC_MEMSTREAM -o $@ test/memstream_test.c test/memstream_ixc.o
test/memstream_link: test/memstream_test.c libixcompat.a $(INCDIR)/stdio.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -Werror=implicit-function-declaration -I$(INCDIR) $(CPPFLAGS) -o $@ test/memstream_test.c libixcompat.a

test/inet_host: test/inet_test.c
	$(HOSTCC) -Wall -O2 -o $@ test/inet_test.c

# the same test, built for the Amiga against the repo's headers and linked
# with libixcompat.a (link only; no rig)
test/inet_link: test/inet_test.c libixcompat.a $(INCDIR)/arpa/inet.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -I$(INCDIR) $(CPPFLAGS) -o $@ test/inet_test.c libixcompat.a

test/pthread_test: test/pthread_test.c pthread.c $(INCDIR)/pthread.h test/pthread_ixc.h
	$(HOSTCC) -Wall -O2 -include test/pthread_ixc.h -I$(INCDIR) -c -o test/pthread_ixc.o pthread.c
	$(HOSTCC) -Wall -O2 -include test/pthread_ixc.h -I$(INCDIR) -o $@ test/pthread_test.c test/pthread_ixc.o
test/wcwidth_test: test/wcwidth_test.c wcwidth.c $(VTCON)/engine/vtwidth.h
	$(HOSTCC) -Wall -O2 -I$(VTCON)/engine -o $@ test/wcwidth_test.c wcwidth.c

# a program's own definition of a C99 function wins over libixcompat's: each
# is its own archive member (link only; bebbo's gcc, as libixcompat.a)
test/own_c99_link: test/own_c99_link.c libixcompat.a
	$(AGCC) -mcrt=ixemul -O2 -Wall $(CPPFLAGS) -o $@ test/own_c99_link.c libixcompat.a

# "-lm" links sqrt, log2 and pow and the result has no _impure_ptr. -L. puts
# this directory's libm.a ahead of newlib's, as the installed one is
# (link only; bebbo's gcc). The fixed-up search order is asserted too: with
# libm.a installed in ixemul/lib, -print-file-name must name it first.
test/libm_link: test/libm_link.c test/libm_names.txt libm.a
	$(AGCC) -mcrt=ixemul -O2 -Wall -fno-builtin $(CPPFLAGS) -L. -o $@ test/libm_link.c -lm
	@if $(dir $(AGCC))m68k-amigaos-nm $@ | grep -q impure_ptr; then \
	  echo "FAIL: test/libm_link references _impure_ptr"; rm -f $@; exit 1; fi
	@$(dir $(AGCC))m68k-amigaos-nm $@ | awk '$$2 ~ /[TtWw]/ {print $$3}' | sort -u > $@.syms
	@missing=$$(while read n; do grep -qx "_$$n" $@.syms || echo $$n; done < test/libm_names.txt); \
	  if [ -n "$$missing" ]; then echo "FAIL: not linked: $$missing"; rm -f $@; exit 1; fi; \
	  echo "libm_link: $$(wc -l < test/libm_names.txt) C99 math symbols present, no _impure_ptr"

# no libm.a function branches back to its own entry (LIBFLAGS). Not run on
# libixcompat.a: newlib's tdelete recurses on purpose (_trecurse) and
# uclass.c's casemap loops back to its entry (a loop, not a call)
selfcall: libm.a
	OBJDUMP=$(dir $(AGCC))m68k-amigaos-objdump python3 -I ../tools/selfcall_check.py libm.a

# values of every function at the edges (0, -0, inf, nan, negative); built for
# the Amiga, run under vamos or on the machine (not part of "make test").
# Linked against this directory's libm.a by path: with a libm.a installed in
# ixemul/lib, -L. -lm picks the installed one and tests the old build
test/softcmp_test: test/softcmp_test.c
	$(AGCC) -mcrt=ixemul -m68000 -msoft-float -O2 -Wall -fno-builtin $(CPPFLAGS) -o $@ test/softcmp_test.c

test/libm_num: test/libm_num.c libm.a
	$(AGCC) -mcrt=ixemul -O2 -Wall -fno-builtin $(CPPFLAGS) -o $@ test/libm_num.c libm.a

# <math.h>'s C99 constants (compile only, against the repo's headers)
test/math_header.o: test/math_header.c $(INCDIR)/math.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -I$(INCDIR) $(CPPFLAGS) -c -o $@ test/math_header.c

# gcc's own include dir (with gcc's older math-68881.h) ahead of ixemul's, the
# order any C++ build needs: <math.h> must still bind to ixemul's copy.
AGCC16 ?= $(HOME)/opt/amiga16/bin/m68k-amigaos-gcc
test/math_68881_order.o: test/math_68881_order.c $(INCDIR)/math.h $(INCDIR)/math-68881.h
	$(AGCC16) -nostdinc -isystem $$($(AGCC16) -print-file-name=include) -isystem $(INCDIR) \
	  -m68020 -m68881 -O2 -Wall -Werror -c -o $@ test/math_68881_order.c

# <math.h> declares every name in test/libm_names.txt. -I../include comes
# first, ahead of the installed header; MATH_INC overrides the dir to run the
# test against another header (the pre-fix one, to see it fail).
MATH_INC ?= $(INCDIR)
test/math_c99.o: test/math_c99.c test/libm_names.txt $(MATH_INC)/math.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -fno-builtin -std=c99 -Werror=implicit-function-declaration -I$(MATH_INC) $(CPPFLAGS) -c -o $@ test/math_c99.c
test/math_c99_gnu89.o: test/math_c99.c test/libm_names.txt $(MATH_INC)/math.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -fno-builtin -std=gnu89 -Werror=implicit-function-declaration -I$(MATH_INC) $(CPPFLAGS) -c -o $@ test/math_c99.c

# getopt_long and pselect resolve from libixcompat.a (link only)
test/ixc_link: test/ixc_link.c libixcompat.a $(INCDIR)/getopt.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -I$(INCDIR) $(CPPFLAGS) -o $@ test/ixc_link.c libixcompat.a

test/inttypes_header.o: test/inttypes_header.c $(INCDIR)/inttypes.h
	$(AGCC) -mcrt=ixemul -O2 -Wall -Werror=format -I$(INCDIR) $(CPPFLAGS) -c -o $@ test/inttypes_header.c

spawnprobe: test/spawnprobe test/envprobe

# rig probe for fstatat (run from RAM:); linking it is part of 'make test'
fstatat_probe: test/fstatat_probe

test/fstatat_probe: test/fstatat_probe.c libixcompat.a
	$(AGCC) -mcrt=ixemul -O2 -Wall -Werror=implicit-function-declaration $(CPPFLAGS) -o $@ test/fstatat_probe.c test/legacy_stat.c libixcompat.a
# libixcompat.a by its path: the driver searches the SDK's lib (an older
# copy) before any -L given here
test/spawnprobe: test/spawnprobe.c libixcompat.a
	$(AGCC) -mcrt=ixemul -O2 -Wall $(CPPFLAGS) -o $@ test/spawnprobe.c libixcompat.a

test/envprobe: test/envprobe.c libixcompat.a
	$(AGCC) -mcrt=ixemul -O2 -Wall $(CPPFLAGS) -o $@ test/envprobe.c libixcompat.a

# FPU flavour, for programs compiled with -m68881: ixemul.library returns a
# double in d0/d1 and FPU code reads fp0 (fpret.py says more). fpu/lib holds
# libixcompat.a and libm.a compiled for the 68881; fpu/<flavour>/libc.a is
# the SDK's libc.a of that flavour with fpret.py's glue and an FPU rand48.o
# in place of the soft-float members. Installed in the libm020/libm881
# directories, which the drivers search for -m68881 and only then (gcc16
# since its LINK_CPU_SPEC took libm881 away from soft-float -m68040).
FPUFLAGS = -m68020 -m68881
FPU_LIBC_abs     = $(SDK)/lib/libc.a
FPU_LIBC_base16  = $(SDK)/lib/libb/libc.a
FPU_LIBC_base32  = $(SDK)/lib/libb32/libm020/libc.a
FPU_FLAGS_base16 = -fbaserel
FPU_FLAGS_base32 = -fbaserel32
FPU_DIR_abs      = libm020/libm881
FPU_DIR_base16   = libb/libm020/libm881
FPU_DIR_base32   = libb32/libm020/libm881
FPU_FLAVOURS     = abs base16 base32
FPRET = AGCC=$(AGCC) INCLUDE=$(INCDIR) python3 -I fpret.py

fpu: $(foreach f,$(FPU_FLAVOURS),fpu/$(f)/libc.a) fpu-lib

fpu/%/libc.a: fpret.py ../static/rand48.c $(INCDIR)/sys/syscall.def $(INCDIR)/math.h $(INCDIR)/stdlib.h $(INCDIR)/time.h
	rm -rf fpu/$* && mkdir -p fpu/$*/obj
	$(FPRET) check $(FPU_LIBC_$*)
	$(FPRET) gen fpu/$*/obj $*
	for s in fpu/$*/obj/*.s; do $(AGCC) $(FPUFLAGS) -c -o $${s%.s}.o $$s || exit 1; done
	$(AGCC) -mcrt=ixemul $(FPUFLAGS) $(FPU_FLAGS_$*) -O2 -Wall -I$(INCDIR) $(CPPFLAGS) -c -o fpu/$*/obj/rand48.o ../static/rand48.c
	cp $(FPU_LIBC_$*) $@.tmp
	$(XAR) rs $@.tmp fpu/$*/obj/*.o
	mv $@.tmp $@

# this Makefile again, in fpu/lib, with the 68881 flags and newlib's FPU archives
fpu-lib:
	mkdir -p fpu/lib
	$(MAKE) -C fpu/lib -f $(CURDIR)/Makefile SRCDIR=$(CURDIR) INCDIR=$(abspath $(INCDIR)) VTCON=$(VTCON) \
	  CPPFLAGS="$(FPUFLAGS) -D__NO_MATH_INLINES -I$(abspath $(INCDIR)) $(CPPFLAGS)" \
	  NEWLIBM=$(dir $(AGCC))../m68k-amigaos/lib/libm020/libm881/libm.a \
	  NEWLIBC=$(dir $(AGCC))../m68k-amigaos/lib/libm020/libm881/libc.a libixcompat.a libm.a
	OBJDUMP=$(dir $(AGCC))m68k-amigaos-objdump python3 -I ../tools/selfcall_check.py fpu/lib/libm.a

# an FPU program's strtod, pow, ldexp, drand48, round ... come from the FPU
# archives: each linked function hands its result over in fp0 (link only;
# test/fpret_test runs it on the Amiga). The archives go by path: the driver
# searches the installed ones first.
FPRET_FUNCS = strtod atof pow ldexp frexp modf difftime sqrt drand48 erand48 round log2
test/fpret_test: test/fpret_test.c fpu
	$(AGCC) -mcrt=ixemul $(FPUFLAGS) -O2 -Wall -fno-builtin $(CPPFLAGS) -o $@ test/fpret_test.c \
	  fpu/lib/libixcompat.a fpu/lib/libm.a fpu/abs/libc.a
	@$(dir $(AGCC))m68k-amigaos-objdump -d $@ > $@.dis
	$(FPRET) verify $@.dis $(FPRET_FUNCS) || { rm -f $@; exit 1; }

install: libixcompat.a libm.a fpu
	cp libixcompat.a $(SDK)/lib/libixcompat.a
	cp libm.a $(SDK)/lib/libm.a
	for f in $(FPU_FLAVOURS); do \
	  case $$f in abs) d=$(FPU_DIR_abs);; base16) d=$(FPU_DIR_base16);; base32) d=$(FPU_DIR_base32);; esac; \
	  mkdir -p $(SDK)/lib/$$d && cp fpu/$$f/libc.a fpu/lib/libixcompat.a fpu/lib/libm.a $(SDK)/lib/$$d/ || exit 1; done

clean:
	rm -rf fpu test/fpret_test test/fpret_test.dis $(OBJS) $(LIBM_OBJS) newlibwcs libixcompat.a libm.a newlibm test/libm_link test/softcmp_test test/wide_test test/wcwidth_test test/nums_test test/strptime_test test/pthread_test test/getline_test test/inet_test test/inet_host test/inet_link test/libc_gaps_test test/libc_gaps_link test/lockf_test test/lockf_link test/mkdtemp_test test/mkdtemp_link test/statvfs_test test/statvfs_link test/memstream_test test/memstream_link test/*_ixc.o test/spawnprobe test/envprobe test/fstatat_probe test/own_c99_link test/math_header.o test/math_68881_order.o test/math_c99.o test/math_c99_gnu89.o test/ixc_link test/inttypes_header.o
# clean must leave no object behind: a stale libm_sqrtf.o once survived it
# and kept a self-calling sqrtf in every rebuilt libm.a.
cleancheck: clean
	@left=$$(ls *.o test/*.o 2>/dev/null); if [ -n "$$left" ]; then echo "[ERROR] clean left: $$left"; exit 1; fi; echo "[OK] clean removes every object"

.PHONY: tables test spawnprobe install clean selfcall cleancheck fpu fpu-lib
