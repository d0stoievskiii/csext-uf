#pragma once

#include <math.h>
#include <stdlib.h>
#include "../util/mat.h"

#define Assert(_exp) ((void)0)

#define FASTSQRT(x) (sqrt)(x)

#define M_PI 3.14159265358979323846

#define M_PI_F ((float)(M_PI))

#define M_PHI 1.61803398874989484820

#define RAD2DEF(x) ((float)(x) * (float)(180.f/M_PI_F))

#define DEG2RAD(x) ((float)(x) * (float)(M_PI_F/180.f))

enum {
	PITCH = 0,
	YAW,
	ROLL
};
