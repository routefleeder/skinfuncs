#include <windows.h>
#include <thread>
#include "sampapi/CNetGame.h"
#include "raknet/RakClient.h"
#include "sampapi/CChat.h"
#include "plugin.h"
#include "common.h"
#include "CBaseModelInfo.h"
#include "CPedModelInfo.h"
#include "CModelInfo.h"
#include "CTxdStore.h"
#include "CCutsceneMgr.h"
#include "CTimer.h"
#include "sampapi/Synchronization.h"
#include "sampapi/CPlayerPool.h"
#include "SetHooks.h"
#include "SkinFuncs.h"

using namespace plugin;

bool sampIsReady = false;
uintptr_t dwSAMP = 0;
SkinFuncs* oSkinfClient = nullptr;
char rpcId = 242;

const int TEXTURE_LIMIT = 8;
unsigned int cutsceneRunLastTime = 0;
std::vector<std::pair<RwTexture**, RwTexture*>> resetEntries;

sampapi::v037r3::CNetGame* pNetGame = nullptr;

class PedExtended
{
public:
	int curRemapNum[TEXTURE_LIMIT];
	int TotalRemapNum[TEXTURE_LIMIT];
	RwTexture * originalRemap[TEXTURE_LIMIT];
	std::list<RwTexture*> remaps[TEXTURE_LIMIT]; // массив из указателей struct RwTexture

	PedExtended(CPed *ped) // конструктор обнуления при инициализации
	{
		for (int i = 0; i < TEXTURE_LIMIT; ++i)
		{
			originalRemap[i] = nullptr;
			curRemapNum[i] = -1;
			TotalRemapNum[i] = 0;
		}
	}
};
PedExtendedData<PedExtended> extData;

int GetIndexFromTexture(PedExtended *info, std::string name, RwTexDictionary * pedTxdDic)
{
	int i;
	for (i = 0; i < TEXTURE_LIMIT; ++i)
	{
		if (info->originalRemap[i] != nullptr)
		{
			std::string nameStr = info->originalRemap[i]->name;
			if (nameStr.compare(name) == 0) return i;
		}
		else
		{
			info->originalRemap[i] = RwTexDictionaryFindNamedTexture(pedTxdDic, &name[0]);
			return i;
		}
	}
	return -1;
}

void FindRemaps(CPed* ped)
{
    if(!sampIsReady) return;

    if (!oSkinfClient || !sampapi::v037r3::RefNetGame()) return;
    auto pPools = sampapi::v037r3::RefNetGame()->m_pPools;
    if (!pPools || !pPools->m_pPlayer) return;

	PedExtended &info = extData.Get(ped);
	// info = PedExtended(ped);
    for (int i = 0; i < TEXTURE_LIMIT; ++i) {
        info.remaps[i].clear();
        info.TotalRemapNum[i] = 0;
        info.originalRemap[i] = nullptr;
    }

	CBaseModelInfo* pedModelInfo = (CBaseModelInfo *)CModelInfo::GetModelInfo(ped->m_nModelIndex);
	if (pedModelInfo)
	{
		TxdDef pedTxd = CTxdStore::ms_pTxdPool->m_pObjects[pedModelInfo->m_nTxdIndex];

		RwTexDictionary * pedTxdDic = pedTxd.m_pRwDictionary;
		if (pedTxdDic)
		{
			RwLinkList *objectList = &pedTxdDic->texturesInDict;
			if (!rwLinkListEmpty(objectList))
			{
				RwTexture * texture;
				RwLLLink * current = rwLinkListGetFirstLLLink(objectList);
				RwLLLink * end = rwLinkListGetTerminator(objectList);

				std::string originalRemapName;

				current = rwLinkListGetFirstLLLink(objectList);
				// цикл перебора всех текстур которые имеют _remap в названии и регистрация ремапов
                while (current != end)
                {
                    texture = rwLLLinkGetData(current, RwTexture, lInDictionary);
                    std::string name = texture->name;
                    size_t found = name.find("_remap");
                    
                    if (found != std::string::npos)
                    {
                        int index = GetIndexFromTexture(&info, name.substr(0, found), pedTxdDic);
                        if (index != -1) 
                        {
                            info.remaps[index].push_back(texture);
                            info.TotalRemapNum[index]++;
                        }
                    }
                    current = rwLLLinkGetNext(current); 
                }
                auto pPlayerPool = sampapi::v037r3::RefNetGame()->m_pPools->m_pPlayer;
                sampapi::ID pPedPlayerid = pPlayerPool->Find(ped);
                if(pPedPlayerid == 65535)
                {
                    if((CPed*)pPlayerPool->m_localInfo.m_pObject->m_pPed == ped || FindPlayerPed(-1) == ped)
                    {
                        pPedPlayerid = pPlayerPool->m_localInfo.m_nId;
                    }
                }
                if (info.TotalRemapNum[0] > 0 && (pPedPlayerid >= 0 && pPedPlayerid < 1000))
                {
                    auto serverTexture = oSkinfClient->GetPlayerTexture(pPedPlayerid);
                    if(serverTexture >= 0 && serverTexture < info.TotalRemapNum[0])
                    {
                        info.curRemapNum[0] = serverTexture;
                    }
                    else
                    {
                        info.curRemapNum[0] = -1;
                    } 
                }
            }
        }
    }
}

