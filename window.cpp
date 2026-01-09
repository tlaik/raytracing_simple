#include <Windows.h>
#include <CommCtrl.h>
#include <Uxtheme.h>
#include <windowsx.h>
#include <cstdlib>
#include "window.h"
#include "settings.h"
#include "threads.h"

#define BTN_START   1001

HWND wnd = nullptr;
HWND btn_start = nullptr;
HWND* progress_bars = nullptr;
HWND wnd_image = nullptr;

hittable_list* world = nullptr;

wchar_t* float_to_wstr(float val)
{
    wchar_t buf[64];
    int char_num = swprintf_s(buf, 64, L"%g", val);

    wchar_t* ret = (wchar_t*)malloc((char_num + 1) * sizeof(wchar_t));
    if(!ret)
        return NULL;
    memcpy(ret, buf, (char_num + 1) * sizeof(wchar_t));
    ret[char_num] = L'\0';

    return ret;
}

float wstr_to_float(wchar_t* str)
{
    float ret;
    swscanf_s(str, L"%f", &ret);

    return ret;
}

LRESULT CALLBACK WndProc(HWND wnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
        case WM_COMMAND:
            if(HIWORD(wParam) == EN_CHANGE)
            {
                for(int i = 0; i < settings_count; i++)
                    if(settings[i]->id == LOWORD(wParam))
                    {
                        wchar_t wnd_text[64];
                        GetWindowText(settings[i]->wnd, wnd_text, 64);
                        settings[i]->val = wstr_to_float(wnd_text);
                        break;
                    }
            }
            else if(HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == BTN_START)
            {
                Button_Enable(btn_start, false);
                if(threads_manager.joinable())
                    threads_manager.detach();
                threads_start(world);
            }
            return 0;
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;
    }

    return DefWindowProcW(wnd, msg, wParam, lParam);
}

void create_window(HINSTANCE hInstance, int nCmdShow, hittable_list* in_world)
{
    WNDCLASSW wc;

    world = in_world;
    InitCommonControls();

    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.lpszClassName = L"Window";
    wc.hInstance = hInstance;
    wc.hbrBackground = GetSysColorBrush(COLOR_3DFACE);
    wc.lpszMenuName = NULL;
    wc.lpfnWndProc = WndProc;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);

    RegisterClassW(&wc);
    wnd = CreateWindowW(wc.lpszClassName, L"raytracing_simple", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        50, 50, 1180, max(580, 100 + thread_count * 30), NULL, NULL, hInstance, NULL);

    btn_start = CreateWindow(L"BUTTON", L"Start", WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON |
        WS_VISIBLE, 10, 10, 300, 25, wnd, (HMENU)BTN_START,
        (HINSTANCE)GetWindowLongPtr(wnd, GWLP_HINSTANCE), NULL);

    progress_bars = (HWND*)malloc(thread_count * sizeof(HWND));
    if(!progress_bars)
        ExitProcess(0);
    for(int i = 0; i < thread_count; i++)
    {
        progress_bars[i] = CreateWindow(PROGRESS_CLASS, L"Progress", WS_CHILD | WS_VISIBLE,
            10, 50 + i * 30, 300, 20, wnd, NULL,
            (HINSTANCE)GetWindowLongPtr(wnd, GWLP_HINSTANCE), NULL);
    }

    int edit_x = 340;
#define SETTINGS_CTRL(label, set) \
    CreateWindow(L"STATIC", label, WS_CHILD | WS_VISIBLE, \
        edit_x, 10, 150, 15, wnd, NULL, \
        (HINSTANCE)GetWindowLongPtr(wnd, GWLP_HINSTANCE), NULL); \
    set.wnd = CreateWindow(L"EDIT", NULL, WS_CHILD | WS_VISIBLE | WS_BORDER, \
        edit_x, 30, 70, 20, wnd, (HMENU)set.id, \
        (HINSTANCE)GetWindowLongPtr(wnd, GWLP_HINSTANCE), NULL); \
    SetWindowText(set.wnd, float_to_wstr(set.val)); \
    edit_x += 80;

    SETTINGS_CTRL(L"Cam X", settings_cam_x);
    SETTINGS_CTRL(L"Cam Y", settings_cam_y);
    SETTINGS_CTRL(L"Cam Z", settings_cam_z);
    SETTINGS_CTRL(L"Width", settings_cam_width);
    SETTINGS_CTRL(L"FOV", settings_cam_fov);
    SETTINGS_CTRL(L"Defocus", settings_cam_def_angle);
    SETTINGS_CTRL(L"Foc. Dist", settings_cam_foc_dist);
    SETTINGS_CTRL(L"Samples per thread", settings_cam_samples);

    wnd_image = CreateWindow(L"STATIC", NULL, WS_CHILD | WS_VISIBLE | SS_BITMAP,
        340, 70, WND_IMG_WIDTH, WND_IMG_HEIGHT, wnd, NULL,
        (HINSTANCE)GetWindowLongPtr(wnd, GWLP_HINSTANCE), NULL);

    ShowWindow(wnd, nCmdShow);
    UpdateWindow(wnd);
}