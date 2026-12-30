// Functions of game/misc/BGSImpactManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include <xmmintrin.h>
#include <math.h>
#include "shared/ArrayCount.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "NiAVObject.h"
#include "shared/BGSObjectInstance.h"
#include "shared/Subject.h"
#include "Setting.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ScrapHeap.h"
#include "types/CombatTargetArc.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/ModelReferenceEffect.h"
#include "enums/BSCRC32.h"

// @f4 0x140d19080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSImpactManager_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSImpactManager_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSImpactManager_lambda_3917b636_operator_call

// @f4 0x140d190d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSImpactManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSImpactManager_lambda_4b841932_operator_call

// @f4 0x140d19260  game/misc/BGSImpactManager.cpp:1094
namespace ns_BGSImpactManager_SoundHandlePool_PlayInstance {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

struct Source;
struct Extra;

// One playback slot: last use time and the distance score of its current source.
struct Slot
{
    void* handle;                            // 0x00
    uint64_t lastUsed;                       // 0x08
    float score;                             // 0x10
    char pad14[4];

    bool BSSoundHandle_IsValid();                    // is the slot busy
    void BSSoundHandle_Stop();                    // stop the current source
    void PlayOneShot(Source* source, const NiPoint3* position, Extra* extra, bool immediate);
};

struct Listener
{
    const NiPoint3* BSAudioManager_GetListenerPosition();   // listener position
};
Listener* BSAudioManager_QInstance();

bool ImpactSoundDistanceTest(Source* source, const NiPoint3* position);
float BGSSoundDescriptorForm_GetMaxAudibleDistance(Source* source);  // falloff distance

extern float real_3f800000;                  // minimum falloff distance

struct SoundHandlePool
{
    Slot* Entries_pBuffer;                   // 0x00
    char pad08[8];
    uint32_t Entries_iSize;                          // 0x10

    bool BGSImpactManager_SoundHandlePool_PlayInstance(Source* source, const NiPoint3& position, Extra* extra);
};

// Assigns the source to a free slot, or steals the oldest slot whose source scores worse.
bool SoundHandlePool::BGSImpactManager_SoundHandlePool_PlayInstance(Source* apSoundForm, const NiPoint3& arLocation, Extra* apObjectToFollow)
{
    if (!apSoundForm || !ImpactSoundDistanceTest(apSoundForm, &arLocation))
        return false;
    Slot* best = 0;
    NiPoint3 listener = *BSAudioManager_QInstance()->BSAudioManager_GetListenerPosition();
    float dy = listener.y - arLocation.y;
    float dx = listener.x - arLocation.x;
    float dz = listener.z - arLocation.z;
    float score = dx * dx + dy * dy + dz * dz;
    float falloff = BGSSoundDescriptorForm_GetMaxAudibleDistance(apSoundForm);
    if (!(falloff > real_3f800000))
        falloff = real_3f800000;
    score /= falloff * falloff;
    for (uint32_t i = 0; i < Entries_iSize; ++i)
    {
        Slot* data = Entries_pBuffer;
        if (!data[i].BSSoundHandle_IsValid())
        {
            best = &Entries_pBuffer[i];
            break;
        }
        Slot* slot = &Entries_pBuffer[i];
        if (!(score >= slot->score) && (!best || best->lastUsed > slot->lastUsed))
            best = slot;
    }
    if (best)
    {
        best->lastUsed = GetTickCount64();
        best->score = score;
        best->BSSoundHandle_Stop();
        best->PlayOneShot(apSoundForm, &arLocation, apObjectToFollow, false);
    }
    return true;
}
}   // namespace ns_BGSImpactManager_SoundHandlePool_PlayInstance

// @f4 0x140d19f20  game/misc/BGSImpactManager.cpp:654
namespace ns_BGSImpactManager_PlayImpactDataSounds {

struct BSSoundHandle // src: PDB 1.10.155
{
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;

    BSSoundHandle() : iSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
};

struct BGSImpactData // src: PDB 1.10.155
{
    char reserved[0x78];
    BGSSoundDescriptorForm* pSound1;
    BGSSoundDescriptorForm* pSound2;
};

extern bool PlayOneShot(BSSoundHandle*, BGSSoundDescriptorForm*, const NiPoint3&, NiAVObject*, bool);
extern bool BGSImpactManager_SoundHandlePool_PlayInstance(void*, BGSSoundDescriptorForm*, const NiPoint3&, NiAVObject*);

struct BGSImpactManager
{
    struct SoundHandlePool; // src: PDB 1.10.155

    struct ImpactSoundData // src: PDB 1.10.155
    {
        const BGSImpactData& rImpactData;
        const NiPoint3& rLocation;
        NiAVObject* pObjectToFollow;
        BSSoundHandle* pSoundHandle1;
        BSSoundHandle* pSoundHandle2;
        bool bPlaySound1;
        bool bPlaySound2;
        bool bLowPriority;
        SoundHandlePool* pPool;
    };

    struct ImpactSoundDebugData // src: PDB 1.10.155
    {
    };

    bool PlayImpactDataSounds(ImpactSoundData& arSD, const ImpactSoundDebugData& arDD); // src: PC_PDB_2019 0x140d19f20
};

bool BGSImpactManager::PlayImpactDataSounds(ImpactSoundData& arSD, const ImpactSoundDebugData& arDD)
{
    BSSoundHandle* pSoundHandle1 = arSD.pSoundHandle1;
    SoundHandlePool* pPool = arSD.pPool;
    BSSoundHandle tempSoundHandle;
    BSSoundHandle* pHandle1 = &tempSoundHandle;
    BSSoundHandle* pHandle2 = &tempSoundHandle;
    if (pSoundHandle1 != nullptr)
        pHandle1 = pSoundHandle1;
    if (arSD.pSoundHandle2 != nullptr)
        pHandle2 = arSD.pSoundHandle2;
    bool sound1Played = false;
    bool result;

    if (arSD.pPool == nullptr)
    {
        if (arSD.bPlaySound1)
        {
            BGSSoundDescriptorForm* sound = arSD.rImpactData.pSound1;
            sound1Played = PlayOneShot(pHandle1, sound, arSD.rLocation, arSD.pObjectToFollow, arSD.bLowPriority);
        }
        if (arSD.bPlaySound2)
            result = PlayOneShot(pHandle2, arSD.rImpactData.pSound2, arSD.rLocation, arSD.pObjectToFollow, arSD.bLowPriority);
        else
            return sound1Played;
    }
    else
    {
        if (arSD.bPlaySound1)
        {
            BGSSoundDescriptorForm* sound = arSD.rImpactData.pSound1;
            sound1Played = BGSImpactManager_SoundHandlePool_PlayInstance(arSD.pPool, sound, arSD.rLocation, arSD.pObjectToFollow);
        }
        if (arSD.bPlaySound2)
        {
            BGSSoundDescriptorForm* sound = arSD.rImpactData.pSound2;
            result = BGSImpactManager_SoundHandlePool_PlayInstance(arSD.pPool, sound, arSD.rLocation, arSD.pObjectToFollow);
        }
        else
            return sound1Played;
    }
    if (result || sound1Played)
        return true;
    return false;
}
}   // namespace ns_BGSImpactManager_PlayImpactDataSounds

