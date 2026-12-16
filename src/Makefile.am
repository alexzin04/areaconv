lib_LTLIBRARIES = libarea.la
libarea_la_SOURCES = area.c area.h
libarea_la_LDFLAGS = -version-info 0:0:0 -no-undefined
include_HEADERS = area.h

bin_PROGRAMS = areaconv
areaconv_SOURCES = areaconv.c
AM_CPPFLAGS = -I$(top_builddir) -DLOCALEDIR='"$(localedir)"'
AM_CFLAGS = -std=c99 -Wall -Wextra -Wpedantic
areaconv_LDADD = libarea.la $(LIBINTL)

