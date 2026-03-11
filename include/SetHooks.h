#pragma once

#include <windows.h>
#include <stdint.h>

namespace SetHooks {
    void* SetCallHook(uintptr_t HookAddress, void* DetourFunction);
    void* SetJmpHook(uintptr_t HookAddress, size_t HookSize, void* DetourFunction);
    void RemoveJmpHook(uintptr_t HookAddress, size_t HookSize, void* Trampoline);
}