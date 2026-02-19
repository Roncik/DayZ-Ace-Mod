#pragma once
#include "stdafx.h"



struct world
{
	char pad_0000[440]; //0x0000
	int64_t Cameraptr; //0x01B8
	char pad_01C0[3136]; //0x01C0
	int64_t BulletManager; //0x0E00
	int32_t BulletManagerSize; //0x0E08
	char pad_0E0C[316]; //0x0E0C
	int64_t NearEntityTablePtr; //0x0F48
	int32_t NearEntityTableSize; //0x0F50
	char pad_0F54[316]; //0x0F54
	int64_t FarEntityTablePtr; //0x1090
	int32_t FarEntityTableSize; //0x1098
	char pad_109C[4012]; //0x109C
	int32_t loottablescount; //0x2048
	char pad_204C[20]; //0x204C
	int64_t FirstLootTablePtr; //0x2060
	char pad_2068[2304]; //0x2068
	int64_t lptr1; //0x2968
};


class entity
{
public:
	char pad_0000[8]; //0x0000
	int64_t checkptr; //0x0008
	char pad_0010[360]; //0x0010
	int8_t IsDead; //0x0178
	char pad_0179[7]; //0x0179
	int64_t nameptr; //0x0180
	char pad_0188[72]; //0x0188
	int64_t VisualState; //0x01D0
	char pad_01D8[1216]; //0x01D8
	int64_t SkeletonPtrZombie; //0x0698
	char pad_06A0[384]; //0x06A0
	int64_t SkeletonPtrHuman; //0x0820
};


class EntitiesArray
{
public:
	uintptr_t Entity[1000];
};
EntitiesArray NearEntitiesArray;
EntitiesArray FarEntitiesArray;


struct Values
{
	uintptr_t Process;
	uintptr_t gameModule;
	uintptr_t worldptr;
	world World;
	uintptr_t Camera;
	uintptr_t NearEntityTable;
	uintptr_t FarEntityTable;
	uintptr_t SlowEntityTable;
	uintptr_t LootEntityTable;
	Vec3 InvertedViewTranslation;
	Vec3 InvertedViewRight;
	Vec3 InvertedViewUp;
	Vec3 InvertedViewForward;
	Vec3 ViewPortSizeVec;
	Vec3 ProjectionD1Vec;
	Vec3 ProjectionD2Vec;
	Vec3 ScreenPosition;
	Vec3 HeadScreenPosition;
	entity NearPlayerEntity;
	entity FarPlayerEntity;
	entity localPlayer;
	uintptr_t LootEntity;
	uintptr_t VisualState;
	uintptr_t BulletTable;
	uintptr_t BulletEntity;
	entity TargetEntity;
	Vec3 EntityCOORDS;
	Vec3 EntityHeadCOORDS;
	Vec3 BulletEntityCOORDS;
	Vec3 LocalCOORDS;
	Vec3 TargetCOORDS;
	float Distance;
	int NetworkID;
	int NearEntityTableSize;
	int FarEntityTableSize;
	int LootEntityTableSize;
	int LootTableCheck[50];
	int EntityType;
	HMODULE hmodule;
	HANDLE ProcessHandle;
	BOOLEAN TargetChosen = false;
	int FovRadius = 30;
	float aimbotheight = 0.0f;
	int lootespdistance = 200;
	bool isDead;
	uintptr_t lootentbuff[20][10000];
	Vec3 posbuff[20][10000];
	void* Hooked_function_PTR;
	HWND consolewindow;
	int tab = 0;
	bool antidebug = false;
}val;

struct Offsets
{
	uintptr_t Worldptr = 0x414CF70; //"DefaultWorld"  <DayZ_x64.exe>+0x40C3F98
	uintptr_t Cameraptr = 0x1B8;
	uintptr_t NearEntityTablePtr = 0x0ED0;
	uintptr_t FarEntityTablePtr = 0x1018;
	uintptr_t SlowEntityTablePtr = 0x1F68;
	uintptr_t VisualStatePtr = 0x1C0;
	uintptr_t LootTablePtr = 0x1FD0;
	uintptr_t loottablesize = 0x1FC8;
	uintptr_t LootTablePtr2 = 0x2078;
	uintptr_t loottablesize2 = 0x2088;
	uintptr_t BulletManager = 0x0D88;
	uintptr_t isDead = 0x175;
}offsets;




struct Status
{
	bool CHEATON = true;
	bool MenuOn = false;
	bool NAMEESP = false;
	bool ITEMESP = false;
	bool ShowZombie = false;
	bool Box2D = false;
	bool Menu = true;
	bool MagicBullet = false;
	bool Aimathumans = false;
	bool espmenu = false;
	bool Mbmenu = false;
	bool SkeletonESP = false;
	bool showmeskeleton = false;
}Status;

class Camera
{
public:
	char pad_0000[8]; //0x0000
	Vec3 InvertedViewRight; //0x0008
	Vec3 InvertedViewUp; //0x0014
	Vec3 InvertedViewForward; //0x0020
	Vec3 InvertedViewTranslation; //0x002C
	char pad_0038[32]; //0x0038
	Vec3 ViewPortSizeVec; //0x0058
	char pad_0064[108]; //0x0064
	Vec3 ProjectionD1Vec; //0x00D0
	Vec3 ProjectionD2Vec; //0x00DC
};