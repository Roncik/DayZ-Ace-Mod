#include "stdafx.h"
#include "DirectX.h"
#include "main.h"
#include "Vectors.h"
#include "gui.h"
#include "DATABASE_CONNECTION_MANAGER.h"
#include "DriverComms.h"
#include "Values.h"
#include "skStr.h"
#include "MySDK.h"
#include "kdmapper_main.hpp"
#include "Drawing.h"
#include "Overlay.h"
#include "utils.h"

#pragma comment(lib, "libcurl.lib")
#pragma comment(lib, "library_x64.lib")

//#define RELEASE
#define INTERNAL

overlay_t Overlay;
target_t Target;
directx_t DirectX;
ID3DXFont* pFont;
LPD3DXFONT font_interface = NULL;
IDirect3D9Ex* p_Object = 0;
IDirect3DDevice9Ex* p_Device = 0;
D3DPRESENT_PARAMETERS p_Params;
RECT rc;

POINTS positionwnd = { };

bool bKeys[255];
bool bKeyPrev[255];







// bool WorldToScreen(Vec3 pos, Vec3& out)
//{
//	if (val.Camera == NULL)
//		return false;
//	val.InvertedViewRight = ReadPM<Vec3>(val.Camera + 0x8);
//	val.InvertedViewUp = ReadPM<Vec3>(val.Camera + 0x14);
//	val.InvertedViewForward = ReadPM<Vec3>(val.Camera + 0x20);
//	val.InvertedViewTranslation = ReadPM<Vec3>(val.Camera + 0x2C);
//	val.ViewPortSizeVec = ReadPM<Vec3>(val.Camera + 0x58);
//	val.ProjectionD1Vec = ReadPM<Vec3>(val.Camera + 0xD0);
//	val.ProjectionD2Vec = ReadPM<Vec3>(val.Camera + 0xDC);
//
//	Vec3 temp = pos - val.InvertedViewTranslation;
//	float z = temp.Dot(val.InvertedViewForward);
//	float x = temp.Dot(val.InvertedViewRight);
//	float y = temp.Dot(val.InvertedViewUp);
//
//	Vec3 tocheck;
//	if (z > 0.01f)
//	{
//		tocheck = Vec3(
//			val.ViewPortSizeVec.x * (1 + (x / val.ProjectionD1Vec.x / z)),
//			val.ViewPortSizeVec.y * (1 - (y / val.ProjectionD2Vec.y / z)),
//			z);
//		if (tocheck.x != 0 && tocheck.y != 0 && tocheck.x <= Overlay.Width && tocheck.y <= Overlay.Height)
//		{
//			out = tocheck;
//			return true;
//		}
//		else
//			return false;
//	}
//	else
//		return false;
//}
Camera OwnedCamera;
bool WorldToScreen(Vec3 pos, Vec3& out)
{
	OwnedCamera = ReadPM<Camera>(val.Camera);

	val.InvertedViewRight = OwnedCamera.InvertedViewRight;
	val.InvertedViewUp = OwnedCamera.InvertedViewUp;
	val.InvertedViewForward = OwnedCamera.InvertedViewForward;
	val.InvertedViewTranslation = OwnedCamera.InvertedViewTranslation;
	val.ViewPortSizeVec = OwnedCamera.ViewPortSizeVec;
	val.ProjectionD1Vec = OwnedCamera.ProjectionD1Vec;
	val.ProjectionD2Vec = OwnedCamera.ProjectionD2Vec;

	Vec3 temp = pos - val.InvertedViewTranslation;
	float z = temp.Dot(val.InvertedViewForward);
	float x = temp.Dot(val.InvertedViewRight);
	float y = temp.Dot(val.InvertedViewUp);

	Vec3 tocheck;
	if (z > 0.01f)
	{
		tocheck = Vec3(
			val.ViewPortSizeVec.x * (1 + (x / val.ProjectionD1Vec.x / z)),
			val.ViewPortSizeVec.y * (1 - (y / val.ProjectionD2Vec.y / z)),
			z);
		if (tocheck.x != 0 && tocheck.y != 0 && tocheck.x <= Overlay.Width && tocheck.y <= Overlay.Height)
		{
			out = tocheck;
			return true;
		}
		else
			return false;
	}
	else
		return false;
}

//struct namestruct
//{
//	char name[100];
//};
//
// char* GetPboName(uintptr_t address)
//{
//	 namestruct namech = ReadPM<namestruct>(address + 0x10);
//	 std::string string;
//	 for (int i = 0; i <= 99; i++)
//	 {
//		 if (namech.name[i] != '\0')
//			 string += namech.name[i];
//		 else
//			 break;
//	 }
//
//	char name2[255];
//	strcpy(name2, string.c_str());
//	return name2;
//
//}
//
//
//
// 
// inline bool GetPboNameString(uintptr_t address, std::string& out)
// {
//	 namestruct namech = ReadPM<namestruct>(address + 0x10);
//	 std::string string;
//	 for (int i = 0; i <= 99; i++)
//	 {
//		 if (namech.name[i] != '\0')
//			 string += namech.name[i];
//		 else
//			 break;
//	 }
//	 out = string;
//	 return true;
//
// }



 char* GetPboName(uintptr_t address)
{
	 namestruct namech = ReadPM<namestruct>(address + 0x10);
	 std::string string;
	 for (int i = 0; i <= 99; i++)
	 {
		 if (namech.name[i] != '\0')
			 string += namech.name[i];
		 else
			 break;
	 }

	char name2[255];
	strcpy(name2, string.c_str());
	return name2;

}

  inline bool GetPboNameString(uintptr_t address, std::string& out)
 {
	 namestruct namech = ReadPM<namestruct>(address + 0x10);
	 std::string string;
	 for (int i = 0; i <= 99; i++)
	 {
		 if (namech.name[i] != '\0')
			 string += namech.name[i];
		 else
			 break;
	 }
	 out = string;
	 return true;

 }

 inline void DrawTextm(const char* text, float x, float y, D3DCOLOR color, ID3DXFont* font)
 {
	 RECT rect;

	 SetRect(&rect, x + 1, y + 1, x + 1, y + 1);
	 font->DrawTextA(NULL, text, -1, &rect, DT_CENTER | DT_NOCLIP, D3DCOLOR_ARGB(255, 0, 0, 0));

	 SetRect(&rect, x, y, x, y);
	 font->DrawTextA(NULL, text, -1, &rect, DT_CENTER | DT_NOCLIP, color);
 }

 inline void DrawTextnoncenter(const char* text, float x, float y, D3DCOLOR color, ID3DXFont* font)
 {
	 RECT rect;

	 SetRect(&rect, x + 1, y + 1, x + 1, y + 1);
	 font->DrawTextA(NULL, text, -1, &rect, DT_NOCLIP, D3DCOLOR_ARGB(255, 0, 0, 0));

	 SetRect(&rect, x, y, x, y);
	 font->DrawTextA(NULL, text, -1, &rect, DT_NOCLIP, color);
 }

