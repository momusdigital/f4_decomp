#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <windows.h>
#include <new>
#include <stdlib.h>
#include "types/BGSActorCellEvent.h"
#include "AIProcess.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"

// src: PC_PDB_2019 0x140c239f0
// Game/Interface/PipboyMapData.cpp

// The game's global new: its memory comes from the memory manager
inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

class MapMarkerData;
class PipboyObject;
class HandleManager;
class BGSLocation;
class BGSKeyword;
class TESObjectCELL;
struct PlayerUpdateEvent;
struct TESLocationClearedEvent;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace TESQuestEvent
{
    struct Event;
}
namespace PlayerCharacterQuestEvent
{
    struct Event;
}
namespace CustomMarkerUpdate
{
    struct Event;
}
namespace LocationMarkerArrayUpdate
{
    struct Event;
}
namespace LocalMapCameraUpdate
{
    struct Event;
}
namespace TravelMarkerStateChange
{
    struct Event;
}

// An event source: the sinks registered with it, guarded by a lock.  src: PC_PDB_2019 (layout, size 0x58)
template <class T>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<T>* apSink);

    BSSpinLock mLock;   // 0x00
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;   // 0x08
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;   // 0x20
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;   // 0x38
    unsigned char cNotifying;   // 0x50
};

// The event sources that can be listened to from anywhere
class BSTGlobalEvent
{
public:
    // Keeps the single object in a static buffer.  src: PC_PDB_2019 (RTTI name)
    struct BSTSingletonSDMOpStaticBuffer
    {
        void* unk00;
        void* unk08;
    };

    // One global event source
    template <class T>
    class EventSource : public BSTSingletonSDMOpStaticBuffer
    {
    public:
        EventSource(void* apArgument);

        BSTEventSource<T> eventSource;   // 0x10
    };

    void* unk00;
    void* unk08;
    void* unk10;
};

// Registers a sink with a global source.  src: reasoned (one function per event type; names not in the registry)
void TravelMarkerStateChange_RegisterSink(BSTEventSink<TravelMarkerStateChange::Event>* apSink);
void TESQuestEvent_RegisterSink(BSTEventSink<TESQuestEvent::Event>* apSink);
void PlayerCharacterQuestEvent_RegisterSink(BSTEventSink<PlayerCharacterQuestEvent::Event>* apSink);
void CustomMarkerUpdate_RegisterSink(BSTEventSink<CustomMarkerUpdate::Event>* apSink);
void LocationMarkerArrayUpdate_RegisterSink(BSTEventSink<LocationMarkerArrayUpdate::Event>* apSink);
void LocalMapCameraUpdate_RegisterSink(BSTEventSink<LocalMapCameraUpdate::Event>* apSink);
void TESObjectREFR_Events_RegisterForLocationCleared(BSTEventSink<TESLocationClearedEvent>* apSink);

// A reference handle.  src: PC_PDB_2019 class layouts
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

// A reference.  src: PC_PDB_2019 class layouts (TESForm 0x20, the reference counter at 0x20, data at 0xc0, size 0x110)
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> avEventSource;   // 0x60
    TESObjectCELL* pParentCell;   // 0xB8
    OBJ_REFR data;   // 0xC0
    LOADED_REF_DATA* pLoadedData;   // 0xF0
    BGSInventoryList* pInventoryList;   // 0xF8
    ExtraDataList* spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10A
    bool bPredestroyed;   // 0x10B
};

template <class T> class NiPointer;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias keeps the caller's smart pointer out of memory between its uses, as the game's code has it
    static bool __declspec(noalias) GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

// A smart pointer to a reference
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) : m_pObject(0)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);

    T* m_pObject;   // 0x00
};

// A string value of a pipboy object that keeps its text itself
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apchString);
    void* pData;   // 0x00
};

// One primitive value of a pipboy object.  src: PC_PDB_2019 (slots)
template <class T>
class PipboyPrimitiveValue
{
public:
    virtual ~PipboyPrimitiveValue();

