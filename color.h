#pragma once

#include "interval.h"
#include "vec3.h"

using color = vec3;

inline double lin_to_gamma(double lin)
{
	if(lin > 0)
		return std::sqrt(lin);

	return 0;
}

void write_color(int* buf, int w, int x, int y, const color& pc);