void DrawTextMenu(const char* text, float x, float y, D3DCOLOR color, ID3DXFont* font)
{
	RECT rect;

	

	SetRect(&rect, x, y, x, y);
	font->DrawTextA(NULL, text, -1, &rect, DT_NOCLIP, color);
}

void DrawTextMenuCenter(const char* text, float x, float y, D3DCOLOR color, ID3DXFont* font)
{
	RECT rect;



	SetRect(&rect, x, y, x, y);
	font->DrawTextA(NULL, text, -1, &rect, DT_NOCLIP | DT_CENTER, color);
}

void DrawESPBox2D(Vector2 top, Vector2 bot, int thickness, ID3DXLine* line, D3DCOLOR color)
{
	int height = (top.y - bot.y);
	Vector2 tl, tr;
	tl.x = top.x - height / 4;
	tr.x = top.x + height / 4;
	tl.y = tr.y = top.y;
	Vector2 bl, br;
	bl.x = bot.x - height / 4;
	br.x = bot.x + height / 4;
	bl.y = br.y = bot.y;
	
	Drawing::Line(tl.x, tl.y, tr.x, tr.y, color, thickness);
	Drawing::Line(bl.x, bl.y, br.x, br.y, color, thickness);
	Drawing::Line(tl.x, tl.y, bl.x, bl.y, color, thickness);
	Drawing::Line(tr.x, tr.y, br.x, br.y, color, thickness);
}






void DirectxFunctions::DirectXInit(HWND hwnd)
{
	if (FAILED(Direct3DCreate9Ex(D3D_SDK_VERSION, &DirectX.Object)))
		exit(1);

	ZeroMemory(&DirectX.Param, sizeof(DirectX.Param));
	DirectX.Param.Windowed = true;
	DirectX.Param.BackBufferFormat = D3DFMT_A8R8G8B8;
	DirectX.Param.BackBufferHeight = Overlay.Height;
	DirectX.Param.BackBufferWidth = Overlay.Width;
	DirectX.Param.EnableAutoDepthStencil = true;
	DirectX.Param.AutoDepthStencilFormat = D3DFMT_D16;
	DirectX.Param.MultiSampleQuality = D3DMULTISAMPLE_NONE;
	DirectX.Param.SwapEffect = D3DSWAPEFFECT_DISCARD;
	DirectX.Param.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
	DirectX.Param.FullScreen_RefreshRateInHz = D3DPRESENT_RATE_DEFAULT;

	if (FAILED(DirectX.Object->CreateDeviceEx(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hwnd, D3DCREATE_HARDWARE_VERTEXPROCESSING, &DirectX.Param, 0, &DirectX.Device)))
		exit(1);
	


	D3DXCreateFont(DirectX.Device, 20, 0, FW_BOLD, 1, false, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Arial", &DirectX.Font);
	D3DXCreateFont(DirectX.Device, 13, 0, 0, 0, false, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, "Arial", &DirectX.espFont);
	D3DXCreateFont(DirectX.Device, 13, 0, 0, 0, false, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, "Arial", &DirectX.LootFont);
	D3DXCreateFont(DirectX.Device, 13, 0, 2, 0, false, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, "Arial", &DirectX.MenuFont); //Comic Sans MS
	D3DXCreateFont(DirectX.Device, 13, 7, 2, 0, false, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, "Comic Sans MS", &DirectX.MenuFontCenter); //Comic Sans MS
	D3DXCreateLine(DirectX.Device, &DirectX.Line);

	if (!DirectX.Line)
		D3DXCreateLine(DirectX.Device, &DirectX.Line);

	DirectX.Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	DirectX.Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	DirectX.Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
	/*DirectX.Device->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_SRCALPHA);
	DirectX.Device->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_DESTALPHA);*/
	//DirectX.Device->SetRenderState(D3DRS_DITHERENABLE, TRUE);
	DirectX.Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_SUBTRACT);
	DirectX.Device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE); //DIFFUSE!!
}


 void buffloot()
{
	int tablescount = val.World.loottablescount;
	for (int y = 0; y <= tablescount; y++)
	{

		val.LootEntityTable = ReadPM<uintptr_t>(val.worldptr + 0x2060 + (y * 0x20));
		if (val.LootEntityTable != 0)
		{
			int size1 = ReadPM<uint32_t>(val.worldptr + 0x2060 + y * 0x20 + 0x8);
			val.LootEntityTableSize = size1;
			val.LootTableCheck[y] = ReadPM<uint32_t>(val.worldptr + 0x2060 + y * 0x20 + 0x10);
			for (int i = 0; i <= val.LootEntityTableSize; i++)
			{
				uint64_t currentindex = val.LootEntityTable + (i * 0x18);
				int validindex = ReadPM<uint32_t>(currentindex);

				if (validindex != 1)
				{
					val.lootentbuff[y][i] = NULL;
					continue;
				}
				
				
				uintptr_t lootent = ReadPM<uintptr_t>(currentindex + 0x8);
				uintptr_t visu = ReadPM<uintptr_t>(lootent + 0x1D0);
				Vec3 pos = ReadPM<Vec3>(visu + 0x2C);
				
				val.lootentbuff[y][i] = ReadPM<uintptr_t>(currentindex + 0x8);

				uintptr_t VisualState = ReadPM<uintptr_t>(val.lootentbuff[y][i] + 0x1D0);
				val.posbuff[y][i] = ReadPM<Vec3>(VisualState + 0x2C);
			}
		}
	}
}

 int GetStance(uintptr_t PlayerEntity, int entitytype)
{
	int Stanceint;
	if (entitytype == 1)
	{
		uintptr_t Skeleton = ReadPM<uintptr_t>(PlayerEntity + 0x7A8);
		uintptr_t Stance_Address = ReadPM<uintptr_t>(Skeleton + 0x98);
		uintptr_t Stance_Address2 = ReadPM<uintptr_t>(Stance_Address + 0x10);
		Stanceint = ReadPM<int>(Stance_Address2 + 0x8);
		return Stanceint;
	}
	else if (entitytype == 2 || entitytype == 3)
	{
		return 0;
	}
	else return 0;
}