// @f4 0x140d1af70  game/misc/BGSImpactManager.cpp:1035
namespace ns_BGSImpactManager_ImpactDebugDataManager_Enable {
struct ImpactDebugDataManager {
    char pad[0x18];
    BSSpinLock lock;
    uint64_t field_20;
    bool initialized;
    void Enable(uint32_t arg);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
void BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_SetSize(ImpactDebugDataManager* worker, uint32_t arg);

void ImpactDebugDataManager::Enable(uint32_t auiLogSize)
{
    BSSpinLock* lock = &this->lock;
    BSSpinLock_Lock(lock, 0);
    if (!initialized) {
        uint32_t saved = etMemContextS;
        etMemContextS = 8;
        BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_SetSize(this, auiLogSize);
        initialized = true;
        etMemContextS = saved;
    }
    lock->Unlock();
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_Enable

// @f4 0x140d1b0e0  game/misc/BGSImpactManager.cpp:1061
namespace ns_BGSImpactManager_ImpactDebugDataManager_ChangeDebugLogLevel {
// Under the object's spin lock (+0x18), raises (up to 2) or lowers (down to 0) the level at +0x24. Real names
// unknown.

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();   // BSSpinLock::Lock

// BSSpinLock::Unlock, inlined.  src: modding community
inline void LocalUnlock(BSSpinLock& lock)
{
    uint32_t count = lock.lockCount;
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

struct LeveledObject
{
    void AdjustLevel(bool increase);

    char unk00[0x18];
    BSSpinLock lock;   // 18
    char unk20[0x24 - 0x20];
    int32_t level;     // 24
};

void LeveledObject::AdjustLevel(bool abIncrease)
{
    BSSpinLock_Lock(&lock, 0);
    if (abIncrease) {
        if (level < 2)
            ++level;
    } else {
        if (level > 0)
            --level;
    }
    LocalUnlock(lock);
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_ChangeDebugLogLevel

// @f4 0x140d1b160  game/misc/BGSImpactManager.cpp:1072
namespace ns_BGSImpactManager_ImpactDebugDataManager_GetDebugLogLevel {
// Acquires the lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* aLock, uint32_t aUnused);

// The locked value.  src: reasoned name
struct ImpactDebugDataManager
{
    char pad0[0x18];
    BSSpinLock m_lock;  // +0x18
    unsigned int m_uiField20;  // +0x20
    int m_iField24;            // +0x24
    int GetDebugLogLevel();
};

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Reads the value under the lock.  src: reasoned name
int ImpactDebugDataManager::GetDebugLogLevel()
{
    BSSpinLock_Lock(&m_lock, 0);
    int value = m_iField24;
    Unlock(&m_lock);
    return value;
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_GetDebugLogLevel

// @f4 0x140d1b1c0  game/misc/BGSImpactManager.cpp:991
namespace ns_BGSImpactManager_ImpactDebugDataManager_TrackImpact {
struct TESForm {
    virtual void vf0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf28(); virtual void vf30(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf190(); virtual void vf198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();
};

struct Entry {
    const char* s1;
    const char* s2;
    const char* s3;
    const char* s4;
};

struct Tracker {
    Entry* entries;
    unsigned char unk8[0x8];
    unsigned int cap;
    unsigned char unk14[4];
    BSSpinLock lock;
    unsigned int idx;
    int maxLevel;
    unsigned char enabled;
    unsigned char dirty;

    void Add(TESForm* a, TESForm* b, TESForm* c, TESForm* d, int level);
};

extern const char* pNotSetStringC;
extern const char* BSFixedString_QString(void* p);

void Tracker::Add(TESForm* apInitiatingForm, TESForm* apImpactedMat, TESForm* apImpactDataSet, TESForm* apImpactData, int aeItemLogLevel) {
    lock.Lock();
    if (enabled && maxLevel >= aeItemLogLevel) {
        const char* s1 = apInitiatingForm ? apInitiatingForm->GetFormEditorID() : pNotSetStringC;
        const char* s2 = apImpactedMat ? BSFixedString_QString((char*)apImpactedMat + 0x60) : pNotSetStringC;
        const char* s3 = apImpactDataSet ? apImpactDataSet->GetFormEditorID() : pNotSetStringC;
        const char* s4 = apImpactData ? apImpactData->GetFormEditorID() : pNotSetStringC;
        const char* def = pNotSetStringC;
        if (!s1) s1 = def;
        if (!s2) s2 = def;
        if (!s3) s3 = def;
        if (!s4) s4 = def;
        entries[idx].s1 = s1;
        entries[idx].s2 = s2;
        entries[idx].s3 = s3;
        entries[idx].s4 = s4;
        ++idx;
        if (idx >= cap) {
            idx = 0;
        }
        dirty = 1;
    }
    lock.Unlock();
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_TrackImpact

// @f4 0x140d1b360  game/misc/BGSImpactManager.cpp:1020
namespace ns_BGSImpactManager_ImpactDebugDataManager_Harvest {
namespace BGSImpactManager {

// One tracked impact: a material pair and the impact data names they produced.  src: PDB 1.10.155
struct BGSImpactManagerDebugDatum {
    const char* pMaterial1;
    const char* pMaterial2;
    const char* pImpactDataSet;
    const char* pImpactData;
};

// Receives the tracked data one datum at a time.  src: PDB 1.10.155
class IBGSImpactHarvester {
public:
    virtual void operator()(const BGSImpactManagerDebugDatum* apDatum) = 0;
};

}

// The engine's dynamic array over an allocator holding the block.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    uint32_t size;
};

// Hands every element of the array to the harvester:
// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::ForEach<BGSImpactManager::IBGSImpactHarvester>
// src: PC_PDB_2019 0x140d1c360
void BSTArray_ForEach_BGSImpactManagerDebugDatum(BSTArray<BGSImpactManager::BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>& arArray,
                   BGSImpactManager::IBGSImpactHarvester& arHarvester);

namespace BGSImpactManager {

class ImpactDebugDataManager {
public:
    // src: PC_PDB_2019 0x140d1b360
    void Harvest(BGSImpactManager::IBGSImpactHarvester& arHarvester);

    BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator> DebugData;  // 0x00
    BSSpinLock DebugDataLock;                                               // 0x18
    uint32_t uiTrackerIndex;                                                // 0x20
    int32_t eCurrentLogLevel;                                               // 0x24
    bool bDebugEnabled;                                                     // 0x28
    bool bDataChanged;                                                      // 0x29
};

// src: PC_PDB_2019 0x140d1b360
void BGSImpactManager::ImpactDebugDataManager::Harvest(BGSImpactManager::IBGSImpactHarvester& arHarvester)
{
    DebugDataLock.Lock();

    if (bDebugEnabled && bDataChanged) {
        // Drop what the tracker slot held and let the harvester rebuild it.
        BGSImpactManagerDebugDatum emptyDatum = { 0, 0, 0, 0 };
        DebugData[uiTrackerIndex] = emptyDatum;
        BSTArray_ForEach_BGSImpactManagerDebugDatum(DebugData, arHarvester);
        bDataChanged = false;
    }

    DebugDataLock.Unlock();
}

}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_Harvest

// @f4 0x140d1b400  game/misc/BGSImpactManager.cpp:644
namespace ns_BGSImpactManager_CollisionSoundPlayedRecently {
// addr: 0x140d1b400
// src: PC_PDB_2019 0x140d1b400
// src: reasoned list search through a lazily allocated sentinel list
extern unsigned int iCollisionSoundTimeDelta_uValue_str;

struct CollisionSoundHistoryItem
{
    unsigned int hA;
    unsigned int hB;
    unsigned long long uiTime;

    bool operator==(const CollisionSoundHistoryItem& o) const
    {
        return (hA == o.hA && hB == o.hB) || (hA == o.hB && hB == o.hA);
    }
};

struct ListNode
{
    ListNode* pNext;
    ListNode* pPrev;
    CollisionSoundHistoryItem item;
};

struct ListIter
{
    ListNode* p;
    ListIter() : p(0) {}
    ListIter(ListNode* n) : p(n) {}
    ~ListIter() {}
    bool operator!=(const ListIter& o) const { return p != o.p; }
    bool operator==(const ListIter& o) const { return p == o.p; }
    ListIter& operator++() { p = p->pNext; return *this; }
    CollisionSoundHistoryItem& operator*() const { return p->item; }
};

struct ItemList
{
    ListNode* pHead;
};

struct BGSImpactManager
{
    char pad[0x20];
    ItemList list;
    bool BGSImpactManager_CollisionSoundPlayedRecently(const CollisionSoundHistoryItem& arSearchItem, unsigned long long auiCurrentTime);
};

bool BGSImpactManager::BGSImpactManager_CollisionSoundPlayedRecently(const CollisionSoundHistoryItem& arSearchItem, unsigned long long auiCurrentTime)
{
    ListIter it(list.pHead ? ListIter(list.pHead->pNext).p : 0);
    ListIter res(list.pHead);
    ListIter end(list.pHead);
    for (; it != end && res == end; ++it)
    {
        if (*it == arSearchItem)
            res = it;
    }
    if (res != ListIter(list.pHead))
    {
        if (auiCurrentTime - (*res).uiTime <= iCollisionSoundTimeDelta_uValue_str)
            return true;
    }
    return false;
}
}   // namespace ns_BGSImpactManager_CollisionSoundPlayedRecently

// @f4 0x140d1b9b0  game/misc/BGSImpactManager.cpp:60
namespace ns_GetDefaultWaterMaterialID {
extern unsigned char DefaultWaterName[];
extern uint32_t uicrc_BGSImpactManager;

void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, void*, uint32_t, int);
void* BSFixedString_QString(void*);

uint32_t GetDefaultWaterMaterialID()
{
    if (uicrc_BGSImpactManager == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uicrc_BGSImpactManager, BSFixedString_QString(DefaultWaterName), BSCRC32::FORCE_CASE_LOWER, 0);
    }
    return uicrc_BGSImpactManager;
}
}   // namespace ns_GetDefaultWaterMaterialID

// @f4 0x140d1ba00  game/misc/BGSImpactManager.cpp:71
extern float real_3f000000;

extern "C" bool ActorState_DoGetMoveModeBits(const void* actorState, uint32_t bits);
extern "C" bool IMovementState_GetCurrentWalkRunPercent(const void* movementState, float& walkPercent, float& runPercent);

struct ActorStateMovement {
    uint8_t pad00[0xc];
    uint32_t uiFlags;
};

struct ActorMovement {
    uint8_t pad00[0x128];
    void* vtable;
};

struct MovementStateVtable {
    uint8_t pad00[0xf8];
    bool (*IsRunning)(const void* movementState);
};

// src: PC_PDB_2019 0x140d1ba00
unsigned int DetermineMovementMode(const ActorMovement& arActor)
{
    unsigned int result = 0;
    if (ActorState_DoGetMoveModeBits((const uint8_t*)&arActor + 0x128, 0x400))
        return result + 4;
    if ((((const ActorStateMovement*)((const uint8_t*)&arActor + 0x128))->uiFlags & 0x3800) == 0x800)
        return 3;
    MovementStateVtable* vtable = *(MovementStateVtable**)&arActor.vtable;
    if (vtable->IsRunning((const uint8_t*)&arActor + 0x128))
        return 2;
    float frunPercent;
    float fwalkPercent;
    if (IMovementState_GetCurrentWalkRunPercent((const uint8_t*)&arActor + 0x128, fwalkPercent, frunPercent))
        result = frunPercent >= real_3f000000;
    return result;
}

// @f4 0x140d1bae0  game/misc/BGSImpactManager.cpp:103
namespace ns_GetFootstepLocationDetails {
struct CellState;
struct WorldSpaceState;
struct DataHandlerState;
struct LandState;
struct LandTextureState;
struct TESWaterForm;
struct BGSMaterialType;

struct NiPoint3 {
    float x;
    float y;
    float z;
};

struct LOADED_REF_DATA {
    uint8_t unk00[0x10];
    TESWaterForm* pCurrentWaterType;
};

struct TESWaterForm {
    uint8_t unk00[0xa0];
    BGSMaterialType* pMaterialType;
};

struct BGSMaterialType {
    uint8_t unk00[0x68];
    uint32_t uiMaterialID;
};

struct Actor {
    uint8_t unk00[0xb8];
    CellState* pParentCell;
    uint8_t unkC0[0x30];
    LOADED_REF_DATA* pLoadedData;
};

struct TES {
    uint8_t unk00[0x58];
    CellState* pInteriorCell;
};

struct bhkCharacterController {
    uint8_t unk00[0x41c];
    uint32_t eSupportMaterial;
};

struct COORD_DATA {
    uint8_t unk00[0x18];
    uint8_t unk18;
    uint8_t unk19[0x23];
    uint16_t unk3c;
    uint64_t unk40;
    uint64_t unk48;
};

struct FixedStringState {
    uint64_t unk00;
};

extern TES* tes_2;
extern DataHandlerState* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint32_t uicrc_BGSImpactManager;
extern FixedStringState DefaultWaterName;

WorldSpaceState* TES_GetWorldSpace(TES* source);
CellState* TESDataHandler_GetCellFromWorldCoord(DataHandlerState* handler, float x, float y, WorldSpaceState* world, bool useCached);
float Actor_IsPointDeepUnderWater(Actor* actor, NiPoint3* location, CellState* cell, void* handle);
const char* BSFixedString_QString(FixedStringState* string);
uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t& crc, const char* __restrict text, uint32_t mode, uint32_t initial);
bhkCharacterController* Actor_GetCharController(Actor* actor);
LandState* TESObjectCELL_GetLand(CellState* cell);
bool TESObjectLAND_GetCoordData(LandState* land, COORD_DATA* data, NiPoint3* location, uint32_t flags);
LandTextureState* TESObjectLAND_GetMainTexture_uchar(LandState* land, uint8_t surface, uint16_t texture);
uint32_t TESLandTexture_GetHavokMaterialType(LandTextureState* texture);
bool TESObjectCELL_GetLandHeight(CellState* cell, NiPoint3* location, float& height);

static inline uint32_t GetWaterMaterial(Actor* actor)
{
    LOADED_REF_DATA* chainA = actor->pLoadedData;
    if (chainA)
    {
        TESWaterForm* chainB = chainA->pCurrentWaterType;
        if (chainB)
        {
            BGSMaterialType* chainC = chainB->pMaterialType;
            if (chainC)
                return chainC->uiMaterialID;
        }
    }
    if (uicrc_BGSImpactManager == 0)
    {
        const char* name = BSFixedString_QString(&DefaultWaterName);
        BSCRC32_GenerateCRC_char_ForceCaseMode(uicrc_BGSImpactManager, name, BSCRC32::FORCE_CASE_LOWER, 0u);
    }
    return uicrc_BGSImpactManager;
}

void GetFootstepLocationDetails(Actor* arActor, uint32_t* material, NiPoint3* arLocation)
{
    TES* source = tes_2;
    CellState* cell = source->pInteriorCell;
    bool haveCell = cell != 0;

    if (!haveCell)
    {
        DataHandlerState* handler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        WorldSpaceState* world = TES_GetWorldSpace(source);
        cell = TESDataHandler_GetCellFromWorldCoord(handler, arLocation->x, arLocation->y, world, haveCell);
    }

    *material = 0;
    if (!cell)
        return;

    float depth = Actor_IsPointDeepUnderWater(arActor, arLocation, arActor->pParentCell, 0);
    uint32_t value;
    if (depth > 0.0f)
    {
        value = GetWaterMaterial(arActor);
    }
    else
    {
        bhkCharacterController* controller = Actor_GetCharController(arActor);
        if (!controller)
            goto afterMaterial;
        value = controller->eSupportMaterial;
    }
    *material = value;

afterMaterial:
    if (*material != 0)
        return;
    if (haveCell)
        return;

    LandState* land = TESObjectCELL_GetLand(cell);
    if (!land)
        return;

    COORD_DATA cdata;
    TESObjectLAND_GetCoordData(land, &cdata, arLocation, 1u);
    LandTextureState* texture = TESObjectLAND_GetMainTexture_uchar(land, cdata.unk18, cdata.unk3c);
    if (texture)
        *material = TESLandTexture_GetHavokMaterialType(texture);

    float height = 0.0f;
    if (TESObjectCELL_GetLandHeight(cell, arLocation, height))
        arLocation->z = height;
}
}   // namespace ns_GetFootstepLocationDetails

// @f4 0x140d1bc80  game/misc/BGSImpactManager.cpp:156
namespace ns_PlayCollisionSound {
// `anonymous namespace'::PlayCollisionSound
// src: PC_PDB_2019 0x140d1bc80
struct Owner;
void* ScatterTableFindValue(Owner* apOwner, unsigned __int64 auiKey); // BGSImpactDataSet::GetImpactData (bound name)

class BGSImpactData
{
public:
    char pad[0x80];
    BGSSoundDescriptorForm* pSound1; // +0x80
};

class BGSImpactDataSet
{
public:
    BGSImpactData* GetImpactData(const void* apMaterial) const
    {
        return (BGSImpactData*)ScatterTableFindValue((Owner*)this, (unsigned __int64)apMaterial);
    }
};

class BGSMaterialType
{
public:
    char pad[0x58];
    BGSImpactDataSet* pHavokImpactDataSet; // +0x58
};

struct BGSCollisionSoundEvent
{
    void* pRef;
    NiPoint3 kPos;     // +0x08
    float fVelocity;   // +0x14
};

class BGSImpactManager
{
public:
    struct SoundHandlePool;
    struct ImpactSoundData
    {
        BGSImpactData* pImpactData;
        const NiPoint3* pLocation;
        void* pObject;
        void* pSound1;
        void* pSound2;
        bool bPlaySound1;
        bool bPlaySound2;
        bool bFlag;
        SoundHandlePool* pPool;
    };
    struct ImpactSoundDebugData
    {
        void* pData;
    };
    bool PlayImpactDataSounds(ImpactSoundData& arData, const ImpactSoundDebugData& arDebug);
};

extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager; // BGSImpactManager::pinstanceS
extern BGSImpactManager::SoundHandlePool CollisionPool; // CollisionPool
extern float fCollisionSoundHeavyThreshold_uValue_str; // 200.0f

namespace {
bool PlayCollisionSound(const BGSMaterialType& arMType1, BGSMaterialType& arMType2, const BGSCollisionSoundEvent& arEvt)
{
    BGSImpactDataSet* pSet = arMType1.pHavokImpactDataSet;
    if (pSet)
    {
        BGSImpactData* pData = pSet->GetImpactData(&arMType2);
        if (pData)
        {
            bool bLoud = pData->pSound1 && !(fCollisionSoundHeavyThreshold_uValue_str > arEvt.fVelocity);
            BGSImpactManager::ImpactSoundData soundData;
            soundData.pImpactData = pData;
            soundData.pLocation = &arEvt.kPos;
            soundData.pObject = 0;
            soundData.pSound1 = 0;
            soundData.pSound2 = 0;
            soundData.bPlaySound1 = !bLoud;
            soundData.bPlaySound2 = bLoud;
            soundData.bFlag = true;
            soundData.pPool = &CollisionPool;
            BGSImpactManager::ImpactSoundDebugData debugData;
            return BSTSingletonSDMBase_pinstanceS_BGSImpactManager->PlayImpactDataSounds(soundData, debugData);
        }
    }
    return false;
}
}

bool (*keep)(const BGSMaterialType&, BGSMaterialType&, const BGSCollisionSoundEvent&) = &PlayCollisionSound;
}   // namespace ns_PlayCollisionSound

// @f4 0x140d1bdc0  game/misc/BGSImpactManager.cpp:219
extern void* pPlayer_2;

float TESObjectREFR_GetDistanceSqFromPoint(void* source, void* target);

bool FootstepParticleDistanceTest(void* object, float distance)
{
    return TESObjectREFR_GetDistanceSqFromPoint(pPlayer_2, object) <= distance * distance;
}

// @f4 0x140d1be10  game/misc/BGSImpactManager.cpp:249
namespace ns_BGSImpactManager_lambda_63bfefe3_operator_call {
extern "C" void AddUnique_BGSFootstepSet_BSScrapArrayAllocator(void* self, void* out);

struct BGSImpactManager_lambda_63bfefe3_operator_call_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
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
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
};

extern "C" bool BGSImpactManager_lambda_63bfefe3_operator_call(void** self, void* param_rdx, BGSImpactManager_lambda_63bfefe3_operator_call_Struct* arBipedObj)
{
    BGSImpactManager_lambda_63bfefe3_operator_call_Struct* ptr = reinterpret_cast<BGSImpactManager_lambda_63bfefe3_operator_call_Struct*>(arBipedObj->unk18);
    if (ptr != nullptr) {
        BGSImpactManager_lambda_63bfefe3_operator_call_Struct* inner = reinterpret_cast<BGSImpactManager_lambda_63bfefe3_operator_call_Struct*>(ptr->unk208);
        if (inner != nullptr) {
            void* arg = inner;
            AddUnique_BGSFootstepSet_BSScrapArrayAllocator(*self, &arg);
        }
    }
    return true;
}
}   // namespace ns_BGSImpactManager_lambda_63bfefe3_operator_call

// @f4 0x140d1be60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSImpactManager_lambda_3622c9b0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSImpactManager_lambda_3622c9b0_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSImpactManager_lambda_3622c9b0_operator_call

// @f4 0x140d1bee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSImpactManager_lambda_48435483_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSImpactManager_lambda_48435483_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSImpactManager_lambda_48435483_operator_call

// @f4 0x140d1bf70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactManager_lambda_013217ad_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSImpactManager_lambda_013217ad_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSImpactManager_lambda_013217ad_operator_call

// @f4 0x140d1bfc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactManager_lambda_013217ad_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSImpactManager_lambda_013217ad_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSImpactManager_lambda_013217ad_helper_func_cdecl

// @f4 0x140d1c040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactManager_lambda_cc19bfc3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSImpactManager_lambda_cc19bfc3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSImpactManager_lambda_cc19bfc3_operator_call

// @f4 0x140d1c060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSImpactManager_lambda_cc19bfc3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSImpactManager_lambda_cc19bfc3_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSImpactManager_lambda_cc19bfc3_helper_func_cdecl

// @f4 0x140d1c0d0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSFootstepSet_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_BGSFootstepSet_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_BGSFootstepSet_BSScrapArrayAllocator

// @f4 0x140d1c1b0  bscore/bstarrayalg.h:197
// src: reasoned name; searches indirect pointer storage from a supplied index.
unsigned int FindIndirectPointerEntry(void* array, void* const* value, unsigned int start)
{
    char* state = static_cast<char*>(array);
    unsigned int result = 0xffffffffu;
    for (unsigned int index = start;
         index < *reinterpret_cast<unsigned int*>(state + 0x18) && result == 0xffffffffu; ++index) {
        if ((*reinterpret_cast<void***>(state + 8))[index] == *value)
            result = index;
    }
    return result;
}

// @f4 0x140d1c200  bscore/bstarrayalg.h:220
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_BGSFootstepSet_BSScrapArrayAllocator_BGSFootstepSet(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}

// @f4 0x140d1c360  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSImpactManagerDebugDatum {
struct Element
{
    uint8_t unknown000[0x20];
};

class IBGSImpactHarvester
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_BGSImpactManagerDebugDatum(IBGSImpactHarvester* visitor) const;

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_BGSImpactManagerDebugDatum(IBGSImpactHarvester* functor) const
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->unknown008(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BGSImpactManagerDebugDatum

// @f4 0x140d1c3d0  shared/misc/BipedAnim.h:189
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// What an armor addon points to at 0x208.
class Unknown_Item;

// An armor addon form; the collected pointer sits at 0x208.  src: PC_PDB_2019 (TESObjectARMA)
class TESObjectARMA {
public:
    virtual ~TESObjectARMA();

    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t pFormRace;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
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
    uint64_t unk178;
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
    uint64_t unk1e8;
    uint64_t AdditionalRaces_pBuffer;
    uint64_t unk1f8;
    uint64_t unk200;
    Unknown_Item* pFootstepSet;
};


// An equipped object of a biped.  src: PC_PDB_2019 (BIPOBJECT)
class TESModel;
class BGSTextureSet;
class WeaponAnimationGraphManagerHolder;
struct BIPOBJECT {
    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiAVObject* spPartClone;
    void* HandleList;
    WeaponAnimationGraphManagerHolder* spObjectGraphManager;
    ModelReferenceEffect* spHitEffect;
    bool bSkinned;
};

// A BSScrapArray of item pointers.
struct Unknown_Array {
    uint32_t GetItemIndex(Unknown_Item* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < base.size && index == (uint32_t)-1; ++i) {
            if (static_cast<Unknown_Item**>(allocator.data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The lambda's capture: the array, by reference.
struct Unknown_Lambda {
    Unknown_Array* items;
};

// The objects a biped wears.  src: PC_PDB_2019 (BipedAnim)
class NiNode;
class BipedAnim {
public:
    // BipedAnim::ForEachBipedObject<lambda>  src: PC_PDB_2019 0x140d1c3d0
    void ForEachBipedObject(const Unknown_Lambda& visitor) const;

    uint32_t refCount;
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    uint32_t hActorRef;
};

// Collects, once each, what the armor addons of the worn objects point to.
void BipedAnim::ForEachBipedObject(const Unknown_Lambda& visitor) const
{
    for (uint32_t i = 0; i < 44; ++i) {
        const BIPOBJECT& bipObject = object[i];
        if (bipObject.pArmorAddon) {
            Unknown_Item* item = bipObject.pArmorAddon->pFootstepSet;
            if (item) {
                Unknown_Array* items = visitor.items;
                if (items->GetItemIndex(item) == (uint32_t)-1) {
                    Unknown_Functor functor;
                    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                    functor.allocator = &items->allocator;
                    uint32_t index = items->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), items->allocator.capacity, sizeof(Unknown_Item*));
                    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                    if (index != (uint32_t)-1) {
                        Unknown_Item** slot = static_cast<Unknown_Item**>(items->allocator.data) + index;
                        if (slot) {
                            *slot = item;
                        }
                    }
                }
            }
        }
    }
}

// @f4 0x140d1c4c0  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_FindImpactEffectFunctor {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// BSFixedString::QString (the shared header does not declare it)
const char* BSFixedString_QString(const BSFixedString* apString);

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

namespace
{
    // Finds the form whose editor ID is the name (case ignored).
    // src: PC_PDB_2019 (anonymous FindImpactEffectFunctor)
    struct FindImpactEffectFunctor
    {
        BSContainer::ForEachResult operator()(TESForm* apForm)
        {
            if (apForm)
            {
                const char* pName = BSFixedString_QString(&sName);
                if (!_stricmp(pName, apForm->GetFormEditorID()))
                {
                    pFound = apForm;
                    return BSContainer::kStop;
                }
            }
            return BSContainer::kContinue;
        }

        BSFixedString sName;   // 0x00
        TESForm* pFound;       // 0x08
    };
}

class TESObjectList;

// src: PC_PDB_2019 (TESDataHandler: its forms by type from 0x68, 159 arrays)
class TESDataHandler
{
public:
    // Calls the functor on every form of a type until it asks to stop.
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    char cData00[0x60];
    TESObjectList* pObjectList;           // 0x60
    BSTArray<TESForm*> pFormArrayA[159];  // 0x68
};

// src: PC_PDB_2019 0x140d1c4c0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& rForms = pFormArrayA[aeType];
    for (BSTArray<TESForm*>::iterator it = rForms.begin(), itEnd = rForms.end(); it != itEnd; ++it)
    {
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}

template void TESDataHandler::ForEachFormOfType<FindImpactEffectFunctor>(ENUM_FORM_ID aeType, FindImpactEffectFunctor& arFunc);
}   // namespace ns_TESDataHandler_ForEachFormOfType_FindImpactEffectFunctor

// @f4 0x140d1c570  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSFootstepSet_ctor {
// Stand-in for the object initialised here (its fields are anonymous in the
// game's type information).
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_BGSFootstepSet_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_BGSFootstepSet_ctor

// @f4 0x140d1c5a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSFootstepSet_BSScrapArrayAllocator_ctor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSTArray_BGSFootstepSet_BSScrapArrayAllocator_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSTArray_BGSFootstepSet_BSScrapArrayAllocator_ctor

// @f4 0x140d1c5d0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BGSImpactManager {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor18ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x18);
    return fields;
}
}   // namespace ns_BSTArray_ctor_BGSImpactManager

// @f4 0x140d1c6e0  game/misc/BGSImpactManager.cpp:689
namespace ns_FindImpactEffectFunctor_ctor {
void BSFixedString_ctor_char(void*);

void* FindImpactEffectFunctor_ctor(void* apArg1)
{
    BSFixedString_ctor_char(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace ns_FindImpactEffectFunctor_ctor

// @f4 0x140d1c720
namespace ns_BSScrapArray_BGSFootstepSet_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BGSFootstepSet_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BGSFootstepSet_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BGSFootstepSet_dtor

// @f4 0x140d1c750  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSFootstepSet_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSFootstepSet_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSFootstepSet_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSFootstepSet_BSScrapArrayAllocator_dtor

// @f4 0x140d1c780  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSImpactManager {
struct BGSImpactManager_SoundHandlePool_HandleEntry;  // BGSImpactManager::SoundHandlePool::HandleEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>
struct BGSImpactManager_SoundHandlePool_HandleEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSImpactManager();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSImpactManager_SoundHandlePool_HandleEntryArray::BSTArray_dtor_BGSImpactManager()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSImpactManager

// @f4 0x140d1c830
namespace ns_BGSImpactManager_SoundHandlePool_dtor {
struct SoundHandlePool : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(SoundHandlePool* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSImpactManager_SoundHandlePool_dtor(SoundHandlePool* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BGSImpactManager_SoundHandlePool_dtor

// @f4 0x140d1c9e0  game/misc/BGSImpactManager.cpp:692
namespace ns_FindImpactEffectFunctor_operator_call {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* _Str1, const char* _Str2);


namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace
{
// src: PC_PDB_2019 (finds the form whose editor ID is the wanted name)
class FindImpactEffectFunctor
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm);

    BSFixedString strEditorID;   // 00
    TESForm* pFoundForm;         // 08
};

// src: PC_PDB_2019 0x140d1c9e0
BSContainer::ForEachResult FindImpactEffectFunctor::operator()(TESForm* apForm)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const char* pWantedID = strEditorID.QString();
    if (_stricmp(pWantedID, apForm->GetFormEditorID()) == 0)
    {
        pFoundForm = apForm;
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}
}   // namespace ns_FindImpactEffectFunctor_operator_call

// @f4 0x140d1ca50  bscore/BSTArray.inl:584
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BGSFootstepSet_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}

// @f4 0x140d1cab0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BGSImpactManager {
// The same machine code as BSTArray<CombatTargetArc,BSTArrayHeapAllocator>::Add(CombatTargetArc&&) (0x14109c230); the declarations below are named after that copy's types.


// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BGSImpactManager(CombatTargetArc&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t CombatTargetArcArray::BSTArray_Add_BGSImpactManager(CombatTargetArc&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatTargetArc));
    new (&static_cast<CombatTargetArc*>(data)[index]) CombatTargetArc(amValue);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSImpactManager

// @f4 0x140d1cb50  bscore/bstlist.inl:311
namespace ns_BSTList_AddBack_BGSImpactManager {
// src: PC_PDB_2019 0x140d1cb50
// Appends a copy of a collision-sound history item to the impact manager's circular list, creating the list's
// sentinel node first when needed. False when an allocation fails.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (BSTListNode<T>)
template <class T>
class BSTListNode
{
public:
    BSTListNode* pNext;   // 00
    BSTListNode* pPrev;   // 08
    T Item;               // 10
};

// src: PC_PDB_2019 (BSTListHeapAllocator<T>)
template <class T>
class BSTListHeapAllocator
{
public:
    BSTListNode<T>* AllocateNode()
    {
        return (BSTListNode<T>*)MemoryManager::GetSingleton().Allocate(sizeof(BSTListNode<T>), 0, false);
    }
};

// src: PC_PDB_2019 (BSTList<T, Allocator>)
template <class T, template <class> class Allocator>
class BSTList : public Allocator<T>
{
public:
    bool AddBack(const T& aValue);

private:
    bool CreateList()
    {
        pList = this->AllocateNode();
        if (pList)
        {
            pList->pNext = pList;
            pList->pPrev = pList;
        }
        return pList != 0;
    }

    BSTListNode<T>* CreateNode(const T& aValue)
    {
        BSTListNode<T>* pNode = this->AllocateNode();
        if (pNode)
            new (&pNode->Item) T(aValue);
        return pNode;
    }

    BSTListNode<T>* pList;   // 00
};

template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddBack(const T& aValue)
{
    bool bAdded = false;
    if (pList || CreateList())
    {
        BSTListNode<T>* pNode = CreateNode(aValue);
        if (pNode)
        {
            pNode->pNext = pList;
            pNode->pPrev = pList->pPrev;
            pList->pPrev->pNext = pNode;
            pList->pPrev = pNode;
            bAdded = true;
        }
    }
    return bAdded;
}

namespace BGSImpactManager
{
    // src: PC_PDB_2019 (BGSImpactManager::CollisionSoundHistoryItem)
    struct CollisionSoundHistoryItem
    {
        unsigned int MType1;                   // 00
        unsigned int MType2;                   // 04
        unsigned __int64 uiLastCollisionTime;  // 08
    };
}

template bool BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator>::AddBack(
    const BGSImpactManager::CollisionSoundHistoryItem& aValue);
}   // namespace ns_BSTList_AddBack_BGSImpactManager

// @f4 0x140d1cc40  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSFootstepSet_BSScrapArrayAllocator_AddUninitialized {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BGSFootstepSet_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BGSFootstepSet_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BGSFootstepSet_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140d1cc80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSImpactManager {
struct BGSImpactManager_SoundHandlePool_HandleEntry;  // BGSImpactManager::SoundHandlePool::HandleEntry

// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>
struct BGSImpactManager_SoundHandlePool_HandleEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSImpactManager_SoundHandlePool_HandleEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSImpactManager::SoundHandlePool::HandleEntry) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSImpactManager

// @f4 0x140d1ccc0  bscore/bstlist.inl:1306
namespace ns_BSTListHeapAllocator_BGSImpactManager_CollisionSoundHistoryItem_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_BGSImpactManager_CollisionSoundHistoryItem_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 32, 0, false);
}
}   // namespace ns_BSTListHeapAllocator_BGSImpactManager_CollisionSoundHistoryItem_Allocate

// @f4 0x140d1cd20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSFootstepSet_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSFootstepSet_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSFootstepSet_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSFootstepSet_BSScrapArrayAllocator_Clear

// @f4 0x140d1cd50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_Clear {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSImpactManagerDebugDatumArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_Clear

// @f4 0x140d1cd80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSImpactManager {
struct BGSImpactManager_SoundHandlePool_HandleEntry;  // BGSImpactManager::SoundHandlePool::HandleEntry

// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>
struct BGSImpactManager_SoundHandlePool_HandleEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSImpactManager_SoundHandlePool_HandleEntryArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSImpactManager

// @f4 0x140d1cdb0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BGSImpactManagerDebugDatum {
struct Entry
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems_BGSImpactManagerDebugDatum(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry != 0)
        {
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
            entry->unk18 = 0;
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSImpactManagerDebugDatum

// @f4 0x140d1cdf0  bscore/bstlist.inl:1474
struct BSTListNode_BGSImpactManager_CollisionSoundHistoryItem_ConstructT_Target
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void BSTListNode_BGSImpactManager_CollisionSoundHistoryItem_ConstructT(BSTListNode_BGSImpactManager_CollisionSoundHistoryItem_ConstructT_Target* self, void* val_rdx)
{
    BSTListNode_BGSImpactManager_CollisionSoundHistoryItem_ConstructT_Target* target = (BSTListNode_BGSImpactManager_CollisionSoundHistoryItem_ConstructT_Target*)((uintptr_t)self + 0x10);
    if (target != nullptr)
    {
        void* rdx_val0 = *(void**)val_rdx;
        target->unk00 = (uint64_t)rdx_val0;
        void* rdx_val8 = *(void**)((uint8_t*)val_rdx + 0x8);
        target->unk08 = (uint64_t)rdx_val8;
    }
}

// @f4 0x140d1ce10  bscore/bstlist.inl:1057
namespace ns_BSTList_CreateList_BGSImpactManager {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct List {
    void** head;
};

extern "C" bool BSTList_CreateList_BGSImpactManager(List* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* p = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    self->head = (void**)p;
    if (p != nullptr) {
        *(void**)p = p;
        void* q = self->head;
        *(void**)((uint8_t*)q + 8) = q;
    }
    return self->head != nullptr;
}
}   // namespace ns_BSTList_CreateList_BGSImpactManager

// @f4 0x140d1ce70  bscore/bstlist.inl:1095
namespace ns_BSTList_CreateNode_BGSImpactManager {
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct CollisionSoundHistoryItem
{
    uint64_t uiData0;
    uint64_t uiData1;
};

struct HistoryNode
{
    HistoryNode* pNext;
    HistoryNode* pPrev;
    CollisionSoundHistoryItem kItem;
};

struct HistoryList
{
    HistoryNode* BSTList_CreateNode_BGSImpactManager(const CollisionSoundHistoryItem& aP0);
};

HistoryNode* HistoryList::BSTList_CreateNode_BGSImpactManager(const CollisionSoundHistoryItem& aP0)
{
    HistoryNode* pNode = (HistoryNode*)MemoryManager::GetSingleton().Allocate(sizeof(HistoryNode), 0, false);
    if (pNode)
        new (&pNode->kItem) CollisionSoundHistoryItem(aP0);
    return pNode;
}
}   // namespace ns_BSTList_CreateNode_BGSImpactManager

// @f4 0x140d1ced0  bscore/bstlist.inl:1314
namespace ns_BSTListHeapAllocator_Deallocate_BGSImpactManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate_BGSImpactManager(void*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}
}   // namespace ns_BSTListHeapAllocator_Deallocate_BGSImpactManager

// @f4 0x140d1cf40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BGSImpactManager {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSImpactManager()
{
}
}   // namespace ns_BSTArray_DestructItems_BGSImpactManager

// @f4 0x140d1cf50  bscore/bstlist.inl:504
void* BSTList_End_BGSImpactManager(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}

// @f4 0x140d1cf60  shared/tesforms/gameplay/BGSImpactData.h:156
float BGSImpactData_GetDecalDepth(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa8);
}

// @f4 0x140d1cf70  shared/tesforms/gameplay/BGSImpactData.h:152
float BGSImpactData_GetDecalMaxHeight(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}

// @f4 0x140d1cf80  shared/tesforms/gameplay/BGSImpactData.h:148
float BGSImpactData_GetDecalMinHeight(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa0);
}

// @f4 0x140d1cf90  shared/tesforms/gameplay/BGSImpactData.h:197
// Returns the float at offset 0x50 of the object, its twenty-first float slot.
float BGSImpactData_GetEffectDuration(float* fields)
{
    return fields[20];
}

// @f4 0x140d1cfa0  shared/tesforms/gameplay/BGSImpactData.h:202
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
};
int BGSImpactData_GetImpactOrientation(const UnknownRecord* record)
{
    return record->unk54;
}

// @f4 0x140d1cfb0  shared/tesforms/gameplay/BGSImpactData.h:225
namespace ns_BGSImpactData_GetSound1 {
class BGSSoundDescriptorForm;
struct BGSImpactData {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pDecalTextureSet;
    uint64_t pDecalTextureSet2;
    BGSSoundDescriptorForm* pSound1;
    BGSSoundDescriptorForm* GetSound1();
};

BGSSoundDescriptorForm* BGSImpactData::GetSound1() {
    return pSound1;
}
}   // namespace ns_BGSImpactData_GetSound1

// @f4 0x140d1cfc0  shared/tesforms/gameplay/BGSImpactData.h:230
namespace ns_BGSImpactData_GetSound2 {
class BGSSoundDescriptorForm;
struct BGSImpactData {
    uint8_t pad0[0x80];
    BGSSoundDescriptorForm* pSound2;
    BGSSoundDescriptorForm* GetSound2();
};

BGSSoundDescriptorForm* BGSImpactData::GetSound2()
{
    return pSound2;
}
}   // namespace ns_BGSImpactData_GetSound2

// @f4 0x140d1cfd0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSImpactManager {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BGSImpactManager(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BGSImpactManager(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_InitialReserve_BGSImpactManager

// @f4 0x140d1d010  game/misc/BGSImpactManager.cpp:197
namespace ns_PlayOneShot {
struct Object
{
    char pad00[0x20];
    char member[1];             // 0x20
};


struct BSAudioManager
{
    char unknown[1];
};

struct BSSoundHandle
{
    char unknown[1];
};

bool ImpactSoundDistanceTest(Object* object, Subject* subject);
BSAudioManager* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(BSAudioManager* manager, Subject* subject);
void BSAudioManager_GetSoundHandle(BSAudioManager* manager, BSSoundHandle* context, void* member, float value, int flags, void* extra);
void BSSoundHandle_SetObjectToFollow(BSSoundHandle* context, void* other);
void BSSoundHandle_SetPosition(BSSoundHandle* context, Subject* subject);
void BSSoundHandle_SetPriority(BSSoundHandle* context, uint8_t value);
bool BSSoundHandle_Play(BSSoundHandle* context);

bool PlayOneShot(BSSoundHandle* arSoundHandle, Object* apSoundForm, Subject* arLocation, void* apObjectToFollow, bool abLowPriorty)
{
    if (apSoundForm && ImpactSoundDistanceTest(apSoundForm, arLocation))
    {
        float value = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), arLocation);
        BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), arSoundHandle, apSoundForm->member, value, 0x10, 0);
        if (apObjectToFollow)
            BSSoundHandle_SetObjectToFollow(arSoundHandle, apObjectToFollow);
        else
            BSSoundHandle_SetPosition(arSoundHandle, arLocation);
        if (abLowPriorty)
            BSSoundHandle_SetPriority(arSoundHandle, 0xff);
        return BSSoundHandle_Play(arSoundHandle);
    }
    return false;
}
}   // namespace ns_PlayOneShot

