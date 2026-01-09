#pragma once

#include <Windows.h>

typedef struct setting
{
	INT_PTR id;
	float val;
	HWND wnd;
} setting_t;

extern setting_t settings_cam_x;
extern setting_t settings_cam_y;
extern setting_t settings_cam_z;
extern setting_t settings_cam_width;
extern setting_t settings_cam_fov;
extern setting_t settings_cam_def_angle;
extern setting_t settings_cam_foc_dist;
extern setting_t settings_cam_samples;

extern setting_t* settings[];
extern int settings_count;