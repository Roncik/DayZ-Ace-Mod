#ifndef DIRECTX
#define DIRECTX
#include "stdafx.h"
#include "Main.h"

#include "Overlay.h"
#include "Drawing.h"


struct directx_t
{
	IDirect3D9Ex * Object;
	IDirect3DDevice9Ex * Device;
	D3DPRESENT_PARAMETERS Param;
	ID3DXFont * Font;
	ID3DXFont * espFont;
	ID3DXFont* LootFont;
	ID3DXFont* MenuFont;
	ID3DXFont* MenuFontCenter;
	ID3DXFont * FontWarning;
	ID3DXLine * Line;
};

extern directx_t DirectX;

namespace DirectxFunctions
{
	void DirectXInit(HWND hwnd);
	void RenderDirectX();
}



#endif