    void* unk08;
    void* unk10;
    T value;   // 0x18
};

// A value shown by the pipboy
class PipboyValue
{
public:
    virtual ~PipboyValue();
};

// An object shown by the pipboy; its values are looked up by name.  src: PC_PDB_2019 (layout, size 0x98)
class PipboyObject : public PipboyValue
{
public:
    PipboyObject(PipboyValue* apParent);

    // Creates a member object under a name
    template <class T>
    T& CreateMember(const BSFixedString& arName)
    {
        T* pMember = new T(this);
        AddMember(arName, pMember);
        return *pMember;
    }

    template <class T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& arValue);

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apMember);

    friend class PipboyMapData;

    void* unk008;   // 0x008
    PipboyValue* pParentValue;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* MemberMap_pTerminator;   // 0x030
    void* unk038;   // 0x038
    void* MemberMap_pTable;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* AddedMemberIds_pTerminator;   // 0x060
    void* unk068;   // 0x068
    void* AddedMemberIds_pTable;   // 0x070
    void* RemovedMemberIds_pBuffer;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
};

class PipboyMapData;

// A list of values shown by the pipboy.  src: PC_PDB_2019 (layout, size 0x80)
class PipboyArray : public PipboyValue
{
public:
    PipboyArray(PipboyValue* apParent);

    void* unk008;   // 0x008
    PipboyValue* pParentValue;   // 0x010
    void* Elements_pBuffer;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* AddedElementsIds_pTerminator;   // 0x048
    void* unk050;   // 0x050
    void* AddedElementsIds_pTable;   // 0x058
    void* RemovedElementIds_pBuffer;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
};

// The hash of a key is the CRC of its raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const;
};

struct BSTScatterTableDefaultKVStorage
{
};

// One slot of a scatter table: the key, the value and the next slot of its chain
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;   // 0x08
    unsigned int uiGood;   // 0x0C
    entry_type* pSentinel;   // 0x10
    unsigned __int64 uiAllocatorPad;   // 0x18
    entry_type* pEntries;   // 0x20
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    // Tells a dropped slot's key and value that they need no clean-up (an empty body).
    // src: reasoned (BSTScatterTableKernel::NoOpFunctor; the call goes to the copy the registry names for another
    // key and value type)
    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Empties the table
    // Q14: forced inline, as the game's build expands this loop into its callers
    __forceinline void Clear()
    {
        if (this->pEntries)
        {
            unsigned int uiIndex = this->uiCapacity;
            entry_type* pEntry = this->pEntries;
            while (uiIndex--)
            {
                if (pEntry->pNext)
                {
                    key_type key(pEntry->kKey);
                    NoOpFunctor(key, pEntry->kValue);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        }
        else
        {
            this->uiCapacity = 0;
        }
        this->uiFree = this->uiCapacity;
        this->uiGood = this->uiCapacity;
    }
};

// The table a hash map keeps by default
template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                  8> Traits;
};

// The table object sits at +8, after the two empty bases
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTableDefaultKVStorage, public BSTScatterTableDefaultHashPolicy<Key>,
                   public BSTScatterTableKernel<typename Table<Key, Value>::Traits>
{
};

// A marker on the map
class MapMarker
{
public:
    static void CreatePlayerMarker();

    enum MARKER_SCOPE
    {
        MARKER_SCOPE_LOCAL,
        MARKER_SCOPE_WORLD
    };
};

// The workshops of the world
namespace Workshop
{
    const BSTArray<RefrHandle, BSTArrayHeapAllocator>& QAllWorkshopsArray();
}