struct matrix4x3
{
	float m[12];
};



class BonesMatrix
{
public:
	matrix4x3 bonematrix[115];
};
BonesMatrix bonesmatrix;

inline BOOLEAN GetBonePosition(DWORD64 matrixclass, matrix4x3 matrix_aa, BonesMatrix bonesmatrix, int index, Vec3& out)
{

	//This is how the game does it, but it's not needed
//DWORD realindex = ReadMemory<DWORD>(animClass + 0x7E4 + index * 4);
//if (realindex == 0xFFFFFFFF) return FALSE;

	DWORD64 matrixClass = matrixclass;
	if (matrixClass <= 1000) return FALSE;

	matrix4x3 matrix_a = matrix_aa;
	Vec3 matrix_b;//Only the last 3 of matrix needed
	matrix_b.x = bonesmatrix.bonematrix[index].m[0];
	matrix_b.y = bonesmatrix.bonematrix[index].m[1];
	matrix_b.z = bonesmatrix.bonematrix[index].m[2];

	out.x = (matrix_a.m[0] * matrix_b.x) + (matrix_a.m[3] * matrix_b.y) + (matrix_a.m[6] * matrix_b.z) + matrix_a.m[9];
	out.y = (matrix_a.m[1] * matrix_b.x) + (matrix_a.m[4] * matrix_b.y) + (matrix_a.m[7] * matrix_b.z) + matrix_a.m[10];
	out.z = (matrix_a.m[2] * matrix_b.x) + (matrix_a.m[5] * matrix_b.y) + (matrix_a.m[8] * matrix_b.z) + matrix_a.m[11];
	return TRUE;
}

inline void DrawLineBetweenBones(int index1, int index2, DWORD64 matrixclass, matrix4x3 matrix_a, BonesMatrix bonesmatrix, D3DCOLOR color, int thickness)
{
	Vec3 bonepos1, bonepos2, screenpos1, screenpos2;
	GetBonePosition(matrixclass, matrix_a, bonesmatrix, index1, bonepos1);
	GetBonePosition(matrixclass, matrix_a, bonesmatrix, index2, bonepos2);
	if (WorldToScreen(bonepos1, screenpos1) && WorldToScreen(bonepos2, screenpos2))
	{
		screenpos1.x -= Overlay.OffsetLeft;
		screenpos1.y -= Overlay.OffsetTop;
		screenpos2.x -= Overlay.OffsetLeft;
		screenpos2.y -= Overlay.OffsetTop;
		Drawing::Line(screenpos1.x, screenpos1.y, screenpos2.x, screenpos2.y, color, thickness);
	}
}

DWORD WINAPI BuffProc(LPVOID lpParam)
{
	while (true)
	{
		buffloot();
		verifykeyauth_readpmmemory();
#ifdef INTERNAL
		if (GetAsyncKeyState(VK_F11) & 1)
		{
			return 0;
			//exit(1);
		}
#endif
		Sleep(1);
	}
}


// MAIN LOOP MAIN LOOP MAIN LOOP MAIN LOOP MAIN LOOP MAIN LOOP MAIN LOOP MAIN LOOP MAIN LOOP MAIN LOOP MAIN LOOP MAIN LOOP 

