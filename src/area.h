/** @file area.h
 * @brief Conversion between common area units.
 */
#ifndef AREACONV_AREA_H
#define AREACONV_AREA_H

#ifdef __cplusplus
extern "C" {
#endif

/** Supported units of area. */
enum area_unit {
  AREA_MM2,
  AREA_CM2,
  AREA_M2,
  AREA_KM2,
  AREA_ARE,
  AREA_HECTARE,
  AREA_ACRE,
  AREA_FT2,
  AREA_UNIT_COUNT
};

/** Convert an amount between area units.
 * @param value Input value.
 * @param from Source unit.
 * @param to Destination unit.
 * @param result Receives the converted value.
 * @return 0 on success, -1 for an invalid unit or null result pointer.
 */
int area_convert(double value, enum area_unit from, enum area_unit to,
                 double *result);

/** Parse a unit code such as "m2" or "acre".
 * @return Unit enum value, or -1 if the code is unknown.
 */
int area_parse_unit(const char *code);

/** Return the canonical command-line code for a unit. */
const char *area_unit_code(enum area_unit unit);

#ifdef __cplusplus
}
#endif

#endif
