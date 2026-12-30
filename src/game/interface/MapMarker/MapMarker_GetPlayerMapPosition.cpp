#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "shared/BSPathingLockData.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSNavmeshInfo.h"


// The engine's handle wrapper: its copy constructor is user-written, so a handle passed by value goes through a copy.
template<class T, class U>
class BSPointerHandle : public U
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aOther) : U(aOther) {}
    BSPointerHandle& operator=(const BSPointerHandle& aOther) { this->iBits = aOther.iBits; return *this; }
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
class ExtraDataList;
struct LOADED_REF_DATA;
namespace BGSInventoryListEvent {
    struct Event;
}
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR;
class Actor;
class NiNode;
class BSTArrayHeapAllocator;
template<class T0, class T1> class BSTArray;

class BGSLocation : public TESForm
{
public:
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t pKeywordsA;
    uint64_t unk048;
    uint64_t pParentLoc;
    uint64_t pUnreportedCrimeFaction;
    uint64_t pMusicType;
    uint64_t pZone;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorldLocMarker;   // 0x70
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool GetInterior() const;
    TESWorldSpace* GetWorldspace();
    void SetLocationOnReference(const NiPoint3& kLocation);

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    unsigned int unk10c;
};

class Actor : public TESObjectREFR
{
public:
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t pSinksA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
};

class PlayerCharacter : public Actor
{
public:
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t pSinksA_pBuffer;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t CrimeGoldMap_pTerminator;
    uint64_t unk658;
    uint64_t CrimeGoldMap_pTable;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t StolenItemValueMap_pTerminator;
    uint64_t unk688;
    uint64_t StolenItemValueMap_pTable;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t FactionOwnerFriendsMap_pTerminator;
    uint64_t unk6e8;
    uint64_t FactionOwnerFriendsMap_pTable;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t CurrentMapMarkers_pBuffer;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t VelocityArray_pBuffer;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t RunesCast_pBuffer;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t pAnimationImageSpaceModifierA_pBuffer;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t PlayerLights_pBuffer;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t listQuestLog_m_item;
    uint64_t listQuestLog_m_pkNext;
    uint64_t listObjectives_pBuffer;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t QuestTargets_pTerminator;
    uint64_t unk810;
    uint64_t QuestTargets_pTable;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t CurrentSayOnceInfosMap_pTerminator;
    uint64_t unk840;
    uint64_t CurrentSayOnceInfosMap_pTable;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t CurrentSpeechRepeatMap_pTerminator;
    uint64_t unk870;
    uint64_t CurrentSpeechRepeatMap_pTable;
    uint64_t unk880;
    uint64_t DroppedRefList_m_pkNext;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;
    uint64_t unk8a8;
    uint64_t pCachedWorldspace;
    NiPoint3 unk8b8;
};

class TESObjectCELL
{
public:
    BGSLocation* GetLocation();
};

struct WORLD_MAP_DATA
{
    unsigned int iUsableWidth;
    unsigned int iUsableHeight;
    short sNWCellX;
    short sNWCellY;
    short sSECellX;
    short sSECellY;
};

class TESWorldSpace
{
public:
    bool GetHideMapMarkers();
    void AdjustMapMarkerCoord(NiPoint3& kCoord, bool bAdjust);
    WORLD_MAP_DATA* GetWorldMapData();
    bool GetMaxHeightAtPoint(const NiPoint3& kPoint, float& fHeight) const;
};

class HandleManager
{
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

template<class TInterface> class BSPointerHandleSmartPointer;
template<class T>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer() : NiPointer<T>() {}
    // Q14: stand-in body of the engine's constructor from a handle: it looks the handle up through a const copy.
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle) : NiPointer<T>()
    {
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handleCopy = handle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, *this);
    }
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class ParentSpaceNode
{
public:
    bool bWorldSpace;
    TESWorldSpace* pWorldSpace;
    uint64_t pInteriorCell;
};

class TeleportLink
{
public:
    uint64_t pDoor;
    NiPoint3 unk08;
    uint32_t unk14;
};

class TeleportPath
{
public:
    TeleportPath();
    ~TeleportPath();

    BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> Spaces;
    BSTArray<TeleportLink, BSTArrayHeapAllocator> Doors;
    NiPoint3 Start;
    NiPoint3 End;
    bool bWorldMapOnly;
};


class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abFlag);
    virtual ~PathingLockData();

    uint64_t unk10;
    uint64_t unk18;
    uint64_t LockData_pActorBase;
    uint64_t LockData_pKey1;
    uint64_t LockData_pKey2;
    uint64_t LockData_pOtherKeysA;
    uint64_t unk40;
    uint64_t unk48;
};

class BSPathing
{
public:
    enum DOOR_LOCK_DISPOSITION
    {
    };
};

class Pathing : public BSPathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const NiPoint3& akPoint, TESWorldSpace* apWorldSpace);
    bool BuildLowPath(BSPathingLocation& kStart, BSPathingLocation& kGoal, TeleportPath* pathToWorldSpace, BSPathingLockData* pLockData, BSPathing::DOOR_LOCK_DISPOSITION eDisposition, bool bFlag);
};

