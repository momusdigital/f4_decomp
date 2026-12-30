#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#define FTOK(a,b,c,d) ((unsigned int)(((a)) | ((b) << 8) | ((c) << 16) | ((d) << 24)))
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "CHUNK_ID.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BSSystemFile.h"
template <unsigned InvalidValue, unsigned AgeBits> class BSUntypedPointerHandle
{
public:
    unsigned i;
};

template <class T, class H> class BSPointerHandle
{
public:
    H handle;
    explicit BSPointerHandle(unsigned value) throw() { handle.i = value; }
    BSPointerHandle(const BSPointerHandle& other) throw() { handle.i = other.handle.i; }
};
enum OBJECT_ACTION : int;
class TESGlobal;
class TESObjectREFR;
class TESLevItem;
class TESWorldSpace;
class TESObjectCELL;
class BGSEncounterZone;
class BGSLocation;
class TESImageSpace;
class AlchemyItem;
class BGSMessage;
class BGSMaterialSwap;
class BGSGodRays;
class TESWaterForm;
class TESRegion;
class BGSKeyword;
class BGSLocationRefType;
class BGSAcousticSpace;
class BGSMusicType;
class ExtraNavMeshPortal;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
struct RADIO_DATA
{
    float frequency;
    float range;
    float other;
    bool flag;
    RADIO_DATA() : frequency(0.0f), range(0.0f), other(0.0f), flag(false) {}
};
struct ExtraLightDataStruct; class ExtraMapMarker; class ExtraTeleport;
class CollisionData;
class RefTarget;
class NiColorA { float r, g, b, a; };
class TESFile
{
    unsigned m_lastError;
    TESFile* pThreadSafeParent;
    void* ThreadSafeFileMap[6];
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    unsigned m_uiBufferAllocSize;
    unsigned m_firstCellOffset;
    unsigned m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned m_currRefOffset;
    struct RecordHeader {
        unsigned type, dataSize, flags, formId, revision;
        unsigned short version, unknown;
    } m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned m_actualChunkSize;

public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* buffer, unsigned size);
    template <class T> bool GetChunkDataStructStream(T& data);
    bool GetMaster() const;

    unsigned GetChunkSize() const { return m_actualChunkSize; }
    unsigned short GetFormVersion() const { return m_currentform.version; }
};
// Engine stand-in hierarchies: field offsets, member names and virtual
// function order taken from the 2019-10-20 development build's type table.
// src: PC_PDB_2019
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"

class BaseExtraList;

class ExtraDataList;

struct BSExtraData;

class BaseFormComponent;

class TESFileContainer;

class TESForm;

struct FORM;

class FILE_HEADER;

class _FILETIME;

class TESFile;


class DoorTeleportData;

class BSFixedStringCS;


class TESFullName;

class MapMarkerData;

class MultiBoundMarkerData;

class RagDollData;

class BGSTopicSubtypeUnion;

class PackageEventAction;

class PatrolRefData;

class ExtraLock;

struct REFR_LOCK;

class ExtraActivateRef;

class ExtraPowerLinks;

class ExtraPreVisRefs;

class ExtraCombinedRefs;

class ExtraWaterData;

class ExtraRagDollData;

class ExtraBendableSplineParams;

class TESRegionList;


class BGSPrimitive;

class ExtraInteriorLODWorldspace;

class NAVMESH_PORTAL;

class ExtraNavMeshPortal;

class OcclusionPlaneLinkedRefData;

class PortalLinkedRefData;

class RoomRefData;

class CollisionData;

class OWNERSHIP_DATA;

class ExtraOwnership;

class ExtraMapMarker;

class ExtraTeleport;

class BSFixedString;

class BGSKeyword;

class ExtraFactionChanges;

class IKeywordFormBase;

class QueuedFile;

class TESFileArray;

class BGSSaveFormBuffer;

class BGSLoadFormBuffer;

class TBO_InstanceData;

struct FORM_GROUP;

class TESObjectREFR;

class TESBoundObject;

class BGSPreviewTransform;

class BGSSoundTagComponent;

class Actor;


class BSTSmartPointerIntrusiveRefCount;

class BSFile;

class TESBitArrayFile;

class TESObjectCELL;

class _SYSTEMTIME;

class NiPoint3A;

class NiStream;

class IMemoryHeap;

class BSSmallBlockAllocator;

class MemoryPoolStats;

class RagDollBone;

class TESIdleForm;

struct REF_PATROL_DATA;

class TESKey;

struct REF_ACTIVATE_DATA;

class TESRegion;

class TESRegionData;

class TESRegionPoint;

class TESWorldSpace;

class NiPoint2;

class bhkPhysicsSystem;

class BSFadeNode;

class NiColorA;

class BSMultiBoundShape;

class NavMesh;

class BGSLightingTemplate;

class TESImageSpace;

class BSTSetKeyValuePolicy;


// BGSWaterCollisionManager holds the nested types the type table names
class BGSWaterCollisionManager
{
public:
    class BGSWaterUpdateI;
};

// BSCurrent holds the nested types the type table names
class BSCurrent
{
public:
    class Action;
    class ActionArray;
};

// BSFile holds the nested types the type table names
class BSFile
{
public:
    class PageCache;
};

// BSStringPool holds the nested types the type table names
class BSStringPool
{
public:
    class Entry;
};


// CompactingStore holds the nested types the type table names
class CompactingStore
{
public:
    class Store;
};

// PowerUtils holds the nested types the type table names
class PowerUtils
{
public:
    class PowerGrid;
};

// Workshop holds the nested types the type table names
class Workshop
{
public:
    class ExtraData;
};


template <class _P0> class BSScrapArray;

template <class _P0, class _P1, class _P2> class BSTScatterTableEntry;

enum IO_TASK_PRIORITY : unsigned int;

enum TES_RETURN_CODE : unsigned int;

enum DIALOGUE_SUBTYPE : unsigned int;

enum PACK_EVENT_ACTION_TYPE : unsigned int;

enum REGION_DATA_ID : unsigned int;

enum COL_LAYER : unsigned int;


class BaseExtraList
{
public:
    BSExtraData * pHead;
    BSExtraData * * ppTail;
    unsigned char * pFlags;
};