// Element access to the shared array that answers null for an empty array
template <class T>
struct TypedArray : public BSTArray<T, BSTArrayHeapAllocator>
{
    class const_iterator
    {
    public:
        const_iterator(const T* a_p) : m_p(a_p) {}
        const T& operator*() const { return *m_p; }
        const_iterator& operator++() { ++m_p; return *this; }
        bool operator!=(const const_iterator& a_rhs) const { return m_p != a_rhs.m_p; }
    private:
        const T* m_p;
    };
    bool empty() const { return this->size == 0; }
    const_iterator begin() const { return const_iterator(empty() ? 0 : (const T*)this->data); }
    const_iterator end() const { return const_iterator(empty() ? 0 : (const T*)this->data + this->size); }
};

// The map's sink for travel marker events; its event handler is the map's ProcessEvent
class TravelMarkerEventSink : public BSTEventSink<TravelMarkerStateChange::Event>
{
};

// The map's sink for actor value events
class ActorValueEventSink : public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
{
};

// The data every pipboy screen shares.  src: PC_PDB_2019 (layout, size 0x98)
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();

    void* unk008;
    void* pSinksA_pBuffer;
    void* unk018;
    void* unk020;
    void* pPendingRegistersA_pBuffer;
    void* unk030;
    void* unk038;
    void* pPendingUnregistersA_pBuffer;
    void* unk048;
    void* unk050;
    void* unk058;
    CRITICAL_SECTION lock;   // 0x60
    void* rThrottleManager;
    void* rRootValue;
};

// The pipboy map.  src: PC_PDB_2019 (layout, size 568)
class PipboyMapData : public PipboyDataGroup,
                      public TravelMarkerEventSink,
                      public BSTEventSink<PlayerUpdateEvent>,
                      public BSTEventSink<BGSActorCellEvent>,
                      public BSTEventSink<TESQuestEvent::Event>,
                      public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                      public BSTEventSink<CustomMarkerUpdate::Event>,
                      public BSTEventSink<LocationMarkerArrayUpdate::Event>,
                      public BSTEventSink<LocalMapCameraUpdate::Event>,
                      public BSTEventSink<TESLocationClearedEvent>,
                      public ActorValueEventSink
{
public:
    virtual void Populate(bool);

private:
    PipboyObject& rMapObject;   // 0xE8
    BSTHashMap<MapMarkerData const*, PipboyObject*, BSTDefaultScatterTable> TravelLocationsMarkers;   // 0xF0
    BSTHashMap<unsigned int, RefrHandle, BSTDefaultScatterTable> TravelLocationRefrHandles;   // 0x120
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> DoorMarkers;   // 0x150
    BSTArray<RefrHandle, BSTArrayHeapAllocator> DoorRefrHandles;   // 0x168
    typedef BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable> MarkerMap;

    MarkerMap LocalQuestMarkers;   // 0x180
    MarkerMap WorldQuestMarkers;   // 0x1B0
    NiPoint3 PlayerLastLocalPosition;   // 0x1E0
    NiPoint3 PlayerLastWorldPosition;   // 0x1EC
    PipboyObject* pLocalPlayerMarker;   // 0x1F8
    PipboyObject* pWorldPlayerMarker;   // 0x200
    PipboyObject* pLocalCustomMarker;   // 0x208
    PipboyObject* pWorldCustomMarker;   // 0x210
    PipboyObject* pLocalPowerArmorMarker;   // 0x218
    PipboyObject* pWorldPowerArmorMarker;   // 0x220
    PipboyObject* pWorldMapExtents;   // 0x228
    PipboyObject* pLocalMapExtents;   // 0x230

    PipboyObject& CreatePlayerMarker(PipboyObject& arParent, float afHeight);
    static PipboyObject& CreateCustomMarker(PipboyObject& arParent);
    static PipboyObject& CreatePowerArmorMarker(PipboyObject& arParent);
    static PipboyObject& CreateMapExtents(PipboyObject& arParent);
    void PopulateTravelLocations(PipboyArray& arArray);
    void PopulateDoors(PipboyArray& arArray);
    void UpdatePlayerMarkerPosition();
    void UpdatePlayerMarkerRotation();
    void UpdateCustomMarker();
    void UpdatePowerArmorMarker();
    void UpdateWorldMapExtents();
    void UpdateLocalMapExtents();
    void UpdateQuestAndDoorMarkers();
};