// @f4 0x140d1d160  bscore/bstlist.inl:892
namespace ns_BSTList_RemoveAt {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Node
{
    Node* next;       // 0x00
    Node* prev;       // 0x08

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

struct Iterator
{
    Node* node;
};

struct List
{
    Iterator* BSTList_RemoveAt(Iterator* result, Iterator* position);
};

Iterator* List::BSTList_RemoveAt(Iterator* result, Iterator* aWhere)
{
    Node* node = aWhere->node;
    Node* next = node->next;
    node->prev->next = next;
    node->next->prev = node->prev;
    node->prev = 0;
    node->next = 0;
    delete node;
    result->node = next;
    return result;
}
}   // namespace ns_BSTList_RemoveAt

// @f4 0x140d1d1e0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_SetSize {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_BGSImpactManagerDebugDatum(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSImpactManagerDebugDatumArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 32  /* sizeof(BGSImpactManagerDebugDatum) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 32  /* sizeof(BGSImpactManagerDebugDatum) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_BGSImpactManagerDebugDatum(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_BGSImpactManagerDebugDatum(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_SetSize

// @f4 0x142a9e480  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSImpactManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSImpactManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSImpactManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSImpactManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSImpactManager

// @f4 0x142a9e4b0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSImpactManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9e4c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSImpactManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSImpactManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSImpactManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSImpactManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSImpactManager

// @f4 0x142a9e4d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSImpactManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSImpactManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSImpactManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSImpactManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSImpactManager

// @f4 0x142a9e4e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSImpactManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSImpactManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSImpactManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSImpactManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSImpactManager

// @f4 0x142a9e4f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSImpactManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSImpactManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSImpactManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSImpactManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSImpactManager

// @f4 0x142a9e500  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSImpactManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSImpactManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSImpactManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSImpactManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSImpactManager

// @f4 0x142a9e510  game/misc/BGSImpactManager.cpp:55
namespace ns_init_CollisionPool {
extern unsigned char CollisionPool[];
void BGSImpactManager_SoundHandlePool_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_CollisionPool();

void init_CollisionPool()
{
    BGSImpactManager_SoundHandlePool_ctor(CollisionPool, 6);
    atexit_atonexit(atexit_CollisionPool);
}
}   // namespace ns_init_CollisionPool

// @f4 0x142a9e540  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSImpactManager {
extern float DEG_1_BGSImpactManager;
extern float real_41700000;
extern float DEG_15_BGSImpactManager;

void init_DEG_15_BGSImpactManager()
{
	DEG_15_BGSImpactManager = real_41700000 * DEG_1_BGSImpactManager;
}
}   // namespace ns_init_DEG_15_BGSImpactManager