class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraTeleport* SetTeleportPtr(DoorTeleportData* apData);
    ExtraMapMarker* SetMapMarkerPtr(MapMarkerData* apData);
    void SetRadioData(RADIO_DATA* apData);
    void SetOwnershipFormID(unsigned aFormID, bool aState);
    void SetGlobal(TESGlobal* apGlobal);
    void SetRank(int aRank);
    void SetHealthPerc(float aPercent);
    void SetCount(short aCount);
    void SetTimeLeft(float aTime);
    void SetCurrentCharge(float aCharge);
    void SetSeedIndex(unsigned char aIndex);
    void SetPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apCell, const NiPoint3& rPos, float aAngle);
    void SetLightData(const ExtraLightDataStruct& rData);
    void SetDistantDataNormal(const NiPoint3& rNormal);
    void SetLockList(TESForm* apForm);
    void SetTeleportNameMessage(BGSMessage* apMessage);
    void SetEnableStateParent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle);
    void SetAttachRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle);
    void SetWaterType(TESWaterForm* apWater);
    void AddLocationRefType(BGSLocationRefType* apType);
    void SetRandomTeleportMarker(TESObjectREFR* apRef);
    void SetLeveledItemBase(TESLevItem* apItem);
    void SetLinkedRefData(unsigned aFormID, BGSKeyword* apKeyword, bool aParent);
    void SetLinkedRefsTransient(bool aTransient);
    void SetLevCreaModifier(int aMod);
    void SetPoison(AlchemyItem* apPoison, unsigned aCount);
    void SetSpawnContainer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle);
    void SetAcousticParent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle);
    void SetEncounterZone(BGSEncounterZone* apZone);
    void SetLocation(BGSLocation* apLocation);
    void SetEmittanceSource(TESForm* apSource);
    void SetMultiBoundRef(TESObjectREFR* apBound);
    void SetMultiBoundData(MultiBoundMarkerData* apData);
    void SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData* apData);
    void SetPortalLinkedRefData(PortalLinkedRefData* apData);
    void SetRoomLinkedRefData(RoomRefData* apData);
    void SetCollisionData(CollisionData* apData);
    void SetRadius(float aRadius);
    void SetReflectedByRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, bool aSet);
    void SetLitWaterRef(TESObjectREFR* apRef, bool aSet);
    void SetPrimitive(BGSPrimitive* apPrim);
    void SetPatrolRefData(PatrolRefData* apData);
    void SetRegionList(TESRegionList* apList);
    void SetMusicType(BGSMusicType* apType);
    void SetAcousticSpace(BGSAcousticSpace* apSpace);
    void SetSkyRegion(TESRegion* apRegion);
    void SetImageSpace(TESImageSpace* apSpace);
    void SetGodRays(BGSGodRays* apRays);
    void SetNavMeshPortal(ExtraNavMeshPortal* apPortal);
    void SetActionFlag(OBJECT_ACTION aFlag);
    void SetAmmoCount(unsigned aCount);
    void SetIgnoredBySandbox(bool aIgnore);
    void SetHeadTrackingWeight(float aWeight);
    void SetFavorCost(float aCost);
    void SetHorse(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle);
    void SetAlphaCutoff(unsigned char aChannel, unsigned char aCutoff);
    void SetWaterEnvMap(const char* apName);
    void SetWaterCurrentZoneLinearVelocity(const NiPoint3& rVec);
    void SetWaterCurrentZoneAngularVelocity(const NiPoint3& rVec);
    void SetMaterialSwap(BGSMaterialSwap* apSwap);
    void RemoveExtra(BSExtraData* apExtra, bool aRemoveAll);
    BSExtraData* GetByType(unsigned char aType);
    void Load(TESFile* apFile, TESForm* apOwner);
    inline void SetEnableStateParentFlags(unsigned char flags);
    inline void SetSpawnContainerFormID(unsigned formId);
    inline void SetAcousticParentFormID(unsigned formId);
    inline void SetEnableStateParentFormID(unsigned formId);
    inline void SetHorseFormID(unsigned formId);
    inline void SetAttachRefFormID(unsigned formId);
    inline void SetReflectedByRefFormID(unsigned formId, bool flag);
    inline BGSWaterCollisionManager::BGSWaterUpdateI* GetWaterUpdate();

public:
public:
    enum CLEAR_FOR : unsigned int;
    typedef unsigned int QualifyingFn;
    unsigned char pad_4[0x4];
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

struct BSExtraData
{
public:
    BSExtraData * pNext;
    unsigned short usFlags;
    unsigned char cEtype;
    unsigned char pad_13[0x5];   // tail
    BSExtraData(unsigned char aType) : pNext(0), usFlags(0), cEtype(aType) {}
private:
    BSExtraData();
    // primary vftable: slots 0..2 (record vshape 3, 0 unnamed)
    virtual void * __vecDelDtor(unsigned int) const;
    virtual bool CompareImpl(const BSExtraData *) const;
    virtual bool CompareForUI(const BSExtraData *) const;
};

extern "C" __declspec(thread) unsigned etMemContextS;
void* AllocateDefaultAlignedBytes(unsigned __int64 aSize);
void AttachLinkedReference(void*, void*, void*, bool);
extern "C" const bool bAllowPluginPreCalcDataWipe_uValue_str;
extern "C" void TESForm_SetInGameFormFlags(TESForm*, unsigned short, bool);
extern "C" void TESForm_AddCompileIndex(unsigned&, TESFile*);
namespace BSCRC32 { void GenerateCRC(unsigned& rCRC, unsigned aSize, unsigned aSeed); }
extern "C" TESFile* TESForm_GetFile(TESForm*, int);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned);
class RefTarget;

extern "C" BSExtraData* ExtraDataList_AddExtra(ExtraDataList*, BSExtraData*);
extern "C" void ExtraDataList_RemoveExtra_BSExtraData(void* apList, void* apExtra, bool abAll);
// A reference that holds a form ID until the forms are linked.
union FormPointer
{
    void* pointer;
    unsigned formId;
};
class NAVMESH_PORTAL
{
public:
    FormPointer mesh;
    unsigned short triangle;
};
class ExtraNavMeshPortal : public BSExtraData
{
public:
    void* pPortals;
    unsigned short usCount;
    explicit ExtraNavMeshPortal(const NAVMESH_PORTAL& portal) : BSExtraData(0x57), pPortals(portal.mesh.pointer), usCount(portal.triangle) {}
};

class ExtraBendableSplineParams : public BSExtraData
{
public:
    ExtraBendableSplineParams() throw() ;
    struct ParamData_Untilv24 {
        float common[5];
        float legacyTangent[2];
        unsigned char flags;
        ParamData_Untilv24();
    };
    struct ParamData {
        unsigned char common[20];
        unsigned char flags;
    } m_parameters;
};
struct REF_PATROL_DATA { unsigned uiFormId; };
struct REF_ACTIVATE_DATA
{
    unsigned uiFormID;
    float fDelay;
    REF_ACTIVATE_DATA() throw() : uiFormID(0), fDelay(0.0f) {}
};
class RoomRefData
{
public:
    RoomRefData() throw() : uiID(0), pOwner(nullptr), linkedRoom(0), pLinkedRooms(nullptr),
        bFlags(0), pParent(nullptr), pCell(nullptr) {}

