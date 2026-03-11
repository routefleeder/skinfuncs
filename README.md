# skinfuncs
A plugin for the SA-MP server that adds the ability to work with user TXD remaps like [PedFuncs by Junior_Djjr](https://github.com/JuniorDjjr/PedFuncs), but it synced in San Andreas Multiplayer.

Example:
```pawn
#include <sscanf2>
#include <Pawn.CMD>
#include <skinfuncs>

public OnPlayerRemaped(playerid, textureid)
{
	printf("Callback: PlayerID: %d; RemapID: %d", playerid, textureid);
	return 1;
}


CMD:sett(playerid, params[])
{
    if(sscanf(params, "ii", params[0], params[1])) return 1;
    
    SetPlayerTexture(params[0], params[1]);
    
    return 1;
}

CMD:sets(playerid, params[])
{
	if(sscanf(params, "ii", params[0], params[1])) return 1;
	
	SetPlayerSkin(params[0], params[1]);
	
	return 1;
}
```
