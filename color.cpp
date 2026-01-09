#include "color.h"


void write_color(int* buf, int w, int x, int y, const color& pc)
{
	auto r = pc.x();
	auto g = pc.y();
	auto b = pc.z();

	r = lin_to_gamma(r);
	g = lin_to_gamma(g);
	b = lin_to_gamma(b);

	static const interval intensity(.0, .999);
	int rbyte = int(256 * intensity.clamp(r));
	int gbyte = int(256 * intensity.clamp(g));
	int bbyte = int(256 * intensity.clamp(b));

	int ofs = (w * y + x) * 3;
	buf[ofs] = rbyte;
	buf[ofs + 1] = gbyte;
	buf[ofs + 2] = bbyte;
}