    unsigned int uiID;
    void* pOwner;
    struct LinkedRoom
    {
        RefHandle reference;
        LinkedRoom* next;
        explicit LinkedRoom(const RefHandle& handle) : reference(handle), next(nullptr) {}
        static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
        static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    };
    __forceinline void AddLinkedRoom(const RefHandle& handle)
    {
        if (linkedRoom.handle.i) {
            LinkedRoom* linked = new LinkedRoom(linkedRoom);
            linked->next = pLinkedRooms;
            pLinkedRooms = linked;
        }
        linkedRoom = handle;
    }
    RefHandle linkedRoom;
    LinkedRoom* pLinkedRooms;
    unsigned char bFlags;
    void* pParent;
    void* pCell;
};

class OWNERSHIP_DATA
{
public:
    OWNERSHIP_DATA() : owner(nullptr), rank(0), flags(0) {}
    TESForm* owner;
    int rank;
    unsigned char flags;
};
class ExtraOwnership : public BSExtraData
{
public:
    ExtraOwnership() : BSExtraData(0x21) {}
    void Load(TESFile*);

private:
    OWNERSHIP_DATA m_data;
};

class BGSKeyword : public TESForm {};
class BGSPrimitive
{
public:
    enum PRIMITIVE_TYPE : unsigned int;
    static BGSPrimitive* CreateAbstract(PRIMITIVE_TYPE aType, const NiPoint3& rSize, const NiColorA& rColor);
};
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
class TESKey;
struct REFR_LOCK
{
    unsigned char cBaseLevel;
    unsigned char pad_1[7];
    TESKey* pKey;
    char cFlags;
    unsigned int uiNumTries;
    void SetLocked(bool abLocked);
    REFR_LOCK() throw() : cBaseLevel(0), pKey(0), cFlags(0), uiNumTries(0) {}
};
class ExtraLock : public BSExtraData
{
public:
    REFR_LOCK* pLock;
    ExtraLock(REFR_LOCK* apLock) throw() ;
};
class ExtraRagDollData : public BSExtraData
{
public:
    RagDollData* data;
    ExtraRagDollData() throw() ;
};
class RagDollData
{
public:
    bool Load(TESFile* apFile);
    RagDollData() throw() ;
private:
    uint64_t m_ragdollData[4];
};
struct ProjectedDecalData
{
    ProjectedDecalData() { scaleBias = scale = 1.0f; }
    float scaleBias;
    float scale;
};
class ExtraProjectedDecalData : public BSExtraData
{
public:
    ExtraProjectedDecalData() : BSExtraData(0xbe) {}
    ProjectedDecalData m_data;
};
class ExtraGIDBuffer : public BSExtraData
{
public:
    char* pBuffer;
    unsigned int uiLength;
    ExtraGIDBuffer() throw() : BSExtraData(0xb2), pBuffer(0), uiLength(0) {}
};
class RefTarget
{
public:
    void* GetLinkedRef();
    virtual ~RefTarget();
};
class ExtraActivateRef : public BSExtraData
{
public:
    ExtraActivateRef() throw() ;
    unsigned char m_flags;
    REF_ACTIVATE_DATA* m_current;
    struct Entry {
        REF_ACTIVATE_DATA* m_data;
        Entry* m_next;
        explicit Entry(REF_ACTIVATE_DATA* data) : m_data(data), m_next(nullptr) {}
    };
    Entry* m_others;

    __forceinline void Insert(REF_ACTIVATE_DATA* data)
    {
        if (m_current) {
            void* memory = MemoryManager::Instance().Allocate(sizeof(Entry), 0, false);
            Entry* entry = memory ? new (memory) Entry(m_current) : nullptr;
            entry->m_next = m_others;
            m_others = entry;
        }
        m_current = data;
    }
};
class Workshop::ExtraData : public BSExtraData
{
public:
    void Load(TESFile* apFile);
    ExtraData() throw() ;
private:
    uint64_t m_workshopData[8];
};
class ExtraPowerLinks : public BSExtraData
{
public:
    void Load(TESFile* apFile);
    ExtraPowerLinks() throw() ;
private:
    uint64_t m_powerData[3];
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned Add(const T&);
};

struct CombinedRefMap;
extern "C" bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(CombinedRefMap*, void*, unsigned, const unsigned&, const unsigned&, char&);
extern "C" void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(CombinedRefMap*);
struct CombinedRefMap
{
    static unsigned Hash(const unsigned& key)
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
    void SetAt(const unsigned& key, const unsigned& value)
    {
        char previousValueFunctor;
        const unsigned hash = Hash(key);
        while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(this, m_entries, hash, key, value, previousValueFunctor))
            BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(this);
    }

    unsigned m_size;
    unsigned m_capacity;
    void* m_allocatorState[3];
    void* m_entries;
};


class ExtraCombinedRefs : public BSExtraData
{
public:
    void Clear();
    ExtraCombinedRefs(unsigned int aSeed, unsigned int aCount) throw();
    unsigned m_combineFlags;
    CombinedRefMap m_linkedRefs;
    BSTArray<unsigned, BSTArrayHeapAllocator> m_combinedRefs;
private:
    uint64_t m_originalIds[6];
};

struct PreVisRefSet
{
    CombinedRefMap m_table;
};
extern "C" bool BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(PreVisRefSet*, const unsigned&, const unsigned&);

class ExtraPreVisRefs : public BSExtraData
{
public:
    void Clear();
    ExtraPreVisRefs(unsigned int aSeed) throw();
    unsigned m_preVisFlags;
    PreVisRefSet m_preVisRefs;
};
class ExtraWaterData : public BSExtraData
{
public:
    explicit ExtraWaterData(BGSWaterCollisionManager::BGSWaterUpdateI* target) throw();
    BGSWaterCollisionManager::BGSWaterUpdateI* m_water;
    BSCurrent::ActionArray* m_actions;
};
class DoorTeleportData
{
public:
    void Load(TESFile* apFile);
    DoorTeleportData() throw() ;
private:
    uint64_t m_teleportData[5];
};
class MapMarkerData
{
public:
    bool Load(TESFile* apFile);
    MapMarkerData() throw() ;
private:
    uint64_t m_markerData[3];
};

class ExtraMapMarker : public BSExtraData
{
public:
    MapMarkerData* m_marker;
};

class ExtraTeleport : public BSExtraData
{
public:
    DoorTeleportData* m_teleport;
};
class MultiBoundMarkerData
{
public:
    bool Load(TESFile* apFile);
    MultiBoundMarkerData() throw() ;
private:
    float m_halfExtents[3];
};
class PatrolRefData
{
public:
    PatrolRefData(const REF_PATROL_DATA& rData) throw() ;
private:
    uint64_t m_patrolData[4];
};
class PackageEventAction
{
public:
    void Load(TESFile* apFile);
};
class BSCurrent::ActionArray
{
public:
    ActionArray(__m128* apDefault, unsigned aCount) throw() ;
    ~ActionArray();
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
private:
    uint64_t m_actionData[3];
};

class BGSWaterCollisionManager::BGSWaterUpdateI
{
public:
    void SetCurrent(BSCurrent::ActionArray*);
};

