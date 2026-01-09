#include <chrono>
#include <fstream>
#include <Windows.h>
#include <windowsx.h>
#include <CommCtrl.h>
#include "threads.h"
#include "rtsimple.h"
#include "camera.h"
#include "window.h"
#include "settings.h"
#include "util.h"


int thread_count = 0;
std::thread threads_manager;
std::chrono::system_clock::time_point start;

void threads_init()
{
	thread_count = std::thread::hardware_concurrency();
}

void threads_start(hittable_list* world)
{
	threads_manager = std::thread(threads_start_manager, world);
}

void threads_start_manager(hittable_list* world)
{
	start = std::chrono::system_clock::now();

	std::vector<std::thread> threads(thread_count);
	std::vector<int*> bufs(thread_count, nullptr);
	std::vector<int> bufsizes(thread_count, 0);
	for (int i = 0; i < thread_count; i++)
		threads[i] = std::thread(thread_payload, i, world, rand(), &bufs[i], &bufsizes[i]);

	for (int i = 0; i < thread_count; i++)
		if (threads[i].joinable())
			threads[i].join();

	int w = max(1, (int)settings_cam_width.val);
	int h = max(1, bufsizes[0] / w / 3 / sizeof(int));

	for (int i = 0; i < bufsizes[0] / sizeof(int); i++)
	{
		for (int j = 1; j < thread_count; j++)
			bufs[0][i] += bufs[j][i];

		bufs[0][i] /= thread_count;
	}

	auto end = std::chrono::system_clock::now();
	std::chrono::duration<double> time_elapsed = end - start;

	wchar_t wnd_title[256];
	swprintf_s(wnd_title, 256, L"raytracing_simple: Last render took %.4g seconds", time_elapsed.count());
	SetWindowText(wnd, wnd_title);

	HDC dc_bmp = CreateCompatibleDC(GetDC(wnd));
	HDC dc_wnd_bmp = CreateCompatibleDC(dc_bmp);

	BYTE* pvBits = nullptr;
	BITMAPINFO bmi = {0};
	bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
	bmi.bmiHeader.biWidth = w;
	bmi.bmiHeader.biHeight = -h;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biBitCount = 24;
	bmi.bmiHeader.biCompression = BI_RGB;
	bmi.bmiHeader.biSizeImage = w * h * 3;
	bmi.bmiHeader.biClrUsed = 0;
	bmi.bmiHeader.biClrImportant = 0;
	HBITMAP bmp = CreateDIBSection(dc_bmp, &bmi, DIB_RGB_COLORS, (void**)&pvBits, NULL, 0);
	if(!bmp)
	{
		MessageBox(NULL, L"Couldn't create bitmap", L"Error", MB_OK | MB_ICONERROR);
		return;
	}
	GdiFlush();
	for(int i = 0; i < w; i++)
		for(int j = 0; j < h; j++)
		{
			pvBits[j * w * 3 + i * 3] = bufs[0][j * w * 3 + i * 3 + 2];
			pvBits[j * w * 3 + i * 3 + 1] = bufs[0][j * w * 3 + i * 3 + 1];
			pvBits[j * w * 3 + i * 3 + 2] = bufs[0][j * w * 3 + i * 3];
		}
	
	HGDIOBJ old_obj = SelectObject(dc_bmp, bmp);
	//HBITMAP bmp_wnd = CreateCompatibleBitmap(dc_wnd_bmp, WND_IMG_WIDTH, WND_IMG_HEIGHT);

	BYTE* pvWndBits = nullptr;
	BITMAPINFO bmi_wnd = { 0 };
	bmi_wnd.bmiHeader.biSize = sizeof(bmi_wnd.bmiHeader);
	bmi_wnd.bmiHeader.biWidth = WND_IMG_WIDTH;
	bmi_wnd.bmiHeader.biHeight = -WND_IMG_HEIGHT;
	bmi_wnd.bmiHeader.biPlanes = 1;
	bmi_wnd.bmiHeader.biBitCount = 24;
	bmi_wnd.bmiHeader.biCompression = BI_RGB;
	bmi_wnd.bmiHeader.biSizeImage = WND_IMG_WIDTH * WND_IMG_HEIGHT * 3;
	bmi_wnd.bmiHeader.biClrUsed = 0;
	bmi_wnd.bmiHeader.biClrImportant = 0;
	HBITMAP bmp_wnd = CreateDIBSection(dc_wnd_bmp, &bmi_wnd, DIB_RGB_COLORS, (void**)&pvWndBits, NULL, 0);
	if (!bmp_wnd)
	{
		MessageBox(NULL, L"Couldn't create window bitmap", L"Error", MB_OK | MB_ICONERROR);
		return;
	}

	HGDIOBJ old_obj_wnd = SelectObject(dc_wnd_bmp, bmp_wnd);
	SetStretchBltMode(dc_bmp, COLORONCOLOR);
	SetStretchBltMode(dc_wnd_bmp, COLORONCOLOR);
	BOOL stretch_res = StretchBlt(dc_wnd_bmp, 0, 0, WND_IMG_WIDTH, WND_IMG_HEIGHT, dc_bmp, 0, 0, w, h, SRCCOPY);
	if (!stretch_res)
		MessageBox(NULL, L"Stretch failed", L"Error", MB_OK | MB_ICONERROR);

	SelectObject(dc_bmp, old_obj);
	SelectObject(dc_wnd_bmp, old_obj_wnd);

	DeleteDC(dc_bmp);
	DeleteDC(dc_wnd_bmp);

	SendMessage(wnd_image, STM_SETIMAGE, (WPARAM)IMAGE_BITMAP, (LPARAM)bmp_wnd);

	save_image(L"raytracing_simple_render.png", bmp);

	Button_Enable(btn_start, true);
}

void thread_progress_cb(int thread_id, float progress)
{
	SendMessage(progress_bars[thread_id], PBM_SETPOS, (WPARAM)(int)(progress * 100), 0);
}

void thread_payload(int thread_id, const hittable_list* world, int rand_seed, int** result, int* ressize)
{
	srand(rand_seed);

	camera cam;

	cam.thread_id = thread_id;

	cam.width = max(1, (int)settings_cam_width.val);
	cam.spp = max(1, (int)settings_cam_samples.val);
	cam.max_depth = 50;

	cam.vfov = settings_cam_fov.val;
	cam.pos = point3(settings_cam_x.val, settings_cam_y.val, settings_cam_z.val);
	cam.lookat = point3(0, 0, 0);

	cam.defocus_angle = settings_cam_def_angle.val;
	cam.focus_dist = settings_cam_foc_dist.val;

	cam.render(world);

	*result = cam.result;
	*ressize = cam.ressize;

	SendMessage(progress_bars[thread_id], PBM_SETPOS, (WPARAM)100, 0);
}