void DirectxFunctions::RenderDirectX()
{
	if (val.Process == NULL)val.Process = get_process_id((std::string_view)skCrypt("DayZ_x64.exe"));
	if (val.Process == NULL)
		while (val.Process == NULL)
		{
			val.Process = get_process_id((std::string_view)skCrypt("DayZ_x64.exe"));
			Sleep(1000);
		}
	if (val.ProcessHandle == NULL)val.ProcessHandle = OpenProcess(PROCESS_ALL_ACCESS, false, val.Process);
	if (val.gameModule == NULL)val.gameModule = get_module_base_address(val.Process,skCrypt("DayZ_x64.exe"));
	if (val.gameModule == NULL) {MessageBoxA(NULL, skCrypt("Driver is not running"), skCrypt("Fatal error"), MB_OK); exit(1);}

	val.worldptr = ReadPM<uintptr_t>(val.gameModule + offsets.Worldptr);
	val.World = ReadPM<world>(val.worldptr);
	val.Camera = val.World.Cameraptr;
	val.NearEntityTable = val.World.NearEntityTablePtr;
	val.FarEntityTable = val.World.FarEntityTablePtr;
	//val.SlowEntityTable = ReadPM<uintptr_t>(val.World + offsets.SlowEntityTablePtr);
	//val.LootEntityTable = ReadPM<uintptr_t>(val.World + offsets.LootTablePtr2);


	DirectX.Device->BeginScene();

	if (GetForegroundWindow() == Target.Window || GetForegroundWindow() == Overlay.Window)
	{
		
		DrawTextnoncenter(skCrypt("Private DayZ Hack for WILDCHEATS by Roncik"), 120, 5, D3DCOLOR_ARGB(255, 255, 255, 255), DirectX.MenuFont);
		if (Status.MenuOn)
		{
			DrawMenu();
		}

		D3DCOLOR playernamecolor = D3DCOLOR_ARGB((int)(clr.PlayerName.a * 255), (int)(clr.PlayerName.r * 255), (int)(clr.PlayerName.g * 255), (int)(clr.PlayerName.b * 255));
		D3DCOLOR skeletoncolor = D3DCOLOR_ARGB((int)(clr.Skeleton.a * 255), (int)(clr.Skeleton.r * 255), (int)(clr.Skeleton.g * 255), (int)(clr.Skeleton.b * 255));
		D3DCOLOR zombienamecolor = D3DCOLOR_ARGB((int)(clr.ZombieName.a * 255), (int)(clr.ZombieName.r * 255), (int)(clr.ZombieName.g * 255), (int)(clr.ZombieName.b * 255));
		D3DCOLOR animalnamecolor = D3DCOLOR_ARGB((int)(clr.AnimalName.a * 255), (int)(clr.AnimalName.r * 255), (int)(clr.AnimalName.g * 255), (int)(clr.AnimalName.b * 255));
		D3DCOLOR lootcolor = D3DCOLOR_ARGB((int)(clr.LootName.a * 255), (int)(clr.LootName.r * 255), (int)(clr.LootName.g * 255), (int)(clr.LootName.b * 255));
		D3DCOLOR carcolor = D3DCOLOR_ARGB((int)(clr.CarName.a * 255), (int)(clr.CarName.r * 255), (int)(clr.CarName.g * 255), (int)(clr.CarName.b * 255));
		D3DCOLOR distancecolor = D3DCOLOR_ARGB((int)(clr.Distance.a * 255), (int)(clr.Distance.r * 255), (int)(clr.Distance.g * 255), (int)(clr.Distance.b * 255));
		D3DCOLOR targetcolor = D3DCOLOR_ARGB((int)(clr.Target.a * 255), (int)(clr.Target.r * 255), (int)(clr.Target.g * 255), (int)(clr.Target.b * 255));
		if (Status.CHEATON)
		{
			uintptr_t lptr1 = val.World.lptr1;
			uintptr_t lptr2 = ReadPM<uintptr_t>(lptr1 + 0x8);
			uint64_t lptr3 = lptr2 - 0xA8; //0xA8
			val.localPlayer = ReadPM<entity>(lptr3);

			if (Status.MagicBullet)
			{
				Drawing::Circle(Target.width / 2 - Overlay.OffsetLeft, Target.height / 2 - Overlay.OffsetTop, val.FovRadius, D3DCOLOR_ARGB(255, 255, 255, 255));
			}
			if (Status.NAMEESP)
			{

				val.VisualState = val.localPlayer.VisualState;
				val.LocalCOORDS = ReadPM<Vec3>(val.VisualState + 0x2C);
				val.NearEntityTableSize = val.World.NearEntityTableSize;
				val.FarEntityTableSize = val.World.FarEntityTableSize;

				NearEntitiesArray = ReadPM<EntitiesArray>(val.NearEntityTable);
				for (int i = 0; i <= val.NearEntityTableSize; i++)
				{
					val.NearPlayerEntity = ReadPM<entity>(NearEntitiesArray.Entity[i]);
					
						val.VisualState = val.NearPlayerEntity.VisualState;
						val.EntityCOORDS = ReadPM<Vec3>(val.VisualState + 0x2C);
						val.EntityHeadCOORDS = val.EntityCOORDS;
						//val.NetworkID = val.NearPlayerEntity.NetworkID;
						int check = val.NearPlayerEntity.IsDead;
						if (check == 1)
							val.isDead = true;
						else
							val.isDead = false;

						
							if (WorldToScreen(val.EntityCOORDS, val.ScreenPosition) && WorldToScreen(val.EntityHeadCOORDS, val.HeadScreenPosition))
							{

								int ScreenPosx = NULL, ScreenPosy = NULL, HeadScreenPosx = NULL, HeadScreenPosy = NULL;
								ScreenPosx = val.ScreenPosition.x - Overlay.OffsetLeft;
								ScreenPosy = val.ScreenPosition.y - Overlay.OffsetTop;
								HeadScreenPosx = val.HeadScreenPosition.x - Overlay.OffsetLeft;
								HeadScreenPosy = val.HeadScreenPosition.y - Overlay.OffsetTop;
								val.Distance = sqrt(pow((val.EntityCOORDS.x - val.LocalCOORDS.x), 2) + pow((val.EntityCOORDS.y - val.LocalCOORDS.y), 2) + pow((val.EntityCOORDS.z - val.LocalCOORDS.z), 2));
								uintptr_t nameptr = val.NearPlayerEntity.nameptr;
								uintptr_t nameptr2 = ReadPM<uintptr_t>(nameptr + 0xA8);
								int distance = val.Distance;
								std::stringstream dist;
								dist << distance;
								std::string dist2 = "Distance " + dist.str();
								char* distmsg = (char*)dist2.c_str();

								char* nameclose = GetPboName(nameptr2);


								if (strcmp(nameclose, skCrypt("dayzplayer")) == 0)
								{
									DrawTextm(skCrypt("Survivor"), ScreenPosx, ScreenPosy, playernamecolor, DirectX.espFont);
									DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);
									
									if (val.isDead == true)
										DrawTextm(skCrypt("DEAD"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);
									val.EntityType = 1;
								}
								else if (strcmp(nameclose, skCrypt("dayzinfected")) == 0 && Status.ShowZombie == true)
								{
									DrawTextm(skCrypt("Infected"), ScreenPosx, ScreenPosy, zombienamecolor, DirectX.espFont);
									DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);

									if (val.isDead == true)
										DrawTextm(skCrypt("DEAD"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);
									val.EntityType = 2;
								}
								else if (strcmp(nameclose, skCrypt("dayzanimal")) == 0)
								{
									DrawTextm(skCrypt("Animal"), ScreenPosx, ScreenPosy, animalnamecolor, DirectX.espFont);
									DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);
									if (val.isDead == true)
										DrawTextm(skCrypt("DEAD"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);
									val.EntityType = 3;

								}
								else if (strcmp(nameclose, skCrypt("car")) == 0)
								{
									DrawTextm(skCrypt("Car"), ScreenPosx, ScreenPosy, carcolor, DirectX.espFont);
									DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);
									val.EntityType = 4;

								}
								else if (nameptr2 == 0)
								{
									uintptr_t checkptr = ReadPM<uintptr_t>(val.NearPlayerEntity.checkptr+0x10);
									char checkchar = ReadPM<char>(checkptr);
									if (checkchar == 'T')
									{
										DrawTextm(skCrypt("Trap"), ScreenPosx, ScreenPosy, D3DCOLOR_ARGB(255, 255, 0, 0), DirectX.espFont);
										DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);
										val.EntityType = 4;
									}
								}

								uintptr_t Skeleton;
								if (val.EntityType == 1)
									Skeleton = val.NearPlayerEntity.SkeletonPtrHuman;
								else if (val.EntityType == 2 || val.EntityType == 3)
									Skeleton = val.NearPlayerEntity.SkeletonPtrZombie;
								uint64_t animClass = ReadPM<uintptr_t>(Skeleton + 0x98);
								uint64_t matrixClass = ReadPM<uint64_t>(animClass + 0xBF0);
								matrix4x3 matrix_a = ReadPM<matrix4x3>(val.VisualState + 0x8);
								bonesmatrix = ReadPM<BonesMatrix>(matrixClass + 0x54);

								if (val.EntityType == 1 && Status.SkeletonESP && val.Distance <= 200) // && val.NearPlayerEntity.VisualState != val.localPlayer.VisualState 
								{
									DrawLineBetweenBones(6, 5, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(5, 4, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(4, 2, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(2, 1, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(1, 0, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(14, 13, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(13, 12, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(12, 10, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(10, 9, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(9, 0, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(0, 20, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(20, 21, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(21, 22, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(22, 24, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(21, 61, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(61, 62, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(6, 5, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(61, 62, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(62, 63, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(63, 64, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(64, 65, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(21, 94, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(94, 96, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(96, 97, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(97, 98, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(98, 99, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
								}
								
								/*if (val.EntityType == 2 || val.EntityType == 3)
								{
									Vec3 Bonepos, screenpos;
									for (int i = 0; i <= 100; i++)
									{
										std::stringstream msg;
										msg << i;
										std::string dist2 = msg.str();
										char* msgch = (char*)dist2.c_str();
										GetBonePosition(Skeleton, val.VisualState, i, Bonepos);
										WorldToScreen(Bonepos, screenpos);
										screenpos.x -= Overlay.OffsetLeft;
										screenpos.y -= Overlay.OffsetTop;
										DrawText(msgch, screenpos.x, screenpos.y, D3DCOLOR_ARGB(255, 255, 255, 255), DirectX.espFont);
									}
								}*/
								
								//if (Status.MagicBullet == true)
								//{
								//	if (sqrt(pow(((Target.width / 2 - Overlay.OffsetLeft) - ScreenPosx), 2) + pow(((Target.height / 2 - Overlay.OffsetTop) - ScreenPosy), 2)) <= val.FovRadius && val.NearPlayerEntity.VisualState != val.localPlayer.VisualState && val.isDead != true)
								//	{
								//		if (val.EntityType < 4 && val.EntityType > 0 && Status.Aimathumans == false)
								//		{

								//			DrawTextm(skCrypt("Target"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);


								//			val.TargetEntity = val.NearPlayerEntity;
								//			

								//				val.TargetChosen = true;
								//				val.BulletTable = val.World.BulletManager;
								//				int bullettablesize = val.World.BulletManagerSize;
								//				for (int i = 0; i < bullettablesize; i++)
								//				{
								//					val.BulletEntity = ReadPM<uintptr_t>(val.BulletTable + i * 0x8);
								//					if (val.BulletEntity != NULL)
								//					{
								//						if (val.EntityType == 1)
								//						{
								//							GetBonePosition(matrixClass, matrix_a, bonesmatrix, 24, val.EntityHeadCOORDS);
								//						}
								//						else if (val.EntityType == 2)
								//						{
								//							GetBonePosition(matrixClass, matrix_a, bonesmatrix, 21, val.EntityHeadCOORDS);
								//						}
								//						else if (val.EntityType == 3)
								//						{
								//							GetBonePosition(matrixClass, matrix_a, bonesmatrix, 1, val.EntityHeadCOORDS);
								//						}
								//						uintptr_t VisualState = ReadPM<uintptr_t>(val.BulletEntity + 0x1d0);
								//						val.TargetCOORDS = val.EntityHeadCOORDS;
								//						//val.TargetCOORDS.z += 0.02f;
								//						write<Vec3>(VisualState + 0x2C, val.TargetCOORDS);
								//						//write(VisualState + 0x30, val.TargetCOORDS.y);
								//						//write(VisualState + 0x34, val.TargetCOORDS.z);

								//					}
								//				}


								//			


								//		}

								//		if (Status.Aimathumans == true && val.EntityType == 1)
								//		{
								//			DrawTextm(skCrypt("Target"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);

								//			val.TargetEntity = val.NearPlayerEntity;
								//			
								//				val.BulletTable = val.World.BulletManager;
								//				int bullettablesize = val.World.BulletManagerSize;
								//				for (int i = 0; i < bullettablesize; i++)
								//				{
								//					val.BulletEntity = ReadPM<uintptr_t>(val.BulletTable + i * 0x8);
								//					if (val.BulletEntity != NULL)
								//					{
								//						GetBonePosition(matrixClass, matrix_a, bonesmatrix, 24, val.EntityHeadCOORDS);

								//						uintptr_t VisualState = ReadPM<uintptr_t>(val.BulletEntity + 0x01D0);
								//						val.TargetCOORDS = val.EntityHeadCOORDS;
								//						write<Vec3>(VisualState + 0x2C, val.TargetCOORDS);
								//						//val.TargetCOORDS.z += 0.02f;
								//						//write(val.VisualState + 0x30, val.TargetCOORDS.y);
								//						//write(val.VisualState + 0x34, val.TargetCOORDS.z);
								//					}
								//				}

								//			


								//		}


								//	}


								//}



							}
						



					
				}
				FarEntitiesArray = ReadPM<EntitiesArray>(val.FarEntityTable);
				for (int i = 0; i <= val.FarEntityTableSize; i++)
				{
					val.FarPlayerEntity = ReadPM<entity>(FarEntitiesArray.Entity[i]);
					
						val.VisualState = val.FarPlayerEntity.VisualState;
						val.EntityCOORDS = ReadPM<Vec3>(val.VisualState + 0x2C);
						val.EntityHeadCOORDS = val.EntityCOORDS;
						//val.NetworkID = val.FarPlayerEntity.NetworkID;
						int check = val.FarPlayerEntity.IsDead;
						if (check == 1)
							val.isDead = true;
						else
							val.isDead = false;


						
							if (WorldToScreen(val.EntityCOORDS, val.ScreenPosition) && WorldToScreen(val.EntityHeadCOORDS, val.HeadScreenPosition))
							{

								int ScreenPosx = NULL, ScreenPosy = NULL, HeadScreenPosx = NULL, HeadScreenPosy = NULL;

								ScreenPosx = val.ScreenPosition.x - Overlay.OffsetLeft;
								ScreenPosy = val.ScreenPosition.y - Overlay.OffsetTop;
								HeadScreenPosx = val.HeadScreenPosition.x - Overlay.OffsetLeft;
								HeadScreenPosy = val.HeadScreenPosition.y - Overlay.OffsetTop;

								val.Distance = sqrt(pow((val.EntityCOORDS.x - val.LocalCOORDS.x), 2) + pow((val.EntityCOORDS.y - val.LocalCOORDS.y), 2) + pow((val.EntityCOORDS.z - val.LocalCOORDS.z), 2));

								uintptr_t nameptr = val.FarPlayerEntity.nameptr;
								uintptr_t nameptr2 = ReadPM<uintptr_t>(nameptr + 0xA8);
								int distance = val.Distance;
								std::stringstream dist;
								dist << distance;
								std::string dist2 = (std::string)skCrypt("Distance ") + dist.str();
								char* distmsg = (char*)dist2.c_str();




								char* namefar = GetPboName(nameptr2);
								if (strcmp(namefar, skCrypt("dayzplayer")) == 0)
								{
									DrawTextm(skCrypt("Survivor"), ScreenPosx, ScreenPosy, playernamecolor, DirectX.espFont);
									DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);
									if (val.isDead == true)
										DrawTextm(skCrypt("DEAD"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);
									val.EntityType = 1;
								}
								//char* namefar2 = GetPboName(nameptr2 + 0x10);
								else if (strcmp(namefar, skCrypt("dayzinfected")) == 0 && Status.ShowZombie == true)
								{
									DrawTextm(skCrypt("Infected"), ScreenPosx, ScreenPosy, zombienamecolor, DirectX.espFont);
									DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);
									if (val.isDead == true)
										DrawTextm(skCrypt("DEAD"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);
									val.EntityType = 2;
								}
								//char* namefar3 = GetPboName(nameptr2 + 0x10);
								else if (strcmp(namefar, skCrypt("dayzanimal")) == 0)
								{
									DrawTextm(skCrypt("Animal"), ScreenPosx, ScreenPosy, animalnamecolor, DirectX.espFont);
									DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);
									if (val.isDead == true)
										DrawTextm(skCrypt("DEAD"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);
									val.EntityType = 3;
								}
								//char* namefar4 = GetPboName(nameptr2 + 0x10);
								else if (strcmp(namefar, skCrypt("car")) == 0)
								{
									DrawTextm(skCrypt("Car"), ScreenPosx, ScreenPosy, carcolor, DirectX.espFont);
									DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);
									val.EntityType = 4;
								}
								else if (nameptr2 == 0)
								{
									uintptr_t checkptr = ReadPM<uintptr_t>(val.NearPlayerEntity.checkptr + 0x10);
									char checkchar = ReadPM<char>(checkptr);
									if (checkchar == 'T')
									{
										DrawTextm(skCrypt("Trap"), ScreenPosx, ScreenPosy, D3DCOLOR_ARGB(255, 255, 0, 0), DirectX.espFont);
										DrawTextm(distmsg, ScreenPosx, ScreenPosy + 10, distancecolor, DirectX.espFont);
										val.EntityType = 4;
									}
								}
								uintptr_t Skeleton;
								if (val.EntityType == 1)
									Skeleton = val.FarPlayerEntity.SkeletonPtrHuman;
								else if (val.EntityType == 2 || val.EntityType == 3)
									Skeleton = val.FarPlayerEntity.SkeletonPtrZombie;
								uint64_t animClass = ReadPM<uintptr_t>(Skeleton + 0x98);
								uint64_t matrixClass = ReadPM<uint64_t>(animClass + 0xBF0);
								matrix4x3 matrix_a = ReadPM<matrix4x3>(val.VisualState + 0x8);
								bonesmatrix = ReadPM<BonesMatrix>(matrixClass + 0x54);

								if (val.EntityType == 1 && Status.SkeletonESP && val.Distance <= 200 && val.FarPlayerEntity.VisualState != val.localPlayer.VisualState) //
								{
									DrawLineBetweenBones(6, 5, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(5, 4, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(4, 2, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(2, 1, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(1, 0, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(14, 13, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(13, 12, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(12, 10, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(10, 9, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(9, 0, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(0, 20, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(20, 21, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(21, 22, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(22, 24, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(21, 61, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(61, 62, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(6, 5, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(61, 62, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(62, 63, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(63, 64, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(64, 65, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(21, 94, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(94, 96, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(96, 97, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(97, 98, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
									DrawLineBetweenBones(98, 99, matrixClass, matrix_a, bonesmatrix, skeletoncolor, 1);
								}


								//if (Status.MagicBullet == true)
								//{
								//	if (sqrt(pow(((Target.width / 2 - Overlay.OffsetLeft) - ScreenPosx), 2) + pow(((Target.height / 2 - Overlay.OffsetTop) - ScreenPosy), 2)) <= val.FovRadius && val.FarPlayerEntity.VisualState != val.localPlayer.VisualState && val.isDead != true)
								//	{
								//		if (val.EntityType < 4 && val.EntityType > 0 && Status.Aimathumans == false)
								//		{

								//			DrawTextm(skCrypt("Target"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);

								//			val.TargetEntity = val.FarPlayerEntity;


								//			val.TargetChosen = true;
								//			val.BulletTable = val.World.BulletManager;
								//			int bullettablesize = val.World.BulletManagerSize;
								//			for (int i = 0; i < bullettablesize; i++)
								//			{
								//				val.BulletEntity = ReadPM<uintptr_t>(val.BulletTable + i * 0x8);
								//				if (val.BulletEntity != NULL)
								//				{
								//					if (val.EntityType == 1)
								//					{
								//						GetBonePosition(matrixClass, matrix_a, bonesmatrix, 24, val.EntityHeadCOORDS);
								//					}
								//					else if (val.EntityType == 2)
								//					{
								//						GetBonePosition(matrixClass, matrix_a, bonesmatrix, 21, val.EntityHeadCOORDS);
								//					}
								//					else if (val.EntityType == 3)
								//					{
								//						GetBonePosition(matrixClass, matrix_a, bonesmatrix, 1, val.EntityHeadCOORDS);
								//					}
								//					uintptr_t VisualState = ReadPM<uintptr_t>(val.BulletEntity + 0x1d0);
								//					val.TargetCOORDS = val.EntityHeadCOORDS;
								//					val.TargetCOORDS.z += 0.02f;

								//					write<Vec3>(VisualState + 0x2C, val.TargetCOORDS);
								//					//write(VisualState + 0x2c, val.TargetCOORDS.x);
								//					//write(VisualState + 0x30, val.TargetCOORDS.y);
								//					//write(VisualState + 0x34, val.TargetCOORDS.z);

								//				}
								//			}





								//		}

								//		if (Status.Aimathumans == true && val.EntityType == 1)
								//		{
								//			DrawTextm(skCrypt("Target"), ScreenPosx, ScreenPosy + 20, targetcolor, DirectX.espFont);

								//			val.TargetEntity = val.FarPlayerEntity;

								//			val.BulletTable = val.World.BulletManager;
								//			int bullettablesize = val.World.BulletManagerSize;
								//			for (int i = 0; i < bullettablesize; i++)
								//			{
								//				val.BulletEntity = ReadPM<uintptr_t>(val.BulletTable + i * 0x8);
								//				if (val.BulletEntity != NULL)
								//				{
								//					GetBonePosition(matrixClass, matrix_a, bonesmatrix, 24, val.EntityHeadCOORDS);

								//					uintptr_t VisualState = ReadPM<uintptr_t>(val.BulletEntity + 0x01D0);
								//					val.TargetCOORDS = val.EntityHeadCOORDS;
								//					write<Vec3>(VisualState + 0x2C, val.TargetCOORDS);
								//					val.TargetCOORDS.z += 0.02f;
								//					//write(val.VisualState + 0x30, val.TargetCOORDS.y);
								//					//write(val.VisualState + 0x34, val.TargetCOORDS.z);
								//				}
								//			}




								//		}


								//	}


								//}
							}
						

					
				}

			}



			if (Status.ITEMESP)
			{
				//val.VisualState = val.localPlayer.VisualState;
				int tablescount = val.World.loottablescount;
				for (int y = 0; y <= tablescount; y++)
				{

					for (int i = 0; i <= 9999; i++)
					{
						Vec3 currentpos = val.posbuff[y][i];
						if (val.lootentbuff[y][i] != NULL && val.lootentbuff[y][i] >= 1000)
							val.Distance = sqrt(pow((val.posbuff[y][i].x - val.LocalCOORDS.x), 2) + pow((val.posbuff[y][i].y - val.LocalCOORDS.y), 2) + pow((val.posbuff[y][i].z - val.LocalCOORDS.z), 2));

						if (val.posbuff[y][i].x != NULL && val.posbuff[y][i].y != NULL && val.posbuff[y][i].z != NULL && val.Distance <= val.lootespdistance)
						{
							Vec3 ScreenPosition;
							if (WorldToScreen(val.posbuff[y][i], ScreenPosition))
							{
								int ScreenPosx = NULL, ScreenPosy = NULL;
								ScreenPosition = Normalizescreenpos(ScreenPosition);
								ScreenPosx = ScreenPosition.x;
								ScreenPosy = ScreenPosition.y;

								uintptr_t nameptr = ReadPM<uintptr_t>(val.lootentbuff[y][i] + 0x180);
								uintptr_t nameptr2 = ReadPM<uintptr_t>(nameptr + 0x4E8);
								int distance = val.Distance;
								std::stringstream dist;
								dist << distance;
								std::string dist2 = (std::string)skCrypt("Distance ") + dist.str();
								char* distmsg = (char*)dist2.c_str();



								std::string name2;
								if (GetPboNameString(nameptr2, name2) == false)
									continue;
								if (name2.length() == NULL)
									continue;
								char* namemsg = (char*)name2.c_str();



								if (namemsg != NULL && val.Distance <= 1000)
								{
									DrawTextm(distmsg, ScreenPosx, ScreenPosy, distancecolor, DirectX.LootFont);
									DrawTextm(namemsg, ScreenPosx, ScreenPosy + 10, lootcolor, DirectX.LootFont);
								}
							}
						}



					}
				}
			}
		}
	}
	else
	{
	Status.MenuOn = false;
	}

			DirectX.Device->EndScene();
			DirectX.Device->PresentEx(0, 0, 0, 0, 0);
			DirectX.Device->Clear(0, 0, D3DCLEAR_TARGET, 0, 1.0f, 0);
		
}








extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND window, UINT message, WPARAM wideParameter, LPARAM longParameter);
POINTS poswnd = { };
LRESULT CALLBACK WinProcedure(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
	if (Status.MenuOn)
		if (ImGui_ImplWin32_WndProcHandler(hWnd, Message, wParam, lParam))
			return true;

	switch (Message)
	{
	case WM_PAINT:
		DirectxFunctions::RenderDirectX();

		break;

	case WM_DESTROY:
		PostQuitMessage(1);
		break;

	default:
		return DefWindowProc(hWnd, Message, wParam, lParam);
		break;


	case WM_SIZE: {
		if (DirectX.Device && wParam != SIZE_MINIMIZED)
		{
			DirectX.Param.BackBufferWidth = LOWORD(lParam);
			DirectX.Param.BackBufferHeight = HIWORD(lParam);
		}
	}return 0;

	case WM_SYSCOMMAND: {
		if ((wParam & 0xfff0) == SC_KEYMENU) // Disable ALT application menu
			return 0;
	}break;


	case WM_LBUTTONDOWN: {
		poswnd = MAKEPOINTS(lParam); // set click points
	}return 0;

	case WM_MOUSEMOVE: {
		if (wParam == MK_LBUTTON)
		{
			const auto points = MAKEPOINTS(lParam);
			auto rect = ::RECT{ };

			GetWindowRect(hWnd, &rect);

			rect.left += points.x - poswnd.x;
			rect.top += points.y - poswnd.y;

			/*if (poswnd.x >= 0 &&
				poswnd.x <= 300 &&
				poswnd.y >= 0 && poswnd.y <= 19)
			{
				HWND setover = FindWindow(skCrypt("PNIHiddenWnd"), NULL);
				SetWindowPos(
					hWnd,
					setover,
					rect.left,
					rect.top,
					0, 0,
					SWP_SHOWWINDOW | SWP_NOSIZE | SWP_NOZORDER
				);
			}*/
		}

	}


	}
	return 0;
}

#ifdef INTERNAL
	DWORD WINAPI ThreadProc(LPVOID lpParam)
#else
INT ThreadProc()
#endif
{
#ifdef RELEASE
	if (FindWindowA(skCrypt("DayZ"), 0) != NULL)
	{
		MessageBoxA(NULL, skCrypt("Close the game before running the cheat"), skCrypt("VIOLATION"), MB_OK);
		exit(1);
	}

	if (!validation())
		exit(1);
	RegistryManager::manager_vulnerabledriverblocklistenable();
	
	Run_kdmapper();

	INPUT inputs[2] = {};
	ZeroMemory(inputs, sizeof(inputs));
	inputs[0].type = INPUT_KEYBOARD;
	inputs[0].ki.wVk = VK_LWIN;
	inputs[1].type = INPUT_KEYBOARD;
	inputs[1].ki.wVk = VK_LWIN;
	inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
	UINT uSent = SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT));
	Sleep(100);
	uSent = SendInput(ARRAYSIZE(inputs), inputs, sizeof(INPUT));
#endif
	

	//if (val.hmodule == NULL)val.hmodule = LoadLibrary((char*)get_string(143).c_str());
	//if (val.Hooked_function_PTR == NULL)val.Hooked_function_PTR = GetProcAddress(val.hmodule, (char*)get_string(145).c_str());


	HWND Check = NULL;
	Check = FindWindowA(skCrypt("DayZ"), 0);
	if (Check == NULL)
		while (Check == NULL)
			Check = FindWindowA(skCrypt("DayZ"), 0);

	Sleep(5000);
	CreateThread(0, NULL, BuffProc, (LPVOID)L"G", NULL, NULL);

#ifdef INTERNAL
	HWND original_worker_window = FindWindowA(skCrypt("WorkerW"), 0);
	int original_worker_style = GetWindowLongA(original_worker_window, GWL_EXSTYLE);
#endif

	OverlayFunctions::GetTargetWindow();
	OverlayFunctions::CreateClass(WinProcedure, (char*)skCrypt(""), (char*)skCrypt("WorkerW"));
	OverlayFunctions::CreateWindowOverlay();
	DirectxFunctions::DirectXInit(Overlay.Window);
	gui::CreateImGui(Overlay.Window, DirectX.Device);
	SetForegroundWindow(Overlay.Window);

#ifdef INTERNAL
	original_worker_style |= WS_EX_TRANSPARENT;
	original_worker_style |= WS_EX_TOOLWINDOW;
	SetWindowLongA(Overlay.Window, GWL_EXSTYLE, original_worker_style);
	SetWindowLongA(original_worker_window, GWL_EXSTYLE, original_worker_style);
#endif

	for (;;)
	{
		OverlayFunctions::UpdateOverlayState(Status.MenuOn, Overlay.Window);
		OverlayFunctions::topmost_manager(Overlay.Window, Target.Window, Status.MenuOn);

		if (PeekMessage(&Overlay.Message, Overlay.Window, 0, 0, PM_REMOVE))
		{
			DispatchMessage(&Overlay.Message);
			TranslateMessage(&Overlay.Message);
		}

		if (FindWindowA(skCrypt("DayZ"), 0) == NULL)
		{
#ifdef INTERNAL
			return 0;
#else
			exit(1);
#endif
		}
		if (GetAsyncKeyState(VK_INSERT) & 1)
			Status.MenuOn = !Status.MenuOn;
		if (GetAsyncKeyState(VK_F11) & 1)
		{
#ifdef INTERNAL
			return 0;
#else
			exit(1);
#endif
		}

		OverlayFunctions::GetTargetWindow();
		Sleep(1);
	}

	
	return 0;
}

#ifdef INTERNAL
BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
	if (ul_reason_for_call == DLL_PROCESS_ATTACH)
	{
		hInstance = hModule;
		CreateThread(0, NULL, ThreadProc, (LPVOID)L"X", NULL, NULL);
	}
	return TRUE;
}
#else
INT WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, INT nCmdShow)
{
	ThreadProc();
	return TRUE;
}
#endif