// @f4 0x142a9e560  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSImpactManager {
extern float DEG_TO_RAD_BGSImpactManager;
extern float DEG_1_BGSImpactManager;

void init_DEG_1_BGSImpactManager()
{
    DEG_1_BGSImpactManager = DEG_TO_RAD_BGSImpactManager;
}
}   // namespace ns_init_DEG_1_BGSImpactManager

// @f4 0x142a9e580  game/misc/BGSImpactManager.cpp:58
class BSFixedString;

extern BSFixedString DefaultWaterName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_DefaultWaterName();
extern int atexit_atonexit(void (*cleanup)());

void init_DefaultWaterName()
{
    BSFixedString_ctor_char(&DefaultWaterName, "Water");
    atexit_atonexit(atexit_DefaultWaterName);
}

// @f4 0x142a9e5b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSImpactManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSImpactManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSImpactManager, 0);
}

// @f4 0x142a9e5c0  game/misc/BGSImpactManager.cpp:54
namespace ns_init_NPCFootPool {
extern unsigned char NPCFootPool[];
void BGSImpactManager_SoundHandlePool_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_NPCFootPool();

void init_NPCFootPool()
{
    BGSImpactManager_SoundHandlePool_ctor(NPCFootPool, 8);
    atexit_atonexit(atexit_NPCFootPool);
}
}   // namespace ns_init_NPCFootPool