SkinFuncs::SkinFuncs(HMODULE hModule) {

    Events::initGameEvent.after += [this, hModule]
    {
        if (dwSAMP = reinterpret_cast<uintptr_t>(GetModuleHandleA("samp.dll")); dwSAMP != 0)
        {
            std::thread([this] {
                while(true)
                {
                    if(sampapi::v037r3::RefNetGame() != nullptr)
                    {
                        if(sampapi::v037r3::RefChat() != nullptr) break;
                    }

                    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
                }

                pNetGame = sampapi::v037r3::RefNetGame();
                int scMAX_PLAYERS = pNetGame->GetPlayerPool()->MAX_PLAYERS-4;
                this->ResizePlayerTexturesArr(scMAX_PLAYERS, -1);
                this->RegisterRPCs();

                sampIsReady = true;
                printf("[SkinFuncs]: Plugin loaded. MAX_PLAYERS: %d\n", scMAX_PLAYERS);
            }).detach();
        }
        else
        {
            FreeLibraryAndExitThread(hModule, 0);
        }
    };

    // Events::processScriptsEvent += []
    // {
    //     if (CCutsceneMgr::ms_running) cutsceneRunLastTime = CTimer::m_snTimeInMilliseconds;
    // };

    Events::pedSetModelEvent += [](CPed *ped, int model)
    {
        FindRemaps(ped);
    };
    Events::pedRenderEvent.before += [](CPed *ped)
    {
        if(!sampIsReady || !oSkinfClient || !ped || !ped->m_pRwClump) return;

        if (ped->m_pRwClump->object.type != rpCLUMP) return;

        PedExtended &info = extData.Get(ped);

        auto pPlayerPool = sampapi::v037r3::RefNetGame()->m_pPools->m_pPlayer;
        sampapi::ID pId = pPlayerPool->Find(ped);

        if (pId == 65535) {
            bool isLocal = false;

            if(pPlayerPool->m_localInfo.m_pObject && (CPed*)pPlayerPool->m_localInfo.m_pObject->m_pPed == ped)
            {
                isLocal = true;
            }
            else if (FindPlayerPed(-1) == ped) {
                isLocal = true;
            }

            if(isLocal)
            {
                pId = pPlayerPool->m_localInfo.m_nId;
            }
        }

        if (pId != 65535 && pId < pPlayerPool->MAX_PLAYERS-4) {
            int textureInArray = oSkinfClient->GetPlayerTexture(pId);
            if (info.curRemapNum[0] != textureInArray) {
                if (info.TotalRemapNum[0] == 0) {
                    FindRemaps(ped);
                }
                info.curRemapNum[0] = textureInArray;
            }
        }

        if (info.curRemapNum[0] < 0) return;

        RpClumpForAllAtomics(ped->m_pRwClump, [](RpAtomic *atomic, void *data)
        {
            PedExtended * info = reinterpret_cast<PedExtended*>(data);
            if (atomic->geometry && atomic->geometry->matList.materials)
            {
                RpGeometryForAllMaterials(atomic->geometry, [](RpMaterial *material, void *data)
                {
                    PedExtended * info = reinterpret_cast<PedExtended*>(data);
                    if(!material->texture) return material;

                    for (int i = 0; i < TEXTURE_LIMIT; ++i)
                    {
                        if (info->originalRemap[i] != nullptr)
                        {
                            if (info->originalRemap[i] == material->texture)
                            {
                                if (info->curRemapNum[i] >= 0 && !info->remaps[i].empty())
                                {
                                    resetEntries.push_back({ &material->texture, material->texture });

                                    auto it = info->remaps[i].begin();
                                    std::advance(it, info->curRemapNum[i]);
                                    material->texture = *it;
                                }
                                break;
                            }
                        }
                        else break;
                    }
                    return material;
                }, info);
            }
            return atomic;
        }, &info);
    };

    Events::pedRenderEvent.after += [](CPed *ped)
    {
        for (auto it = resetEntries.rbegin(); it != resetEntries.rend(); ++it) {
            *(it->first) = it->second;
        }
        resetEntries.clear();
    };
}

void SkinFuncs::RegisterRPCs()
{
    sampapi::v037r3::RefNetGame()->m_pRakClient->RegisterAsRemoteProcedureCall(&rpcId, &WorldPlayerAdd__GetPlayerTextureId);
}

void SkinFuncs::AssignPlayerTexture(unsigned int playerid, int textureid)
{
    playerTextures[playerid] = textureid;
}

int SkinFuncs::GetPlayerTexture(unsigned int playerid)
{
    return this->playerTextures[playerid];
}

void SkinFuncs::ResizePlayerTexturesArr(unsigned int newsize, int textureids)
{
    playerTextures.resize(newsize, textureids);
}

void WorldPlayerAdd__GetPlayerTextureId(RPCParameters *rpcparams)
{
    WORD fPlayerid;
    int fPskin;
    int textureid;

    RakNet::BitStream stream = RakNet::BitStream(rpcparams->input, rpcparams->numberOfBitsOfData / 8 + 1, true);
    stream.Read(fPlayerid);
    stream.Read(fPskin);
    stream.Read(textureid);

    oSkinfClient->AssignPlayerTexture(fPlayerid, textureid);

    // char buffer[512];
    // sprintf(buffer, "spPlayerid: %d; spPlayerskin: %d; spTextureid: %d", fPlayerid, fPskin, textureid);
    // sampapi::v037r3::RefChat()->AddMessage(-1, buffer);
}

// void InitAndLoad(HMODULE hModule)
// {
//     oSkinfClient = new SkinFuncs(hModule);
// }

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        oSkinfClient = new SkinFuncs(hModule);
    }
    else if(ul_reason_for_call == DLL_PROCESS_DETACH) { delete oSkinfClient; }

    return TRUE;
}