AC_PREREQ([2.69])
AC_INIT([areaconv], [1.0], [alex@example.org])
AC_CONFIG_SRCDIR([src/areaconv.c])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_MACRO_DIRS([m4])
AM_INIT_AUTOMAKE([foreign subdir-objects])
AC_USE_SYSTEM_EXTENSIONS
AC_PROG_CC
AM_PROG_AR
LT_INIT([disable-static])

AM_GNU_GETTEXT_VERSION([0.21])
AM_GNU_GETTEXT([external])

AC_PATH_PROG([DOXYGEN], [doxygen])
AC_CONFIG_FILES([Makefile src/Makefile tests/Makefile po/Makefile.in])
AC_OUTPUT