// The player
class TESFileArray;
class TESBoundObject;
class TESForm;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class CastPowerItem;
class TESRace;
class Perks;
class BipedAnim;
class PlayerCharacter
{
public:
    void* unk000;   // 0x000
    TESFileArray* SourceFiles_pArray;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* pPendingUnregistersA_pBuffer;   // 0x098
    void* unk0A0;   // 0x0A0
    void* unk0A8;   // 0x0A8
    void* unk0B0;   // 0x0B0
    TESObjectCELL* pParentCell;   // 0x0B8
    void* unk0C0;   // 0x0C0
    void* unk0C8;   // 0x0C8
    void* unk0D0;   // 0x0D0
    void* unk0D8;   // 0x0D8
    TESBoundObject* data_pObjectReference;   // 0x0E0
    void* unk0E8;   // 0x0E8
    LOADED_REF_DATA* pLoadedData;   // 0x0F0
    BGSInventoryList* pInventoryList;   // 0x0F8
    ExtraDataList* spExtraList_pPtr;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* pPostUpdateDispelList;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    void* unk150;   // 0x150
    void* unk158;   // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1A0
    void* unk1A8;   // 0x1A8
    void* unk1B0;   // 0x1B0
    void* unk1B8;   // 0x1B8
    void* unk1C0;   // 0x1C0
    void* unk1C8;   // 0x1C8
    void* unk1D0;   // 0x1D0
    void* unk1D8;   // 0x1D8
    void* unk1E0;   // 0x1E0
    void* pPendingRegistersA_pBuffer;   // 0x1E8
    void* unk1F0;   // 0x1F0
    void* unk1F8;   // 0x1F8
    void* unk200;   // 0x200
    void* unk208;   // 0x208
    void* unk210;   // 0x210
    void* unk218;   // 0x218
    void* unk220;   // 0x220
    void* pSinksA_pBuffer;   // 0x228
    void* unk230;   // 0x230
    void* unk238;   // 0x238
    void* unk240;   // 0x240
    void* unk248;   // 0x248
    void* unk250;   // 0x250
    void* unk258;   // 0x258
    void* unk260;   // 0x260
    void* unk268;   // 0x268
    void* unk270;   // 0x270
    void* unk278;   // 0x278
    void* unk280;   // 0x280
    void* unk288;   // 0x288
    void* unk290;   // 0x290
    void* unk298;   // 0x298
    void* unk2A0;   // 0x2A0
    void* unk2A8;   // 0x2A8
    void* unk2B0;   // 0x2B0
    void* unk2B8;   // 0x2B8
    void* unk2C0;   // 0x2C0
    void* unk2C8;   // 0x2C8
    void* unk2D0;   // 0x2D0
    void* unk2D8;   // 0x2D8
    void* unk2E0;   // 0x2E0
    void* unk2E8;   // 0x2E8
    TESForm* pEditorLocForm;   // 0x2F0
    BGSLocation* pEditorLocation;   // 0x2F8
    AIProcess* pCurrentProcess;   // 0x300
    ActorMover* pActorMover;   // 0x308
    BGSKeyword* pSpeakingAnimArchType;   // 0x310
    MovementControllerNPC* spMovementController_pPtr;   // 0x318
    TESPackage* pInitialPackage;   // 0x320
    CombatController* pCombatController;   // 0x328
    TESFaction* pVendorFaction;   // 0x330
    void* AVStorage_BaseValuesA_pBuffer;   // 0x338
    void* unk340;   // 0x340
    void* unk348;   // 0x348
    void* AVStorage_ModifiersA_pBuffer;   // 0x350
    void* unk358;   // 0x358
    void* unk360;   // 0x360
    void* unk368;   // 0x368
    BGSDialogueBranch* pExclusiveBranch;   // 0x370
    void* unk378;   // 0x378
    void* unk380;   // 0x380
    void* unk388;   // 0x388
    void* unk390;   // 0x390
    void* unk398;   // 0x398
    void* unk3A0;   // 0x3A0
    void* unk3A8;   // 0x3A8
    void* unk3B0;   // 0x3B0
    void* unk3B8;   // 0x3B8
    void* unk3C0;   // 0x3C0
    void* unk3C8;   // 0x3C8
    void* unk3D0;   // 0x3D0
    void* unk3D8;   // 0x3D8
    void* unk3E0;   // 0x3E0
    void* unk3E8;   // 0x3E8
    void* unk3F0;   // 0x3F0
    void* unk3F8;   // 0x3F8
    void* unk400;   // 0x400
    CastPowerItem* pCastPowerItems;   // 0x408
    TESForm* pSelectedPower;   // 0x410
    TESRace* pRace;   // 0x418
    Perks* pPerks;   // 0x420
    BipedAnim* spBiped_pPtr;   // 0x428
    void* unk430;   // 0x430
    void* unk438;   // 0x438
    void* unk440;   // 0x440
    void* unk448;   // 0x448
    void* unk450;   // 0x450
    void* unk458;   // 0x458
    void* unk460;   // 0x460
    void* unk468;   // 0x468
    void* unk470;   // 0x470
    void* unk478;   // 0x478
    void* unk480;   // 0x480
    void* unk488;   // 0x488
    void* unk490;   // 0x490
    void* unk498;   // 0x498
    void* unk4A0;   // 0x4A0
    void* unk4A8;   // 0x4A8
    void* unk4B0;   // 0x4B0
    void* unk4B8;   // 0x4B8
    void* unk4C0;   // 0x4C0
    BSTEventSource<BGSActorCellEvent> cellEventSource;   // 0x4C8
};

