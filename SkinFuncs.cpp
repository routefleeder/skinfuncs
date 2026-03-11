// #include "ptl.h"
// #include <windows.h>
#include <thread>
// #include "sampgdk.h"
#include "PluginNatives.h"
#include "plugincommon.h"
#include "InitStuff.h"
#include "PluginPointers.h"
#include "Structure.h"

using namespace Structure;

extern void *pAMXFunctions;


AMX_NATIVE_INFO NATIVES_LIST[] =
{
  {"SetPlayerTexture", PluginNatives::SetPlayerTexture},
  {"GetPlayerTexture", PluginNatives::GetPlayerTexture},
  { 0, 0 },
};

inline bool CreatePluginObject()
{
  if(oSkinFuncs == nullptr)
  {
    oSkinFuncs = new Structure::SkinFuncs(sampgdk_GetMaxPlayers());
  }
  return true;
}

inline bool RemovePluginObject()
{
  if(oSkinFuncs != nullptr)
  {
    delete oSkinFuncs;
    oSkinFuncs = nullptr;
  }
  return true;
}

PLUGIN_EXPORT bool PLUGIN_CALL Load(void **ppData) {
  std::thread(PluginInitialize::InitializeCNetGame).detach();
  pAMXFunctions = ppData[PLUGIN_DATA_AMX_EXPORTS];
  sampgdk_logprintf("\n----------------------------------------\nskinfuncs plugin v1.0 successfully loaded!\n\nAuthor: routefleeder\n\nhttps://github.com/routefleeder/skinfuncs\n----------------------------------------\n");

  // CreatePluginObject();

  return sampgdk::Load(ppData);
}

PLUGIN_EXPORT void PLUGIN_CALL Unload()
{
  RemovePluginObject();
  return sampgdk::Unload();
}

PLUGIN_EXPORT int PLUGIN_CALL AmxLoad(AMX* amx)
{
  // CreatePluginObject();
  return amx_Register(amx, NATIVES_LIST, -1);
}

PLUGIN_EXPORT int PLUGIN_CALL AmxUnload(AMX *amx)
{
  // return RemovePluginObject();
  return true;
}

PLUGIN_EXPORT unsigned int PLUGIN_CALL Supports() {
  return sampgdk::Supports() | SUPPORTS_VERSION | SUPPORTS_AMX_NATIVES | SUPPORTS_PROCESS_TICK;
}

PLUGIN_EXPORT bool PLUGIN_CALL OnGameModeInit()
{
  return CreatePluginObject();
}

PLUGIN_EXPORT bool PLUGIN_CALL OnGameModeExit()
{
  return RemovePluginObject();
}

PLUGIN_EXPORT void PLUGIN_CALL ProcessTick()
{
  sampgdk::ProcessTick();
}