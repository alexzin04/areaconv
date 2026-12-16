#include "area.h"

#include <stddef.h>
#include <string.h>

/* Conversion factors to square metres. */
static const double square_metres[AREA_UNIT_COUNT] = {
    0.000001, 0.0001, 1.0, 1000000.0, 100.0, 10000.0,
    4046.8564224, 0.09290304};

static const char *const unit_codes[AREA_UNIT_COUNT] = {
    "mm2", "cm2", "m2", "km2", "a", "ha", "acre", "ft2"};

int area_convert(double value, enum area_unit from, enum area_unit to,
                 double *result) {
  if (result == NULL || from < 0 || from >= AREA_UNIT_COUNT || to < 0 ||
      to >= AREA_UNIT_COUNT)
    return -1;

  *result = value * square_metres[from] / square_metres[to];
  return 0;
}

int area_parse_unit(const char *code) {
  int i;

  if (code == NULL)
    return -1;
  for (i = 0; i < AREA_UNIT_COUNT; i++)
    if (strcmp(code, unit_codes[i]) == 0)
      return i;
  return -1;
}

const char *area_unit_code(enum area_unit unit) {
  if (unit < 0 || unit >= AREA_UNIT_COUNT)
    return NULL;
  return unit_codes[unit];
}