// The player
extern PlayerCharacter* pPlayer_2;
// The first-use flag and the storage of the text a new string value starts with
extern unsigned int BSFixedStringCS_QEmptyString_local_static_guard;
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern void atexit_BSFixedStringCS_QEmptyString_empty();
// The names of the map's values
extern const BSFixedString PipboyMapData_CurrWorldspaceNameKeySC;
extern const BSFixedString PipboyMapData_CurrCellNameKeySC;
extern const BSFixedString PipboyMapData_WorldMapTextureKeySC;
extern const BSFixedString PipboyMapData_LocalMarkerKeySC;
extern const BSFixedString PipboyMapData_WorldMarkerKeySC;
extern const BSFixedString PipboyMapData_TravelLocationMarkersKeySC;
extern const BSFixedString PipboyMapData_DoorMarkersKeySC;
extern const BSFixedString PipboyMapData_QuestMarkersKeySC;
// The player update event source's single instance and its storage
extern BSTGlobalEvent::EventSource<PlayerUpdateEvent>* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
extern BSTGlobalEvent::EventSource<PlayerUpdateEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent;
// The object whose member the player update event source is created with
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// Q14: the first-use initialisation of a static, written out (the compiler writes it for a local static)
inline const BSFixedStringCS& QInitialText()
{
    unsigned int uiFlags = BSFixedStringCS_QEmptyString_local_static_guard;
    if ((uiFlags & 1) == 0)
    {
        uiFlags |= 1;
        BSFixedStringCS_QEmptyString_local_static_guard = uiFlags;
        new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS("");
        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }
    return BSFixedStringCS_QEmptyString_empty;
}

