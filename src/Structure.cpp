#include "Structure.h"
#include "SetHooks.h"
#include "InitStuff.h"

namespace Structure {

SkinFuncs* oSkinFuncs = nullptr;

SkinFuncs::SkinFuncs(unsigned int size) : playerTextures(size, -1) {};
SkinFuncs::~SkinFuncs()
{
    if (PluginInitialize::opSendRPCWorldPlayerAdd)
    {
        SetHooks::RemoveJmpHook(0x486DE0, 7, PluginInitialize::opSendRPCWorldPlayerAdd);
        PluginInitialize::opSendRPCWorldPlayerAdd = nullptr;
    }
}

void SkinFuncs::AssignPlayerTexture(unsigned int playerid, int textureid)
{
    this->playerTextures[playerid] = textureid;
}

int SkinFuncs::GetPlayerTexture(unsigned int playerid)
{
    return this->playerTextures[playerid];
}

}