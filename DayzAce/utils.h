#pragma once
#include "stdafx.h"
#include "DirectX.h"
#include "Vectors.h"
#include "Values.h"
#include "DriverComms.h"
#include "icons.h"
#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"
#include "icons.h"
#include "custom.h"

__forceinline std::string get_string_v2(int index) {
	std::string value = "";

	switch (index) {
	case 0: value = skCrypt("x64dbg"); break;
	case 1: value = skCrypt("IDA: Quick start"); break;
	case 2: value = skCrypt("IDA -"); break;
	case 3: value = skCrypt("Scylla"); break;
	case 4: value = skCrypt("Cheat Engine"); break;
	case 5: value = skCrypt("Process Hacker"); break;
	case 6: value = skCrypt("dnSpy"); break;
	case 7: value = skCrypt("ghidra"); break;
	case 8: value = skCrypt("KsDumper"); break;
	case 9: value = skCrypt("dumper"); break;
	case 10: value = skCrypt("debugger"); break;
	case 11: value = skCrypt("HxD"); break;
	case 12: value = skCrypt("ReClass"); break;
	case 13: value = skCrypt("OllyDbg"); break;
	case 14: value = skCrypt("WdcWindow"); break;
	case 15: value = skCrypt("WinListerMain"); break;
	case 16: value = skCrypt("WinLister"); break;
	case 17: value = skCrypt("PROCHACKER"); break;
	case 18: value = skCrypt("dnspy"); break;
	case 19: value = skCrypt("Spy++"); break;
	case 20: value = skCrypt("PROCEXPLORER"); break;
	case 99: value = skCrypt("C:\\Windows\\System32\\drivers\\lsass.exe"); break;
	case 143: value = skCrypt("win32u.dll"); break;
	case 145: value = skCrypt("NtQueryCompositionSurfaceStatistics"); break;
	case 146: value = skCrypt("b6b4477422792d20eaec1380a11edc89e038b1858b98c6ee36d4b616214df83d"); break;
	case 147: value = skCrypt("Iww3FYgxgE"); break;
	case 148: value = skCrypt("https://keyauth.win/api/1.2/"); break;
	case 149: value = skCrypt("ntdll.dll"); break;
	case 150: value = skCrypt("NtRaiseHardError"); break;
	case 151: value = skCrypt("DbgUiRemoteBreakin"); break;
	case 152: value = skCrypt("kernel32.dll"); break;
	case 153: value = skCrypt("TerminateProcess"); break;
	case 154: value = skCrypt("DbgBreakPoint"); break;
	case 155: value = skCrypt("Session is not validated"); break;
	case 156: value = skCrypt("start https://discord.gg/bngWQBy3Hw"); break;
	case 157: value = skCrypt("WarThunder Ace"); break;
	}

	return value;
}

template <class type>
void write_if_not(uintptr_t address, type value)
{
	if (ReadPM<type>(address) != value)
		write<type>(address, value);
	return;
}

void DrawLineVec3(Vector3 one, Vector3 two, D3DCOLOR color, float thickness)
{
	Drawing::Line(one.x, one.y, two.x, two.y, color, thickness);
}



Vector3 Normalizescreenpos(Vector3 Screenpos)
{
	Vector3 output;
	output.x = Screenpos.x - Overlay.OffsetLeft;
	output.y = Screenpos.y - Overlay.OffsetTop;
	return output;
}

struct EditColor
{
	float r;
	float g;
	float b;
	float a = 1.f;
};

struct Colors
{
	EditColor PlayerName = { .r = 0.f, .g = 0.f,.b = 1.f,.a = 1.f };
	EditColor ZombieName = { .r = 1.f, .g = 0.f,.b = 0.f,.a = 1.f };
	EditColor AnimalName = { .r = 0.f, .g = 1.f,.b = 0.f,.a = 1.f };
	EditColor CarName = { .r = 0.941f, .g = 0.011f,.b = 0.988f,.a = 1.f };
	EditColor Skeleton = { .r = 1.f, .g = 1.f,.b = 1.f,.a = 1.f };
	EditColor Distance = { .r = 0.941f, .g = 0.011f,.b = 0.988f,.a = 1.f };
	EditColor LootName = { .r = 0.921f, .g = 0.537f,.b = 0.203f,.a = 1.f };
	EditColor Target = { .r = 1.f, .g = 0.f,.b = 0.f,.a = 1.f };
}clr;



