#include "PluginNatives.h"
#include "BitStream.h"
// #include <string>
// #include "sampgdk.h"
#include "PluginPointers.h"
// #include "Callbacks.h"
#include "InitStuff.h"

#include "Structure.h"

using namespace Structure;

cell AMX_NATIVE_CALL PluginNatives::SetPlayerTexture(AMX* amx, cell* params)
{
    cell playerid = (cell)params[1];
    cell textureid = (cell)params[2];
    
    if(playerid > sampgdk_GetMaxPlayers()) return -1;

    oSkinFuncs->AssignPlayerTexture(playerid, textureid);
    
    int skin = 0;
    RakNet::BitStream bs;
    bs.Write((short)playerid);
    bs.Write(skin);
    bs.Write(textureid);

    if(sampgdk_IsPlayerConnected(playerid))
    {
        PluginPointers::GetCNetGamePointer()->SendToPlayer(&PluginInitialize::rpcId, &bs, playerid, 0);
    }

    for(int i = 0; i < sampgdk_GetMaxPlayers(); i++)
    {
        if(!sampgdk_IsPlayerConnected(i)) continue;

        if(sampgdk_IsPlayerStreamedIn(playerid, i))
        {
            PluginPointers::GetCNetGamePointer()->SendToPlayer(&PluginInitialize::rpcId, &bs, i, 0);
        }
    }

    PluginCallbacks::OnPlayerRemaped(textureid, playerid);

    return 0;
}

cell AMX_NATIVE_CALL PluginNatives::GetPlayerTexture(AMX* amx, cell* params)
{
    cell playerid = (cell)params[1];
    
    if(playerid > sampgdk_GetMaxPlayers()) return -1;

    int textureid = oSkinFuncs->GetPlayerTexture(playerid);

    return textureid;
}

//     int playerid;
//     int textureid;
//     RakNet::BitStream stream = RakNet::BitStream(rpcparams->input, rpcparams->numberOfBitsOfData / 8 + 1, true);
//     stream.Read(playerid);
//     stream.Read(textureid);