#include <Windows.h>
#include <thread>
#include <chrono>
#include <ctime>
#include "rtsimple.h"
#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"
#include "camera.h"
#include "window.h"


int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	threads_init();

	hittable_list world;

	auto mat_ground = make_shared<lambertian>(color(.5, .5, .5));
	world.add(make_shared<sphere>(point3(0, -1000, 0), 1000, mat_ground));

	for (int a = -11; a < 11; a++)
		for (int b = -11; b < 11; b++)
		{
			auto choose_mat = random_double();
			point3 center(a + random_double() * .9, .2, b + random_double() * .9);

			if ((center - point3(4, .2, 0)).length() > .9)
			{
				shared_ptr<material> mat_sphere;

				if (choose_mat < .8)
				{
					auto albedo = color::random() * color::random();
					mat_sphere = make_shared<lambertian>(albedo);
					world.add(make_shared<sphere>(center, .2, mat_sphere));
				}
				else if (choose_mat < .95)
				{
					auto albedo = color::random(.5, 1);
					auto fuzz = random_double(0, .5);
					mat_sphere = make_shared<metal>(albedo, fuzz);
					world.add(make_shared<sphere>(center, .2, mat_sphere));
				}
				else
				{
					mat_sphere = make_shared<dielectric>(1.5);
					world.add(make_shared<sphere>(center, .2, mat_sphere));
				}
			}
		}

	auto mat1 = make_shared<dielectric>(1.5);
	world.add(make_shared<sphere>(point3(0, 1, 0), 1, mat1));

	auto mat2 = make_shared<lambertian>(color(.4, .2, .1));
	world.add(make_shared<sphere>(point3(-4, 1, 0), 1, mat2));

	auto mat3 = make_shared<metal>(color(.7, .6, .5), 0);
	world.add(make_shared<sphere>(point3(4, 1, 0), 1, mat3));


	create_window(hInstance, nCmdShow, &world);

	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}