// @f4 0x142a9e5f0  game/misc/BGSImpactManager.cpp:51
namespace ns_init_bFootstepSoundsEnabled {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFootstepSoundsEnabled;   // INISetting "bFootstepSoundsEnabled:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFootstepSoundsEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFootstepSoundsEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bFootstepSoundsEnabled:Audio" (the key of the setting at bFootstepSoundsEnabled)
void InitINISetting_bFootstepSoundsEnabled_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFootstepSoundsEnabled);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bFootstepSoundsEnabled);
}
}   // namespace ns_init_bFootstepSoundsEnabled

// @f4 0x142a9e650  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSImpactManager {
extern float fHk2BSScaleSC_BGSImpactManager;
extern float fBS2HkScaleSC_BGSImpactManager;

float init_bhkConvert_fBS2HkScaleSC_BGSImpactManager()
{
    fBS2HkScaleSC_BGSImpactManager = 1.0f / fHk2BSScaleSC_BGSImpactManager;
    return 1.0f / fHk2BSScaleSC_BGSImpactManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSImpactManager

// @f4 0x142a9e6e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSImpactManager {
extern float DEG_15_BGSImpactManager;
extern float fMaxAngleToConsiderForwardC_BGSImpactManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSImpactManager()
{
    fMaxAngleToConsiderForwardC_BGSImpactManager = DEG_15_BGSImpactManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSImpactManager

// @f4 0x142a9e700  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSImpactManager {
extern float DEG_1_BGSImpactManager;
extern float fSmallAngleS_BGSImpactManager;

void init_Movement_Constants_fSmallAngleS_BGSImpactManager()
{
    fSmallAngleS_BGSImpactManager = DEG_1_BGSImpactManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSImpactManager

// @f4 0x142a9e720  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSImpactManager {
extern float DEG_1_BGSImpactManager;
extern float fSmallAngleSpeedS_BGSImpactManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSImpactManager()
{
    fSmallAngleSpeedS_BGSImpactManager = DEG_1_BGSImpactManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSImpactManager

// @f4 0x142a9e7a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSImpactManager {
extern float fBS2HkScaleSC_BGSImpactManager;
extern float vBS2HkScaleSC_BGSImpactManager;
extern float vBS2HkScaleSC_m128_f32_1_BGSImpactManager;
extern float vBS2HkScaleSC_m128_f32_2_BGSImpactManager;

void init_bhkConvert_vBS2HkScaleSC_BGSImpactManager()
{
	vBS2HkScaleSC_BGSImpactManager = fBS2HkScaleSC_BGSImpactManager;
	vBS2HkScaleSC_m128_f32_1_BGSImpactManager = fBS2HkScaleSC_BGSImpactManager;
	vBS2HkScaleSC_m128_f32_2_BGSImpactManager = fBS2HkScaleSC_BGSImpactManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSImpactManager

// @f4 0x142a9e7d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSImpactManager {
extern float fHk2BSScaleSC_BGSImpactManager;
extern float vHk2BSScaleSC_BGSImpactManager;
extern float vHk2BSScaleSC_m128_f32_1_BGSImpactManager;
extern float vHk2BSScaleSC_m128_f32_2_BGSImpactManager;

void init_bhkConvert_vHk2BSScaleSC_BGSImpactManager()
{
	vHk2BSScaleSC_BGSImpactManager = fHk2BSScaleSC_BGSImpactManager;
	vHk2BSScaleSC_m128_f32_1_BGSImpactManager = fHk2BSScaleSC_BGSImpactManager;
	vHk2BSScaleSC_m128_f32_2_BGSImpactManager = fHk2BSScaleSC_BGSImpactManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSImpactManager

// @f4 0x142bd8e40
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd8ea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSImpactManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSImpactManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSImpactManager

// @f4 0x142bd8eb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSImpactManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSImpactManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSImpactManager

// @f4 0x142bd8ec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSImpactManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSImpactManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSImpactManager

// @f4 0x142bd8ed0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSImpactManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSImpactManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSImpactManager

// @f4 0x142bd8ee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSImpactManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSImpactManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSImpactManager

// @f4 0x142bd8ef0
namespace ns_atexit_CollisionPool {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray CollisionPool;
void BSTArray_DestructItems_BGSImpactManager(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_CollisionPool()
{
    if (CollisionPool.heap.data) {
        BSTArray_DestructItems_BGSImpactManager(&CollisionPool, 0, CollisionPool.base.size);
        CollisionPool.heap.Deallocate();
        CollisionPool.base.size = 0;
    }
    BSTArrayBase_dtor(&CollisionPool.base);
    BSTArrayHeapAllocator_dtor(&CollisionPool.heap);
}
}   // namespace ns_atexit_CollisionPool

// @f4 0x142bd8f50
namespace ns_atexit_DefaultWaterName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultWaterName;
void BSFixedString_dtor(void *object);

void atexit_DefaultWaterName() { BSFixedString_dtor(&DefaultWaterName); }
}   // namespace ns_atexit_DefaultWaterName

// @f4 0x142bd8f60
namespace ns_atexit_NPCFootPool {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NPCFootPool;
void BSTArray_DestructItems_BGSImpactManager(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_NPCFootPool()
{
    if (NPCFootPool.heap.data) {
        BSTArray_DestructItems_BGSImpactManager(&NPCFootPool, 0, NPCFootPool.base.size);
        NPCFootPool.heap.Deallocate();
        NPCFootPool.base.size = 0;
    }
    BSTArrayBase_dtor(&NPCFootPool.base);
    BSTArrayHeapAllocator_dtor(&NPCFootPool.heap);
}
}   // namespace ns_atexit_NPCFootPool

// @f4 0x142bd8fc0
namespace ns_atexit_bFootstepSoundsEnabled {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "bFootstepSoundsEnabled:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bFootstepSoundsEnabled;

void SettingDestructor_bFootstepSoundsEnabled_Audio()
{
    bFootstepSoundsEnabled = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&bFootstepSoundsEnabled);

    Setting_dtor(&bFootstepSoundsEnabled);
}
}   // namespace ns_atexit_bFootstepSoundsEnabled