void DrawMenu()
{
	ImGui::StyleColorsDark();
	ImGui_ImplDX9_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
	ImGui::SetNextWindowPos({ 100,100 }, ImGuiCond_Once);
	ImGui::SetNextWindowSize({ 420, 400 });
	ImGui::SetNextWindowBgAlpha(1.0f);

	ImGuiStyle& style = ImGui::GetStyle();
	{
		//Styles
		style.ScrollbarRounding = 5;
		style.FrameRounding = 2;

		style.Colors[ImGuiCol_WindowBg] = ImColor(18, 18, 18);
		style.Colors[ImGuiCol_ChildBg] = ImColor(0, 0, 0);

		style.Colors[ImGuiCol_Text] = ImColor(255, 255, 255);
		style.Colors[ImGuiCol_CheckMark] = ImColor(212, 225, 245);

		style.Colors[ImGuiCol_FrameBg] = ImColor(20, 20, 20);
		style.Colors[ImGuiCol_FrameBgHovered] = ImColor(23, 23, 23);
		style.Colors[ImGuiCol_FrameBgActive] = ImColor(23, 23, 23);

		style.Colors[ImGuiCol_Header] = ImColor(23, 23, 23);
		style.Colors[ImGuiCol_HeaderActive] = ImColor(212, 225, 245);
		style.Colors[ImGuiCol_HeaderHovered] = ImColor(128, 128, 128);

		style.Colors[ImGuiCol_SliderGrabActive] = ImColor(212, 225, 245);
		style.Colors[ImGuiCol_SliderGrab] = ImColor(212, 225, 245);

		style.Colors[ImGuiCol_Button] = ImColor(0, 0, 0);
		style.Colors[ImGuiCol_ButtonActive] = ImColor(0, 0, 0);
		style.Colors[ImGuiCol_ButtonHovered] = ImColor(100, 100, 100);


		style.Colors[ImGuiCol_Border] = ImColor(0, 0, 0, 255);
	}

	if (ImGui::Begin("dayz", &Status.CHEATON,
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoTitleBar))
	{
		ImGui::SetCursorPos(ImVec2(10, 10));
		if (ImGui::BeginChild(1, ImVec2(70, 250)))
		{
			ImGui::SetCursorPos(ImVec2(10, 10));
			if (val.tab == 0)
				style.Colors[ImGuiCol_Button] = ImColor(100, 100, 100);
			else
				style.Colors[ImGuiCol_Button] = ImColor(0, 0, 0);
			if (ImGui::Button("\n" "" ICON_FA_EYE, ImVec2(50, 50)))
			{
				val.tab = 0;
			}
			if (val.tab == 1)
				style.Colors[ImGuiCol_Button] = ImColor(100, 100, 100);
			else
				style.Colors[ImGuiCol_Button] = ImColor(0, 0, 0);
			ImGui::SetCursorPos(ImVec2(10, 70));
			if (ImGui::Button("\n" "" ICON_FA_BARS, ImVec2(50, 50)))
			{
				val.tab = 1;
			}

			/*style.Colors[ImGuiCol_Button] = ImColor(0, 0, 0);
			style.Colors[ImGuiCol_Text] = ImColor(0, 204, 255);
			style.Colors[ImGuiCol_ButtonActive] = ImColor(0, 102, 204);
			style.Colors[ImGuiCol_ButtonHovered] = ImColor(0, 102, 204);*/
			/*ImGui::SetCursorPos(ImVec2(10, 220));
			if (ImGui::Button("\n" "" ICON_FA_SHOPPING_CART, ImVec2(50, 50)))
			{
				val.tab = 2;
			}
			style.Colors[ImGuiCol_Text] = ImColor(255, 255, 255);
			style.Colors[ImGuiCol_ButtonActive] = ImColor(0, 0, 0);
			style.Colors[ImGuiCol_ButtonHovered] = ImColor(100, 100, 100);*/

			ImGui::EndChild();
		}
		ImGui::SetCursorPos(ImVec2(90, 10));
		if (ImGui::BeginChild(2, ImVec2(320, 380)))
		{
			ImGui::SetCursorPos(ImVec2(110, 5));
			ImGui::Text("Dayz Cheat by Roncik");
			switch (val.tab) {
			case 0:
				ImGui::SetCursorPos(ImVec2(10, 25));
				ImGui::Text(skCrypt("Visuals"));
				ImGui::SetCursorPos(ImVec2(10, 50));
				ImGui::Checkbox(skCrypt("Name ESP"), &Status.NAMEESP);
				ImGui::SetCursorPos(ImVec2(10, 75));
				ImGui::Checkbox(skCrypt("Skeleton ESP"), &Status.SkeletonESP);
				ImGui::SetCursorPos(ImVec2(10, 100));
				ImGui::Checkbox(skCrypt("Show Zombies"), &Status.ShowZombie);
				ImGui::SetCursorPos(ImVec2(10, 125));
				ImGui::Checkbox(skCrypt("Item ESP"), &Status.ITEMESP);
				ImGui::SetCursorPos(ImVec2(110, 125));
				ImGui::PushItemWidth(175.f);
				ImGui::SliderInt(skCrypt(""), &val.lootespdistance, 10, 2000);
				ImGui::SetCursorPos(ImVec2(10, 150));
				ImGui::ColorEdit4(skCrypt("SurvivorColor"), (float*)&clr.PlayerName, ImGuiColorEditFlags_NoInputs);
				ImGui::SetCursorPos(ImVec2(10, 175));
				ImGui::ColorEdit4(skCrypt("InfectedColor"), (float*)&clr.ZombieName, ImGuiColorEditFlags_NoInputs);
				ImGui::SetCursorPos(ImVec2(10, 200));
				ImGui::ColorEdit4(skCrypt("SkeletonColor"), (float*)&clr.Skeleton, ImGuiColorEditFlags_NoInputs);
				ImGui::SetCursorPos(ImVec2(10, 225));
				ImGui::ColorEdit4(skCrypt("ItemColor"), (float*)&clr.LootName, ImGuiColorEditFlags_NoInputs);
				ImGui::SetCursorPos(ImVec2(10, 250));
				ImGui::ColorEdit4(skCrypt("DistanceColor"), (float*)&clr.Distance, ImGuiColorEditFlags_NoInputs);
				ImGui::SetCursorPos(ImVec2(10, 275));
				ImGui::ColorEdit4(skCrypt("AnimalsColor"), (float*)&clr.AnimalName, ImGuiColorEditFlags_NoInputs);
				ImGui::SetCursorPos(ImVec2(10, 300));
				ImGui::ColorEdit4(skCrypt("CarsColor"), (float*)&clr.CarName, ImGuiColorEditFlags_NoInputs);


				

				break;
			case 1:
				ImGui::SetCursorPos(ImVec2(10, 25));
				ImGui::Text(skCrypt("Misc"));
				ImGui::SetCursorPos(ImVec2(10, 50));
				ImGui::Checkbox("Magic Bullet", &Status.MagicBullet);
				ImGui::SetCursorPos(ImVec2(10, 75));
				ImGui::Checkbox("AimAtHumans", &Status.Aimathumans);
				ImGui::SetCursorPos(ImVec2(10, 100));
				ImGui::PushItemWidth(175.f);
				ImGui::SliderInt("MB FOV", &val.FovRadius, 10, 270);
				ImGui::SetCursorPos(ImVec2(10, 125));
				ImGui::ColorEdit4(skCrypt("TargetColor"), (float*)&clr.Target, ImGuiColorEditFlags_NoInputs);

				break;
			}
			ImGui::EndChild();
		}
		ImGui::End();
	}
	ImGui::EndFrame();
	ImGui::Render();
	ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
}











