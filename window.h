#pragma once

#include "hittable.h"
#include "hittable_list.h"

#define WND_IMG_WIDTH 800
#define WND_IMG_HEIGHT 450

extern HWND wnd;
extern HWND btn_start;
extern HWND* progress_bars;
extern HWND wnd_image;

void create_window(HINSTANCE hInstance, int nCmdShow, hittable_list* in_world);