struct WaterReferenceExtraList
{
    unsigned char m_referenceState[0x100];
    ExtraDataList* spExtraList;
};
class ExtraInteriorLODWorldspace : public BSExtraData
{
public:
    TESWorldSpace* pInterior;
    float kOffset_x;
    float kOffset_y;
    float kOffset_z;
    ExtraInteriorLODWorldspace() throw() : BSExtraData(0xca), pInterior(0) { kOffset_x = NiPoint3_ZERO; kOffset_y = NiPoint3_ZERO_y; kOffset_z = NiPoint3_ZERO_z; }
};
class TESRegion
{
public:
    void Initialize();
};
class TESRegionList
{
public:
    TESRegionList(bool aDynamic) throw() ;
    TESRegion* Find(unsigned aFormID);
    bool Add(TESRegion* apRegion);
private:
    uint64_t m_listData[4];
};

class TESDataHandler
{
    unsigned char m_formStorage[0xf50];
public:
    TESRegionList* pRegionList;
};

extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
class PortalLinkedRefData
{
public:
    unsigned uiRefID;
    unsigned uiLinkedRefID;
    PortalLinkedRefData() throw() : uiRefID(0), uiLinkedRefID(0) {}
};
class OcclusionPlaneLinkedRefData
{
public:
    unsigned long long m_linkedRefs[2];
    OcclusionPlaneLinkedRefData() throw()
    {
        m_linkedRefs[0] = 0;
        m_linkedRefs[1] = 0;
    }
};
class CollisionData
{
public:
    unsigned m_layer;
    CollisionData() throw() : m_layer(0x16) {}
};
extern "C" const float ExtraLightDataStruct_fDefaultFOV, ExtraLightDataStruct_fDefaultFade, ExtraLightDataStruct_fDefaultEndDistanceCap, ExtraLightDataStruct_fDefaultShadowDepthBias, ExtraLightDataStruct_fDefaultSpotNearClip, ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
struct ExtraLightDataStruct
{
    float fovOffset, fadeOffset, endDistance, shadowBias, nearClip, powerAdjust;
    ExtraLightDataStruct() : fovOffset(ExtraLightDataStruct_fDefaultFOV), fadeOffset(ExtraLightDataStruct_fDefaultFade), endDistance(ExtraLightDataStruct_fDefaultEndDistanceCap),
        shadowBias(ExtraLightDataStruct_fDefaultShadowDepthBias), nearClip(ExtraLightDataStruct_fDefaultSpotNearClip), powerAdjust(ExtraLightDataStruct_fDefaultVolumetricLightIntensity) {}
};

class ExtraEnableStateParent : public BSExtraData
{
public:
    unsigned char m_flags;
};

inline BGSWaterCollisionManager::BGSWaterUpdateI* ExtraDataList::GetWaterUpdate()
{
    BGSWaterCollisionManager::BGSWaterUpdateI* update = nullptr;
    if (ExtraWaterData* water = static_cast<ExtraWaterData*>(GetByType(0xaa)))
        update = water->m_water;
    return update;
}
inline bool IsBelow(float value, float tolerance)
{
    if (value >= tolerance)
        return false;
    return true;
}
inline bool IsNearZero(float value)
{
    return value > 0.0f ? IsBelow(value, 0.001f) : IsBelow(-value, 0.001f);
}
inline void ExtraDataList::SetEnableStateParentFlags(unsigned char flags)
{
    if (ExtraEnableStateParent* parent = static_cast<ExtraEnableStateParent*>(GetByType(0x36)))
        parent->m_flags = flags;
}

class ExtraPoison : public BSExtraData
{
public:
    unsigned m_count;
};

struct PackageEventData
{
    void* m_head;
    PackageEventAction m_action;
};
class ExtraPackageEvent : public BSExtraData
{
public:
    PackageEventData* m_events;
};

struct WORLD_LOCATION
{
    TESWorldSpace* ws;
    NiPoint3 pos;
    float angle;
};

static_assert(sizeof(RagDollData) == 0x20, "RagDollData");
static_assert(sizeof(MapMarkerData) == 0x18, "MapMarkerData");
static_assert(sizeof(DoorTeleportData) == 0x28, "DoorTeleportData");
static_assert(sizeof(PatrolRefData) == 0x20, "PatrolRefData");
static_assert(sizeof(BSCurrent::ActionArray) == 0x18, "ActionArray");
static_assert(sizeof(MultiBoundMarkerData) == 0xc, "MultiBoundMarkerData");
static_assert(sizeof(ExtraPowerLinks) == 0x30, "ExtraPowerLinks");
static_assert(sizeof(Workshop::ExtraData) == 0x58, "ExtraData");
static_assert(sizeof(ExtraCombinedRefs) == 0x90, "ExtraCombinedRefs");

template <class T> struct ScrapView
{
    explicit ScrapView(const MemoryManager::AutoScrapBuffer& buffer) : items(static_cast<T*>(buffer.pPtr)) {}
    T& operator[](unsigned index) const { return items[index]; }
    operator T*() const { return items; }
    T* items;
};

inline void ExtraDataList::SetSpawnContainerFormID(unsigned formId) { SetSpawnContainer(RefHandle(formId)); }
inline void ExtraDataList::SetAcousticParentFormID(unsigned formId) { SetAcousticParent(RefHandle(formId)); }
inline void ExtraDataList::SetEnableStateParentFormID(unsigned formId) { SetEnableStateParent(RefHandle(formId)); }
inline void ExtraDataList::SetHorseFormID(unsigned formId) { SetHorse(RefHandle(formId)); }
inline void ExtraDataList::SetAttachRefFormID(unsigned formId) { SetAttachRef(RefHandle(formId)); }
inline void ExtraDataList::SetReflectedByRefFormID(unsigned formId, bool flag) { SetReflectedByRef(RefHandle(formId), flag); }

// Hands a reference's water the currents that were read for it.
struct WaterCurrentUpdate
{
    WaterCurrentUpdate(BGSWaterCollisionManager::BGSWaterUpdateI* update, BSCurrent::ActionArray* actions) : m_update(update), m_actions(actions) {}
    void Apply() const
    {
        if (m_update)
            m_update->SetCurrent(m_actions);
    }
    BGSWaterCollisionManager::BGSWaterUpdateI* m_update;
    BSCurrent::ActionArray* m_actions;
};

// Tags the allocations of one scope for the memory tracker.
struct MemoryContextScope
{
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    unsigned previous;
};

