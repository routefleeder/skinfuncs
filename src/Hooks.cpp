#include <iostream>
#include "InitStuff.h"
#include "SetHooks.h"
#include "Structure.h"
#include "PluginPointers.h"
#include "CnetGame.h"
#include "RakServerInterface.h"
#include "CPlayer.h"

using namespace Structure;

void* PluginInitialize::opSendRPCWorldPlayerAdd = nullptr;

void HOOK_WorldPlayerAdd(CPlayer* pPlayer, short playerid)
{
    unsigned char* rawPtr = (unsigned char*)pPlayer;
    int pSkin = *(int*)(rawPtr + 0x2BFD + 1);
    WORD wPlayerId = *(WORD*)(rawPtr + 0x2967);

    int textureid = oSkinFuncs->GetPlayerTexture(wPlayerId);

    RakNet::BitStream bs;
    bs.Write(wPlayerId);
    bs.Write(pSkin);
    bs.Write(textureid);
    
    PluginPointers::GetCNetGamePointer()->SendToPlayer(&PluginInitialize::rpcId, &bs, playerid, 0);
}

void __declspec(naked) HOOK_Raw_WorldPlayerAdd(void)
{
    static CPlayer* pPlayer;
    static short playerid;
    __asm {
        mov pPlayer, ecx
        mov eax, [esp + 0x04]
        mov playerid, ax
        pushad
    }

    HOOK_WorldPlayerAdd(pPlayer, playerid);

    __asm {
        popad
        jmp PluginInitialize::opSendRPCWorldPlayerAdd
    }
}

void PluginInitialize::RegisterHooks()
{
    PluginInitialize::opSendRPCWorldPlayerAdd = SetHooks::SetJmpHook(0x486DE0, 7, &HOOK_Raw_WorldPlayerAdd);
}