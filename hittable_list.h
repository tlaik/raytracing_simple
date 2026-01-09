#pragma once

#include <vector>
#include "hittable.h"

class hittable_list : public hittable
{
public:
	std::vector<shared_ptr<hittable>> objects;

	hittable_list() {}
	hittable_list(shared_ptr<hittable> object) { add(object); }

	void clear() { objects.clear(); }

	void add(shared_ptr<hittable> object) { objects.push_back(object); }

	bool hit(const ray& r, interval ray_t, hit_record& rec) const override
	{
		hit_record tmp_rec;
		bool hit_anything = false;
		auto closest_so_far = ray_t.maxv;

		for(const auto& object : objects)
		{
			if(object->hit(r, interval(ray_t.minv, closest_so_far), tmp_rec))
			{
				hit_anything = true;
				closest_so_far = tmp_rec.t;
				rec = tmp_rec;
			}
		}

		return hit_anything;
	}
};