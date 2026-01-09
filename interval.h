#pragma once

#include "rtsimple.h"

class interval
{
public:
	double minv, maxv;

	interval() : minv(+infinity), maxv(-infinity) {}

	interval(double minv, double maxv) : minv(minv), maxv(maxv) {}

	double size() const { return maxv - minv; }

	bool contains(double x) const { return minv <= x && x <= maxv; }

	bool surrounds(double x) const { return minv < x && x < maxv; }

	double clamp(double x) const
	{
		if(x < minv) return minv;
		if(x > maxv) return maxv;
		return x;
	}

	static const interval empty, universe;
};