// src: PC_PDB_2019 0x1400828f0
void ExtraDataList::Load(TESFile* apFile, TESForm* apOwner)
{
    MemoryContextScope context(94);
    CHUNK_ID chunk = apFile->GetTESChunk();
    switch (static_cast<int>(chunk))
    {
    case FTOK('X','I','S','2'):
    {
        SetIgnoredBySandbox(true);
        break;
    }
    case FTOK('X','P','P','A'):
    {
        ExtraPackageEvent* extra = static_cast<ExtraPackageEvent*>(GetByType(0x6b));
        PackageEventData* events = extra ? extra->m_events : nullptr;
        apFile->NextChunk();
        events->m_action.Load(apFile);
        break;
    }
    case FTOK('X','R','G','B'):
    case FTOK('X','R','G','D'):
    {
        ExtraRagDollData* extra = static_cast<ExtraRagDollData*>(GetByType(0x14));
        RagDollData* ragdoll;
        if (extra) {
            ragdoll = extra->data;
        } else {
            extra = new ExtraRagDollData();
            extra->data = new RagDollData();
            ExtraDataList_AddExtra(this, extra);
            ragdoll = extra->data;
        }
        if (!ragdoll->Load(apFile))
            ExtraDataList_RemoveExtra_BSExtraData(this, extra, true);
        break;
    }
    case FTOK('X','L','I','B'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetLeveledItemBase(reinterpret_cast<TESLevItem*>(static_cast<uintptr_t>(uiid)));
        break;
    }
    case FTOK('X','G','L','B'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetGlobal(reinterpret_cast<TESGlobal*>(static_cast<uintptr_t>(uiid)));
        break;
    }
    case FTOK('X','A','M','C'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetAmmoCount(uiid);
        break;
    }
    case FTOK('X','L','O','C'):
    {
        ExtraLock* extra = static_cast<ExtraLock*>(GetByType(0x2a));
        struct LockRecord { unsigned level, keyFormId; unsigned char flags; unsigned trailingData; } filedata;
        apFile->GetChunkData(&filedata, sizeof(filedata));
        REFR_LOCK* lock;
        if (!extra) {
            lock = new REFR_LOCK();
            extra = new ExtraLock(lock);
            ExtraDataList_AddExtra(this, extra);
        } else {
            lock = extra->pLock;
        }
        lock->cBaseLevel = static_cast<unsigned char>(filedata.level);
        lock->pKey = reinterpret_cast<TESKey*>(static_cast<uintptr_t>(filedata.keyFormId));
        lock->cFlags = filedata.flags;
        lock->SetLocked(true);
        break;
    }
    case FTOK('X','S','P','C'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetSpawnContainerFormID(uiid);
        break;
    }
    case FTOK('X','P','S','C'):
    {
        unsigned uicount = 0;
        apFile->GetChunkData(&uicount, sizeof(uicount));
        if (ExtraPoison* extra = static_cast<ExtraPoison*>(GetByType(0x3e)))
            extra->m_count = uicount;
        break;
    }
    case FTOK('X','C','Z','C'):
    case FTOK('X','C','Z','R'):
    {
        apFile->NextChunk();
        break;
    }
    case FTOK('X','P','D','D'):
    {
        ExtraProjectedDecalData* decal = static_cast<ExtraProjectedDecalData*>(GetByType(0xbe));
        if (!decal) {
            decal = new ExtraProjectedDecalData();
            ExtraDataList_AddExtra(this, decal);
        }
        apFile->GetChunkData(&decal->m_data, sizeof(decal->m_data));
        break;
    }
    case FTOK('X','S','E','D'):
    {
        unsigned char seed = 0;
        if (apFile->GetChunkSize() == sizeof(unsigned)) {
            unsigned oldSeed = 0;
            apFile->GetChunkData(&oldSeed, sizeof(oldSeed));
            seed = static_cast<unsigned char>(oldSeed);
        } else {
            apFile->GetChunkData(&seed, sizeof(seed));
        }
        SetSeedIndex(seed);
        break;
    }
    case FTOK('X','C','G','D'):
    {
        const unsigned uisize = apFile->GetChunkSize();
        if (uisize) {
            ExtraGIDBuffer* gid = static_cast<ExtraGIDBuffer*>(GetByType(0xb2));
            if (!gid) {
                gid = new ExtraGIDBuffer();
                ExtraDataList_AddExtra(this, gid);
            }
            if (gid->pBuffer)
                delete[] gid->pBuffer;
            gid->pBuffer = new char[uisize];
            gid->uiLength = uisize;
            apFile->GetChunkData(gid->pBuffer, uisize);
        }
        break;
    }
    case FTOK('X','L','O','D'):
    {
        NiPoint3 normal = { 0.0f, 0.0f, 0.97f };
        apFile->GetChunkData(&normal, sizeof(normal));
        SetDistantDataNormal(normal);
        break;
    }
    case FTOK('X','P','O','D'):
    {
        PortalLinkedRefData* portal = new PortalLinkedRefData();
        apFile->GetChunkData(portal, sizeof(PortalLinkedRefData));
        SetPortalLinkedRefData(portal);
        break;
    }
    case FTOK('X','A','P','D'):
    {
        ExtraActivateRef* activate = static_cast<ExtraActivateRef*>(GetByType(0x52));
        if (!activate) {
            activate = new ExtraActivateRef();
            ExtraDataList_AddExtra(this, activate);
        }
        if (apFile->GetChunkSize() == sizeof(unsigned)) {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            activate->m_flags = static_cast<unsigned char>(uiid);
        } else {
            apFile->GetChunkData(&activate->m_flags, sizeof(activate->m_flags));
        }
        break;
    }
    case FTOK('X','O','R','D'):
    {
        OcclusionPlaneLinkedRefData* refs = new OcclusionPlaneLinkedRefData();
        apFile->GetChunkData(refs, sizeof(OcclusionPlaneLinkedRefData));
        SetOcclusionPlaneLinkedRefData(refs);
        break;
    }
    case FTOK('X','P','R','D'):
    {
        REF_PATROL_DATA filedata;
        apFile->GetChunkData(&filedata, sizeof(filedata));
        PatrolRefData* patrol = new PatrolRefData(filedata);
        SetPatrolRefData(patrol);
        break;
    }
    case FTOK('X','B','S','D'):
    {
        ExtraBendableSplineParams* spline = new ExtraBendableSplineParams();
        ExtraDataList_AddExtra(this, spline);
        if (apFile->GetFormVersion() >= 0x83) {
            apFile->GetChunkData(&spline->m_parameters, 0x18);
        } else {
            ExtraBendableSplineParams::ParamData_Untilv24 oldData;
            apFile->GetChunkData(&oldData, sizeof(oldData));
            memcpy_s(spline->m_parameters.common, sizeof(spline->m_parameters.common),
                oldData.common, sizeof(oldData.common));
            spline->m_parameters.flags = oldData.flags;
        }
        break;
    }
    case FTOK('X','C','H','G'):
    {
        float fvalue = 0.0f; apFile->GetChunkData(&fvalue, sizeof(fvalue)); SetCurrentCharge(fvalue);
        break;
    }
    case FTOK('X','L','I','G'):
    {
        ExtraLightDataStruct lightData;
        apFile->GetChunkData(&lightData, sizeof(lightData));
        SetLightData(lightData);
        break;
    }
    case FTOK('X','W','P','G'):
    case FTOK('X','W','P','N'):
    {
        Workshop::ExtraData* extra = static_cast<Workshop::ExtraData*>(GetByType(0xbf));
        if (!extra) {
            extra = new Workshop::ExtraData();
            ExtraDataList_AddExtra(this, extra);
        }
        extra->Load(apFile);
        break;
    }
    case FTOK('X','E','M','I'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetEmittanceSource((TESForm*)uiid);
        break;
    }
    case FTOK('X','C','R','I'):
    {
        if (!bAllowPluginPreCalcDataWipe_uValue_str && !apFile->GetMaster())
            break;
        const unsigned byteCount = apFile->GetChunkSize();
        const unsigned wordCount = byteCount / sizeof(unsigned);
        if (wordCount == 0)
            break;
        MemoryManager::AutoScrapBuffer scrapBuffer(byteCount, 8);
        const unsigned* words = static_cast<const unsigned*>(scrapBuffer.pPtr);
        apFile->GetChunkData(scrapBuffer.pPtr, wordCount * sizeof(unsigned));

        ExtraCombinedRefs* refs = static_cast<ExtraCombinedRefs*>(GetByType(0xc5));
        if (!refs) {
            refs = new ExtraCombinedRefs(words[1], words[0]);
            ExtraDataList_AddExtra(this, refs);
        } else {
            refs->Clear();
        }
        if (words[0]) {
            for (unsigned index = 0; index < words[0]; ++index)
                refs->m_combinedRefs.Add(words[static_cast<uint64_t>(index) + 2]);
        }
        if (words[1]) {
            const unsigned* linkedRefs = words + (static_cast<uint64_t>(words[0]) + 2);
            const unsigned short version = apFile->GetFormVersion();
            for (unsigned index = 0; index < words[1];) {
                unsigned formId = linkedRefs[index++];
                TESForm_AddCompileIndex(formId, apFile);
                unsigned flags = 0;
                if (version >= 0x72)
                    flags = linkedRefs[index++];
                refs->m_linkedRefs.SetAt(formId, flags);
            }
        }
        break;
    }
    case FTOK('X','P','R','I'):
    {
        if (!bAllowPluginPreCalcDataWipe_uValue_str && !apFile->GetMaster())
            break;
        const unsigned byteCount = apFile->GetChunkSize();
        const unsigned count = byteCount / sizeof(unsigned);
        if (count == 0)
            break;
        MemoryManager::AutoScrapBuffer scrapBuffer(byteCount, 8);
        const ScrapView<const unsigned> references(scrapBuffer);
        apFile->GetChunkData(scrapBuffer.pPtr, count * sizeof(unsigned));
        ExtraPreVisRefs* refs = static_cast<ExtraPreVisRefs*>(GetByType(0x15));
        if (!refs) {
            refs = new ExtraPreVisRefs(count);
            ExtraDataList_AddExtra(this, refs);
        } else {
            refs->Clear();
        }
        for (unsigned index = 0; index < count; ++index)
            BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(&refs->m_preVisRefs, references[index], references[index]);
        break;
    }
    case FTOK('X','T','R','I'):
    {
        CollisionData* collision = new CollisionData();
        apFile->GetChunkData(collision, sizeof(CollisionData));
        SetCollisionData(collision);
        break;
    }
    case FTOK('X','P','L','K'):
    {
        ExtraPowerLinks* extra = static_cast<ExtraPowerLinks*>(GetByType(0xd0));
        if (!extra) {
            extra = new ExtraPowerLinks();
            ExtraDataList_AddExtra(this, extra);
        }
        extra->Load(apFile);
        break;
    }
    case FTOK('X','R','N','K'):
    {
        int rank = 0;
        apFile->GetChunkData(&rank, sizeof(rank));
        SetRank(rank);
        break;
    }
    case FTOK('X','M','R','K'):
    {
        ExtraMapMarker* extra = static_cast<ExtraMapMarker*>(GetByType(0x2c));
        MapMarkerData* marker = extra ? extra->m_marker : nullptr;
        if (!marker) {
            marker = new MapMarkerData();
            SetMapMarkerPtr(marker);
        }
        marker->Load(apFile);
        break;
    }
    case FTOK('X','T','E','L'):
    {
        ExtraTeleport* extra = static_cast<ExtraTeleport*>(GetByType(0x2b));
        DoorTeleportData* teleport = extra ? extra->m_teleport : nullptr;
        if (!teleport) {
            teleport = new DoorTeleportData();
            SetTeleportPtr(teleport);
        }
        teleport->Load(apFile);
        break;
    }
    case FTOK('X','I','L','L'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetLockList((TESForm*)uiid);
        break;
    }
    case FTOK('X','P','S','L'):
    {
        WORLD_LOCATION wl;
        memset(&wl, 0, sizeof(wl));
        apFile->GetChunkDataStructStream(wl);
        SetPackageStartLocation(wl.ws, nullptr, wl.pos, wl.angle);
        break;
    }
    case FTOK('X','P','T','L'):
    case FTOK('X','O','C','P'):
    {
        char portalData[36];
        memset(portalData, 0, sizeof(portalData));
        apFile->GetChunkData(&portalData, sizeof(portalData));
        break;
    }
    case FTOK('X','C','V','L'):
    {
        struct VelocityRecord { float x, y, z; } tempData;
        apFile->GetChunkData(&tempData, sizeof(tempData));
        NiPoint3 vec = { tempData.x, tempData.y, tempData.z };
        SetWaterCurrentZoneLinearVelocity(vec);
        break;
    }
    case FTOK('X','C','C','M'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetSkyRegion((TESRegion*)uiid);
        break;
    }
    case FTOK('X','L','C','M'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetLevCreaModifier((int)uiid);
        break;
    }
    case FTOK('X','W','E','M'):
    {
        const unsigned uisize = apFile->GetChunkSize();
        if (uisize) {
            MemoryManager::AutoScrapBuffer scrapBuffer(uisize, 8);
            const ScrapView<char> buffer(scrapBuffer);
            apFile->GetChunkData(buffer, uisize);
            SetWaterEnvMap(buffer);
        }
        break;
    }
    case FTOK('X','C','I','M'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetImageSpace((TESImageSpace*)uiid);
        break;
    }
    case FTOK('X','T','I','M'):
    {
        float fvalue = 0.0f; apFile->GetChunkData(&fvalue, sizeof(fvalue)); SetTimeLeft(fvalue);
        break;
    }
    case FTOK('X','T','N','M'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetTeleportNameMessage((BGSMessage*)uiid);
        break;
    }
    case FTOK('X','P','R','M'):
    {
        struct PrimitiveRecord { NiPoint3 size; NiColorA color; BGSPrimitive::PRIMITIVE_TYPE type; };
        PrimitiveRecord record = {};
        apFile->GetChunkData(&record, sizeof(record));
        if (BGSPrimitive* primitive = BGSPrimitive::CreateAbstract(record.type, record.size, record.color))
            SetPrimitive(primitive);
        break;
    }
    case FTOK('X','R','T','M'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetRandomTeleportMarker((TESObjectREFR*)uiid);
        break;
    }
    case FTOK('X','L','C','N'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetLocation((BGSLocation*)uiid);
        break;
    }
    case FTOK('X','W','C','N'):
    {
        unsigned currentCount = 0;
        apFile->GetChunkData(&currentCount, sizeof(currentCount));
        apFile->NextChunk();
        if (currentCount == 0)
            break;
        MemoryManager::AutoScrapBuffer scrapBuffer(static_cast<unsigned>(currentCount * sizeof(__m128)), 16);
        __m128* currents = static_cast<__m128*>(scrapBuffer.pPtr);
        apFile->GetChunkData(currents, static_cast<unsigned>(currentCount * sizeof(__m128)));
        const float* components = reinterpret_cast<const float*>(static_cast<__m128*>(currents));
        bool hasCurrent = false;
        for (unsigned index = 0; !hasCurrent && index < currentCount * 4; ++index)
            hasCurrent = !IsNearZero(components[index]);
        if (hasCurrent) {
            ExtraWaterData* water = static_cast<ExtraWaterData*>(GetByType(0xaa));
            if (!water) {
                water = new ExtraWaterData(nullptr);
                ExtraDataList_AddExtra(this, water);
            }
            if (water->m_actions)
                delete water->m_actions;
            water->m_actions = new BSCurrent::ActionArray(currents, currentCount);
            if (apOwner && apOwner->IsReference() && apOwner->IsWater()) {
                WaterCurrentUpdate currentUpdate(reinterpret_cast<WaterReferenceExtraList*>(apOwner)->spExtraList->GetWaterUpdate(), water->m_actions);
                currentUpdate.Apply();
            }
        }
        break;
    }
    case FTOK('X','P','S','N'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetPoison(reinterpret_cast<AlchemyItem*>(static_cast<uintptr_t>(uiid)), 1);
        break;
    }
    case FTOK('X','O','W','N'):
    {
        if (apFile->GetFormVersion() < 0x54) {
            unsigned uiid = 0;
            apFile->GetChunkData(&uiid, sizeof(uiid));
            SetOwnershipFormID(uiid, false);
        } else {
            ExtraOwnership* ownership = static_cast<ExtraOwnership*>(GetByType(0x21));
            if (!ownership) {
                ownership = new ExtraOwnership();
                ExtraDataList_AddExtra(this, ownership);
            }
            ownership->Load(apFile);
        }
        break;
    }
    case FTOK('X','E','Z','N'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetEncounterZone((BGSEncounterZone*)uiid);
        break;
    }
    case FTOK('X','M','B','O'):
    {
        MultiBoundMarkerData* multiBound = new MultiBoundMarkerData();
        multiBound->Load(apFile);
        SetMultiBoundData(multiBound);
        break;
    }
    case FTOK('X','R','D','O'):
    {
        RADIO_DATA settings;
        apFile->GetChunkData(&settings, sizeof(settings));
        SetRadioData(&settings);
        break;
    }
    case FTOK('X','C','M','O'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetMusicType(reinterpret_cast<BGSMusicType*>(static_cast<uintptr_t>(uiid)));
        break;
    }
    case FTOK('X','N','D','P'):
    {
        struct NavMeshPortalRecord { unsigned formId; unsigned short count, flags; } filedata;
        apFile->GetChunkData(&filedata, sizeof(filedata));
        NAVMESH_PORTAL portal;
        portal.mesh.pointer = nullptr;
        portal.mesh.formId = filedata.formId;
        portal.triangle = filedata.count;
        ExtraNavMeshPortal extraPortal(portal);
        SetNavMeshPortal(&extraPortal);
        break;
    }
    case FTOK('X','A','L','P'):
    {
        unsigned short cutoff = 0;
        apFile->GetChunkData(&cutoff, sizeof(cutoff));
        SetAlphaCutoff(static_cast<unsigned char>(cutoff), static_cast<unsigned char>(cutoff >> 8));
        break;
    }
    case FTOK('X','A','S','P'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetAcousticParentFormID(uiid);
        break;
    }
    case FTOK('X','E','S','P'):
    {
        struct EnableParentRecord { unsigned formId; unsigned char flags; } filedata = {};
        apFile->GetChunkData(&filedata, sizeof(filedata));
        SetEnableStateParentFormID(filedata.formId);
        SetEnableStateParentFlags(filedata.flags);
        break;
    }
    case FTOK('X','M','S','P'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        if (uiid)
            SetMaterialSwap(reinterpret_cast<BGSMaterialSwap*>(static_cast<uintptr_t>(uiid)));
        break;
    }
    case FTOK('X','A','T','P'):
    {
        if (apOwner && apOwner->IsReference())
            TESForm_SetInGameFormFlags(apOwner, 4, true);
        break;
    }
    case FTOK('X','M','B','R'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetMultiBoundRef((TESObjectREFR*)uiid);
        break;
    }
    case FTOK('X','A','C','R'):
    {
        ExtraActivateRef* activate = static_cast<ExtraActivateRef*>(GetByType(0x52));
        if (!activate) {
            activate = new ExtraActivateRef();
            ExtraDataList_AddExtra(this, activate);
        }
        struct ActivateParentRecord { unsigned formId; float delay; unsigned flags; } filedata = {};
        apFile->GetChunkData(&filedata, sizeof(filedata));
        REF_ACTIVATE_DATA* entry = new REF_ACTIVATE_DATA();
        entry->uiFormID = filedata.formId;
        entry->fDelay = filedata.delay;
        activate->Insert(entry);
        activate->m_flags = static_cast<unsigned char>(filedata.flags);
        break;
    }
    case FTOK('X','G','D','R'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetGodRays((BGSGodRays*)uiid);
        break;
    }
    case FTOK('X','L','K','R'):
    {
        if (apFile->GetChunkSize() == sizeof(unsigned)) {
            unsigned referenceId = 0;
            apFile->GetChunkData(&referenceId, sizeof(referenceId));
            AttachLinkedReference(this, reinterpret_cast<void*>(static_cast<uintptr_t>(referenceId)), nullptr, true);
        } else {
            struct LinkedReferenceRecord { unsigned keywordId, referenceId; } record;
            apFile->GetChunkData(&record, sizeof(record));
            BGSKeyword* keyword = reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(record.keywordId));
            unsigned keywordId = static_cast<unsigned>(reinterpret_cast<uintptr_t>(keyword));
            if (keywordId && apOwner) {
                TESForm_AddCompileIndex(keywordId, TESForm_GetFile(apOwner, -1));
                keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(keywordId));
                if (!keyword)
                    break;
            }
            AttachLinkedReference(this, reinterpret_cast<void*>(static_cast<uintptr_t>(record.referenceId)), keyword, true);
        }
        break;
    }
    case FTOK('X','C','L','R'):
    {
        const unsigned byteCount = apFile->GetChunkSize();
        const unsigned regionCount = byteCount / sizeof(unsigned);
        if (byteCount % sizeof(unsigned))
            break;
        TESRegionList* regions = new TESRegionList(false);
        MemoryManager::AutoScrapBuffer scrapBuffer(byteCount, 8);
        const ScrapView<unsigned> regionIds(scrapBuffer);
        apFile->GetChunkData(regionIds, byteCount);
        for (unsigned index = 0; index < regionCount; ++index) {
            TESForm_AddCompileIndex(regionIds[index], apFile);
            TESRegionList* allRegions = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pRegionList;
            if (TESRegion* region = allRegions->Find(regionIds[index]))
                regions->Add(region);
        }
        SetRegionList(regions);
        break;
    }
    case FTOK('X','R','M','R'):
    {
        RoomRefData* roomData = new RoomRefData();
        unsigned uiloaddata = 0;
        unsigned formId = 0;
        apFile->GetChunkData(&uiloaddata, sizeof(uiloaddata));
        roomData->bFlags = static_cast<unsigned char>(uiloaddata >> 16);
        uiloaddata = static_cast<unsigned short>(uiloaddata);
        const bool hasLightingTemplate = (uiloaddata & 0x4000) != 0;
        const bool hasImageSpace = (uiloaddata & 0x8000) != 0;
        uiloaddata &= ~0xC000u;
        if (hasImageSpace) {
            apFile->NextChunk();
            apFile->GetChunkData(&formId, sizeof(formId));
            roomData->pParent = reinterpret_cast<void*>(static_cast<uintptr_t>(formId));
        }
        if (hasLightingTemplate) {
            apFile->NextChunk();
            apFile->GetChunkData(&formId, sizeof(formId));
            roomData->pCell = reinterpret_cast<void*>(static_cast<uintptr_t>(formId));
        }
        for (unsigned index = 0; index < uiloaddata; ++index) {
            apFile->NextChunk();
            if (apFile->GetTESChunk() == static_cast<CHUNK_ID>(FTOK('X','R','M','R'))) {
                --index;
            } else {
                apFile->GetChunkData(&formId, sizeof(formId));
                if (formId)
                    roomData->AddLinkedRoom(RefHandle(formId));
            }
        }
        SetRoomLinkedRefData(roomData);
        break;
    }
    case FTOK('X','H','O','R'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetHorseFormID(uiid);
        break;
    }
    case FTOK('X','A','P','R'):
    {
        ExtraActivateRef* activate = static_cast<ExtraActivateRef*>(GetByType(0x52));
        if (!activate) {
            activate = new ExtraActivateRef();
            ExtraDataList_AddExtra(this, activate);
        }
        REF_ACTIVATE_DATA* entry = new REF_ACTIVATE_DATA();
        apFile->GetChunkData(entry, sizeof(REF_ACTIVATE_DATA));
        if (entry)
            activate->Insert(entry);
        break;
    }
    case FTOK('X','A','T','R'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetAttachRefFormID(uiid);
        break;
    }
    case FTOK('X','C','V','R'):
    {
        struct VelocityRecord { float x, y, z; } tempData;
        apFile->GetChunkData(&tempData, sizeof(tempData));
        NiPoint3 vec = { tempData.x, tempData.y, tempData.z };
        SetWaterCurrentZoneAngularVelocity(vec);
        break;
    }
    case FTOK('X','P','W','R'):
    {
        if (!apOwner->IsWater()) {
            unsigned tempID = 0;
            apFile->GetChunkData(&tempID, sizeof(tempID));
            SetReflectedByRefFormID(tempID, true);
        }
        break;
    }
    case FTOK('X','C','A','S'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetAcousticSpace((BGSAcousticSpace*)uiid);
        break;
    }
    case FTOK('X','R','D','S'):
    {
        float fvalue = 0.0f; apFile->GetChunkData(&fvalue, sizeof(fvalue)); SetRadius(fvalue);
        break;
    }
    case FTOK('X','A','C','T'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetActionFlag((OBJECT_ACTION)uiid);
        break;
    }
    case FTOK('X','L','K','T'):
    {
        SetLinkedRefsTransient(true);
        break;
    }
    case FTOK('X','H','L','T'):
    {
        float fvalue = 0.0f; apFile->GetChunkData(&fvalue, sizeof(fvalue)); SetHealthPerc(fvalue);
        break;
    }
    case FTOK('X','C','N','T'):
    {
        unsigned uiid = 0;
        apFile->GetChunkData(&uiid, sizeof(uiid));
        SetCount(static_cast<short>(uiid));
        break;
    }
    case FTOK('X','L','R','T'):
    {
        MemoryManager::AutoScrapBuffer scrapBuffer(apFile->GetChunkSize(), 8);
        const ScrapView<const unsigned> formIds(scrapBuffer);
        const unsigned typeCount = apFile->GetChunkSize() / sizeof(unsigned);
        apFile->GetChunkData(scrapBuffer.pPtr, typeCount * sizeof(unsigned));
        for (unsigned index = 0; index < typeCount; ++index)
            AddLocationRefType(reinterpret_cast<BGSLocationRefType*>(static_cast<uintptr_t>(formIds[index])));
        break;
    }
    case FTOK('X','C','W','T'):
    {
        unsigned uiid = 0; apFile->GetChunkData(&uiid, sizeof(uiid)); SetWaterType((TESWaterForm*)uiid);
        break;
    }
    case FTOK('X','I','L','W'):
    {
        ExtraInteriorLODWorldspace* extra = static_cast<ExtraInteriorLODWorldspace*>(GetByType(0xbe));
        if (!extra) {
            extra = new ExtraInteriorLODWorldspace();
            ExtraDataList_AddExtra(this, extra);
        }
        apFile->GetChunkDataStructStream(*extra);
        break;
    }
    case FTOK('X','H','T','W'):
    {
        float afWeight = 0.0f;
        apFile->GetChunkData(&afWeight, sizeof(afWeight));
        SetHeadTrackingWeight(afWeight);
    }
    case FTOK('X','F','V','C'):
    {
        float afcost = 0.0f;
        apFile->GetChunkData(&afcost, sizeof(afcost));
        SetFavorCost(afcost);
        break;
    }
    case FTOK('X','L','T','W'):
    {
        if (!apOwner->IsWater()) {
            unsigned tempID;
            apFile->GetChunkData(&tempID, sizeof(tempID));
            SetLitWaterRef(reinterpret_cast<TESObjectREFR*>(static_cast<uintptr_t>(tempID)), true);
        }
        break;
    }
    default:
        break;
    }
}