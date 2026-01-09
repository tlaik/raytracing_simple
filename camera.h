#pragma once

#include <memory>
#include "hittable.h"
#include "material.h"
#include "threads.h"
#include "color.h"

class camera
{
public:
	int thread_id = 0;
	int width = 640;
	double aspect_ratio = 16.0 / 9.0;
	int spp = 34;
	int max_depth = 50;

	double vfov = 90;
	point3 pos = point3(0, 0, 0);
	point3 lookat = point3(0, 0, -1);
	vec3 vup = vec3(0, 1, 0);

	double defocus_angle = 0;
	double focus_dist = 10;

	int* result = nullptr;
	int ressize = 0;
	int last_pixel = -1;
	float last_progress = 0;

	void render(const hittable* world)
	{
		init();

		for (int j = 0; j < height; j++)
		{
			for (int i = 0; i < width; i++)
			{
				auto ploc = pzero + (i * pdu) + (j * pdv);
				auto raydir = ploc - campos;

				color pcol;
				for(int sample = 0; sample < spp; sample++)
				{
					ray r = get_ray(i, j);
					pcol += ray_color(r, max_depth, world);
				}
				write_color(result, width, i, j, pcol * pixel_samples_scale);
				last_pixel++;
				float progress = (float)last_pixel / (width * height);
				if(progress - last_progress >= .025f || last_pixel + 1 == width * height)
				{
					thread_progress_cb(thread_id, progress);
					last_progress = progress;
				}
			}
		}
	}

private:
	int height = 0;
	double pixel_samples_scale = 1;
	point3 campos;
	point3 pzero;
	vec3 pdu;
	vec3 pdv;
	vec3 u, v, w;
	vec3 defocus_disk_u;
	vec3 defocus_disk_v;

	void init()
	{
		height = int(width / aspect_ratio);
		height = height < 1 ? 1 : height;

		pixel_samples_scale = 1. / spp;

		campos = pos;

		auto theta = deg_to_rad(vfov);
		auto halfheight = std::tan(theta * .5);
		auto vph = 2 * halfheight * focus_dist;
		auto vpw = vph * (double(width) / height);

		w = unit_vector(pos - lookat);
		u = unit_vector(cross(vup, w));
		v = cross(w, u);

		auto vpu = u * vpw;
		auto vpv = -v * vph;

		pdu = vpu / width;
		pdv = vpv / height;

		auto vp_upper_left = campos - w * focus_dist - vpu * .5 - vpv * .5;
		pzero = vp_upper_left + (pdu + pdv) * .5;

		auto defocus_radius = focus_dist * std::tan(deg_to_rad(defocus_angle * .5));
		defocus_disk_u = u * defocus_radius;
		defocus_disk_v = v * defocus_radius;

		if(result)
			free(result);

		ressize = width * height * 3 * sizeof(int);
		result = (int*)malloc(ressize);
	}

	ray get_ray(int i, int j) const
	{
		auto offset = sample_square();
		auto pixel_sample = pzero +
			((i + offset.x()) * pdu) +
			((j + offset.y()) * pdv);

		auto ray_origin = defocus_angle <= 0 ? campos : defocus_disk_sample();
		auto ray_dir = pixel_sample - ray_origin;

		return ray(ray_origin, ray_dir);
	}

	vec3 sample_square() const
	{
		return vec3(random_double() - .5, random_double() - .5, 0);
	}

	point3 defocus_disk_sample() const
	{
		auto p = random_in_unit_disk();
		return campos + (p[0] * defocus_disk_u) + (p[1] * defocus_disk_v);
	}

	color ray_color(const ray& r, int depth, const hittable* world) const
	{
		if(depth <= 0)
			return color(0, 0, 0);

		hit_record rec;

		if (world->hit(r, interval(0.001, infinity), rec))
		{
			ray scattered;
			color atten;
			if(rec.mat->scatter(r, rec, atten, scattered))
				return ray_color(scattered, depth - 1, world) * atten;
			return color(0, 0, 0);
		}

		vec3 unit_dir = unit_vector(r.direction());
		auto a = (unit_dir.y() + 1.0) * .5;
		return color(.5, .7, 1.) * a + color(1, 1, 1) * (1 - a);
	}
};