void PipboyMapData::Populate(bool)
{
    rMapObject.CreateMember<BSFixedStringCS>(PipboyMapData_CurrWorldspaceNameKeySC, QInitialText());
    rMapObject.CreateMember<BSFixedStringCS>(PipboyMapData_CurrCellNameKeySC, QInitialText());
    rMapObject.CreateMember<BSFixedStringCS>(PipboyMapData_WorldMapTextureKeySC, QInitialText());

    PipboyObject& rLocal = rMapObject.CreateMember<PipboyObject>(PipboyMapData_LocalMarkerKeySC);
    PipboyObject& rWorld = rMapObject.CreateMember<PipboyObject>(PipboyMapData_WorldMarkerKeySC);

    pLocalPlayerMarker = &CreatePlayerMarker(rLocal, 7.5f);
    pWorldPlayerMarker = &CreatePlayerMarker(rWorld, 75.0f);
    pLocalCustomMarker = &CreateCustomMarker(rLocal);
    pWorldCustomMarker = &CreateCustomMarker(rWorld);
    pLocalPowerArmorMarker = &CreatePowerArmorMarker(rLocal);
    pWorldPowerArmorMarker = &CreatePowerArmorMarker(rWorld);
    pWorldMapExtents = &CreateMapExtents(rWorld);
    pLocalMapExtents = &CreateMapExtents(rLocal);

    PipboyArray& rLocalTravel = rWorld.CreateMember<PipboyArray>(PipboyMapData_TravelLocationMarkersKeySC);
    PopulateTravelLocations(rLocalTravel);
    rLocal.CreateMember<PipboyArray>(PipboyMapData_QuestMarkersKeySC);
    rWorld.CreateMember<PipboyArray>(PipboyMapData_QuestMarkersKeySC);

    LocalQuestMarkers.Clear();
    WorldQuestMarkers.Clear();

    PipboyArray& rLocalDoors = rLocal.CreateMember<PipboyArray>(PipboyMapData_DoorMarkersKeySC);
    PopulateDoors(rLocalDoors);

    UpdatePlayerMarkerPosition();
    UpdatePlayerMarkerRotation();
    UpdateCustomMarker();
    UpdatePowerArmorMarker();
    UpdateWorldMapExtents();
    UpdateLocalMapExtents();
    UpdateQuestAndDoorMarkers();

    TravelMarkerStateChange_RegisterSink(static_cast<BSTEventSink<TravelMarkerStateChange::Event>*>(this));
    // Q14: the single instance is created on first use in its storage
    if (!BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent) BSTGlobalEvent::EventSource<PlayerUpdateEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk10);
    BSTEventSource<PlayerUpdateEvent>& rPlayerUpdateSource = BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent->eventSource;
    rPlayerUpdateSource.RegisterSink(static_cast<BSTEventSink<PlayerUpdateEvent>*>(this));
    pPlayer_2->cellEventSource.RegisterSink(static_cast<BSTEventSink<BGSActorCellEvent>*>(this));
    TESQuestEvent_RegisterSink(static_cast<BSTEventSink<TESQuestEvent::Event>*>(this));
    PlayerCharacterQuestEvent_RegisterSink(static_cast<BSTEventSink<PlayerCharacterQuestEvent::Event>*>(this));
    CustomMarkerUpdate_RegisterSink(static_cast<BSTEventSink<CustomMarkerUpdate::Event>*>(this));
    LocationMarkerArrayUpdate_RegisterSink(static_cast<BSTEventSink<LocationMarkerArrayUpdate::Event>*>(this));
    LocalMapCameraUpdate_RegisterSink(static_cast<BSTEventSink<LocalMapCameraUpdate::Event>*>(this));
    TESObjectREFR_Events_RegisterForLocationCleared(static_cast<BSTEventSink<TESLocationClearedEvent>*>(this));

    MapMarker::CreatePlayerMarker();

    // Q14: the array is read through a typed view
    const TypedArray<RefrHandle>& allWorkshops = (const TypedArray<RefrHandle>&)Workshop::QAllWorkshopsArray();
    for (const RefrHandle& rHandle : allWorkshops)
    {
        NiPointer<TESObjectREFR> spworkshop(rHandle);
        if (spworkshop.m_pObject)
            spworkshop.m_pObject->avEventSource.RegisterSink(static_cast<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*>(this));
    }
}
