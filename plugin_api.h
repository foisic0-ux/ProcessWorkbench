#pragma once
#include <windows.h>
#include <cstdint>

// Plugins run inside the dedicated ProcessWorkbench plugin host.
struct WorkbenchPluginContext {
    DWORD size;
    DWORD version;
    HWND owner;
    // Optional extension. A cooperative plugin observes this event, stops its
    // workers and returns from its entry point before the host unloads it.
    HANDLE stopEvent;
};
using WorkbenchPluginEntry = int (WINAPI *)(const WorkbenchPluginContext*);
inline constexpr DWORD WorkbenchPluginVersion = 1;
inline constexpr char WorkbenchPluginEntryName[] = "WorkbenchPluginMain";