class MapMarker
{
public:
    // src: PC_PDB_2019 0x140af8bb0
    static bool GetPlayerMapPosition(NiPoint3& arPlayerPos, TESWorldSpace* apWorldSpace, NiAVObject* apCameraRoot);
};

extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;
extern NiPointer<PlayerCharacter> pPlayer;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing; // Pathing singleton instance
extern float real_3f000000;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > MapMarker_hPlayerMarkerLoc_S;

bool MapMarker::GetPlayerMapPosition(NiPoint3& arPlayerPos, TESWorldSpace* apWorldSpace, NiAVObject* apCameraRoot)
{
    NiPoint3 returnPos;
    returnPos.x = NiPoint3_INFINITY_POINT3;
    returnPos.y = NiPoint3_INFINITY_POINT3_y;
    returnPos.z = NiPoint3_INFINITY_POINT3_z;

    bool result = true;

    if (pPlayer->GetInterior())
    {
        TESObjectCELL* cell = pPlayer->pParentCell;
        if (cell)
        {
            BGSLocation* location = cell->GetLocation();
            if (location && ((uint8_t)(location->iFormFlags >> 11) & 1) != 0)
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spworldlocMarkerRef(location->hWorldLocMarker);
                if (spworldlocMarkerRef)
                    returnPos = spworldlocMarkerRef->data.Location;
            }
        }

        if (returnPos.x == NiPoint3_INFINITY_POINT3 && returnPos.y == NiPoint3_INFINITY_POINT3_y && returnPos.z == NiPoint3_INFINITY_POINT3_z)
            returnPos = pPlayer->unk8b8;

        if (returnPos.x == NiPoint3_INFINITY_POINT3 && returnPos.y == NiPoint3_INFINITY_POINT3_y && returnPos.z == NiPoint3_INFINITY_POINT3_z && apWorldSpace)
        {
            TeleportPath pathToWorldSpace;
            BSPathingLocation playerLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pPlayer);
            BSPathingLocation worldSpaceLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(NiPoint3::ZERO, apWorldSpace);
            PathingLockData playerLockData(hPlayer_2, true);

            if (BSTSingletonSDMBase_pinstanceS_Pathing->BuildLowPath(playerLoc, worldSpaceLoc, &pathToWorldSpace, &playerLockData, static_cast<BSPathing::DOOR_LOCK_DISPOSITION>(1), true))
            {
                // Q14: both array sizes are read once into locals before the loop.
                uint32_t spaceCount = pathToWorldSpace.Spaces.size;
                uint32_t doorCount = pathToWorldSpace.Doors.size;
                for (uint32_t index = 1; index < spaceCount; ++index)
                {
                    if (static_cast<ParentSpaceNode*>(pathToWorldSpace.Spaces.QBuffer())[index].bWorldSpace && static_cast<ParentSpaceNode*>(pathToWorldSpace.Spaces.QBuffer())[index].pWorldSpace == apWorldSpace && index - 1 < doorCount)
                        returnPos = static_cast<TeleportLink*>(pathToWorldSpace.Doors.QBuffer())[index - 1].unk08;
                }
            }
        }
    }
    else
    {
        TESWorldSpace* playerWorldSpace = pPlayer->GetWorldspace();
        if (!playerWorldSpace || !playerWorldSpace->GetHideMapMarkers())
        {
            NiPoint3* sourcePos = apCameraRoot ? &apCameraRoot->m_kWorld.m_Translate : &pPlayer->data.Location;
            returnPos = *sourcePos;
            if (playerWorldSpace)
                playerWorldSpace->AdjustMapMarkerCoord(returnPos, false);
        }
    }

    if (returnPos.x == NiPoint3_INFINITY_POINT3 && returnPos.y == NiPoint3_INFINITY_POINT3_y && returnPos.z == NiPoint3_INFINITY_POINT3_z)
    {
        NiPoint3 mapCenter = NiPoint3::ZERO;
        if (apWorldSpace)
        {
            WORLD_MAP_DATA* worldMapData = apWorldSpace->GetWorldMapData();
            if (worldMapData)
            {
                mapCenter.x = ((float)(worldMapData->sSECellX << 12) + (float)(worldMapData->sNWCellX << 12)) * real_3f000000;
                mapCenter.y = ((float)(worldMapData->sSECellY << 12) + (float)(worldMapData->sNWCellY << 12)) * real_3f000000;
            }
            float fmaxHeight = 0.0f;
            apWorldSpace->GetMaxHeightAtPoint(mapCenter, fmaxHeight);
            mapCenter.z = fmaxHeight;
        }
        returnPos = mapCenter;
        result = false; // Q14: the result is cleared after the fallback position is stored.
    }

    arPlayerPos = returnPos;

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spplayerLoc;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(MapMarker_hPlayerMarkerLoc_S, spplayerLoc);
    if (spplayerLoc)
        spplayerLoc->SetLocationOnReference(arPlayerPos);

    return result;
}
