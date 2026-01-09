#pragma once

#include "hittable.h"
#include "color.h"

class material
{
public:
	virtual ~material() = default;

	virtual bool scatter(const ray& r_in, const hit_record& rec, color& atten, ray& scattered) const
	{
		return false;
	}
};

class lambertian : public material
{
public:
	lambertian(const color& albedo) : albedo(albedo) {}

	bool scatter(const ray& r_in, const hit_record& rec, color& atten, ray& scattered) const override
	{
		auto scatter_dir = rec.nrm + random_unit_vector();

		if(scatter_dir.near_zero())
			scatter_dir = rec.nrm;

		scattered = ray(rec.p, scatter_dir);
		atten = albedo;
		return true;
	}

private:
	color albedo;
};

class metal : public material
{
public:
	metal(const color& albedo, double fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {}

	bool scatter(const ray& r_in, const hit_record& rec, color& atten, ray& scattered) const override
	{
		vec3 reflected = reflect(r_in.direction(), rec.nrm);
		reflected = unit_vector(reflected) + (random_unit_vector() * fuzz);
		scattered = ray(rec.p, reflected);
		atten = albedo;
		return dot(scattered.direction(), rec.nrm) > 0;
	}

private:
	color albedo;
	double fuzz;
};

class dielectric : public material
{
public:
	dielectric(double refr_idx) : refr_idx(refr_idx) {}

	bool scatter(const ray& r_in, const hit_record& rec, color& atten, ray& scattered) const override
	{
		atten = color(1, 1, 1);
		double ri = rec.front_face ? (1 / refr_idx) : refr_idx;

		vec3 unit_dir = unit_vector(r_in.direction());
		double cos_theta = std::fmin(dot(-unit_dir, rec.nrm), 1);
		double sin_theta = std::sqrt(1 - cos_theta * cos_theta);

		bool cannot_refract = ri * sin_theta > 1;
		vec3 dir;

		if(cannot_refract || reflectance(cos_theta, ri) > random_double())
			dir = reflect(unit_dir, rec.nrm);
		else
			dir = refract(unit_dir, rec.nrm, ri);

		scattered = ray(rec.p, dir);
		return true;
	}

private:
	double refr_idx;

	static double reflectance(double cosine, double refraction_idx)
	{
		auto r0 = (1 - refraction_idx) / (1 + refraction_idx);
		r0 = r0 * r0;
		return r0 + (1 - r0) * std::pow((1 - cosine), 5);
	}
};