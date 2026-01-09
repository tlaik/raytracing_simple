#pragma once

#include <cstdlib>
#include <memory>
#include "vec3.h"
#include "ray.h"
#include "interval.h"

using std::make_shared;
using std::shared_ptr;

class material;

class hit_record
{
public:
	point3 p;
	vec3 nrm;
	shared_ptr<material> mat;
	double t = 0;
	bool front_face = true;

	void set_face_normal(const ray& r, const vec3& outward_nrm)
	{
		front_face = dot(r.direction(), outward_nrm) < 0;
		nrm = front_face ? outward_nrm : -outward_nrm;
	}
};

class hittable
{
public:
	virtual ~hittable() = default;

	virtual bool hit(const ray& r, interval ray_t, hit_record& rec) const = 0;
};