#include "area.h"

#include <math.h>
#include <stdio.h>

static int close_to(double actual, double expected) {
  return fabs(actual - expected) <= 1e-8 * fmax(1.0, fabs(expected));
}

int main(void) {
  double result;
  int i;
  for (i = 0; i < AREA_UNIT_COUNT; i++) {
    if (area_convert(1.0, (enum area_unit)i, AREA_M2, &result) != 0 ||
        !close_to(result, (double[]){0.000001, 0.0001, 1.0, 1000000.0,
                                    100.0, 10000.0, 4046.8564224,
                                    0.09290304}[i])) {
      fprintf(stderr, "unit-to-square-metre conversion failed for %d\n", i);
      return 1;
    }
  }
  if (area_convert(1.0, AREA_ACRE, AREA_HECTARE, &result) != 0 ||
      !close_to(result, 0.40468564224)) {
    fputs("acre-to-hectare conversion failed\n", stderr);
    return 1;
  }
  if (area_parse_unit("acre") != AREA_ACRE || area_parse_unit("bad") != -1 ||
      area_unit_code(AREA_FT2) == NULL || area_unit_code(AREA_UNIT_COUNT) != NULL) {
    fputs("unit parsing or naming failed\n", stderr);
    return 1;
  }
  if (area_convert(1.0, AREA_M2, AREA_FT2, NULL) == 0 ||
      area_convert(1.0, (enum area_unit)-1, AREA_M2, &result) == 0) {
    fputs("invalid conversion arguments were accepted\n", stderr);
    return 1;
  }
  puts("all area conversion tests passed");
  return 0;
}
