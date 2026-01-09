#include <Windows.h>
#include <gdiplus.h>
using namespace Gdiplus;

void save_image(const wchar_t* file_name, HBITMAP bmp)
{
	GdiplusStartupInput gdip_si;
	ULONG_PTR gdip_token;
	GdiplusStartup(&gdip_token, &gdip_si, NULL);

	CLSID encoder_clsid;

	UINT encoder_num = 0;
	UINT encoders_size = 0;

	ImageCodecInfo* ici = NULL;

	GetImageEncodersSize(&encoder_num, &encoders_size);
	if(encoders_size == 0)
	{
		MessageBox(NULL, L"Couldn't find any image encoders!", L"Error", MB_OK | MB_ICONERROR);
		return;
	}

	ici = (ImageCodecInfo*)malloc(encoders_size);
	if(!ici)
	{
		MessageBox(NULL, L"Couldn't allocate memory for encoders!", L"Error", MB_OK | MB_ICONERROR);
		return;
	}

	GetImageEncoders(encoder_num, encoders_size, ici);

	for(int i = 0; i < encoder_num; ++i)
		if(wcscmp(ici[i].MimeType, L"image/png") == 0)
		{
			encoder_clsid = ici[i].Clsid;
			break;
		}

	free(ici);

	Bitmap* bmp_save = new Bitmap(bmp, NULL);
	bmp_save->Save(file_name, &encoder_clsid, NULL);
	delete bmp_save;

	GdiplusShutdown(gdip_token);
}