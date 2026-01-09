#pragma once

#include <thread>
#include "hittable.h"
#include "hittable_list.h"


extern int thread_count;
extern std::thread threads_manager;

void threads_init();
void threads_start(hittable_list* world);
void threads_start_manager(hittable_list* world);
void thread_progress_cb(int thread_id, float progress);
void thread_payload(int thread_id, const hittable_list* world, int rand_seed, int** result, int* ressize);