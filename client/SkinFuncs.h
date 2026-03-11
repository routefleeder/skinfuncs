#pragma once

#include <vector>

extern void* opCNet__InitialNotification;
extern bool sampIsReady;
extern uintptr_t dwSAMP;
extern char rpcId;

extern const int TEXTURE_LIMIT;
extern unsigned int cutsceneRunLastTime;

void WorldPlayerAdd__GetPlayerTextureId(RPCParameters *rpcparams);

class SkinFuncs
{
    private:
        std::vector<int> playerTextures;
    public:
        SkinFuncs(HMODULE hModule);

        void RegisterRPCs();
        void AssignPlayerTexture(unsigned int playerid, int textureid);
        int GetPlayerTexture(unsigned int playerid);
        void ResizePlayerTexturesArr(unsigned int newsize, int textureids);
};