#pragma once
#include "sampgdk.h"
#include "Callbacks.h"

namespace PluginNatives {
    cell AMX_NATIVE_CALL SetPlayerTexture(AMX* amx, cell* params);
    cell AMX_NATIVE_CALL GetPlayerTexture(AMX* amx, cell* params);
}