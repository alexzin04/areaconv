#include "area.h"

#include <errno.h>
#include <getopt.h>
#include <libintl.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define _(message) gettext(message)

static void print_help(FILE *stream, const char *program) {
  fprintf(stream, _("Usage: %s VALUE FROM TO\n"), program);
  fprintf(stream, _("Convert area between supported units.\n\n"));
  fprintf(stream, _("Options:\n"));
  fprintf(stream, _("  -h, --help       show this help and exit\n"));
  fprintf(stream, _("  -V, --version    show version and exit\n\n"));
  fprintf(stream, _("Units: mm2 cm2 m2 km2 a ha acre ft2\n"));
}

int main(int argc, char **argv) {
  static const struct option options[] = {
      {"help", no_argument, NULL, 'h'},
      {"version", no_argument, NULL, 'V'},
      {NULL, 0, NULL, 0}};
  int option;
  char *end;
  double value;
  double result;
  int from;
  int to;

  setlocale(LC_ALL, "");
  bindtextdomain("areaconv", LOCALEDIR);
  textdomain("areaconv");

  while ((option = getopt_long(argc, argv, "hV", options, NULL)) != -1) {
    if (option == 'h') {
      print_help(stdout, argv[0]);
      return 0;
    }
    if (option == 'V') {
      puts("areaconv 1.0");
      return 0;
    }
    print_help(stderr, argv[0]);
    return 2;
  }

  if (argc - optind != 3) {
    fprintf(stderr, _("Error: expected VALUE FROM TO. Try --help.\n"));
    return 2;
  }

  errno = 0;
  value = strtod(argv[optind], &end);
  if (errno != 0 || end == argv[optind] || *end != '\0' || !isfinite(value)) {
    fprintf(stderr, _("Error: invalid number: %s\n"), argv[optind]);
    return 2;
  }

  from = area_parse_unit(argv[optind + 1]);
  to = area_parse_unit(argv[optind + 2]);
  if (from < 0 || to < 0) {
    fprintf(stderr, _("Error: unknown unit. Try --help.\n"));
    return 2;
  }

  if (area_convert(value, (enum area_unit)from, (enum area_unit)to,
                   &result) != 0) {
    fprintf(stderr, _("Error: conversion failed.\n"));
    return 2;
  }

  printf("%.10g %s = %.10g %s\n", value, area_unit_code((enum area_unit)from),
         result, area_unit_code((enum area_unit)to));
  return 0;
}
