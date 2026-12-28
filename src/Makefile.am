EXTRA_DIST = cwwx.manifest cwcli.svg cwcurses.svg cwwx.svg cwcli.ico cwcurses.ico cwwx.ico getopt_long_only.c vvv.c buildinfo.h

bin_PROGRAMS = cwcli

if COMPILE_CURSES
bin_PROGRAMS += cwcurses
cwcurses_SOURCES = cwcurses.c play.c conf.c cwstudio.h
cwcurses_LDADD = libcwgen.a $(PTHREAD_LIBS) $(CURSES_LIB)
if HAVE_WINDRES
cwcurses_SOURCES += cwcurses-res.rc
endif
endif

if COMPILE_WX
bin_PROGRAMS += cwwx
cwwx_SOURCES = cwwx.cc
cwwx_CPPFLAGS = $(WX_CPPFLAGS)
cwwx_LDADD = play.o conf.o libcwgen.a $(WX_LIBS)
if HAVE_WINDRES
cwwx_SOURCES += cwwx-res.rc
endif
endif


cwcli_SOURCES = cwcli.c play.c cwstudio.h
cwcli_LDADD = libcwgen.a $(PTHREAD_LIBS) $(CURSES_LIB)


#AM_CFLAGS = -static-libgcc
#AM_CXXFLAGS =  -static-libgcc -static-libstdc++

noinst_LIBRARIES        = libcwgen.a
libcwgen_a_SOURCES        = fft.c morse.c noise.c random.c sound.c wav.c mp3.c words.c calls.c init.c cwgen.h
#libcwgen_a_LDFLAGS		  = -shared
#libcwgen_a_LIBADD        = -lm -lwinmm

if HAVE_WINDRES
cwcli_SOURCES += cwcli-res.rc
endif

.rc.o:
	$(WINDRES) $^ -o $@

.PHONY: FORCE

if GIT_BUILDING

BUILT_SOURCES = build.h
CLEANFILES = build.h.tmp

build.h: FORCE
	@{ \
	    echo '#define GIT_VERSION "'`git describe --tags --always --dirty 2>/dev/null || echo unknown`'"'; \
	    echo '#define BUILD_MOMENT "'`date -u +%Y%m%d%H%M%SZ`'"'; \
	} > build.h.tmp
	@cmp -s build.h.tmp build.h || mv build.h.tmp build.h
	@rm -f build.h.tmp

endif
