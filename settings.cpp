#include "settings.h"

setting_t settings_cam_x = {1002, 13};
setting_t settings_cam_y = {1003, 2};
setting_t settings_cam_z = {1004, 3};
setting_t settings_cam_width = {1005, 800};
setting_t settings_cam_fov = {1006, 20};
setting_t settings_cam_def_angle = {1007, .6};
setting_t settings_cam_foc_dist = {1008, 10};
setting_t settings_cam_samples = {1009, 2};

setting_t* settings[] =
{
	&settings_cam_x, &settings_cam_y, &settings_cam_z,
	&settings_cam_width, &settings_cam_fov, &settings_cam_def_angle,
	&settings_cam_foc_dist, &settings_cam_samples
};
int settings_count = 8;