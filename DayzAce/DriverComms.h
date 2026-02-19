#pragma once
#include "stdafx.h"
#include "Values.h"
#include "skStr.h"

typedef struct _NULL_MEMORY
{
	void* buff_address;
	ULONGLONG	size;
	UINT_PTR	address;
	int			check;
	BOOLEAN		write, read, req_base, antidebug;
	ULONG		pid;
	void* output;
	const char* module_name;
	ULONG64		base_address;
}NULL_MEMORY;

struct HandleDisposer
{
	using pointer = HANDLE;
	void operator()(HANDLE handle) const
	{
		if (handle != NULL || handle != INVALID_HANDLE_VALUE)
		{
			CloseHandle(handle);
		}
	}
};
using unique_handle = std::unique_ptr<HANDLE, HandleDisposer>;

template<typename ... Arg> uint64_t call_hook(const Arg ... args)
{
	//void* hooked_func = GetProcAddress(val.hmodule, skCrypt("NtQueryCompositionSurfaceStatistics")); //NtQueryCompositionSurfaceStatistics  NtSetCompositionSurfaceStatistics  NtGdiDdCanCreateSurface

	auto func = static_cast<uint64_t(_fastcall*)(Arg...)>(val.Hooked_function_PTR);

	return func(args ...);
}

std::uint32_t get_process_id(std::string_view process_name)
{
	PROCESSENTRY32 processentry;
	const unique_handle snapshot_handle(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL));

	if (snapshot_handle.get() == INVALID_HANDLE_VALUE)
		return NULL;

	processentry.dwSize = sizeof(MODULEENTRY32);

	while (Process32Next(snapshot_handle.get(), &processentry) == TRUE)
	{
		if (process_name.compare(processentry.szExeFile) == NULL)
		{
			return processentry.th32ProcessID;
		}
	}
	return processentry.th32ProcessID;
}

static uintptr_t get_module_base_address(uintptr_t procId, const char* modName)
{
	HANDLE hModule = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, procId);
	MODULEENTRY32 mEntry;
	mEntry.dwSize = sizeof(mEntry);

	do
	{
		if (!_stricmp(mEntry.szModule, modName))
		{
			CloseHandle(hModule);
			return (uintptr_t)mEntry.hModule;
		}
	} while (Module32Next(hModule, &mEntry));
	return 0;
}

static ULONG64 get_module_size(const char* module_name)
{
	DWORD procId = get_process_id(module_name);
	HANDLE hModule = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, procId);
	MODULEENTRY32 mEntry;
	mEntry.dwSize = sizeof(mEntry);

	do
	{
		if (!strcmp(mEntry.szModule, module_name))
		{
			CloseHandle(hModule);
			return (uintptr_t)mEntry.dwSize;
		}
	} while (Module32Next(hModule, &mEntry));
	return 0;
}

template <class T> __forceinline T ReadPM(UINT_PTR read_address)
{
	T response{};
	ReadProcessMemory(val.ProcessHandle, (LPBYTE*)read_address, &response, sizeof(T), 0);
	return response;
}

template <class T> __forceinline T ReadPM_secure(UINT_PTR read_address, UINT_PTR read_size)
{
	T response{};
	ReadProcessMemory(val.ProcessHandle, (void*)read_address, &response, read_size, 0);
	return response;
}

bool write_memory(UINT_PTR write_address, UINT_PTR source_address, SIZE_T write_size)
{
	bool status = WriteProcessMemory(val.ProcessHandle, (void*)write_address, &source_address, write_size, 0);
	return status;
}

template<typename S> bool write(UINT_PTR write_address, const S& value)
{
	return write_memory(write_address, (UINT_PTR)&value, sizeof(S));
}

bool being_debugged_kernel()
{
	NULL_MEMORY instructions;
	instructions.check = 76542454;
	instructions.address = 0;
	instructions.pid = GetCurrentProcessId();
	instructions.write = FALSE;
	instructions.read = FALSE;
	instructions.req_base = FALSE;
	instructions.antidebug = TRUE;
	instructions.base_address = 0;
	instructions.size = 0;

	call_hook(40521, 176, &instructions);

	if (instructions.address == 101)
		return true;
	else
		return false;
}

bool being_debugged_kernel_thread()
{
	NULL_MEMORY instructions;
	instructions.check = 76542454;
	instructions.address = 0;
	instructions.pid = GetCurrentThreadId();
	instructions.write = FALSE;
	instructions.read = FALSE;
	instructions.req_base = FALSE;
	instructions.antidebug = TRUE;
	instructions.base_address = 0;
	instructions.size = 0;

	call_hook(40521, 176, &instructions);

	if (instructions.address == 101)
		return true;
	else
		return false;
}

template <class T> T ReadOwnProcessPM(UINT_PTR read_address)
{
	T response{};
	NULL_MEMORY instructions;
	instructions.check = 76542454;
	instructions.pid = GetCurrentProcessId();
	instructions.size = sizeof(T);
	instructions.address = read_address;
	instructions.read = TRUE;
	instructions.write = FALSE;
	instructions.req_base = FALSE;
	instructions.output = &response;

	call_hook(40521, 176, &instructions);

	return response;
}

bool WriteOwnProcessPM(UINT_PTR write_address, UINT_PTR source_address, SIZE_T write_size)
{
	NULL_MEMORY instructions;
	instructions.check = 76542454;
	instructions.address = write_address;
	instructions.pid = GetCurrentProcessId();
	instructions.write = TRUE;
	instructions.read = FALSE;
	instructions.req_base = FALSE;
	instructions.buff_address = (void*)source_address;
	instructions.size = write_size;

	call_hook(40521, 176, &instructions);

	return true;

}

__forceinline void ForceBSOD()
{
	NULL_MEMORY instructions;
	instructions.check = 76542354; //On Purpose
	instructions.address = 0;
	instructions.pid = 0;
	instructions.write = FALSE;
	instructions.read = FALSE;
	instructions.req_base = FALSE;
	instructions.antidebug = TRUE;
	instructions.base_address = 200;

	call_hook(40521, 176, &instructions);
}