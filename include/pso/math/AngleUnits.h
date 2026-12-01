#ifndef PSO_MATH_ANGLE_UNITS_H
#define PSO_MATH_ANGLE_UNITS_H

// Angles are integers with 0x10000 units per turn.
#define ANGLE_DEGREES(degrees) ((degrees) * 0x10000 / 360)

// Radians to angle units: 32768 / pi, with the game's float pi (3.141592f).
#define RADIANS_TO_ANGLE (32768.0 / 3.141592f)
// Angle units to radians: pi / 32768, with the same float pi.
#define ANGLE_TO_RADIANS (3.141592f / 32768.0)

// Degrees to angle units: 0x10000 / 360, as the game's float.
#define DEGREES_TO_ANGLE (65536.0f / 360)
// Angle units to degrees: 360 / 0x10000.
#define ANGLE_TO_DEGREES (360.0 / 0x10000)

#endif
