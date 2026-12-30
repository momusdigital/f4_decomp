// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "AITimer.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <type_traits>
#include "BSFaceGenAnimationData.h"
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include <float.h>
#include "BSSimpleList.h"
#include <cstdint>
#include "BaseFormComponent.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/Collector.h"
#include "shared/ContainerObject.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/PointerList.h"
#include "shared/ReadWriteLock.h"
#include "shared/RefCounted.h"
#include "shared/SavedContext.h"
#include "shared/SubgraphIdentifier.h"
#include "fields/AIProcess.h"
#include "AIProcess.h"
#include "types/CommandedActorData.h"
#include "enums/BGSBodyPartDefs.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "enums/SIT_SLEEP_STATE.h"
#include "types/BSAnimationGraphManager.h"

// @f4 0x140e6e770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_MiddleHigh_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AIProcess_MiddleHigh_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_3917b636_operator_call

// @f4 0x140e6e7c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_MiddleHigh_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_MiddleHigh_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AIProcess_MiddleHigh_lambda_4b841932_operator_call

// @f4 0x140e6e810  game/ai/AIProcess_MiddleHigh.cpp:663
namespace ns_EquippedItem_SaveGame {
// src: PC_PDB_2019 0x140e6e810 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, slots, layouts, the save helpers' layering)

class BGSLoadFormBuffer;
class EquippedItem;
class TESForm;

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PDB 1.10.155 (base)
class BGSEquipSlot : public TESForm
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x10)
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (SaveGame; the size, 0x4)
class BGSEquipIndex
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, SaveGame, LoadGame and GetObjectType in slots 0 to 4; the
// size, 0x10)
class EquippedItemData
{
public:
    virtual ~EquippedItemData();
    virtual void DeleteThis();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const EquippedItem& arItem) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, const EquippedItem& arItem) = 0;
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (member, the conversion to the pointer, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x28)
class EquippedItem
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// Saves the item, its equip slot and index, then the type of its extra data (0 when there is none) and, when it has
// some, the data itself. The metadata argument is unused by these writes and the game's code shows no value for it:
// written 0.
void EquippedItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    Item.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pEquipSlot, 0);
    EquipIndex.SaveGame(apSaveGameBuffer);
    unsigned int uidataType = spData ? spData->GetObjectType() : 0;
    apSaveGameBuffer->SaveData(&uidataType, sizeof(uidataType), 0);
    if (uidataType)
        spData->SaveGame(apSaveGameBuffer, *this);
}
}   // namespace ns_EquippedItem_SaveGame

// @f4 0x140e6ea10  game/ai/AIProcess_MiddleHigh.cpp:694
namespace ns_EquippedWeaponData_ctor_AIProcess_MiddleHigh {
// src: PC_PDB_2019 0x140e6ea10 (EquippedWeaponData::EquippedWeaponData, Game/AI/AIProcess_MiddleHigh.cpp)

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject live object count

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase::BSTArrayBase

class TESAmmo;
class AimModel;
class MuzzleFlash;
class NiAVObject;
class QueuedFile;
class BSCloneReserver;
class BGSSoundKeywordMapping;

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSSoundHandle)
struct BSSoundHandle
{
    BSSoundHandle() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), uiState(0) {}

    uint32_t uiSoundID;     // 00
    bool bAssumeSuccess;    // 04
    uint8_t uiState;        // 05
};

// src: PC_PDB_2019 (the BSTArray member's layout: allocator then base)
struct LocalFireLocationArray
{
    LocalFireLocationArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0
};

// src: PC_PDB_2019
class __declspec(novtable) EquippedItemData : public NiRefObject
{
public:
};

// src: PC_PDB_2019
class EquippedWeaponData : public EquippedItemData
{
public:
    EquippedWeaponData();
    virtual ~EquippedWeaponData();

    TESAmmo* pAmmo;                                   // 10
    uint32_t uiAmmoCount;                             // 18
    AimModel* pAimModel;                              // 20
    MuzzleFlash* pMuzzleFlash;                        // 28
    NiAVObject* pFireNode;                            // 30
    ATTACK_STATE_ENUM eAttackState;                   // 38
    LocalFireLocationArray FireLocationArray;     // 40
    NiPointer<QueuedFile> spWeaponPreload;            // 58
    NiPointer<QueuedFile> spProjectilePreload;        // 60
    NiPointer<BSCloneReserver> spReserveProjectileClones;   // 68
    BSSoundHandle hIdleSound;                         // 70
    BSSoundHandle hAttackSound;                       // 78
    BSSoundHandle hReverbSound;                       // 80
    BSSoundHandle hPrevAttack;                        // 88
    BSSoundHandle hPrevReverb;                        // 90
    const BGSSoundKeywordMapping* pAttackSoundData;   // 98
    bool bReverbSoundIsTail;                          // a0
};

EquippedWeaponData::EquippedWeaponData() :
    pAmmo(0),
    uiAmmoCount(0),
    pAimModel(0),
    pMuzzleFlash(0),
    pFireNode(0),
    eAttackState(ATTACK_STATE_NONE),
    pAttackSoundData(0),
    bReverbSoundIsTail(false)
{
}
}   // namespace ns_EquippedWeaponData_ctor_AIProcess_MiddleHigh

// @f4 0x140e6ec90  game/ai/AIProcess_MiddleHigh.cpp:722
namespace ns_EquippedWeaponData_dtor {
struct EquippedWeaponData;
struct BSCloneReserver;
struct QueuedFile;
struct IOTask;

class AimModel;
class MuzzleFlash;
struct EquippedWeaponData
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    AimModel* pAimModel; // +0x20
    MuzzleFlash* pMuzzleFlash; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0x17];
    IOTask* spWeaponPreload; // +0x58
    QueuedFile* spProjectilePreload; // +0x60
    BSCloneReserver* spReserveProjectileClones; // +0x68
};

struct BSCloneReserver
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct QueuedFile
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};

struct IOTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char EquippedWeaponData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* AimModel_dtor(void*);
void* DeferredDeleter_Add_QueuedFile(void*);
void* DeferredDeleter_Add_BSCloneReserver(void*);
void* EquippedWeaponData_StopLoopingFireSounds(EquippedWeaponData*);
void* BSTArray_dtor_AnimationStanceFireLocationData_NiPoint3(void*);
void* MuzzleFlash_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* EquippedWeaponData_dtor(EquippedWeaponData* apArg1)
{
    void* value = apArg1->pAimModel;
    apArg1->m0 = EquippedWeaponData_vftable;
    if (value != 0)
    {
        AimModel_dtor(value);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    void* value9 = apArg1->pMuzzleFlash;
    if (apArg1->pMuzzleFlash != 0)
    {
        void* value5 = apArg1->pMuzzleFlash;
        MuzzleFlash_dtor(apArg1->pMuzzleFlash);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
        value9 = value5;
    }
    if (apArg1->spWeaponPreload != 0)
    {
        DeferredDeleter_Add_QueuedFile(&apArg1->spWeaponPreload);
    }
    if (apArg1->spProjectilePreload != 0)
    {
        DeferredDeleter_Add_QueuedFile(&apArg1->spProjectilePreload);
    }
    if (apArg1->spReserveProjectileClones != 0)
    {
        DeferredDeleter_Add_BSCloneReserver(&apArg1->spReserveProjectileClones);
    }
    EquippedWeaponData_StopLoopingFireSounds(apArg1);
    if (apArg1->spReserveProjectileClones != 0)
    {
        BSCloneReserver* value14 = apArg1->spReserveProjectileClones;
        long count0 = _InterlockedDecrement((long*)&apArg1->spReserveProjectileClones->m_uiRefCount);
        if (count0 == 0)
        {
            value14->DeleteThis();
        }
    }
    if (apArg1->spProjectilePreload != 0)
    {
        QueuedFile* value16 = apArg1->spProjectilePreload;
        if (_InterlockedDecrement((long*)&apArg1->spProjectilePreload->iRefCount) == 0)
        {
            value16->vf0(1);
        }
    }
    if (apArg1->spWeaponPreload != 0)
    {
        IOTask* value18 = apArg1->spWeaponPreload;
        if (_InterlockedDecrement((long*)&apArg1->spWeaponPreload->iRefCount) == 0)
        {
            value18->vf0(1);
        }
    }
    BSTArray_dtor_AnimationStanceFireLocationData_NiPoint3(&apArg1->m40);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return NiRefObject_vftable;
}
}   // namespace ns_EquippedWeaponData_dtor

// @f4 0x140e6edf0  game/ai/AIProcess_MiddleHigh.cpp:742
namespace ns_EquippedWeaponData_GetFireLocationData {
template <class T>
struct BSTPoint2 {
    T x, y;
};

template <class T>
class AnimationStanceFireLocationData {
public:
    T FireLocation;
    BSTPoint2<char> GridExtents;
    BSTPoint2<float> GridStart;
    BSTPoint2<float> GridSize;
    T* pFireLocationGridArray;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) const { return ((T*)this->data)[i]; }
    uint32_t GetSize() const { return size; }
    template <class K>
    uint32_t Find(const K& key) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (key == (*this)[i].first)
                uiIndex = i;
        }
        return uiIndex;
    }
};

class EquippedItemData {
public:
    virtual ~EquippedItemData();
    void* pad08;
};

class TESAmmo;
class AimModel;
class MuzzleFlash;
class NiAVObject;
class EquippedWeaponData : public EquippedItemData {
public:
    const AnimationStanceFireLocationData<NiPoint3>* GetFireLocationData(unsigned int auiStanceKey) const;

    TESAmmo* pAmmo;
    unsigned int uiAmmoCount;
    AimModel* pAimModel;
    MuzzleFlash* pMuzzleFlash;
    NiAVObject* pFireNode;
    int eAttackState;
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> > > FireLocationArray;
};

// src: PC_PDB_2019 0x140e6edf0
const AnimationStanceFireLocationData<NiPoint3>* EquippedWeaponData::GetFireLocationData(unsigned int auiStanceKey) const
{
    const unsigned int uiIndex = FireLocationArray.Find(auiStanceKey);
    return uiIndex < FireLocationArray.GetSize() ? &FireLocationArray[uiIndex].second : 0;
}
}   // namespace ns_EquippedWeaponData_GetFireLocationData

// @f4 0x140e6f100  game/ai/AIProcess_MiddleHigh.cpp:776
namespace ns_EquippedWeaponData_ClearFireLocationData {
struct EquippedWeaponData;
struct Object2;
struct Object3;

struct EquippedWeaponData
{
    uint8_t pad0[0x40];
    Object3* FireLocationArray_pBuffer; // +0x40
    void ClearFireLocationData();
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void AnimationStanceFireLocationData_NiPoint3_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object2*);

void EquippedWeaponData::ClearFireLocationData()
{
    void* value7 = FireLocationArray_pBuffer;
    Object2* value8 = (Object2*)&FireLocationArray_pBuffer;
    if (FireLocationArray_pBuffer != 0)
    {
        Object2* sub = (Object2*)&FireLocationArray_pBuffer;
        void* value6 = FireLocationArray_pBuffer;
        if (sub->m10 != 0)
        {
            void* value2 = &FireLocationArray_pBuffer->m8;
            int value3 = sub->m10;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                AnimationStanceFireLocationData_NiPoint3_dtor(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value7 = value6;
        value8 = sub;
    }
}
}   // namespace ns_EquippedWeaponData_ClearFireLocationData

// @f4 0x140e6f2c0  game/ai/AIProcess_MiddleHigh.cpp:807
namespace ns_EquippedWeaponData_SetupFireSounds {
class ScrapHeap;                       // src: PDB 1.10.155
class BGSKeyword;                      // src: PDB 1.10.155
class Actor;                           // src: PDB 1.10.155
class TESObjectWEAP;                   // src: PDB 1.10.155
struct BGSSoundKeywordMapping;         // src: PDB 1.10.155

extern "C" const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155
extern "C" unsigned __int64 TESObjectREFR_pPlayerRefr;       // TESObjectREFR::pPlayerRefr  // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;   // +0x00
    void* pBuffer;           // +0x08
    uint32_t uiAllocSize;    // +0x10
};

// BSScrapArray<BGSKeyword const*>  // src: PDB 1.10.155
struct BSScrapArray_BGSKeyword {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

// Allocation functor for BSScrapArrayAllocator-backed arrays  // src: PDB 1.10.155
struct BSScrapAllocatorFunctor {
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    BSScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator)
        : vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), pAllocator(apAllocator) {}
};

// BGSObjectInstanceT<TESObjectWEAP>  // src: PDB 1.10.155
class TBO_InstanceData;
struct BGSObjectInstance {
    TESObjectWEAP* pObject;    // +0x00
    TBO_InstanceData* pInstanceData;       // +0x08
};

// EquippedWeaponData: the sound data slot used here  // src: PDB 1.10.155
struct EquippedWeaponData {
    char pad0[0x98];
    const BGSSoundKeywordMapping* pAttackSoundData;  // +0x98
};

extern "C" void TESObjectWEAP_CollectSoundKeywords(TESObjectWEAP* pWeapon, BSScrapArray_BGSKeyword* pKeywords, void* pInstanceData);  // TESObjectWEAP::CollectSoundKeywords
extern "C" void BGSAudio_KeywordListToSoundData(BSScrapArray_BGSKeyword* pKeywords, const BGSSoundKeywordMapping** appMapping);     // BGSAudio::KeywordListToSoundData
extern "C" BGSKeyword* BGSAudio_QPlayerSoundKeyword();                                                                         // BGSAudio::QPlayerSoundKeyword
extern "C" void BSTArrayBase_ctor(__int64 aBase);                                                                   // BSTArrayBase::BSTArrayBase
extern "C" void BSTArrayBase_dtor(__int64 aBase);                                                                   // BSTArrayBase::~BSTArrayBase
extern "C" void BSScrapArrayAllocator_Deallocate(__int64 aAllocator);                                                              // BSScrapArrayAllocator::Deallocate

// Builds the attack sound data from the weapon's sound keywords.  // src: PDB 1.10.155
extern "C" void EquippedWeaponData_SetupFireSounds(
    EquippedWeaponData* thisPtr,
    const Actor* arFiringActor,
    const BGSObjectInstance* arWeapon)
{
    BSScrapArray_BGSKeyword keywordA;

    keywordA.allocator.pScrapHeap = nullptr;
    keywordA.allocator.pBuffer = nullptr;
    keywordA.allocator.uiAllocSize = 0;
    BSTArrayBase_ctor((__int64)&keywordA.base);

    TESObjectWEAP_CollectSoundKeywords(arWeapon->pObject, &keywordA, arWeapon->pInstanceData);

    if ((unsigned __int64)arFiringActor == TESObjectREFR_pPlayerRefr) {
        BGSKeyword* pKeyword = BGSAudio_QPlayerSoundKeyword();
        if (pKeyword != nullptr) {
            BSScrapAllocatorFunctor functor(&keywordA.allocator);
            uint32_t capacity = keywordA.allocator.uiAllocSize;
            uint32_t index = keywordA.base.AddUninitialized(
                *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
                capacity, 8u);
            if (index != 0xFFFFFFFF) {
                BGSKeyword** pSlot =
                    (BGSKeyword**)keywordA.allocator.pBuffer + index;
                if (pSlot != nullptr) {
                    *pSlot = pKeyword;
                }
            }
        }
    }

    const BGSSoundKeywordMapping* pMapping = nullptr;
    BGSAudio_KeywordListToSoundData(&keywordA, &pMapping);
    thisPtr->pAttackSoundData = pMapping;

    if (keywordA.allocator.pBuffer != nullptr) {
        BSScrapArrayAllocator_Deallocate((__int64)&keywordA.allocator);
        keywordA.base.size = 0;
    }
    BSTArrayBase_dtor((__int64)&keywordA.base);
}
}   // namespace ns_EquippedWeaponData_SetupFireSounds

// @f4 0x140e6f3c0  game/ai/AIProcess_MiddleHigh.cpp:887
namespace ns_EquippedWeaponData_PlayFireSounds {
class BGSSoundDescriptorForm;
class BGSSoundKeywordMapping;
class BSCloneReserver;
class MuzzleFlash;
class NiCollisionObject;
class NiExtraData;
class NiNode;
class NiTimeController;
class QueuedFile;
class TESAmmo;
class TESObjectWEAP;
class AimModel;
template <class T> class BGSObjectInstanceT;

// src: reasoned scene graph layout
class NiObjectNET : public NiRefObject {
    BSFixedString name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

class NiTransform {
public:
    float rotation[3][3];
    NiPoint3 translate;
    float scale;
};

class NiAVObject : public NiObjectNET {
    NiNode* parent;
    uint32_t parentIndex;
    NiCollisionObject* collisionObject;
    NiTransform local;
    NiTransform world;

public:
    const NiPoint3& GetWorldTranslate() const { return world.translate; }
};

// src: TESObjectREFR::Get3D symbols and virtual dispatch
class TESObjectREFR : public TESForm {
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();

public:
    virtual NiAVObject* Get3D() const;
    bool IsPlayerRef() const;
};

class Actor : public TESObjectREFR {};

// src: RTTI and the singleton comparison
class PlayerCharacter : public Actor {
public:
    static const PlayerCharacter* GetSingleton();
};

// src: reasoned name for a reference-counted scene or form pointer
template <class T>
class NiPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

extern "C" NiPointer<PlayerCharacter> TESObjectREFR_pPlayerRefr;

inline const PlayerCharacter* PlayerCharacter::GetSingleton()
{
    return TESObjectREFR_pPlayerRefr.get();
}

inline bool TESObjectREFR::IsPlayerRef() const
{
    const TESObjectREFR* player = PlayerCharacter::GetSingleton();
    const TESObjectREFR* reference = this;
    // Q14: Compare the stored representations of the two reference pointers.
    return memcmp(&reference, &player, sizeof(reference)) == 0;
}

class VATS {
public:
    float GetUpdateMult(const TESObjectREFR* reference) const;
};

class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3& position) const;
};

// src: BSSoundHandle symbols and handle initialization
class BSSoundHandle {
public:
    bool IsPlaying() const;
    bool FadeOutAndRelease(uint16_t milliseconds);
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    void Reset()
    {
        soundID = UINT32_MAX;
        assumeSuccess = false;
        state = 0;
    }
};

extern "C" BSAudioManager* BSAudioManager_QInstance();
extern "C" bool BGSSoundDescriptorForm_GetIsLoop(const BGSSoundDescriptorForm* descriptor);
extern "C" uint8_t BSSoundHandle_IsValid(const BSSoundHandle* handle);

extern "C" VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern "C" const float BSTimer_fGlobalTimeMultiplierTarget;

namespace TESAudio {
bool GetAttackDescriptor(const BGSSoundKeywordMapping& mapping, float updateMult,
                         const BGSSoundDescriptorForm*& descriptor, bool& altSound);
}

// src: RTTI and the derived class layout
class EquippedItemData {
public:
    virtual ~EquippedItemData();

private:
    const TESForm* equippedForm;
};

// src: PC_PDB_2019 class layout
class EquippedWeaponData : public EquippedItemData {
public:
    void PlayFireSounds(const Actor& arFiringActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);

protected:
    void RefreshAttackHandle(const BGSSoundDescriptorForm& descriptor, float distance, NiAVObject* node,
                             const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    void RefreshReverbHandle(float distance, NiAVObject* node, const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    void PlayAttackHandle();
    void PlayReverbHandle();

private:
    TESAmmo* pAmmo;
    unsigned int uiAmmoCount;
    AimModel* pAimModel;
    MuzzleFlash* pMuzzleFlash;
    NiAVObject* pFireNode;
    int eAttackState;
    struct FireLocations : BSTArrayHeapAllocator, BSTArrayBase {} FireLocationArray;
    QueuedFile* spWeaponPreload;
    QueuedFile* spProjectilePreload;
    BSCloneReserver* spReserveProjectileClones;
    BSSoundHandle hIdleSound;
    BSSoundHandle hAttackSound;
    BSSoundHandle hReverbSound;
    BSSoundHandle hPrevAttack;
    BSSoundHandle hPrevReverb;
    const BGSSoundKeywordMapping* pAttackSoundData;
    bool bReverbSoundIsTail;
};

// src: PC_PDB_2019 0x140e6f3c0
void EquippedWeaponData::PlayFireSounds(const Actor& arFiringActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    if (!pAttackSoundData) {
        return;
    }

    const float updateScale = BSTimer_fGlobalTimeMultiplierTarget;
    bool baltSound = false;
    const BGSSoundDescriptorForm* pattackDesc = nullptr;
    if (!TESAudio::GetAttackDescriptor(*pAttackSoundData, BSTSingletonSDMBase_pinstanceS_VATS->GetUpdateMult(&arFiringActor) * updateScale,
                                      pattackDesc, baltSound)) {
        return;
    }

    NiAVObject* fireNode = pFireNode;
    if (!fireNode || arFiringActor.IsPlayerRef()) {
        fireNode = arFiringActor.Get3D();
    }

    float listenerDistance;
    if (!arFiringActor.IsPlayerRef() && fireNode) {
        listenerDistance = BSAudioManager_QInstance()->GetListenerDistance(fireNode->GetWorldTranslate());
    } else {
        listenerDistance = 0.0f;
    }

    if (BGSSoundDescriptorForm_GetIsLoop(pattackDesc)) {
        if (!BSSoundHandle_IsValid(&hAttackSound)) {
            RefreshAttackHandle(*pattackDesc, listenerDistance, fireNode, arWeapon);
        }
        if (!baltSound && !BSSoundHandle_IsValid(&hReverbSound)) {
            RefreshReverbHandle(listenerDistance, fireNode, arWeapon);
        }
        if (!hAttackSound.IsPlaying()) {
            PlayAttackHandle();
        }
        if (baltSound) {
            hPrevReverb.FadeOutAndRelease(500);
        } else if (!bReverbSoundIsTail && !hReverbSound.IsPlaying()) {
            PlayReverbHandle();
        }
    } else {
        RefreshAttackHandle(*pattackDesc, listenerDistance, fireNode, arWeapon);
        if (!baltSound) {
            RefreshReverbHandle(listenerDistance, fireNode, arWeapon);
        }
        PlayAttackHandle();
        if (baltSound) {
            hPrevReverb.FadeOutAndRelease(500);
        } else {
            PlayReverbHandle();
        }
        hAttackSound.Reset();
        hReverbSound.Reset();
    }
}
}   // namespace ns_EquippedWeaponData_PlayFireSounds

// @f4 0x140e6f5d0  game/ai/AIProcess_MiddleHigh.cpp:940
namespace ns_EquippedWeaponData_StopLoopingFireSounds {
struct BSSoundHandle {
    uint32_t iSoundID;
    uint8_t bAssumeSuccess;
    uint8_t eState;
};

struct EquippedWeaponData {
    uint8_t unk00[0x78];
    BSSoundHandle slots[5];
    uint8_t bReverbSoundIsTail;
    void StopLoopingFireSounds();
};

extern uint64_t BSSoundHandle_NullHandle;

extern "C" bool BSSoundHandle_IsPlaying(BSSoundHandle* slot);
extern "C" uint32_t BSSoundHandle_GetLoopType(BSSoundHandle* slot);
extern "C" void BSSoundHandle_Stop(BSSoundHandle* slot);
extern "C" void BSSoundHandle_Play(BSSoundHandle* slot);
extern "C" void BSSoundHandle_FadeOutAndRelease(BSSoundHandle* slot, uint32_t count);

void EquippedWeaponData::StopLoopingFireSounds()
{
    if (!BSSoundHandle_IsPlaying(&slots[0]))
        return;
    if (!BSSoundHandle_GetLoopType(&slots[0]))
        return;
    BSSoundHandle_Stop(&slots[0]);

    slots[0].iSoundID = 0xffffffff;
    slots[0].bAssumeSuccess = 0x0; slots[0].eState = 0x0;

    uint64_t global = BSSoundHandle_NullHandle;
    BSSoundHandle* slot = &slots[1];

    if ((uint32_t)global == slot->iSoundID)
        return;

    if (bReverbSoundIsTail)
    {
        if ((uint32_t)global != slots[3].iSoundID)
            BSSoundHandle_FadeOutAndRelease(&slots[3], 500);
        BSSoundHandle_Play(slot);
        slots[3] = *slot;
    }
    else
    {
        BSSoundHandle_Stop(slot);
    }

    slot->bAssumeSuccess = 0x0; slot->eState = 0x0;
    slot->iSoundID = 0xffffffff;
}
}   // namespace ns_EquippedWeaponData_StopLoopingFireSounds

// @f4 0x140e6f680  game/ai/AIProcess_MiddleHigh.cpp:965
namespace ns_EquippedWeaponData_ReleaseSounds {
extern "C" int BSSoundHandle_NullHandle;
extern "C" bool BSSoundHandle_IsPlaying(void* self);
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, int value);
extern "C" void BSSoundHandle_Release(void* self, bool flag);

struct EquippedWeaponData {
    uint8_t unk00[0x70];
    int hIdleSound_iSoundID;
};

extern "C" void EquippedWeaponData_ReleaseSounds(EquippedWeaponData* self, bool abImmediate)
{
    int* field = &self->hIdleSound_iSoundID;
    if (BSSoundHandle_NullHandle != *field) {
        if (BSSoundHandle_IsPlaying(field) && abImmediate == 0) {
            BSSoundHandle_FadeOutAndRelease(field, 0x1f4);
            return;
        }
        BSSoundHandle_Release(field, true);
    }
}
}   // namespace ns_EquippedWeaponData_ReleaseSounds

// @f4 0x140e6f6e0  game/ai/AIProcess_MiddleHigh.cpp:979
namespace ns_EquippedWeaponData_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct BGSSaveFormBuffer {
    void* vtable;
    char* Buffer;         // 08
    uint32_t iBufferSize;  // 10
    uint32_t iBufferPosition;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void EquippedWeaponWrite(BGSSaveFormBuffer* buffer, T value)
{
    uint32_t size = buffer->iBufferPosition + sizeof(T);
    if (size > buffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->Buffer + buffer->iBufferPosition) = value;
    buffer->iBufferPosition = size;
}

void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveFormBuffer* buffer, void* form, int unk);  // writes a form reference
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveFormBuffer* buffer, const void* data, uint32_t size, uint32_t writeSize, int unk);  // writes raw bytes

// src: RTTI (.?AVEquippedWeaponData@@); fields from this function
class TESAmmo;
struct EquippedWeaponData {
    void* vtable;
    void* unk08;
    TESAmmo* pAmmo;        // 10
    uint32_t uiAmmoCount;    // 18
    uint8_t unk1C[0x38 - 0x1c];
    uint32_t eAttackState;    // 38
};

// src: RTTI (slot 2 of EquippedWeaponData's vtable); the function's name is not known. Saves the weapon form, the
// value at +0x18 and the value at +0x38.
void EquippedWeaponData_SaveGame(EquippedWeaponData* data, BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, data->pAmmo, 0);
    EquippedWeaponWrite(apSaveGameBuffer, data->uiAmmoCount);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &data->eAttackState, 4, 4, 0);
}
}   // namespace ns_EquippedWeaponData_SaveGame

// @f4 0x140e6f8b0  game/ai/AIProcess_MiddleHigh.cpp:1003
extern unsigned int EquippedWeaponData_GetClassType_local_static_guard;
extern unsigned int EquippedWeaponData_GetClassType_uitype;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A EquippedWeaponData type object's CRC getter (it does not use the object).
struct LocalEquippedWeaponData {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "EquippedWeaponData", cached in a function-local static)
unsigned int LocalEquippedWeaponData::GetTypeCRC() const
{
    if (!(EquippedWeaponData_GetClassType_local_static_guard & 1))
    {
        EquippedWeaponData_GetClassType_local_static_guard |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "EquippedWeaponData", BSCRC32::FORCE_CASE_NONE, 0);
        EquippedWeaponData_GetClassType_uitype = crc;
    }
    return EquippedWeaponData_GetClassType_uitype;
}

// @f4 0x140e6f900  game/ai/AIProcess_MiddleHigh.cpp:833
namespace ns_EquippedWeaponData_RefreshAttackHandle {
struct EquippedWeaponData;

struct BSSoundHandle
{
	char data[0x4];
};

struct EquippedWeaponData
{
	char pad00[0x78];
	BSSoundHandle hAttackSound;
	unsigned char hAttackSound_bAssumeSuccess;
    void RefreshAttackHandle(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4);
};

void BGSAutoWeaponSoundDef_GetAutoWeaponSoundHandle(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
void BSSoundHandle_SetObjectToFollow(void*, unsigned __int64);

void EquippedWeaponData::RefreshAttackHandle(unsigned __int64 arDesc, unsigned __int64 afDist, unsigned __int64 apSoundNode, unsigned __int64 arWeapon)
{
	BGSAutoWeaponSoundDef_GetAutoWeaponSoundHandle(&hAttackSound, arDesc, afDist, 0x10, arWeapon);
	hAttackSound_bAssumeSuccess = 1;
	BSSoundHandle_SetObjectToFollow(&hAttackSound, apSoundNode);
}
}   // namespace ns_EquippedWeaponData_RefreshAttackHandle

// @f4 0x140e6f960  game/ai/AIProcess_MiddleHigh.cpp:846
namespace ns_EquippedWeaponData_RefreshReverbHandle {
class TESAmmo;
class AimModel;
class MuzzleFlash;
class NiAVObject;
class QueuedFile;
class BSCloneReserver;
struct EquippedWeaponData {
    void* field00;
    void* field08;
    TESAmmo* pAmmo;
    void* field18;
    AimModel* pAimModel;
    MuzzleFlash* pMuzzleFlash;
    NiAVObject* pFireNode;
    void* field38;
    void* FireLocationArray_pBuffer;
    void* field48;
    void* field50;
    QueuedFile* spWeaponPreload;
    QueuedFile* spProjectilePreload;
    BSCloneReserver* spReserveProjectileClones;
    void* hIdleSound;
    void* hAttackSound;
    uint32_t hReverbSound_iSoundID; bool enabled; uint8_t f85; uint16_t f86;
    void* hPrevAttack; void* field90; void* source; bool pending;
    void RefreshReverbHandle(float value, NiAVObject* arg, void* extra);
};
bool TESAudio_GetReverbDescriptor(void*, void**, bool*);
void BGSAutoWeaponSoundDef_GetAutoWeaponSoundHandle(void*, void*, float, int, void*);
void BSSoundHandle_SetObjectToFollow(void*, void*);
void EquippedWeaponData::RefreshReverbHandle(float afDist, NiAVObject* apSoundNode, void* arWeapon)
{
    pending = false;
    void* pdesiredReverbSD = 0;
    if (source && TESAudio_GetReverbDescriptor(source, &pdesiredReverbSD, &pending)) {
        BGSAutoWeaponSoundDef_GetAutoWeaponSoundHandle(&hReverbSound_iSoundID, pdesiredReverbSD, afDist, 16, arWeapon);
        enabled = true;
        BSSoundHandle_SetObjectToFollow(&hReverbSound_iSoundID, apSoundNode);
    }
}
}   // namespace ns_EquippedWeaponData_RefreshReverbHandle

// @f4 0x140e6fa10  game/ai/AIProcess_MiddleHigh.cpp:859
namespace ns_EquippedWeaponData_PlayAttackHandle {
extern "C" uint64_t BSSoundHandle_NullHandle;
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, int value);
extern "C" void BSSoundHandle_Play(void* self);

struct EquippedWeaponData {
    uint8_t unk00[0x78];
    uint64_t hAttackSound;
    uint8_t unk80[0x8];
    uint64_t hPrevAttack;
};

extern "C" void EquippedWeaponData_PlayAttackHandle(EquippedWeaponData* self)
{
    uint64_t value = BSSoundHandle_NullHandle;
    uint64_t* p78 = &self->hAttackSound;
    if (static_cast<uint32_t>(value) == *reinterpret_cast<uint32_t*>(p78)) {
        return;
    }
    uint64_t* p88 = &self->hPrevAttack;
    if (static_cast<uint32_t>(value) != *reinterpret_cast<uint32_t*>(p88)) {
        BSSoundHandle_FadeOutAndRelease(p88, 0x1f4);
    }
    BSSoundHandle_Play(p78);
    *p88 = *p78;
}
}   // namespace ns_EquippedWeaponData_PlayAttackHandle

// @f4 0x140e6fa70  game/ai/AIProcess_MiddleHigh.cpp:873
namespace ns_EquippedWeaponData_PlayReverbHandle {
extern "C" uint64_t BSSoundHandle_NullHandle;
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, int value);
extern "C" void BSSoundHandle_Play(void* self);

struct EquippedWeaponData {
    uint8_t unk00[0x80];
    uint64_t hReverbSound;
    uint8_t unk88[0x8];
    uint64_t hPrevReverb;
};

extern "C" void EquippedWeaponData_PlayReverbHandle(EquippedWeaponData* self)
{
    uint64_t id = BSSoundHandle_NullHandle;
    if (static_cast<uint32_t>(id) == *reinterpret_cast<uint32_t*>(&self->hReverbSound)) {
        return;
    }
    if (static_cast<uint32_t>(id) != *reinterpret_cast<uint32_t*>(&self->hPrevReverb)) {
        BSSoundHandle_FadeOutAndRelease(&self->hPrevReverb, 0x1f4);
    }
    BSSoundHandle_Play(&self->hReverbSound);
    self->hPrevReverb = self->hReverbSound;
}
}   // namespace ns_EquippedWeaponData_PlayReverbHandle

// @f4 0x140e6fb00  game/ai/AIProcess_MiddleHigh.cpp:9011
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalQwordAt8Offset3B0(const uint64_t* const* fields) {
    const uint64_t* values = fields[1];
    if (values && values[118]) {
        return true;
    }
    return false;
}

// @f4 0x140e6fb20  game/ai/AIProcess_MiddleHigh.cpp:1229
namespace ns_AIProcess_GetCurrentPackageSpell {
// The part's value at +0x3d0.  src: reasoned name
class MagicItem;
struct MiddleHighProcessData {
    char unknown000[0x3d0];
    MagicItem* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    MagicItem* AIProcess_GetCurrentPackageSpell() const;
};

// The part's value, or null when there is no part.
MagicItem* AIProcess::AIProcess_GetCurrentPackageSpell() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetCurrentPackageSpell

// @f4 0x140e6fb40  game/ai/AIProcess_MiddleHigh.cpp:1235
namespace ns_AIProcess_SetCurrentPackageSpell {
// The part's setting at +0x3d0.  src: reasoned name
class MagicItem;
struct MiddleHighProcessData {
    char unknown000[0x3d0];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetCurrentPackageSpell(MagicItem* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetCurrentPackageSpell(MagicItem* apSpell)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = apSpell;
}
}   // namespace ns_AIProcess_SetCurrentPackageSpell

// @f4 0x140e6fb60  game/ai/AIProcess_MiddleHigh.cpp:1242
struct AIProcess_ClearFaceAnimationData_Target
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void AIProcess_ClearFaceAnimationData(AIProcess_ClearFaceAnimationData_Target* self)
{
    uint64_t rax_val = self->unk08;

    if (rax_val != 0)
    {
        uint64_t* target = (uint64_t*)rax_val;
        target[0x3c8 / 8] = 0;
    }
}

// @f4 0x140e6fb80  game/ai/AIProcess_MiddleHigh.cpp:1249
namespace ns_AIProcess_GetIdleDoneOnce {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x49e.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x49e];
    bool flag;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    bool AIProcess_GetIdleDoneOnce() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_GetIdleDoneOnce() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetIdleDoneOnce

// @f4 0x140e6fba0  game/ai/AIProcess_MiddleHigh.cpp:1255
namespace ns_AIProcess_SetIdleDoneOnce {
// The part's byte setting at +0x49e.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x49e];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetIdleDoneOnce(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetIdleDoneOnce(bool abflag)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abflag;
}
}   // namespace ns_AIProcess_SetIdleDoneOnce

// @f4 0x140e6fe70  game/ai/AIProcess_MiddleHigh.cpp:1339
namespace ns_AIProcess_SetTargetForPackage {
class TESFileArray;
class TESForm
{
public:
	virtual ~TESForm();

	bool IsDeleted() const { return (formFlags >> 5) & 1; }
	bool IsFlag21() const { return (formFlags >> 21) & 1; }

	TESFileArray* sourceFiles;
	uint32_t formFlags;
	uint32_t formID;
	uint16_t inGameFormFlags;
	uint8_t formType;
};

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	uint32_t QRefCount() const { return refCount & 0x3FF; }
	void DecRefCount()
	{
		if ((_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) & 0x3FF) == 0)
		{
			DeleteThis();
		}
	}
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
	uint8_t pad30[0xd0 - 0x30];
	NiPoint3 location;
	uint8_t padDC[0x100 - 0xdc];
	ExtraDataList* extraList;
};

class Actor;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() { handle.handle = BSUntypedPointerHandle_21_5_hNull; }
	BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
	operator bool() const { return handle.handle != 0; }

	Handle handle;
};

template <class T>
class NiPointer
{
public:
	NiPointer() : object(0) {}
	T* get() const { return object; }

	T* object;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* ptr);
	static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& ptr);
	static BSPointerHandle<T> GetHandle(T* ptr)
	{
		if (ptr && ptr->QRefCount() == 0)
		{
			return BSPointerHandle<T>();
		}
		return CreateHandle(ptr);
	}
};

class ExtraDataList
{
public:
	BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

class PackageTarget;
class TESPackage
{
public:
	uint8_t pad00[0x24];
	uint8_t packageType;
	uint8_t pad25[0x40 - 0x25];
	PackageTarget* packData;
};

class MiddleHighProcessData
{
public:
	uint8_t pad00[0xe8];
	NiPoint3 targetLocation;
};

class MiddleLowProcessData;
class HighProcessData;
class AIProcess
{
public:
	void ClearTarget();
	void SetTarget(Actor* actor, BSPointerHandle<TESObjectREFR> target);
	bool SetTargetForPackage(Actor* actor);

private:
	void GetTargetForPackage(Actor* actor, TESPackage* package, NiPointer<TESObjectREFR>& target);

public:
	MiddleLowProcessData* middleLow;
	MiddleHighProcessData* middleHigh;
	HighProcessData* high;
	void* packageLock;
	TESPackage* package;
};

TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* process);
void TESObjectREFR_SetTargeted(TESObjectREFR* ref, bool update);

// src: PC_PDB_2019 0x140e6fe70
bool AIProcess::SetTargetForPackage(Actor* apActor)
{
	if (middleHigh)
	{
		ClearTarget();
		TESPackage* currentPackage = AIProcess_GetPackageThatIsRunning_2(this);
		if (currentPackage && (currentPackage->packData || currentPackage->packageType == 12 || currentPackage->packageType == 13))
		{
			BSPointerHandle<TESObjectREFR> handle;
			NiPointer<TESObjectREFR> sptarget;
			BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(handle, sptarget);
			GetTargetForPackage(apActor, currentPackage, sptarget);
			TESObjectREFR* ref = sptarget.get();
			SetTarget(apActor, BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(ref));
			bool result;
			if (ref)
			{
				if (ref->IsFlag21())
				{
					ClearTarget();
					result = false;
				}
				else
				{
					if (ref->IsDeleted())
					{
						BSPointerHandle<TESObjectREFR> hpt = ref->extraList->GetContainerReferenceHandle();
						if (hpt)
						{
							SetTarget(apActor, hpt);
						}
					}
					middleHigh->targetLocation = ref->location;
					TESObjectREFR_SetTargeted(ref, true);
					result = true;
				}
				ref->DecRefCount();
			}
			else
			{
				result = false;
			}
			return result;
		}
	}
	else
	{
		TESPackage* currentPackage = package;
		BSPointerHandle<TESObjectREFR> handle;
		NiPointer<TESObjectREFR> sptarget;
		BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(handle, sptarget);
		GetTargetForPackage(apActor, currentPackage, sptarget);
		TESObjectREFR* ref = sptarget.get();
		SetTarget(apActor, BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(ref));
		if (ref)
		{
			ref->DecRefCount();
			return true;
		}
		return false;
	}
	return false;
}
}   // namespace ns_AIProcess_SetTargetForPackage

// @f4 0x140e700a0  game/ai/AIProcess_MiddleHigh.cpp:1384
namespace ns_AIProcess_ProcessRemoveWorn {
class BipedAnim;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer;
class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (TESForm::formType at +0x1a; FormType 0x2d = NPC_)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;  // 1a
};

class TESNPC
{
public:
    void InitParts(TESObjectREFR* apRef, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, bool abForce);
};

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESObjectREFR
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;  // slot 162

    void InitDefaultWorn(bool abForce, bool abFirstPerson);

    char unk008[0xe0 - 0x8];
    TESForm* pObjectReference;  // e0  (data.objectReference)
};

class MiddleHighProcessData
{
public:
    char unk000[0x496];
    unsigned short usUpdateFlags;  // 496
};

class TESPackage : public TESForm
{
public:
    char unk1b[0x24 - 0x1b];
    unsigned char ePackType;  // 24
};

// src: PC_PDB_2019 (struct ActorPackage: lock, package, ..., the package flags copied from the base package)
struct ActorPackage
{
    BSSpinLock PackageLock;      // 00
    TESPackage* pPackage;        // 08
    char unk10[0x24 - 0x10];
    unsigned int uiPackageFlags;  // 24

    bool IsPackageFlagSet(unsigned int auiFlag) const { return (uiPackageFlags >> auiFlag) & 1; }
};

class Actor;

// src: PC_PDB_2019 (class AIProcess)
class MiddleLowProcessData;
class HighProcessData;
class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;                     // 00
    MiddleHighProcessData* pMiddleHigh;   // 08
    HighProcessData* pHigh;                          // 10
    ActorPackage CurrentPackage;          // 18

    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    void ProcessRemoveWorn(Actor* apActor, bool abInterateIndex);
};

class Actor : public TESObjectREFR
{
public:
    char unk0e8[0x300 - 0xe8];
    AIProcess* pCurrentProcess;  // 300
};

enum
{
    FORM_TYPE_NPC = 0x2d,
    PACKAGE_TYPE_SLEEP = 4,
    PACKAGE_FLAG_KEEP_WORN = 21,
};

// src: PC_PDB_2019 0x140e700a0
void AIProcess::ProcessRemoveWorn(Actor* apActor, bool abInterateIndex)
{
    if (!apActor) {
        return;
    }
    TESForm* pBase = apActor->pObjectReference;
    if (!pBase || pBase->formType != FORM_TYPE_NPC) {
        return;
    }
    if (pMiddleHigh) {
        TESPackage* pPackage = CurrentPackage.pPackage;
        ActorPackage* pActorPackage = pPackage ? &CurrentPackage : 0;
        bool bForce = true;
        if (pPackage) {
            if (pPackage->ePackType == PACKAGE_TYPE_SLEEP) {
                bForce = false;
            } else if (pActorPackage && pActorPackage->IsPackageFlagSet(PACKAGE_FLAG_KEEP_WORN)) {
                bForce = false;
            }
        }
        apActor->InitDefaultWorn(bForce, true);
        MiddleHighProcessData* pData = apActor->pCurrentProcess->pMiddleHigh;
        if (pData) {
            pData->usUpdateFlags |= 1;
        }
    } else {
        ((TESNPC*)pBase)->InitParts(apActor, apActor->GetCurrentBiped(), true);
    }
    if (abInterateIndex) {
        AddToProcedureIndexRunning(apActor, 1);
    }
}
}   // namespace ns_AIProcess_ProcessRemoveWorn

// @f4 0x140e701a0  game/ai/AIProcess_MiddleHigh.cpp:1420
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A0(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1184]) {
        return true;
    }
    return false;
}

// @f4 0x140e701c0  game/ai/AIProcess_MiddleHigh.cpp:1427
// Object holding a byte flag at offset 0x4a0.
struct FlagTarget {
    uint8_t pad[0x4a0];
    bool flag;
};

// Wrapper holding an optional target pointer at offset 8.
struct FlagTargetHolder {
    void* vtbl;
    FlagTarget* target;
};

// Sets the flag on the held target when there is one.
void AIProcess_SetPickpocketed(FlagTargetHolder* holder, bool value)
{
    FlagTarget* target = holder->target;
    if (target)
        target->flag = value;
}

// @f4 0x140e70530  game/ai/AIProcess_MiddleHigh.cpp:1536
namespace ns_AIProcess_GetCurrentAmmo {
class AIProcess;
class TESAmmo;

// Which hand an equipped item is in.  src: modding community (CommonLibF4 BGSEquipIndex)
struct BGSEquipIndex {
    uint32_t index;
};

// A reference-counted object (Gamebryo): the count at 0x8, slot 1 deletes it.  src: Gamebryo NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A smart pointer to a reference-counted object.  src: Gamebryo NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// The data of an equipped weapon: its ammunition at 0x10.  src: modding community (CommonLibF4 EquippedWeaponData)
class EquippedWeaponData : public NiRefObject {
public:
    TESAmmo* ammo;
};

bool AIProcess_GetEquippedWeaponData(const AIProcess* process, BGSEquipIndex index, NiPointer<EquippedWeaponData>* data) throw();

// An actor's AI process.  src: modding community (CommonLibF4 AIProcess)
class AIProcess {
public:
    TESAmmo* GetCurrentAmmo(BGSEquipIndex index, void* unused) const;
};

// The ammunition loaded in the weapon in a hand, if there is one.  src: modding community (CommonLibF4 + Address Library)
TESAmmo* AIProcess::GetCurrentAmmo(BGSEquipIndex aEquipIndex, void* unused) const
{
    TESAmmo* ammo = 0;
    NiPointer<EquippedWeaponData> spweaponData;
    if (AIProcess_GetEquippedWeaponData(this, aEquipIndex, &spweaponData)) {
        ammo = spweaponData->ammo;
    }
    return ammo;
}
}   // namespace ns_AIProcess_GetCurrentAmmo

// @f4 0x140e70580  game/ai/AIProcess_MiddleHigh.cpp:1636
namespace ns_AIProcess_GetCurrentAmmoCount {
// Reference-counted weapon data; the count is at +8 and the ammo count at +0x18.
class EquippedWeaponData {
public:
	virtual ~EquippedWeaponData();
	virtual void DeleteThis();
	volatile long refCount;
	unsigned int pad0c;
	unsigned long long pad10;
	unsigned int ammoCount;
};

template <class T>
class NiPointer {
public:
	T* ptr;
	NiPointer() : ptr(0) {}
	~NiPointer() throw()
	{
		if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
			ptr->DeleteThis();
	}
};

class AIProcess {
public:
	bool GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData>& out) const throw();
	unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex, int unused) const;
};

// src: PC_PDB_2019 0x140e70580
unsigned int AIProcess::GetCurrentAmmoCount(BGSEquipIndex aEquipIndex, int unused) const
{
	NiPointer<EquippedWeaponData> spequippedWeaponData;
	if (!GetEquippedWeaponData(aEquipIndex, spequippedWeaponData))
		return 0;
	return spequippedWeaponData.ptr->ammoCount;
}
}   // namespace ns_AIProcess_GetCurrentAmmoCount

// @f4 0x140e70850  game/ai/AIProcess_MiddleHigh.cpp:1645
namespace ns_AIProcess_SetCurrentAmmoCount {
uint64_t AIProcess_GetEquippedWeaponData(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t AIProcess_SetCurrentAmmoCount(uint64_t self, uint64_t aEquipIndex, uint32_t auiCount)
{
    uint64_t spequippedWeaponData;
    spequippedWeaponData = 0;
    const uint64_t callResult231 = AIProcess_GetEquippedWeaponData(self, aEquipIndex, reinterpret_cast<uintptr_t>(&spequippedWeaponData));
    const uint64_t value281 = spequippedWeaponData;
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        *reinterpret_cast<uint32_t*>(value281 + 0x18) = auiCount;
    }
    if (value281 == 0) {
        return callResult231;
    } else {
        const uint32_t atomicValue451 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (atomicValue451 != 0) {
            return callResult231;
        } else {
            const uint64_t value511 = spequippedWeaponData;
            const uint64_t value561 = *reinterpret_cast<const uint64_t*>(value511);
            const uint64_t callResult591 = reinterpret_cast<NiRefObject*>(value511)->Invoke();
            return callResult591;
        }
    }
}
}   // namespace ns_AIProcess_SetCurrentAmmoCount

// @f4 0x140e70a60  game/ai/AIProcess_MiddleHigh.cpp:1690
namespace ns_AIProcess_ForceEquipmentWornQueue {
class Actor;
struct AIProcess;
struct MiddleHighProcessData;
struct Object3;
struct TBO_InstanceData;
struct IOTask;

struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh;
    void ForceEquipmentWornQueue(Actor* apArg2);
};

class QueuedItem;
struct MiddleHighProcessData
{
    uint8_t pad0[0x220];
    void* pListItemstoEquipUnequip;
};

struct Object3
{
    void* m0;
    void* m8;
    int m10;
    int m14;
    void* m18;
    uint8_t pad20[0x9];
    unsigned char m29;
    unsigned char m2a;
    unsigned char m2b;
    unsigned char m2c;
    uint8_t pad2d[0x3];
    IOTask* m30;
    unsigned char m38;
};

struct TBO_InstanceData
{
    virtual void* vf0(int);
    int m8;
};

struct IOTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct StackObj60
{
    uint8_t pad0[0x8];
    TBO_InstanceData* m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
void* BGSObjectInstance_ctor_TESForm(void*, void*, int);
void* ActorEquipManager_EquipObject(void*, void*, void*, int, int, void*, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void AIProcess::ForceEquipmentWornQueue(Actor* apActor)
{
    StackObj60 tmp;
    if (pMiddleHigh != 0 && pMiddleHigh->pListItemstoEquipUnequip != 0)
    {
        MiddleHighProcessData* value = pMiddleHigh;
        Object3* cur = (Object3*)value->pListItemstoEquipUnequip;
        while (cur != 0)
        {
            value->pListItemstoEquipUnequip = cur->m0;
            if (cur->m38 != 0)
            {
                BGSObjectInstance_ctor_TESForm(&tmp, cur->m8, 0);
                ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apActor, &tmp, cur->m10, cur->m14, cur->m18, 0, cur->m29, cur->m2a, cur->m2b, cur->m2c);
                if (tmp.m8 != 0)
                {
                    TBO_InstanceData* value5 = tmp.m8;
                    long count0 = _InterlockedDecrement((long*)&tmp.m8->m8);
                    if (count0 == 0)
                    {
                        value5->vf0(1);
                    }
                }
                if (cur->m30 != 0)
                {
                    IOTask* value7 = cur->m30;
                    if (_InterlockedDecrement((long*)&cur->m30->m30) == 0)
                    {
                        value7->vf0(1);
                    }
                }
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, cur, 0);
            }
            cur = (Object3*)value->pListItemstoEquipUnequip;
        }
    }
}
}   // namespace ns_AIProcess_ForceEquipmentWornQueue

// @f4 0x140e70ba0  game/ai/AIProcess_MiddleHigh.cpp:1714
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalQwordAt8Offset220(const uint64_t* const* fields) {
    const uint64_t* values = fields[1];
    if (values && values[68]) {
        return true;
    }
    return false;
}

// @f4 0x140e70bc0  game/ai/AIProcess_MiddleHigh.cpp:1720
namespace ns_AIProcess_AddQueuedItem {
class Actor;
class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

extern __declspec(thread) uint32_t etMemContextS;

class TESForm;

struct ObjectEquipParams {
    uint32_t id;
    uint32_t count;
    uint64_t handle;
    uint64_t pSlotBeingReplaced;
    uint16_t unk18;
    uint8_t bPlayEquipSounds;
    uint8_t bApplyNow;
    uint8_t bLocked;
    uint8_t bExtraWasDeleted;

    ObjectEquipParams() : id(0xFFFFFFFF), count(1), handle(0), pSlotBeingReplaced(0), unk18(0), bPlayEquipSounds(1), bApplyNow(0), bLocked(0), bExtraWasDeleted(0) {}
};

struct QueuedNode {
    QueuedNode* next;
    TESForm* form;
    ObjectEquipParams key;
    void* unk30;
    uint8_t loaded;

    QueuedNode() : next(0), form(0), unk30(0), loaded(0) {}
    void QueuedItem_QueueFiles(void* target);
};

class QueueOwner;

class MiddleLowProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;
    QueueOwner* pMiddleHigh;

    void AIProcess_AddQueuedItem(Actor* target, bool loaded, TESForm* form, const ObjectEquipParams& key);
};

// Queues a load request for the form unless an equal request (same loaded flag, form, id and handle) is already in
// the owner's list; the new node is appended at the tail.
void AIProcess::AIProcess_AddQueuedItem(Actor* apActor, bool abEquip, TESForm* apObject, const ObjectEquipParams& arParams)
{
    if (pMiddleHigh) {
        SavedContext saved = { etMemContextS };
        etMemContextS = 0x6e;
        QueuedNode** link = reinterpret_cast<QueuedNode**>(reinterpret_cast<uint8_t*>(pMiddleHigh) + 0x220);
        bool found = false;
        QueuedNode* node = *link;
        while (node && !found) {
            found = node->loaded == abEquip && node->form == apObject && arParams.id == node->key.id && arParams.handle == node->key.handle;
            link = &node->next;
            node = *link;
        }
        if (!found) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(QueuedNode), 0, false);
            QueuedNode* created = memory ? new (memory) QueuedNode() : 0;
            created->form = apObject;
            created->loaded = abEquip;
            created->key = arParams;
            created->QueuedItem_QueueFiles(apActor);
            *link = created;
        }
        etMemContextS = saved.value;
    }
}
}   // namespace ns_AIProcess_AddQueuedItem

// @f4 0x140e70d50  game/ai/AIProcess_MiddleHigh.cpp:1747
namespace ns_AIProcess_RemoveQueuedItem {
class TESBoundObject;
struct AIProcess;
struct MiddleHighProcessData;
struct Object3;
struct Object4;
struct IOTask;

struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh;
    void RemoveQueuedItem(TESBoundObject* apArg2, unsigned int apArg3);
};

struct MiddleHighProcessData
{
    uint8_t pad0[0x220];
    unsigned char m220;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x1c];
    IOTask* m30;
};

struct IOTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    long iRefCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* pIOManager_2;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void* IOManager_TryCancelTask(void*, void*, int);

void AIProcess::RemoveQueuedItem(TESBoundObject* apObject, unsigned int auiStackIndex)
{
    if (pMiddleHigh != 0)
    {
        Object3* list = (Object3*)&pMiddleHigh->m220;
        Object4* cur = (Object4*)list->m0;
        bool found = false;
        while (cur != 0)
        {
            if (found)
            {
                break;
            }
            if (cur->m8 == apObject && auiStackIndex == cur->m10)
            {
                IOTask* task = cur->m30;
                found = true;
                if (task != 0)
                {
                    IOManager_TryCancelTask(pIOManager_2, task, 0);
                }
                list->m0 = cur->m0;
                IOTask* task2 = cur->m30;
                if (task2 != 0)
                {
                    long count0 = _InterlockedDecrement(&task2->iRefCount);
                    if (count0 == 0)
                    {
                        task2->vf0(1);
                    }
                }
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, cur, 0);
            }
            else
            {
                found = false;
                list = (Object3*)cur;
            }
            cur = (Object4*)list->m0;
        }
    }
}
}   // namespace ns_AIProcess_RemoveQueuedItem

// @f4 0x140e70e40  game/ai/AIProcess_MiddleHigh.cpp:1771
namespace ns_AIProcess_RemoveAllQueuedItems {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* pIOManager_2;

void MemoryManager_UpdateInitState(void* manager, int* state);
void IOManager_TryCancelTask(void* registry, void* object, int flag);

inline long AtomicDecrement(volatile long* v)
{
	long count = _InterlockedDecrement(v);
	return count;
}

class IOTask
{
public:
	virtual void DeleteThis(int flag);
	char pad[0x28];
	volatile long refCount;         // 0x30 (object at 0x00)
};

class QueuedFile;
struct QueuedItem
{
	QueuedItem* pNext;           // 0x00
	char pad08[0x28];
	QueuedFile* spQueuedFiles;                  // 0x30
};

struct MiddleHighProcessData
{
	char pad00[0x220];
	QueuedItem* pListItemstoEquipUnequip;           // 0x220
};

class AIProcess
{
public:
	char pad00[8];
	MiddleHighProcessData* pMiddleHigh;         // 0x08

	void AIProcess_RemoveAllQueuedItems();
};

void AIProcess::AIProcess_RemoveAllQueuedItems()
{
	MiddleHighProcessData* o = pMiddleHigh;
	if (!o)
		return;
	QueuedItem* node = o->pListItemstoEquipUnequip;
	while (node) {
		if (node->spQueuedFiles)
			IOManager_TryCancelTask(pIOManager_2, node->spQueuedFiles, 0);
		o->pListItemstoEquipUnequip = node->pNext;
		IOTask* ref = (IOTask*)node->spQueuedFiles;
		if (ref && AtomicDecrement(&ref->refCount) == 0)
			ref->DeleteThis(1);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(node, false);
		node = o->pListItemstoEquipUnequip;
	}
}
}   // namespace ns_AIProcess_RemoveAllQueuedItems

// @f4 0x140e70ef0  game/ai/AIProcess_MiddleHigh.cpp:1802
namespace ns_AIProcess_GetWeaponBone {
struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct Target
{
    char pad00[8];
    void* handle;           // 0x08
};

struct Actor
{
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v050();
    virtual void v051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v076();
    virtual void v077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void* GetThing();
};

void* ActorUtils_GetWeaponBoneName(void* a, uint32_t b);
#ifdef __clang__
void* BSUtilities_GetObjectByName(void* a, void* b, bool c, bool d)
    __asm__("?BSUtilities_GetObjectByName@ns_AIProcess_GetWeaponBone@@YAHPEAX0_N1@Z");
#else
int BSUtilities_GetObjectByName(void* a, void* b, bool c, bool d);
#endif

struct AIProcess
{
#ifdef __clang__
    void* AIProcess_GetWeaponBone(Actor* source, Target** target, BGSEquipIndex value)
    __asm__("?AIProcess_GetWeaponBone@AIProcess@ns_AIProcess_GetWeaponBone@@QEAAHPEAUActor@2@PEAPEAUTarget@2@UBGSEquipIndex@2@@Z");
#else
    int AIProcess_GetWeaponBone(Actor* source, Target** target, BGSEquipIndex value);
#endif
};

#ifdef __clang__
void* AIProcess::AIProcess_GetWeaponBone(Actor* arActor, Target** aspBiped, BGSEquipIndex aEquipIndex)
#else
int AIProcess::AIProcess_GetWeaponBone(Actor* arActor, Target** aspBiped, BGSEquipIndex aEquipIndex)
#endif
{
    void* thing = ActorUtils_GetWeaponBoneName(arActor->GetThing(), aEquipIndex.uiIndex);
    if (*aspBiped)
        return BSUtilities_GetObjectByName((*aspBiped)->handle, thing, true, true);
    return 0;
}
}   // namespace ns_AIProcess_GetWeaponBone

// @f4 0x140e70f50  game/ai/AIProcess_MiddleHigh.cpp:1812
namespace ns_AIProcess_GetTorchBone {
class NiNode;
// src: reasoned layout from this function: the argument's object (its target at +8)
struct SmallTargetHolder {
    void* unk00;
    void* target;   // 08
};

// src: reasoned layout from this function: the object tested (a pointer at +8)
class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;    // 08
    void* GetTorchBone(SmallTargetHolder** holder);
};

extern uint8_t FixedStrings_strShieldBone;                                              // the key passed on
void* BSUtilities_GetObjectByName(void* target, const void* name, bool a, bool b);       // finds the named object under the target

// src: the function's name is not known. When +8 is set and the argument holds an object, returns BSUtilities_GetObjectByName for that
// object's target with FixedStrings_strShieldBone; null otherwise.
void* AIProcess::GetTorchBone(SmallTargetHolder** aspBiped)
{
    if (pMiddleHigh && *aspBiped) {
        return BSUtilities_GetObjectByName((*aspBiped)->target, &FixedStrings_strShieldBone, true, true);
    }
    return 0;
}
}   // namespace ns_AIProcess_GetTorchBone

// @f4 0x140e70f80  game/ai/AIProcess_MiddleHigh.cpp:1820
namespace ns_AIProcess_GetShieldBone {
class NiNode;
// src: reasoned layout from this function: the argument's object (its target at +8)
struct SmallTargetHolder {
    void* unk00;
    void* target;   // 08
};

// src: reasoned layout from this function: the object tested (a pointer at +8)
class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;    // 08
    void* GetShieldBone(SmallTargetHolder** holder);
};

extern uint8_t FixedStrings_strShieldBone;                                              // the key passed on
void* BSUtilities_GetObjectByName(void* target, const void* name, bool a, bool b);       // finds the named object under the target

// src: the function's name is not known. When +8 is set and the argument holds an object, returns BSUtilities_GetObjectByName for that
// object's target with FixedStrings_strShieldBone; null otherwise.
void* AIProcess::GetShieldBone(SmallTargetHolder** aspBiped)
{
    if (pMiddleHigh && *aspBiped) {
        return BSUtilities_GetObjectByName((*aspBiped)->target, &FixedStrings_strShieldBone, true, true);
    }
    return 0;
}
}   // namespace ns_AIProcess_GetShieldBone

// @f4 0x140e70fb0  game/ai/AIProcess_MiddleHigh.cpp:1828
namespace ns_AIProcess_GetQuiverBone {
class NiNode;
// src: reasoned layout from this function: the argument's object (its target at +8)
struct SmallTargetHolder {
    void* unk00;
    void* target;   // 08
};

// src: reasoned layout from this function: the object tested (a pointer at +8)
class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;    // 08
    void* GetQuiverBone(SmallTargetHolder** holder);
};

extern uint8_t FixedStrings_strQuiverBone;                                              // the key passed on
void* BSUtilities_GetObjectByName(void* target, const void* name, bool a, bool b);       // finds the named object under the target

// src: the function's name is not known. When +8 is set and the argument holds an object, returns BSUtilities_GetObjectByName for that
// object's target with FixedStrings_strQuiverBone; null otherwise.
void* AIProcess::GetQuiverBone(SmallTargetHolder** aspBiped)
{
    if (pMiddleHigh && *aspBiped) {
        return BSUtilities_GetObjectByName((*aspBiped)->target, &FixedStrings_strQuiverBone, true, true);
    }
    return 0;
}
}   // namespace ns_AIProcess_GetQuiverBone

// @f4 0x140e70fe0  game/ai/AIProcess_MiddleHigh.cpp:1837
namespace ns_AIProcess_GetAnimationEventResponse {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class Actor;
class BSFixedString;
template <class Event> class DoNothingUnhandledPolicy
{
public:
    virtual ~DoNothingUnhandledPolicy();
};

struct BSIntrusiveRefCounted
{
    mutable volatile long refCount;

    long IncRefCount() const { return _InterlockedIncrement(&refCount); }
    long DecRefCount() const { return _InterlockedDecrement(&refCount); }
};

template <class Event, class Receiver, class Argument, template <class> class UnhandledPolicy>
class BSResponse : public BSIntrusiveRefCounted, public UnhandledPolicy<Event>
{
public:
    virtual ~BSResponse();
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* object) { object->IncRefCount(); }
    template <class T> static void Release(T* object)
    {
        if (object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pointer;
        T* old = pointer;
        if (next != old) {
            if (next)
                Policy::Acquire(next);
            pointer = next;
            if (old)
                Policy::Release(old);
        }
        return *this;
    }
    operator bool() const { return pointer != 0; }
private:
    T* pointer;
};

typedef BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> AnimationResponse;
typedef BSTSmartPointer<AnimationResponse, BSTSmartPointerIntrusiveRefCount> AnimationResponsePtr;

struct MiddleHighProcessData
{
    const AnimationResponsePtr& Response() const { return FieldAt<AnimationResponsePtr>(this, 0x100); }
};

struct MiddleLowProcessData;

class AIProcess
{
public:
    bool GetAnimationEventResponse(AnimationResponsePtr& response) const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e70fe0
bool AIProcess::GetAnimationEventResponse(AnimationResponsePtr& arspAnimResponse) const
{
    return pMiddleHigh && (arspAnimResponse = pMiddleHigh->Response());
}
}   // namespace ns_AIProcess_GetAnimationEventResponse

// @f4 0x140e71040  game/ai/AIProcess_MiddleHigh.cpp:1846
namespace ns_AIProcess_SetAnimationEventResponse {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned
struct MiddleHighProcessData
{
    uint8_t           unk000[0x100];
    Object* spAnimResponse; // 0x100
};

// src: reasoned
struct AIProcess
{
    bool AIProcess_SetAnimationEventResponse(Object* const* object);

    uint64_t          pMiddleLow;
    MiddleHighProcessData* pMiddleHigh; // 0x08
};

// Makes the object the target's current object; false when there is no target.
bool AIProcess::AIProcess_SetAnimationEventResponse(Object* const* arspAnimResponse)
{
    MiddleHighProcessData* t = pMiddleHigh;
    if (t)
    {
        Object* created = *arspAnimResponse;
        Object* old = t->spAnimResponse;
        if (created != old)
        {
            if (created)
                _InterlockedIncrement(&created->refCount);
            t->spAnimResponse = created;
            if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0)
                old->DeleteThis(1);
        }
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_SetAnimationEventResponse

// @f4 0x140e710a0  game/ai/AIProcess_MiddleHigh.cpp:1860
namespace ns_AIProcess_GetAnimationGraphManager {
class MiddleHighProcessData;
struct AIProcess {
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
};

extern "C" bool AIProcess_GetAnimationGraphManager(const AIProcess* self, void** arspAnimGraphMgr)
{
    void* rax = self->pMiddleHigh;
    void* rcx = *arspAnimGraphMgr;
    if (rax != nullptr) {
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x258);
        if (rax != rcx) {
            if (rax != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
            }
            *arspAnimGraphMgr = rax;
            if (rcx != nullptr) {
                if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rcx);
                    delete reinterpret_cast<BSAnimationGraphManager*>(rcx);
                }
            }
        }
    } else {
        if (rcx != nullptr) {
            *arspAnimGraphMgr = nullptr;
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                delete reinterpret_cast<BSAnimationGraphManager*>(rcx);
            }
        }
    }
    return *arspAnimGraphMgr != nullptr;
}
}   // namespace ns_AIProcess_GetAnimationGraphManager

// @f4 0x140e71130  game/ai/AIProcess_MiddleHigh.cpp:1873
namespace ns_AIProcess_SetAnimationGraphManager {
struct AIProcess;
struct MiddleHighProcessData;
struct BSAnimationGraphManager;
struct Object4;
struct Object5;

struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh; // +0x8
    bool SetAnimationGraphManager(Object4* apArg2);
};

class BSAnimationGraphVariableCache;
struct MiddleHighProcessData
{
    uint8_t pad0[0x258];
    BSAnimationGraphManager* spAnimationGraphManager_pPtr; // +0x258
    void* pAnimationVariableCache; // +0x260
};

struct BSAnimationGraphManager
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x7c];
    unsigned char m88; // +0x88
};


void* MiddleHighUtil_ClearAnimationInfo(void*);

bool AIProcess::SetAnimationGraphManager(Object4* aspAnimGraphMgr)
{
    if (pMiddleHigh != 0)
    {
        BSAnimationGraphManager* value2 = pMiddleHigh->spAnimationGraphManager_pPtr;
        if (pMiddleHigh->spAnimationGraphManager_pPtr != 0)
        {
            void* value = pMiddleHigh->spAnimationGraphManager_pPtr;
            _InterlockedIncrement((long*)&pMiddleHigh->spAnimationGraphManager_pPtr->uiRefCount);
            value2 = (BSAnimationGraphManager*)value;
        }
        if (aspAnimGraphMgr->m0 != (void*)pMiddleHigh->spAnimationGraphManager_pPtr)
        {
            void* value6 = aspAnimGraphMgr->m0;
            MiddleHighProcessData* value7 = pMiddleHigh;
            BSAnimationGraphManager* value8 = pMiddleHigh->spAnimationGraphManager_pPtr;
            if (aspAnimGraphMgr->m0 != 0)
            {
                void* value3 = pMiddleHigh;
                void* value4 = aspAnimGraphMgr->m0;
                void* value5 = pMiddleHigh->spAnimationGraphManager_pPtr;
                _InterlockedIncrement((long*)&aspAnimGraphMgr->m0->m8);
                value6 = value4;
                value7 = (MiddleHighProcessData*)value3;
                value8 = (BSAnimationGraphManager*)value5;
            }
            value7->spAnimationGraphManager_pPtr = (BSAnimationGraphManager*)value6;
            if (value8 != 0)
            {
                long result = _InterlockedExchangeAdd((long*)&value8->uiRefCount, -1);
                if ((result - 1) == 0)
                {
                    value8->vf0(1);
                }
            }
        }
        if (aspAnimGraphMgr->m0 != 0)
        {
            pMiddleHigh->pAnimationVariableCache = &aspAnimGraphMgr->m0->m88;
        }
        else
        {
            if (value2 == 0)
            {
                return true;
            }
            pMiddleHigh->pAnimationVariableCache = 0;
            MiddleHighUtil_ClearAnimationInfo(pMiddleHigh);
        }
        if (value2 != 0)
        {
            if (_InterlockedDecrement((long*)&value2->uiRefCount) == 0)
            {
                value2->vf0(1);
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_SetAnimationGraphManager

// @f4 0x140e71230  game/ai/AIProcess_MiddleHigh.cpp:1894
namespace ns_AIProcess_GetVariableCache {
// The part's value at +0x260.  src: reasoned name
class BSAnimationGraphVariableCache;
struct MiddleHighProcessData {
    char unknown000[0x260];
    BSAnimationGraphVariableCache* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    BSAnimationGraphVariableCache* AIProcess_GetVariableCache() const;
};

// The part's value, or null when there is no part.
BSAnimationGraphVariableCache* AIProcess::AIProcess_GetVariableCache() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetVariableCache

// @f4 0x140e71250  game/ai/AIProcess_MiddleHigh.cpp:1901
namespace ns_AIProcess_ClearDefaultAndWeaponAnimationSubGraphs {
struct AIProcess;
struct MiddleHighProcessData;
struct Object3;
struct Object4;

struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh;
    void ClearDefaultAndWeaponAnimationSubGraphs(void* arActor);
};

struct MiddleHighProcessData
{
    uint8_t pad0[0x2b8];
    Object3* SubGraphHandleA_pBuffer;
    uint8_t pad2c0[0x10];
    int flags0;
    uint8_t pad2d4[0x4];
    void* CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;
    uint8_t pad2e0[0x8];
    int CurrentDefaultSubGraphID_iSize;
    uint8_t pad2ec[0x4];
    int flags1;
    uint8_t pad2f4[0x4];
    void* RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;
    uint8_t pad300[0x8];
    int RequestedDefaultSubGraphID_iSize;
    uint8_t pad30c[0x4];
    int flags2;
    uint8_t pad314[0x4];
    void* CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;
    uint8_t pad320[0x8];
    int CurrentWeaponSubGraphID_iSize;
    uint8_t pad32c[0x4];
    int flags3;
    uint8_t pad334[0x4];
    void* RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;
    uint8_t pad340[0x8];
    int RequestedWeaponSubGraphID_iSize;
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object4
{
    int flags;
    uint8_t pad4[0x4];
    void* ptr;
    uint8_t pad10[0x8];
    int count;
};

extern "C" void BGSAnimationSystemUtils_ReleaseSubGraph(void*, void*, int);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);

static inline void ReleaseArray(Object4* arr)
{
    void* p;
    if ((arr->flags & 0x80000000) != 0)
    {
        p = (uint8_t*)arr + 8;
    }
    else
    {
        p = arr->ptr;
    }
    if (p != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(arr);
        arr->count = 0;
    }
}

void AIProcess::ClearDefaultAndWeaponAnimationSubGraphs(void* arActor)
{
    AIProcess* self = this;
    void* actor = arActor;
    MiddleHighProcessData* data = self->pMiddleHigh;
    if (data != 0)
    {
        BGSAnimationSystemUtils_ReleaseSubGraph(actor, data->SubGraphHandleA_pBuffer, 0);
        data = self->pMiddleHigh;
        BGSAnimationSystemUtils_ReleaseSubGraph(actor, (uint8_t*)data->SubGraphHandleA_pBuffer + 0x40, 0);
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x2d0));
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x2f0));
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x310));
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x330));
    }
}
}   // namespace ns_AIProcess_ClearDefaultAndWeaponAnimationSubGraphs

// @f4 0x140e71390  game/ai/AIProcess_MiddleHigh.cpp:1928
namespace ns_AIProcess_AddSubGraphIdleManagerRoot {
// addr: 0x140e71390
// src: public symbols, PC_PDB_2019 0x140e71390 (AIProcess::AddSubGraphIdleManagerRoot)

struct BSFixedString
{
    void* pData;
};

struct SubgraphIdentifier
{
    uint64_t ulIdentifier;
};

struct LocalSubGraphIdleRootData
{
    BSFixedString root;             // 00
    SubgraphIdentifier identifier;  // 08
    uint8_t count;                            // 10
};

struct SubGraphIdleRootArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    LocalSubGraphIdleRootData* items() { return static_cast<LocalSubGraphIdleRootData*>(data); }
    LocalSubGraphIdleRootData& operator[](uint32_t i) { return items()[i]; }
};

// SubGraphIdleRootData identifier comparison
bool CompareSubGraphIdleRootDataByID(LocalSubGraphIdleRootData* apData, const SubgraphIdentifier& arIdentifier);

// BSTArray<SubGraphIdleRootData>::Add(identifier, root, forFirst)
uint32_t BSTArray_Add_SubGraphIdleRootData(SubGraphIdleRootArray* apArray, const SubgraphIdentifier& arIdentifier, const BSFixedString& arBehaviorRoot, bool abForFirst);

struct MiddleHighProcessData
{
    __forceinline uint32_t FindSubGraphIdleRoot(const SubgraphIdentifier& arIdentifier)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t n = SubGraphIdleRoots.size;
        for (uint32_t i = 0; i < n && index == 0xFFFFFFFF; i++) {
            if (CompareSubGraphIdleRootDataByID(&SubGraphIdleRoots[i], arIdentifier))
                index = i;
        }
        return index;
    }

    uint8_t unk000[0x268];
    SubGraphIdleRootArray SubGraphIdleRoots;  // 268
};

class MiddleLowProcessData;
struct AIProcess
{
    bool AIProcess_AddSubGraphIdleManagerRoot(const BSFixedString& arBehaviorRoot, bool abForFirst, const SubgraphIdentifier& arIdentifier);

    MiddleLowProcessData* pMiddleLow;                              // 00
    MiddleHighProcessData* pMiddleHigh;  // 08
};

// AIProcess::AddSubGraphIdleManagerRoot
bool AIProcess::AIProcess_AddSubGraphIdleManagerRoot(const BSFixedString& arBehaviorRoot, bool abForFirst, const SubgraphIdentifier& arIdentifier)
{
    MiddleHighProcessData* pMH = pMiddleHigh;
    if (pMH) {
        uint32_t index = pMH->FindSubGraphIdleRoot(arIdentifier);
        if (index == 0xFFFFFFFF)
            index = BSTArray_Add_SubGraphIdleRootData(&pMH->SubGraphIdleRoots, arIdentifier, arBehaviorRoot, abForFirst);
        if (index < pMiddleHigh->SubGraphIdleRoots.size) {
            pMiddleHigh->SubGraphIdleRoots[index].count++;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_AIProcess_AddSubGraphIdleManagerRoot

// @f4 0x140e71490  game/ai/AIProcess_MiddleHigh.cpp:1949
namespace ns_AIProcess_ActivateSubGraphIdleManagerRoot {
// src: PC_PDB_2019 0x140e71490
struct Actor;

struct IdleRootData {
    char pad[0x11];
    unsigned char count;
    char pad2[6];
};

struct SubgraphData {
    char pad0[0x268];
    IdleRootData* m_pData;
    char pad1[8];
    unsigned int m_uiCount;
};

extern "C" bool CompareSubGraphIdleRootDataByID(IdleRootData* p, SubgraphIdentifier const& id);
extern "C" void AIProcess_SetupSubgraphData(void* p, Actor const& a, SubgraphIdentifier const& i);

class MiddleLowProcessData;
class MiddleHighProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    bool ActivateSubGraphIdleManagerRoot(Actor const& arActor, SubgraphIdentifier const& arIdentifier);
};

bool AIProcess::ActivateSubGraphIdleManagerRoot(Actor const& arActor, SubgraphIdentifier const& arIdentifier)
{
    SubgraphData* pData = (SubgraphData*)pMiddleHigh;
    bool result = false;
    if (0 != pData)
    {
        unsigned int count = (&pData->m_uiCount)[0];
        uint32_t index;
        index = 0xffffffff;
        unsigned int i = 0;
        while (i < count && index == 0xffffffff)
        {
            IdleRootData* __restrict base = (&pData->m_pData)[0];
            IdleRootData* __restrict entry = &base[i];
            if (CompareSubGraphIdleRootDataByID(entry, arIdentifier))
                index = i;
            ++i;
        }
        if (index < (&pData->m_uiCount)[0])
        {
            unsigned __int64 offset = 24 * (unsigned __int64)index;
            IdleRootData* base = pData->m_pData;
            auto t1 = (char*)base;
            IdleRootData* __restrict entry = (IdleRootData*)(t1 + offset);
            if (!(&entry->count)[0])
                AIProcess_SetupSubgraphData(this, arActor, arIdentifier);
            auto t2 = (SubgraphData*)pMiddleHigh;
            ++(t2)->m_pData[index].count;
            result = true;
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ActivateSubGraphIdleManagerRoot

// @f4 0x140e71580  game/ai/AIProcess_MiddleHigh.cpp:1974
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_AIProcess_DeactivateSubGraphIdleManagerRoot {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// (layout from the 2019 PC symbols)
struct SubgraphIdentifier
{
    SubgraphIdentifier();

    unsigned __int64 ulIdentifier;   // 0x0
};

// SubgraphIdentifier::SubgraphIdentifier() (the default identifier; the shared map has no entry for the constructor).
SubgraphIdentifier SubgraphIdentifier_ctor_BSSubGraphDataTypes();

// One sub-graph idle manager root a middle-high process keeps; only the members used here are modelled.
struct SubGraphIdleRootData
{
    SubgraphIdentifier Identifier;   // 0x00
    void*              IdleRootName_pData;
    unsigned char      ucRefCount;      // 0x10 (name reasoned)
    unsigned char      ucActiveCount;   // 0x11 (name reasoned)
};

// The middle-high process data; only the array used here is modelled.
class MiddleHighProcessData
{
public:
    char unk000[0x268];
    BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator> SubGraphIdleManagerRootsA;   // 0x268 (name reasoned)
};

// `anonymous namespace'::CompareSubGraphIdleRootDataByID: whether the root has the identifier. Its body is carried
// under its address: DeactivateSubGraphIdleManagerRoot's code depends on it being known.
bool CompareSubGraphIdleRootDataByID(const SubGraphIdleRootData& arData, const SubgraphIdentifier& arIdentifier)
{
    return arData.Identifier.ulIdentifier == arIdentifier.ulIdentifier;
}

// BSTArray<SubGraphIdleRootData>::Remove (the shared array template does not declare it yet).
void BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Remove(BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>& arArray, unsigned int auiIndex, unsigned int auiCount);

// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline unsigned int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, const K&), const K& arKey)
{
    bool (*pFunc)(const T&, const K&) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.QBuffer())[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

// The item at an index (the array's inline accessor).
template <class T, class A>
inline T& ItemAt(BSTArray<T, A>& arArray, unsigned int auiIndex)
{
    return static_cast<T*>(arArray.QBuffer())[auiIndex];
}

class Actor;

class MiddleLowProcessData;
class AIProcess
{
public:
    bool DeactivateSubGraphIdleManagerRoot(const Actor& arActor, const SubgraphIdentifier& arIdentifier);
    void SetupSubgraphData(const Actor& arActor, const SubgraphIdentifier& arIdentifier);

    MiddleLowProcessData*                  pMiddleLow;    // 0x00
    MiddleHighProcessData* pMiddleHigh;   // 0x08
};


// Index of the first item the predicate accepts, or -1 (the array's inline search with a functor).
template <class T, class A, class P>
inline unsigned int FindIndexIf(BSTArray<T, A>& arArray, const P& arPred)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arPred(static_cast<T*>(arArray.QBuffer())[i]))
            uiIndex = i;
    }
    return uiIndex;
}

// Whether a root is in use and active.
struct IsActiveRoot
{
    bool operator()(const SubGraphIdleRootData& arData) const { return arData.ucRefCount && arData.ucActiveCount; }
};

// src: PC_PDB_2019 0x140e71580
bool AIProcess::DeactivateSubGraphIdleManagerRoot(const Actor& arActor, const SubgraphIdentifier& arIdentifier)
{
    bool bResult = false;
    if (pMiddleHigh)
    {
        const unsigned int uiIndex = FindIndexInArray(pMiddleHigh->SubGraphIdleManagerRootsA, &CompareSubGraphIdleRootDataByID, arIdentifier);
        if (uiIndex < pMiddleHigh->SubGraphIdleManagerRootsA.size)
        {
            --ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucActiveCount;
            if (!ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucActiveCount)
            {
                // Set the sub-graph data up for the first root still in use and active, or for the default identifier.
                const unsigned int uiActive = FindIndexIf(pMiddleHigh->SubGraphIdleManagerRootsA, IsActiveRoot());
                SetupSubgraphData(arActor, uiActive < 0xFFFFFFFF ? ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiActive).Identifier : SubgraphIdentifier_ctor_BSSubGraphDataTypes());
            }
            if (!ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucRefCount && !ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucActiveCount)
                BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Remove(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex, 1);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_AIProcess_DeactivateSubGraphIdleManagerRoot
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140e71700  game/ai/AIProcess_MiddleHigh.cpp:2303
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_AIProcess_RemoveSubGraphIdleManagerRoot {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// One sub-graph idle manager root a middle-high process keeps; only the members used here are modelled.
struct SubGraphIdleRootData
{
    SubgraphIdentifier Identifier;   // 0x00
    void*              IdleRootName_pData;
    unsigned char      ucRefCount;   // 0x10 (name reasoned)
    bool               bKeep;        // 0x11 (name reasoned)
};

// The middle-high process data; only the array used here is modelled.
class MiddleHighProcessData
{
public:
    char unk000[0x268];
    BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator> SubGraphIdleManagerRootsA;   // 0x268 (name reasoned)
};

// `anonymous namespace'::CompareSubGraphIdleRootDataByID: whether the root has the identifier. Its body is carried
// under its address: RemoveSubGraphIdleManagerRoot's code depends on it being known.
bool CompareSubGraphIdleRootDataByID(const SubGraphIdleRootData& arData, const SubgraphIdentifier& arIdentifier)
{
    return arData.Identifier.ulIdentifier == arIdentifier.ulIdentifier;
}

// BSTArray<SubGraphIdleRootData>::Remove (the shared array template does not declare it yet).
void BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Remove(BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>& arArray, unsigned int auiIndex, unsigned int auiCount);

// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline unsigned int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, const K&), const K& arKey)
{
    bool (*pFunc)(const T&, const K&) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.QBuffer())[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

// The item at an index (the array's inline accessor).
template <class T, class A>
inline T& ItemAt(BSTArray<T, A>& arArray, unsigned int auiIndex)
{
    return static_cast<T*>(arArray.QBuffer())[auiIndex];
}

class MiddleLowProcessData;
class AIProcess
{
public:
    bool RemoveSubGraphIdleManagerRoot(const SubgraphIdentifier& arIdentifier);

    MiddleLowProcessData*                  pMiddleLow;    // 0x00
    MiddleHighProcessData* pMiddleHigh;   // 0x08
};

// src: PC_PDB_2019 0x140e71700
bool AIProcess::RemoveSubGraphIdleManagerRoot(const SubgraphIdentifier& arIdentifier)
{
    bool bRemoved = false;
    if (pMiddleHigh)
    {
        const unsigned int uiIndex = FindIndexInArray(pMiddleHigh->SubGraphIdleManagerRootsA, &CompareSubGraphIdleRootDataByID, arIdentifier);
        if (uiIndex < pMiddleHigh->SubGraphIdleManagerRootsA.size)
        {
            --ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucRefCount;
            if (!ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).ucRefCount &&
                !ItemAt(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex).bKeep)
                BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_Remove(pMiddleHigh->SubGraphIdleManagerRootsA, uiIndex, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace ns_AIProcess_RemoveSubGraphIdleManagerRoot
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140e717f0  game/ai/AIProcess_MiddleHigh.cpp:2324
namespace ns_AIProcess_ClearActiveButUnusedSubGraphIdleManagerRoot {
struct SubGraphIdleRootVtbl {
  void (*OnRemove)(void*, uint32_t);
  void (*OnShift)(void*, uint32_t, uint32_t);
  void (*OnCleanup)(void*);
};

struct SubGraphIdleRootData {
  SubGraphIdleRootVtbl* vtbl;
  uint64_t manager;
  uint64_t root;
  uint32_t flags;
  uint32_t state;
};

struct SubGraphIdleRootArray {
  SubGraphIdleRootData* data;
  uint32_t capacity;
  uint32_t size;
};

struct IdleRootPredicate {
  bool operator()(const SubGraphIdleRootData& item) const {
    return item.manager == 0 && item.root == 0 && (item.flags & 1) != 0;
  }
};

void BSTArray_ConditionalRemove_SubGraphIdleRootData(SubGraphIdleRootArray* arr, const IdleRootPredicate& pred, bool ordered)
{
  uint32_t i = 0;
  while (i < arr->size) {
    SubGraphIdleRootData& cur = arr->data[i];
    if (pred(cur)) {
      if (cur.vtbl) {
        switch (cur.state) {
        case 0:
          cur.vtbl->OnRemove(&cur, 0);
          break;
        case 1:
          cur.vtbl->OnRemove(&cur, 1);
          cur.vtbl->OnCleanup(&cur);
          break;
        case 2:
          cur.vtbl->OnShift(&cur, i, arr->size);
          cur.vtbl->OnRemove(&cur, 2);
          break;
        case 3:
          cur.vtbl->OnCleanup(&cur);
          cur.vtbl->OnShift(&cur, i, arr->capacity);
          break;
        default:
          cur.vtbl->OnRemove(&cur, cur.state);
          break;
        }
      }
      uint32_t last = arr->size - 1;
      if (ordered) {
        if (i < last) {
          memmove(&arr->data[i], &arr->data[i + 1], (size_t)(last - i) * sizeof(SubGraphIdleRootData));
          for (uint32_t j = i; j < last; ++j) {
            if (arr->data[j].vtbl) {
              arr->data[j].vtbl->OnShift(&arr->data[j], j, last);
            }
          }
        }
      } else {
        if (i < last) {
          arr->data[i] = arr->data[last];
          if (arr->data[i].vtbl) {
            arr->data[i].vtbl->OnShift(&arr->data[i], i, last);
          }
        }
      }
      memset(&arr->data[last], 0, sizeof(SubGraphIdleRootData));
      arr->size = last;
    } else {
      ++i;
    }
  }
}

struct MiddleHighProcessData {
  uint8_t pad[0x268];
  SubGraphIdleRootArray SubGraphIdleManagerRootA;
};

struct AIProcess {
  uint8_t pad[8];
  MiddleHighProcessData* pMiddleHigh;
    void ClearActiveButUnusedSubGraphIdleManagerRoot();
};

void AIProcess::ClearActiveButUnusedSubGraphIdleManagerRoot()
{
  MiddleHighProcessData* middleLow = pMiddleHigh;
  if (middleLow) {
    BSTArray_ConditionalRemove_SubGraphIdleRootData(&middleLow->SubGraphIdleManagerRootA, IdleRootPredicate(), true);
  }
}
}   // namespace ns_AIProcess_ClearActiveButUnusedSubGraphIdleManagerRoot

// @f4 0x140e71820  game/ai/AIProcess_MiddleHigh.cpp:2005
namespace ns_AIProcess_GetSubGraphIdleManagerRoots_BSTObjectArena {
// src: PC_PDB_2019 0x140e71820 (Game/AI/AIProcess_MiddleHigh.cpp)
// AIProcess::GetSubGraphIdleManagerRoots: collects (remapped) the idle manager roots of the active sub graphs for the
// first or third person, newest first; returns whether any was found.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRHS) throw();
    ~BSFixedString() throw();

    void* pData;
};

namespace BehaviorNameRemappingSingleton
{
    bool GetRemappedBehaviorName(BSFixedString& arName) throw();
}

class AIProcess;

struct BSTObjectArenaScrapAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>, reduced)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
    friend class AIProcess;

    void* Reserve() throw();
};

// src: PC_PDB_2019 (sub graph data of MiddleHighProcessData, reduced: 0x18 bytes)
struct SubGraphData
{
    void* pGraph;                      // +0x00
    BSFixedString IdleManagerRoot;     // +0x08
    unsigned char ucActiveCount;       // +0x10
    bool bUnk11;                       // +0x11
    bool bFirstPerson;                 // +0x12
};

// BSTArray<SubGraphData>
struct SubGraphArray : BSTArrayHeapAllocator, BSTArrayBase
{
    SubGraphData& operator[](unsigned int i) { return ((SubGraphData*)data)[i]; }
};

// src: PC_PDB_2019 (MiddleHighProcessData, reduced)
struct MiddleHighProcessData
{
    char unk000[0x268];
    SubGraphArray SubGraphA;   // +0x268
};

// src: PC_PDB_2019 (AIProcess, reduced)
class MiddleLowProcessData;
class AIProcess
{
public:
    bool GetSubGraphIdleManagerRoots(bool abForFirst,
                                     BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA) const
        throw();

    MiddleLowProcessData* pMiddleLow;                    // +0x00
    MiddleHighProcessData* pMiddleHigh;  // +0x08
};

bool AIProcess::GetSubGraphIdleManagerRoots(bool abForFirst,
                                            BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA)
    const throw()
{
    bool bFound = false;
    if (pMiddleHigh)
    {
        for (int i = pMiddleHigh->SubGraphA.size - 1; i >= 0; --i)
        {
            if (pMiddleHigh->SubGraphA[i].bFirstPerson == abForFirst && pMiddleHigh->SubGraphA[i].ucActiveCount > 0)
            {
                BSFixedString idleRootName(pMiddleHigh->SubGraphA[i].IdleManagerRoot);
                BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);
                new (arBehaviorRootA.Reserve()) BSFixedString(idleRootName);
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace ns_AIProcess_GetSubGraphIdleManagerRoots_BSTObjectArena

// @f4 0x140e71fe0  game/ai/AIProcess_MiddleHigh.cpp:2122
namespace ns_AIProcess_ApplyLoadedButToBeReplacedRootData {
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase() throw();
    ~BSTObjectArenaScrapAllocBase() throw();
    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned auiSize) const throw();
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    struct iterator {
        T *cur;
        Page *page;
        iterator(const iterator &o) : cur(o.cur), page(o.page) {}
        iterator(T *c, Page *p) : cur(c), page(p) {}
        bool operator!=(const iterator &o) const { return cur != o.cur; }
        T &operator*() const { return *cur; }
        void operator++() {
            ++cur;
            if (cur >= page->items + N) {
                page = page->next;
                if (page)
                    cur = page->items;
            }
        }
    };

    BSTObjectArena() : head(0), tailNext(&head), tail(0), freePages(0), pEnd(0), pBegin(0), size(0) {}
    ~BSTObjectArena() { Clear(true); }
    void Clear(bool) throw();

    T *EndCursor() const {
        T *e = pEnd;
        if (tail && e >= tail->items + N) {
            Page *n = tail->next;
            if (n)
                e = n->items;
        }
        return e;
    }
    iterator end() const { return iterator(EndCursor(), 0); }
    iterator begin() const { return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(head ? pBegin : 0, head); }
    __forceinline void Push(const T &arValue) {
        if (!tail || pEnd == tail->items + N) {
            Page *p = freePages;
            if (p)
                freePages = p->next;
            else
                p = static_cast<Page *>(this->Allocate(sizeof(Page)));
            if (p) {
                p->next = 0;
                *tailNext = p;
                tailNext = &p->next;
                tail = p;
            } else {
                tail = 0;
            }
            pEnd = reinterpret_cast<T *>(tail);
            if (!pBegin)
                pBegin = pEnd;
        }
        T *slot = pEnd++;
        ++size;
        new (slot) T(arValue);
    }

    Page *head;
    Page **tailNext;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
};

struct SubGraphData {
    unsigned char animationData[0x50];
    unsigned type;
    unsigned char attachmentData[0x1c];
    SubGraphData(const SubGraphData &) throw();
};
struct SubgraphIdentifier {
    unsigned __int64 value;
    SubgraphIdentifier(unsigned __int64) throw();
};
struct SubgraphHandle;
template <class T>
struct SubgraphArray {
    unsigned capacity;
    union {
        T *heap;
        unsigned __int64 local[2];
    };
    unsigned size;
    T *data() { return capacity & 0x80000000u ? reinterpret_cast<T*>(local) : heap; }
};
typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphArena;
struct MiddleHighProcessData {
    char processState[0x2b8];
    SubgraphArray<SubgraphHandle> *subGraphHandles;
    char arrayState[0x10];
    SubgraphArray<SubgraphIdentifier> currentDefaultSubGraphID, requestedDefaultSubGraphID, currentWeaponSubGraphID, requestedWeaponSubGraphID;
};
class Actor;
class BSAnimationGraphManager;
extern void BGSAnimationSystemUtils_SwapSubGraphContainers(void *, void *) throw();
extern bool BGSAnimationSystemUtils_RequestAnimationSubGraph_SubGraphData(const Actor &, const BSAnimationGraphManager &, const SubgraphArena &, const int &, SubgraphArray<SubgraphHandle> &) throw();
extern bool BSTArray_CopyTo_SubgraphIdentifier(void *, void *) throw();
extern bool BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_SetSize(void *, unsigned) throw();
class MiddleLowProcessData;
class AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
public:
    bool ApplyLoadedButToBeReplacedRootData(const Actor &, const BSAnimationGraphManager &, const SubgraphArena &);
};
// src: PC_PDB_2019 0x140e71fe0
bool AIProcess::ApplyLoadedButToBeReplacedRootData(const Actor &arActor, const BSAnimationGraphManager &arAnimationGraphManagerC,
                                                   const SubgraphArena &arSavedLoadedButToBeReplacedSubgraphDataA) {
    if (pMiddleHigh && arSavedLoadedButToBeReplacedSubgraphDataA.size) {
        SubgraphArena savedActiveButReleasedMTSubgraphDataA;
        SubgraphArena savedActiveButReleasedWeaponSubgraphDataA;
        for (const auto &entry : arSavedLoadedButToBeReplacedSubgraphDataA) {
            switch (entry.type) {
                case 0: savedActiveButReleasedMTSubgraphDataA.Push(entry); break;
                case 1: savedActiveButReleasedWeaponSubgraphDataA.Push(entry); break;
            }
        }
        if (savedActiveButReleasedMTSubgraphDataA.size && pMiddleHigh->subGraphHandles[0].size) {
            BGSAnimationSystemUtils_SwapSubGraphContainers(&pMiddleHigh->subGraphHandles[1], &pMiddleHigh->subGraphHandles[0]);
            if (BGSAnimationSystemUtils_RequestAnimationSubGraph_SubGraphData(arActor, arAnimationGraphManagerC, savedActiveButReleasedMTSubgraphDataA, 0, pMiddleHigh->subGraphHandles[0])) {
                BSTArray_CopyTo_SubgraphIdentifier(&pMiddleHigh->currentDefaultSubGraphID, &pMiddleHigh->requestedDefaultSubGraphID);
                BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_SetSize(&pMiddleHigh->currentDefaultSubGraphID, pMiddleHigh->subGraphHandles[0].size);
                for (unsigned i = 0; i < pMiddleHigh->currentDefaultSubGraphID.size; ++i)
                    pMiddleHigh->currentDefaultSubGraphID.data()[i] = SubgraphIdentifier(0);
            } else {
                BGSAnimationSystemUtils_SwapSubGraphContainers(&pMiddleHigh->subGraphHandles[1], &pMiddleHigh->subGraphHandles[0]);
            }
        }
        if (savedActiveButReleasedWeaponSubgraphDataA.size && pMiddleHigh->subGraphHandles[2].size) {
            BGSAnimationSystemUtils_SwapSubGraphContainers(&pMiddleHigh->subGraphHandles[3], &pMiddleHigh->subGraphHandles[2]);
            if (BGSAnimationSystemUtils_RequestAnimationSubGraph_SubGraphData(arActor, arAnimationGraphManagerC, savedActiveButReleasedWeaponSubgraphDataA, 0, pMiddleHigh->subGraphHandles[2])) {
                BSTArray_CopyTo_SubgraphIdentifier(&pMiddleHigh->currentWeaponSubGraphID, &pMiddleHigh->requestedWeaponSubGraphID);
                BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_SetSize(&pMiddleHigh->currentWeaponSubGraphID, pMiddleHigh->subGraphHandles[2].size);
                for (unsigned i = 0; i < pMiddleHigh->currentDefaultSubGraphID.size; ++i)
                    pMiddleHigh->currentWeaponSubGraphID.data()[i] = SubgraphIdentifier(0);
            } else {
                BGSAnimationSystemUtils_SwapSubGraphContainers(&pMiddleHigh->subGraphHandles[3], &pMiddleHigh->subGraphHandles[2]);
            }
        }
    }
    return false;
}
}   // namespace ns_AIProcess_ApplyLoadedButToBeReplacedRootData

// @f4 0x140e724a0  game/ai/AIProcess_MiddleHigh.cpp:2176
namespace ns_AIProcess_SetupSubgraphData {
struct IAnimationStanceData {
    virtual void unk00(uint32_t freeMemory);
    uint32_t uiRefCount;
};

struct MiddleHighProcessData {
    uint8_t unk000[0x350];
    IAnimationStanceData* spStanceData;
};

struct AIProcess {
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
    void SetupSubgraphData(void* arg, IAnimationStanceData** source);
};

bool AnimationStanceDataSingleton_GetStanceDataForSubgraph(IAnimationStanceData** source, IAnimationStanceData** out);
void AIProcess_GenerateStanceData(AIProcess* owner, void* arg);

void AIProcess::SetupSubgraphData(void* arActor, IAnimationStanceData** arIdentifier)
{
    MiddleHighProcessData* holder = pMiddleHigh;
    if (holder == 0)
        return;

    IAnimationStanceData* spstanceData = 0;
    IAnimationStanceData* original = holder->spStanceData;
    if (original != 0)
        _InterlockedIncrement(reinterpret_cast<long*>(&original->uiRefCount));

    if (*arIdentifier != 0 && AnimationStanceDataSingleton_GetStanceDataForSubgraph(arIdentifier, &spstanceData))
    {
        MiddleHighProcessData* current = pMiddleHigh;
        IAnimationStanceData* previous = current->spStanceData;
        IAnimationStanceData* incoming = spstanceData;
        if (incoming != previous)
        {
            if (incoming != 0)
                _InterlockedIncrement(reinterpret_cast<long*>(&incoming->uiRefCount));
            current->spStanceData = incoming;
            if (previous != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&previous->uiRefCount)) == 0)
                previous->unk00(1);
        }
    }
    else
    {
        MiddleHighProcessData* current = pMiddleHigh;
        IAnimationStanceData* previous = current->spStanceData;
        if (previous != 0)
        {
            current->spStanceData = 0;
            if (_InterlockedDecrement(reinterpret_cast<long*>(&previous->uiRefCount)) == 0)
                previous->unk00(1);
        }
    }

    if (original != pMiddleHigh->spStanceData)
        AIProcess_GenerateStanceData(this, arActor);

    if (original != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&original->uiRefCount)) == 0)
        original->unk00(1);

    IAnimationStanceData* local = spstanceData;
    if (local != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&local->uiRefCount)) == 0)
        local->unk00(1);
}
}   // namespace ns_AIProcess_SetupSubgraphData

// @f4 0x140e72820  game/ai/AIProcess_MiddleHigh.cpp:2234
namespace ns_AIProcess_GetStanceData {
// src: RTTI
class IAnimationStanceData
{
public:
    virtual ~IAnimationStanceData() throw();

    long refCount;  // src: Intrusive reference count used by stance data owners.
};

// src: PC_PDB_2019 0x140e72820
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr) throw()
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    template <class T>
    static void Release(T* ptr) throw()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

// src: PC_PDB_2019 0x140e72820
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(nullptr) {}

    BSTSmartPointer(const BSTSmartPointer& other) throw()
    {
        T* ptr = other.pPtr;
        pPtr = ptr;
        RefCount::Acquire(ptr);
    }

    ~BSTSmartPointer() throw()
    {
        RefCount::Release(pPtr);
    }

    BSTSmartPointer& operator=(BSTSmartPointer&& other) throw()
    {
        if (pPtr != other.pPtr)
        {
            T* previous = pPtr;
            pPtr = other.pPtr;
            other.pPtr = previous;
        }
        return *this;
    }

    operator bool() const throw() { return pPtr != nullptr; }

private:
    T* pPtr;
};

class MiddleLowProcessData;

// src: PC_PDB_2019 0x140e72820
struct MiddleHighProcessData
{
    std::aligned_storage<0x350, 8>::type precedingProcessData;  // src: Opaque layout before the stance data member.
    BSTSmartPointer<IAnimationStanceData> spStanceData;  // src: Stance data retrieved by AIProcess.
};

// src: PC_PDB_2019 0x140e72820
class AIProcess
{
public:
    bool GetStanceData(BSTSmartPointer<IAnimationStanceData>& arspStanceData) const throw();

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e72820
bool AIProcess::GetStanceData(BSTSmartPointer<IAnimationStanceData>& arspStanceData) const throw()
{
    arspStanceData = pMiddleHigh
        ? BSTSmartPointer<IAnimationStanceData>(pMiddleHigh->spStanceData)
        : BSTSmartPointer<IAnimationStanceData>();
    return static_cast<bool>(arspStanceData);
}
}   // namespace ns_AIProcess_GetStanceData

// @f4 0x140e728f0  game/ai/AIProcess_MiddleHigh.cpp:2243
namespace ns_AIProcess_GetNodeLocationData {
struct Entry
{
    uint32_t key;
    uint32_t field04;
    uint64_t field08;
    int64_t field10;
    uint64_t field18;
    uint64_t field20;
};

struct MiddleHighProcessData
{
    uint64_t InventoryEventSource_mLock;
    uint64_t InventoryEventSource_pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk50;
    uint64_t unk48;
    uint64_t spPoseBound;
    uint64_t RunOncePackage_PackageLock;
    uint64_t RunOncePackage_pPackage;
    uint64_t RunOncePackage_pData;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t DeadDetectList_pBuffer;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t RefListChairBed_m_item;
    uint64_t RefListChairBed_m_pkNext;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t spAnimResponse;
    uint64_t CommandedActorsA_pBuffer;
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
    uint64_t pWeaponBone;
    uint64_t pHeadNode;
    uint64_t pTorsoNode;
    uint64_t pFaceTargetSourceNode;
    uint64_t pFaceNodeSkinned;
    uint64_t pLightingProperty;
    uint64_t pListItemstoEquipUnequip;
    uint64_t pLastHitData;
    uint64_t pHeadDeferredHideLimb;
    uint64_t ActiveEffects_DataA_pBuffer;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t spAnimationGraphManager;
    uint64_t pAnimationVariableCache;
    uint64_t SubGraphIdleManagerRootA_pBuffer;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t EquippedItemsLock;
    uint64_t EquippedItems_pBuffer;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t ClothExtraDataCacheA_pBuffer;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t SubGraphHandleA_pBuffer;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t spStanceData;
    Entry* NodeLocationArray_pBuffer;
    uint64_t unk360;
    uint32_t NodeLocationArray_iSize;
};

struct AIProcess
{
    uint64_t pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint64_t pHigh;
    uint32_t* AIProcess_GetNodeLocationData(uint32_t key);
};

uint32_t* AIProcess::AIProcess_GetNodeLocationData(uint32_t auiStanceKey)
{
    uint32_t* result = 0;
    MiddleHighProcessData* inner = this->pMiddleHigh;
    if (inner != 0)
    {
        uint32_t count = inner->NodeLocationArray_iSize;
        uint32_t found = UINT32_MAX;
        for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
        {
            if (auiStanceKey == inner->NodeLocationArray_pBuffer[i].key)
                found = i;
        }
        if (found < count)
            result = &inner->NodeLocationArray_pBuffer[found].field04;
    }
    return result;
}
}   // namespace ns_AIProcess_GetNodeLocationData

// @f4 0x140e72960  game/ai/AIProcess_MiddleHigh.cpp:2256
namespace ns_AIProcess_GetNodeLocationDataArray {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x358.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x358];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    Member* AIProcess_GetNodeLocationDataArray() const;
};

// The part's member, or the default when there is no part.
Member* AIProcess::AIProcess_GetNodeLocationDataArray() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_AIProcess_GetNodeLocationDataArray

// @f4 0x140e72980  game/ai/AIProcess_MiddleHigh.cpp:2264
// src: reasoned name — reads a paired response value from a per-form response table.
struct ResponseKey {
    uint8_t category;
    uint8_t subCategory;
};

struct ResponseRecord {
    uint32_t key;
    uint32_t weight;
};

struct ResponseBlock {
    ResponseRecord records[110]; // paired response records, 0x370 bytes
    float values[2];
};

struct ResponseTableHolder {
    void* unk00;
    ResponseBlock* block;
};

float GetCombatResponseValue(ResponseTableHolder* self, const ResponseKey* key)
{
    ResponseBlock* block = self->block;
    if (block) {
        const size_t index = (size_t)key->category * 2 + (size_t)key->subCategory;
        return block->values[index];
    }
    return 0.0f;
}

// @f4 0x140e729b0  game/ai/AIProcess_MiddleHigh.cpp:2271
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset3A0(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[232];
    }
    return 0.0f;
}

// @f4 0x140e729d0  game/ai/AIProcess_MiddleHigh.cpp:2277
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B9(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1209]) {
        return true;
    }
    return false;
}

// @f4 0x140e729f0  game/ai/AIProcess_MiddleHigh.cpp:2282
namespace ns_AIProcess_ClearQueuedModifyInitialAnimationPose {
// The part's setting at +0x4b9.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4b9];
    uint8_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_ClearQueuedModifyInitialAnimationPose();
};

// Sets the part's setting to 0, if there is a part.
void AIProcess::AIProcess_ClearQueuedModifyInitialAnimationPose()
{
    if (pMiddleHigh)
        pMiddleHigh->setting = 0;
}
}   // namespace ns_AIProcess_ClearQueuedModifyInitialAnimationPose

// @f4 0x140e72a10  game/ai/AIProcess_MiddleHigh.cpp:2288
namespace ns_AIProcess_GetAvoidPlayer {
class MiddleHighProcessData;
struct AIProcess
{
    uint8_t unk00[0x8];
    MiddleHighProcessData* pMiddleHigh;
};

struct DataStruct
{
    uint8_t unk00[0x4ba];
    uint8_t flag;
};

extern "C" bool AIProcess_GetAvoidPlayer(const AIProcess* self)
{
    DataStruct* data = (DataStruct*)self->pMiddleHigh;
    if (data != nullptr)
    {
        if (data->flag == 0)
        {
            return false;
        }
    }

    return true;
}
}   // namespace ns_AIProcess_GetAvoidPlayer

// @f4 0x140e72a30  game/ai/AIProcess_MiddleHigh.cpp:2293
namespace ns_AIProcess_SetAvoidPlayer {
// The part's byte setting at +0x4ba.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4ba];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetAvoidPlayer(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetAvoidPlayer(bool abValue)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abValue;
}
}   // namespace ns_AIProcess_SetAvoidPlayer

// @f4 0x140e72a50  game/ai/AIProcess_MiddleHigh.cpp:2341
namespace ns_AIProcess_ForceWeaponDrawnSheathed {
struct AIProcess;
struct Actor;
struct Object3;
struct BipedAnim;
struct NiAVObject;

class MiddleHighProcessData;
struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh;
    void ForceWeaponDrawnSheathed(Object3* apArg2, Actor* apArg3);
};

struct Actor
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void* LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void* vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void* GetVisualsRace();
};

struct Object3
{
    BipedAnim* m0;
};

class NiNode;
struct BipedAnim
{
    uint8_t pad0[0x8];
    NiNode* pRoot;
};

struct NiAVObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void* vf45(unsigned char);
};

extern unsigned char FixedStrings_strLightOn[];
extern unsigned char FixedStrings_strNifRound[];
void* BipedAnim_GetBipedObjectEquipIndex(void*, void*, unsigned int);
void* ActorUtils_GetWeaponBoneName(void*, int);
void* AIProcess_GetCurrentAmmo(AIProcess*, int);
int AIProcess_GetCurrentAmmoCount(AIProcess*, int);
NiAVObject* BSUtilities_GetObjectByName(void*, void*, unsigned char, bool);

void AIProcess::ForceWeaponDrawnSheathed(Object3* aspBiped, Actor* apActor)
{
    int weaponEquipIndex;
    void* weaponBoneName;
    NiAVObject* weaponNode;
    BipedAnim* rootNode;
    NiAVObject* result2;
    bool value;

    if (pMiddleHigh != 0)
    {
        BipedAnim_GetBipedObjectEquipIndex(&weaponEquipIndex, apActor, 0);
        weaponBoneName = ActorUtils_GetWeaponBoneName(apActor->GetVisualsRace(), weaponEquipIndex);
        if (aspBiped->m0 != 0)
        {
            weaponNode = BSUtilities_GetObjectByName(aspBiped->m0->pRoot, weaponBoneName, 1, true);
        }
        else
        {
            weaponNode = 0;
        }
        rootNode = aspBiped->m0;
        if (rootNode == 0)
        {
            rootNode = (BipedAnim*)apActor->vf140();
        }
        else
        {
            rootNode = (BipedAnim*)rootNode->pRoot;
            if (rootNode == 0)
            {
                rootNode = (BipedAnim*)apActor->vf140();
            }
        }
        if (weaponNode != 0 && rootNode != 0)
        {
            result2 = BSUtilities_GetObjectByName(rootNode, FixedStrings_strNifRound, 1, true);
            if (result2 != 0)
            {
                if (AIProcess_GetCurrentAmmo(this, weaponEquipIndex) == 0 || AIProcess_GetCurrentAmmoCount(this, weaponEquipIndex) == 0)
                {
                    value = true;
                }
                else
                {
                    value = false;
                }
                result2->vf45(value);
            }
            result2 = BSUtilities_GetObjectByName(rootNode, FixedStrings_strLightOn, 1, true);
            if (result2 != 0)
            {
                result2->vf45(1);
            }
        }
    }
}
}   // namespace ns_AIProcess_ForceWeaponDrawnSheathed

// @f4 0x140e72b90  game/ai/AIProcess_MiddleHigh.cpp:2426
namespace ns_AIProcess_GetRunOncePackage_AIProcess_MiddleHigh {
class MiddleHighProcessData;
struct AIProcess
{
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
};

struct DataStruct
{
    uint8_t unk00[0x68];
    void* unk68;
};

extern "C" void* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(const AIProcess* self)
{
    void* data_ptr = self->pMiddleHigh;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk68;
    }

    return nullptr;
}
}   // namespace ns_AIProcess_GetRunOncePackage_AIProcess_MiddleHigh

// @f4 0x140e72bb0  game/ai/AIProcess_MiddleHigh.cpp:2432
namespace ns_AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2 {
class MiddleHighProcessData;
struct AIProcess
{
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
};

struct DataStruct
{
    uint8_t unk00[0x68];
    void* unk68;
};

extern "C" void* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* self)
{
    void* data_ptr = self->pMiddleHigh;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk68;
    }

    return nullptr;
}
}   // namespace ns_AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2

// @f4 0x140e72bd0  game/ai/AIProcess_MiddleHigh.cpp:2439
uint64_t TESPackage_ComputeInitialTarget(uint64_t, uint64_t);
uint64_t ActorPackage_InitFromPackage(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t AIProcess_ClearMovementStopped(uint64_t);
uint64_t AIProcess_ClearRunOncePackage(uint64_t, uint64_t);
uint64_t AIProcess_ClearTarget(uint64_t);

void AIProcess_SetRunOncePackage(uint64_t self, uint64_t apPack, uint64_t apActor)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value1 == 0)) {
        if (!(apPack != 0)) {
            const uint64_t callResult1 = AIProcess_ClearRunOncePackage(self, apActor);
            const uint64_t callResult2 = AIProcess_ClearTarget(self);
            const uint64_t callResult3 = AIProcess_ClearMovementStopped(self);
            return;
        }
        const uint64_t callResult1 = TESPackage_ComputeInitialTarget(apPack, apActor);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t callResult2 = ActorPackage_InitFromPackage((value3 + 0x60), apPack, callResult1, apActor);
        const uint64_t callResult3 = AIProcess_ClearMovementStopped(self);
        return;
    }
    return;
}

// @f4 0x140e72c50  game/ai/AIProcess_MiddleHigh.cpp:2458
namespace ns_AIProcess_ClearRunOncePackage {
struct AIProcess;
struct MiddleHighProcessData;

struct AIProcess
{
    void ClearRunOncePackage(void*);

    uint8_t unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;
};

struct MiddleHighProcessData
{
    uint8_t unknown000[0x60];
    uint8_t unknown060[0x8];
    int64_t RunOncePackage_pPackage;
};

void ActorPackage_Clear(uint8_t*, void*);  // ActorPackage::Clear (src: PDB 1.10.155)
void AIProcess_SetupNewPackage(AIProcess*);  // AIProcess::SetupNewPackage (src: PDB 1.10.155)
void AIProcess_SetEvalTimer(AIProcess*, float);  // AIProcess::SetEvalTimer (src: PDB 1.10.155)
void AIProcess_SetProcedureEvalTimer(AIProcess*, float);  // AIProcess::SetProcedureEvalTimer (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::ClearRunOncePackage(void* arActor)
{
    MiddleHighProcessData* entry;
    int64_t value;

    entry = this->pMiddleHigh;
    if (entry != 0)
    {
        value = entry->RunOncePackage_pPackage;
        ActorPackage_Clear(entry->unknown060, arActor);
        AIProcess_SetEvalTimer(this, 0.0);
        AIProcess_SetProcedureEvalTimer(this, 0.0);
        if (value != 0)
        {
            AIProcess_SetupNewPackage(this);
            return;
        }
    }
}
}   // namespace ns_AIProcess_ClearRunOncePackage

// @f4 0x140e72cb0  game/ai/AIProcess_MiddleHigh.cpp:2477
namespace ns_AIProcess_SetRunOnceProcedureIndex {
// The part's setting at +0x7c.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x7c];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetRunOnceProcedureIndex(int value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetRunOnceProcedureIndex(int aiNewIndex)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = aiNewIndex;
}
}   // namespace ns_AIProcess_SetRunOnceProcedureIndex

// @f4 0x140e72cd0  game/ai/AIProcess_MiddleHigh.cpp:2483
namespace ns_AIProcess_GetRunOnceProcedureIndex {
struct AIProcess {
    char m_pad_0x0[0x8];
    char* pMiddleHigh;
    int GetRunOnceProcedureIndex();
};

int AIProcess::GetRunOnceProcedureIndex() { return pMiddleHigh ? *(int*)(pMiddleHigh + 0x7c) : 0; }
}   // namespace ns_AIProcess_GetRunOnceProcedureIndex

// @f4 0x140e72cf0  game/ai/AIProcess_MiddleHigh.cpp:2489
struct AIProcess_AddToRunOnceProcedureIndex_Data
{
    uint8_t unk00[0x7c];
    int32_t total; // 0x7c
};

// Reasoned: adds to the total of the optional data at 0x08.
struct AIProcess_AddToRunOnceProcedureIndex_Owner
{
    void AIProcess_AddToRunOnceProcedureIndex(int32_t amount);

    uint64_t            unk00;
    AIProcess_AddToRunOnceProcedureIndex_Data* data; // 0x08
};

void AIProcess_AddToRunOnceProcedureIndex_Owner::AIProcess_AddToRunOnceProcedureIndex(int32_t amount)
{
    if (data)
        data->total += amount;
}

// @f4 0x140e72d10  game/ai/AIProcess_MiddleHigh.cpp:2495
namespace ns_AIProcess_GetRunOncePackageInstanceData {
// The part's value at +0x70.  src: reasoned name
class ActorPackageData;
struct MiddleHighProcessData {
    char unknown000[0x70];
    ActorPackageData* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    ActorPackageData* AIProcess_GetRunOncePackageInstanceData() const;
};

// The part's value, or null when there is no part.
ActorPackageData* AIProcess::AIProcess_GetRunOncePackageInstanceData() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetRunOncePackageInstanceData

// @f4 0x140e72d30  game/ai/AIProcess_MiddleHigh.cpp:2501
namespace ns_AIProcess_GetActorPackageThatIsRunning {
class MiddleHighProcessData;
struct AIProcess
{
    uint8_t unk00[0x8];
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unk10[0x8];
    void* CurrentPackage_PackageLock;
};

struct SubObject
{
    uint8_t unk00[0x68];
    uint64_t unk68;
};

extern "C" void* AIProcess_GetActorPackageThatIsRunning(AIProcess* self)
{
    void* ptr = self->pMiddleHigh;

    if (ptr != nullptr)
    {
        SubObject* sub = (SubObject*)ptr;
        if (sub->unk68 != 0)
        {
            return (void*)((uintptr_t)ptr + 0x60);
        }
    }

    return (void*)((uintptr_t)self + 0x18);
}
}   // namespace ns_AIProcess_GetActorPackageThatIsRunning

// @f4 0x140e72d50  game/ai/AIProcess_MiddleHigh.cpp:2507
namespace ns_AIProcess_GetCharController {
// The part's value at +0x3e0.  src: reasoned name
class bhkCharacterController;
struct MiddleHighProcessData {
    char unknown000[0x3e0];
    bhkCharacterController* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    bhkCharacterController* AIProcess_GetCharController() const;
};

// The part's value, or null when there is no part.
bhkCharacterController* AIProcess::AIProcess_GetCharController() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetCharController

// @f4 0x140e72d70  game/ai/AIProcess_MiddleHigh.cpp:2536
namespace ns_AIProcess_SetCharController {
struct AIProcess;
struct MiddleHighProcessData;
struct Object3;
struct NiRefObject;
struct bhkCharacterController;

struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh; // +0x8
    void SetCharController(Object3* apArg2);
};

struct MiddleHighProcessData
{
    uint8_t pad0[0x3e0];
    bhkCharacterController* spCharController_m_pObject; // +0x3e0
};

struct Object3
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};

struct bhkCharacterController
{
    virtual void vf0();
    virtual void DeleteThis(Object3*, void*);
    int m_uiRefCount; // +0x8
};

void AIProcess::SetCharController(Object3* apControl)
{
    if (pMiddleHigh != 0 && (void*)pMiddleHigh->spCharController_m_pObject != apControl->m0)
    {
        void* value4 = apControl->m0;
        MiddleHighProcessData* value5 = pMiddleHigh;
        bhkCharacterController* value6 = pMiddleHigh->spCharController_m_pObject;
        if (apControl->m0 != 0)
        {
            void* value = pMiddleHigh;
            void* value2 = pMiddleHigh->spCharController_m_pObject;
            void* value3 = apControl->m0;
            _InterlockedIncrement((long*)&apControl->m0->m_uiRefCount);
            value4 = value3;
            value5 = (MiddleHighProcessData*)value;
            value6 = (bhkCharacterController*)value2;
        }
        value5->spCharController_m_pObject = (bhkCharacterController*)value4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m_uiRefCount);
            if (count0 == 0)
            {
                value6->DeleteThis(apControl, value5);
            }
        }
    }
    if (apControl->m0 != 0)
    {
        NiRefObject* value8 = apControl->m0;
        if (_InterlockedDecrement((long*)&apControl->m0->m_uiRefCount) == 0)
        {
            value8->vf1();
        }
    }
}
}   // namespace ns_AIProcess_SetCharController

// @f4 0x140e72de0  game/ai/AIProcess_MiddleHigh.cpp:2527
namespace ns_AIProcess_SetRagdollPenetrationUtil {
struct bhkRagdollPenetrationUtil
{
    virtual void unk00(int flags) = 0;

    long uiRefCount;
};

class MiddleHighProcessData;
struct AIProcess
{
    uint64_t pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    void SetRagdollPenetrationUtil(bhkRagdollPenetrationUtil** source);
};

struct Container
{
    char unk000[0x3e8];
    bhkRagdollPenetrationUtil* item;
};

void AIProcess::SetRagdollPenetrationUtil(bhkRagdollPenetrationUtil** arRagdollPen)
{
    Container* container = (Container*)pMiddleHigh;
    if (container == 0)
        return;

    bhkRagdollPenetrationUtil* incoming = *arRagdollPen;
    bhkRagdollPenetrationUtil* previous = container->item;
    if (incoming == previous)
        return;

    if (incoming != 0)
        _InterlockedIncrement(&incoming->uiRefCount);

    container->item = incoming;

    if (previous != 0 && _InterlockedDecrement(&previous->uiRefCount) == 0)
        previous->unk00(1);
}
}   // namespace ns_AIProcess_SetRagdollPenetrationUtil

// @f4 0x140e72ea0  game/ai/AIProcess_MiddleHigh.cpp:2955
namespace ns_AIProcess_ProcessGetUpOneHour {
struct AIProcess_ProcessGetUpOneHour_Target;
void Actor_StopInteractingQuick(AIProcess_ProcessGetUpOneHour_Target* target, bool a, bool b, bool c);

// Reasoned: refreshes the target fully when there is data (0x08).
class MiddleHighProcessData;
struct AIProcess
{
    void AIProcess_ProcessGetUpOneHour(AIProcess_ProcessGetUpOneHour_Target* target);

    uint64_t pMiddleLow;
    MiddleHighProcessData*    pMiddleHigh; // 0x08
};

void AIProcess::AIProcess_ProcessGetUpOneHour(AIProcess_ProcessGetUpOneHour_Target* apActor)
{
    if (pMiddleHigh)
    {
        bool all = true;
        Actor_StopInteractingQuick(apActor, all, all, all);
    }
}
}   // namespace ns_AIProcess_ProcessGetUpOneHour

// @f4 0x140e73370  game/ai/AIProcess_MiddleHigh.cpp:3083
namespace ns_AIProcess_AlignToFurnitureAndAddPostAnimSitSleep {
extern "C" void* pPlayer_2;
extern "C" bool PlayerCharacter_IsSleepingorResting(void* self);
extern "C" void Actor_StopInteractingQuick(void* self, uint8_t a, uint8_t b, uint8_t c);
extern "C" bool AIProcess_SitOrSleep(void* self, void* arg);

struct AIProcess {
    uint8_t unk00[8];
    uint8_t* pMiddleHigh;
};

extern "C" void AIProcess_AlignToFurnitureAndAddPostAnimSitSleep(AIProcess* self, void* arActor)
{
    if (!PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
        uint8_t* p = self->pMiddleHigh;
        if (p != nullptr) {
            if (*reinterpret_cast<int*>(p + 0x478) == -1) {
                Actor_StopInteractingQuick(arActor, 1, 1, 1);
                return;
            }
            if (!AIProcess_SitOrSleep(self, arActor)) {
                uint8_t* q = self->pMiddleHigh;
                if (q != nullptr) {
                    *reinterpret_cast<uint16_t*>(q + 0x494) = 0;
                }
            }
        }
    }
}
}   // namespace ns_AIProcess_AlignToFurnitureAndAddPostAnimSitSleep

// @f4 0x140e73400  game/ai/AIProcess_MiddleHigh.cpp:3106
namespace ns_AIProcess_ShouldDisableCharController {
extern "C" bool TESObjectREFR_IsPerch(void* self);
extern "C" bool TESObjectREFR_IsFurniture(void* self);
extern "C" void* TESFurniture_GetMarker(void* self, uint32_t a);

class MiddleHighProcessData;
struct AIProcess {
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
};

class TESBoundObject;
struct TESObjectREFR {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
};

extern "C" bool AIProcess_ShouldDisableCharController(const AIProcess* self, TESObjectREFR* apFurnitureRef, uint32_t aiFurnitureNum)
{
    if (self->pMiddleHigh == nullptr || apFurnitureRef == nullptr) {
        return false;
    }
    bool di = TESObjectREFR_IsPerch(apFurnitureRef);
    void* rcx;
    if (TESObjectREFR_IsFurniture(apFurnitureRef)) {
        rcx = apFurnitureRef->data_pObjectReference;
    } else {
        rcx = nullptr;
    }
    if (!di) {
        if (rcx == nullptr) {
            return false;
        }
        if (TESFurniture_GetMarker(rcx, aiFurnitureNum) == nullptr) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_AIProcess_ShouldDisableCharController

// @f4 0x140e738c0  game/ai/AIProcess_MiddleHigh.cpp:3458
namespace ns_AIProcess_ResetPackageIdleTimer {
// The part's setting at +0x420.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x420];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_ResetPackageIdleTimer();
};

// Sets the part's setting to 0, if there is a part.
void AIProcess::AIProcess_ResetPackageIdleTimer()
{
    if (pMiddleHigh)
        pMiddleHigh->setting = 0;
}
}   // namespace ns_AIProcess_ResetPackageIdleTimer

// @f4 0x140e738e0  game/ai/AIProcess_MiddleHigh.cpp:3655
struct AIProcess_IsRunningRunOnce_Data
{
    uint8_t unk00[0x68];
    void*   value; // 0x68
};

// Reasoned: whether the data (0x08) has a value (0x68).
struct AIProcess_IsRunningRunOnce_Object
{
    bool AIProcess_IsRunningRunOnce() const;

    uint64_t            unk00;
    AIProcess_IsRunningRunOnce_Data* data; // 0x08
};

bool AIProcess_IsRunningRunOnce_Object::AIProcess_IsRunningRunOnce() const
{
    void* value = data ? data->value : NULL;
    return value != NULL;
}

// @f4 0x140e73910  game/ai/AIProcess_MiddleHigh.cpp:3661
namespace ns_AIProcess_GetLastIdlePlayed {
// The part's value at +0x3f8.  src: reasoned name
class TESIdleForm;
struct MiddleHighProcessData {
    char unknown000[0x3f8];
    TESIdleForm* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    TESIdleForm* AIProcess_GetLastIdlePlayed() const;
};

// The part's value, or null when there is no part.
TESIdleForm* AIProcess::AIProcess_GetLastIdlePlayed() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetLastIdlePlayed

// @f4 0x140e73930  game/ai/AIProcess_MiddleHigh.cpp:3667
namespace ns_AIProcess_SetLastIdlePlayed {
// The part's setting at +0x3f8.  src: reasoned name
class TESIdleForm;
struct MiddleHighProcessData {
    char unknown000[0x3f8];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetLastIdlePlayed(TESIdleForm* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetLastIdlePlayed(TESIdleForm* apIdle)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = apIdle;
}
}   // namespace ns_AIProcess_SetLastIdlePlayed

// @f4 0x140e73950  game/ai/AIProcess_MiddleHigh.cpp:3684
namespace ns_AIProcess_GetActiveEffectList {
// src: reasoned name
struct ActiveEffectList {
    char unknown000[1];
};

// The part's member at +0x238.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x238];
    ActiveEffectList member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    ActiveEffectList* AIProcess_GetActiveEffectList() const;
};

// The part's member, or the default when there is no part.
ActiveEffectList* AIProcess::AIProcess_GetActiveEffectList() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_AIProcess_GetActiveEffectList

// @f4 0x140e73970  game/ai/AIProcess_MiddleHigh.cpp:3690
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset428(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[266];
    }
    return 0.0f;
}

// @f4 0x140e73990  game/ai/AIProcess_MiddleHigh.cpp:3696
namespace ns_AIProcess_SetDesiredSpeed {
// AIProcess_SetDesiredSpeed: sets the float at +0x428 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    float    value;  // 428
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetDesiredSpeed(float a_value);
};

void AIProcess::AIProcess_SetDesiredSpeed(float afSpeedC)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afSpeedC;
    }
}
}   // namespace ns_AIProcess_SetDesiredSpeed

// @f4 0x140e739b0  game/ai/AIProcess_MiddleHigh.cpp:3702
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset42C(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[267];
    }
    return 0.0f;
}

// @f4 0x140e739d0  game/ai/AIProcess_MiddleHigh.cpp:3708
namespace ns_AIProcess_SetAnimationSpeed {
// AIProcess_SetAnimationSpeed: sets the float at +0x42C of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint32_t fDesiredSpeed;  // 428
    float    value;  // 42C
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetAnimationSpeed(float a_value);
};

void AIProcess::AIProcess_SetAnimationSpeed(float afSpeedC)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afSpeedC;
    }
}
}   // namespace ns_AIProcess_SetAnimationSpeed

// @f4 0x140e739f0  game/ai/AIProcess_MiddleHigh.cpp:3715
namespace ns_AIProcess_GetMovementRotation {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0xb8.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0xb8];
    NiPoint3 member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    NiPoint3* AIProcess_GetMovementRotation() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_GetMovementRotation() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_GetMovementRotation

// @f4 0x140e73a10  game/ai/AIProcess_MiddleHigh.cpp:3721
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetC0(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[48];
    }
    return 0.0f;
}

// @f4 0x140e73a30  game/ai/AIProcess_MiddleHigh.cpp:3727
namespace ns_AIProcess_SetDirection {
// AIProcess_SetDirection: sets the float at +0xC0 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    float    value;  // C0
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetDirection(float a_value);
};

void AIProcess::AIProcess_SetDirection(float afDirectionC)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afDirectionC;
    }
}
}   // namespace ns_AIProcess_SetDirection

// @f4 0x140e73a50  game/ai/AIProcess_MiddleHigh.cpp:3733
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetB8(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[46];
    }
    return 0.0f;
}

// @f4 0x140e73a70  game/ai/AIProcess_MiddleHigh.cpp:3739
namespace ns_AIProcess_SetPitch {
// AIProcess_SetPitch: sets the float at +0xB8 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    float    value;  // B8
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetPitch(float a_value);
};

void AIProcess::AIProcess_SetPitch(float afPitchC)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afPitchC;
    }
}
}   // namespace ns_AIProcess_SetPitch

// @f4 0x140e73a90  game/ai/AIProcess_MiddleHigh.cpp:3745
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetBC(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[47];
    }
    return 0.0f;
}

// @f4 0x140e73ab0  game/ai/AIProcess_MiddleHigh.cpp:3751
void AIProcess_SetRoll(void *object, float value) {
  char *bytes = static_cast<char *>(object);
  void *nested = *reinterpret_cast<void **>(bytes + 8);
  if (nested) {
    *reinterpret_cast<float *>(static_cast<char *>(nested) + 0xbc) = value;
  }
}

// @f4 0x140e73ad0  game/ai/AIProcess_MiddleHigh.cpp:3757
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetCC(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[51];
    }
    return 0.0f;
}

// @f4 0x140e73af0  game/ai/AIProcess_MiddleHigh.cpp:3763
namespace ns_AIProcess_SetHeadingRotationSpeed {
// AIProcess_SetHeadingRotationSpeed: sets the float at +0xCC of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint32_t RotationSpeed_y;  // C8
    float    value;  // CC
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetHeadingRotationSpeed(float a_value);
};

void AIProcess::AIProcess_SetHeadingRotationSpeed(float afRotationSpeedC)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afRotationSpeedC;
    }
}
}   // namespace ns_AIProcess_SetHeadingRotationSpeed

// @f4 0x140e73b10  game/ai/AIProcess_MiddleHigh.cpp:3770
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetC4(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[49];
    }
    return 0.0f;
}

// @f4 0x140e73b30  game/ai/AIProcess_MiddleHigh.cpp:3776
namespace ns_AIProcess_SetPitchRotationSpeed {
struct MiddleHighProcessData
{
    char pad00[0xC4];
    float RotationSpeed_x;            // 0xC4
};

struct AIProcess
{
    char pad00[8];
    MiddleHighProcessData* pMiddleHigh;   // 0x08
    void SetPitchRotationSpeed(float value);
};

void AIProcess::SetPitchRotationSpeed(float afRotationSpeedC)
{
    if (pMiddleHigh)
        pMiddleHigh->RotationSpeed_x = afRotationSpeedC;
}
}   // namespace ns_AIProcess_SetPitchRotationSpeed

// @f4 0x140e73b50  game/ai/AIProcess_MiddleHigh.cpp:3785
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8OffsetC8(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[50];
    }
    return 0.0f;
}

// @f4 0x140e73b70  game/ai/AIProcess_MiddleHigh.cpp:3794
namespace ns_AIProcess_SetRollRotationSpeed {
// AIProcess_SetRollRotationSpeed: sets the float at +0xC8 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    float    value;  // C8
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetRollRotationSpeed(float a_value);
};

void AIProcess::AIProcess_SetRollRotationSpeed(float afRotationSpeedC)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afRotationSpeedC;
    }
}
}   // namespace ns_AIProcess_SetRollRotationSpeed

// @f4 0x140e73b90  game/ai/AIProcess_MiddleHigh.cpp:3808
namespace ns_AIProcess_SetEating {
// The part's byte setting at +0x4ab.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4ab];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetEating(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetEating(bool abEating)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abEating;
}
}   // namespace ns_AIProcess_SetEating

// @f4 0x140e73bb0  game/ai/AIProcess_MiddleHigh.cpp:3801
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AB(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1195]) {
        return true;
    }
    return false;
}

// @f4 0x140e73bd0  game/ai/AIProcess_MiddleHigh.cpp:3821
namespace ns_AIProcess_SetFleeing {
// The part's byte setting at +0x4af.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4af];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetFleeing(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetFleeing(bool abFleeing)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abFleeing;
}
}   // namespace ns_AIProcess_SetFleeing

// @f4 0x140e73bf0  game/ai/AIProcess_MiddleHigh.cpp:3814
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AF(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1199]) {
        return true;
    }
    return false;
}

// @f4 0x140e73c10  game/ai/AIProcess_MiddleHigh.cpp:3877
namespace ns_AIProcess_KnockParalyze {
class AIProcess;
class BSAnimationGraphManager;
class BSFixedString;
class NiAVObject;
class TESBoundObject;
class TESObjectCELL;
class bhkWorld;
class hknpBSWorld;
struct MiddleLowProcessData;
struct MiddleHighProcessData;

enum SIT_SLEEP_STATE {
    kNotSittingOrSleeping
}; // src: reasoned name

enum KNOCK_STATE {
    kKnockNormal,
    kKnockOut = 3,
    kKnockQueued = 6
}; // src: reasoned name

// src: modding community
enum COL_LAYER {
    kLayerBiped = 8
};

namespace bhkUtilFunctions {
namespace AttachCollisionObjectsMassMode {
enum Enum {
    kRestoreMass = 1
}; // src: reasoned name
}
void SetLayerAndGroup(NiAVObject* object, COL_LAYER layer, unsigned int group);
void AttachCollisionObjects(NiAVObject* object, AttachCollisionObjectsMassMode::Enum massMode);
}

// src: PC_PDB_2019 0x140d961b0
class CFilter {
public:
    unsigned short GetGroup() const { return group; }

private:
    unsigned short layerAndFlags;
    unsigned short group;
};

// src: RTTI
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

private:
    long refCount;
};

// src: RTTI
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    void Reset() {
        T* object = pointer;
        if (object) {
            object->DecRef();
        }
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI
namespace RagdollSystemUtils {
struct SetPhysicsWorldFunctor {
    bhkWorld* world;
    bool defer;
};
struct AddRagdollToWorldFunctor { bool added; };
struct UpdateRagdollConstraints { bool updated; };
struct RemoveAttachmentsFromWorldFunctor { bool removed; };
struct RestoreOriginalMassInRagdollFunctor { bool restored; };
}

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& functor);
};

// src: RTTI
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual bool GetGraphVariableImpl(const BSFixedString& name, int& value) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& name, float& value) const;
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& manager) const;

    template <class Functor>
    void ForEachAnimationGraph(Functor& functor) {
        BSTSmartPointer<BSAnimationGraphManager> manager;
        if (GetAnimationGraphManagerImpl(manager)) {
            manager->ForEachAnimationGraph(functor);
        }
        manager.Reset();
    }
};

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: reasoned names from event source registration and notification
template <class Event>
class BSTEventSource {
    template <class Item>
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    SinkArray<BSTEventSink<Event>*> sinks;
    SinkArray<BSTEventSink<Event>*> pendingRegisters;
    SinkArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
struct BGSActorCellEvent;

// src: RTTI
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void Save();
    virtual void LoadHeader();
    virtual void Sort();
    virtual void CreateDuplicateForm();
    virtual bool AddChange(int changeFlags);

private:
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BSHandleRefObject : public BSIntrusiveRefCounted {};

// src: modding community
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<BGSActorCellEvent> {
public:
    virtual NiAVObject* Get3D() const;

    TESObjectCELL* parentCell;
    TESBoundObject* objectReference;
    NiPoint3 angle;
    NiPoint3 location;
    TESBoundObject* loadedData;
    void* extraList;
    LOADED_REF_DATA* inventoryList;
    BGSInventoryList* activationData;
    ExtraDataList* referenceLighting;
    void* referenceAnimation;
};


// src: RTTI
class ActorState {
public:
    virtual ~ActorState();
    virtual unsigned short DoGetMoveMode() const;
    virtual unsigned short DoGetMoveModeBits() const;
    virtual bool DoSetMoveMode(unsigned short mode);
    virtual bool DoSetMoveModeBits(unsigned short mode);
    virtual bool DoClearMoveModeBits(unsigned short mode);
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetMovementHeading() const;
    virtual void DoGetPathingLocation() const;
    virtual bool DoGetCurrentMaxSpeeds() const;
    virtual float DoGetMovementHeight() const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters() const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetFlightAngleGain() const;
    virtual bool DoCanRotate() const;
    virtual void DoGetFaceTargetSource() const;
    virtual bool DoShouldDecelerateToStop() const;
    virtual void DoGetMaxAngles() const;
    virtual void DoGetDirectionVector() const;
    virtual void DoGetDirectionAngles() const;
    virtual void DoGetRotation() const;
    virtual void DoGetTransform() const;
    virtual void DoGetCCRotation() const;
    virtual void DoGetCCTransform() const;
    virtual float DoGetMinSpeed() const;
    virtual float DoGetMaxSpeed() const;
    virtual void DoGetMaxRotationSpeed() const;
    virtual void DoGetCurrentWalkRunPercent() const;
    virtual bool SetWeaponMagicDrawn(bool drawn);
    virtual bool SetSneaking(bool sneaking);
    virtual bool SetInIronSightsImpl(bool inSights);
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE state);
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;

    KNOCK_STATE GetKnockState() const { return static_cast<KNOCK_STATE>(knockState); }
    void SetKnockState(KNOCK_STATE state) { knockState = static_cast<unsigned int>(state); }

private:
    unsigned int movementAndLifeState : 21;
    unsigned int knockState : 4;
    unsigned int combatState : 7;
    unsigned int additionalState;
};

struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;

// src: PC_PDB_2019 0x140e73c10
class Actor :
    public TESObjectREFR,
    public MagicTarget,
    public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>,
    public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>,
    public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>,
    public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor,
    public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent> {
public:
    void StopInteractingQuick(bool stopAnimation, bool clearInteraction, bool force);
    void InterruptCast(bool refund);
    CFilter GetCollisionFilter() const;
    NiAVObject* GetRoot3D() const;

    bool CanRagdoll() const { return canRagdoll; } // src: reasoned name

private:
    unsigned int actorFlags : 31;
    unsigned int canRagdoll : 1;
};

// src: PC_PDB_2019 0x140e73c10
class AIProcess {
public:
    void KnockParalyze(Actor& arActor);

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x1403b49a0
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

// src: reasoned names for the scene and simulation data owned by the physics world
class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkWorld {
public:
    hknpBSWorld* GetWorld() const { return world; }

private:
    virtual ~bhkWorld();

    void* scene;
    hkTaskQueue* collisionFilter;
    void* stepListeners;
    void* contactListeners;
    void* bodyListeners;
    hkbnpPhysicsInterface* worldOriginData;
    void* worldGravityData;
    void* systems;
    void* constraints;
    void* collisionObjects;
    void* worldSignals;
    hknpBSWorld* world;
};

struct KnockParalyzeEquippedItem;

extern "C" {
void AIProcess_ForEachEquippedItem_lambda_8f8fe562(AIProcess* process, unsigned char equipIndex, const KnockParalyzeEquippedItem& callback);
bool IAnimationGraphManagerHolder_SetGraphVariable_int(IAnimationGraphManagerHolder* holder, const BSFixedString& variable, int value);
void DoKnockAction(Actor& actor);
void hknpBSWorld_markForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForRead(hknpBSWorld* world);
extern const BSFixedString FixedStrings_strGetUpType;
}

extern "C" __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // Physics command deferral flag.

// src: reasoned name for the scoped Havok access mode
class PhysicsWorldLock {
public:
    enum Mode {
        kRead,
        kWrite,
        kDeferred
    };

    explicit PhysicsWorldLock(bhkWorld* wrapper, Mode access) : mode(access) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (wrapper) {
                world = wrapper->GetWorld();
                if (world) {
                    hknpBSWorld_markForWrite(world);
                }
            } else {
                world = nullptr;
            }
        } else {
            mode = kDeferred;
            world = nullptr;
        }
    }

    void Unlock() {
        if (world) {
            if (mode == kRead) {
                hknpBSWorld_unmarkForRead(world);
            } else {
                hknpBSWorld_unmarkForWrite(world);
            }
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: reasoned name for the equipped-item visitor's reference capture
struct KnockParalyzeEquippedItemState {
    bool alreadyProcessed;
};

struct KnockParalyzeEquippedItem {
    bool* alreadyProcessed;
};

// src: PC_PDB_2019 0x140e73c10
void AIProcess::KnockParalyze(Actor& arActor) {
    const KNOCK_STATE knockState = arActor.GetKnockState();
    if (pMiddleHigh && arActor.CanRagdoll() &&
        (knockState == kKnockNormal || knockState == kKnockQueued)) {
        if (arActor.DoGetSitSleepState() != kNotSittingOrSleeping) {
            arActor.StopInteractingQuick(true, true, false);
        }
        arActor.InterruptCast(false);

        KnockParalyzeEquippedItemState itemState = {};
        const KnockParalyzeEquippedItem visitEquippedItem = {&itemState.alreadyProcessed};
        AIProcess_ForEachEquippedItem_lambda_8f8fe562(this, 43, visitEquippedItem);
        arActor.AddChange(4);

        bhkWorld* world = arActor.parentCell ? arActor.parentCell->GetHavokWorld() : nullptr;
        RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc = {world, false};
        arActor.ForEachAnimationGraph(setWorldFunc);
        arActor.SetKnockState(kKnockOut);

        PhysicsWorldLock lock(world, PhysicsWorldLock::kWrite);
        const unsigned int group = arActor.GetCollisionFilter().GetGroup();
        bhkUtilFunctions::SetLayerAndGroup(arActor.TESObjectREFR::Get3D(), kLayerBiped, group);

        RagdollSystemUtils::AddRagdollToWorldFunctor addRagdollFunc = {false};
        arActor.ForEachAnimationGraph(addRagdollFunc);
        RagdollSystemUtils::UpdateRagdollConstraints updateRagdollConstraintsFunc = {false};
        arActor.ForEachAnimationGraph(updateRagdollConstraintsFunc);
        RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor removeAttachmentsFunc = {false};
        arActor.ForEachAnimationGraph(removeAttachmentsFunc);
        RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor restoreOriginalMassInRagdollFunc = {false};
        arActor.ForEachAnimationGraph(restoreOriginalMassInRagdollFunc);

        bhkUtilFunctions::AttachCollisionObjects(arActor.GetRoot3D(),
                                                bhkUtilFunctions::AttachCollisionObjectsMassMode::kRestoreMass);
        IAnimationGraphManagerHolder_SetGraphVariable_int(&arActor, FixedStrings_strGetUpType, 1);
        DoKnockAction(arActor);
        lock.Unlock();
    }
}
}   // namespace ns_AIProcess_KnockParalyze

// @f4 0x140e73f40  game/ai/AIProcess_MiddleHigh.cpp:3938
namespace ns_AIProcess_KnockExplosion {
class Actor;
struct NiPoint3
{
    float x;
    float y;
    float z;
};

extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueActorKnockExplosion(void* manager, void* a, float x, float y, float z, float w);

class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess
{
    void AIProcess_KnockExplosion(Actor* a, const NiPoint3& point, float w);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh; // 0x08
};

void AIProcess::AIProcess_KnockExplosion(Actor* apActor, const NiPoint3& aSourceLocation, float afMagnitude)
{
    if (pMiddleHigh)
    {
        TaskQueueInterface_QueueActorKnockExplosion(TaskQueueInterface_pInstance, apActor, aSourceLocation.x, aSourceLocation.y, aSourceLocation.z, afMagnitude);
    }
}
}   // namespace ns_AIProcess_KnockExplosion

// @f4 0x140e74710  game/ai/AIProcess_MiddleHigh.cpp:4188
namespace ns_AIProcess_GetUpFromKnock {
class AIProcess;
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(void* self, void* out);
extern "C" void DoGetUp(void* self, uint8_t flag);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" void AIProcess_GetUpFromKnock(AIProcess* self, uint8_t* obj)
{
    void** vtbl = *reinterpret_cast<void***>(obj + 0x48);
    void* result;
    uint8_t flag;
    flag = 0;
    result = nullptr;
    typedef bool (*Fn)(void*, void**);
    bool ok = reinterpret_cast<Fn>(vtbl[4])(obj + 0x48, &result);
    if (ok) {
        BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(result, &flag);
    }
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
    DoGetUp(obj, flag);
}
}   // namespace ns_AIProcess_GetUpFromKnock

// @f4 0x140e74920  game/ai/AIProcess_MiddleHigh.cpp:4431
struct AIProcess_Set3DUpdateFlag_Data
{
    uint8_t  unk000[0x496];
    uint16_t value; // 0x496
};

// Reasoned: updates the 16-bit value of the optional data at 0x8.
struct AIProcess_Set3DUpdateFlag_Owner
{
    void AIProcess_Set3DUpdateFlag(uint16_t v);

    uint8_t        unk00[0x8];
    AIProcess_Set3DUpdateFlag_Data* data; // 0x8
};

void AIProcess_Set3DUpdateFlag_Owner::AIProcess_Set3DUpdateFlag(uint16_t v)
{
    if (data)
        data->value |= v;
}

// @f4 0x140e74940  game/ai/AIProcess_MiddleHigh.cpp:4437
void AIProcess_Clear3DUpdateFlag(uint64_t self, uint64_t aeFlag)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value1 == 0)) {
        *reinterpret_cast<uint16_t*>(value1 + 0x496) = (*reinterpret_cast<const uint16_t*>(value1 + 0x496) & (~static_cast<uint16_t>(aeFlag)));
    }
}

// @f4 0x140e74960  game/ai/AIProcess_MiddleHigh.cpp:4443
struct AIProcess_ClearAll3DUpdateFlags_State
{
    uint8_t  unk000[0x496];
    uint16_t flags; // 0x496
};

// Reasoned: clears the state's flags (0x08 -> 0x496), if there is a state.
struct AIProcess_ClearAll3DUpdateFlags_Owner
{
    void AIProcess_ClearAll3DUpdateFlags();

    uint64_t             unk00;
    AIProcess_ClearAll3DUpdateFlags_State* state; // 0x08
};

void AIProcess_ClearAll3DUpdateFlags_Owner::AIProcess_ClearAll3DUpdateFlags()
{
    if (state)
        state->flags = 0;
}

// @f4 0x140e74980  game/ai/AIProcess_MiddleHigh.cpp:4449
struct AIProcess_Get3DUpdateFlag_State
{
    uint8_t  unk000[0x496];
    uint16_t flags; // 0x496
};

// Reasoned: whether the state (0x08) has any of the mask's flags.
struct AIProcess_Get3DUpdateFlag_Owner
{
    bool AIProcess_Get3DUpdateFlag(uint32_t mask) const;

    uint64_t             unk00;
    AIProcess_Get3DUpdateFlag_State* state; // 0x08
};

bool AIProcess_Get3DUpdateFlag_Owner::AIProcess_Get3DUpdateFlag(uint32_t mask) const
{
    if (state && (mask & state->flags))
        return true;
    return false;
}

// @f4 0x140e749a0  game/ai/AIProcess_MiddleHigh.cpp:4455
namespace ns_AIProcess_GetAll3DUpdateFlags {
class MiddleHighProcessData;
struct AIProcess
{
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
};

struct DataStruct
{
    uint8_t unk00[0x496];
    uint16_t unk496;
};

extern "C" uint16_t AIProcess_GetAll3DUpdateFlags(const AIProcess* self)
{
    void* data_ptr = self->pMiddleHigh;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk496;
    }

    return 0;
}
}   // namespace ns_AIProcess_GetAll3DUpdateFlags

// @f4 0x140e752d0  game/ai/AIProcess_MiddleHigh.cpp:6136
namespace ns_AIProcess_GetFurnitureIdle {
// The part's value at +0x3c0.  src: reasoned name
class TESIdleForm;
struct MiddleHighProcessData {
    char unknown000[0x3c0];
    TESIdleForm* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    const TESIdleForm* AIProcess_GetFurnitureIdle() const;
};

// The part's value, or null when there is no part.
const TESIdleForm* AIProcess::AIProcess_GetFurnitureIdle() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetFurnitureIdle

// @f4 0x140e752f0  game/ai/AIProcess_MiddleHigh.cpp:6141
namespace ns_AIProcess_SetFurnitureIdle {
// The part's setting at +0x3c0.  src: reasoned name
class TESIdleForm;
struct MiddleHighProcessData {
    char unknown000[0x3c0];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetFurnitureIdle(void* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetFurnitureIdle(void* apFurnitureIdle)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = apFurnitureIdle;
}
}   // namespace ns_AIProcess_SetFurnitureIdle

// @f4 0x140e75310  game/ai/AIProcess_MiddleHigh.cpp:4694
namespace ns_AIProcess_GetFurnitureMarkerID {
struct AIProcess {
    char m_pad_0x0[0x8];
    char* pMiddleHigh;
    int GetFurnitureMarkerID();
};

int AIProcess::GetFurnitureMarkerID() { return pMiddleHigh ? *(int*)(pMiddleHigh + 0x478) : -1; }
}   // namespace ns_AIProcess_GetFurnitureMarkerID

// @f4 0x140e75330  game/ai/AIProcess_MiddleHigh.cpp:4703
namespace ns_AIProcess_GetOccupiedFurnitureMarkerID {
struct AIProcess {
    char m_pad_0x0[0x8];
    char* pMiddleHigh;
    int GetOccupiedFurnitureMarkerID();
};

int AIProcess::GetOccupiedFurnitureMarkerID() { return pMiddleHigh ? *(int*)(pMiddleHigh + 0x47c) : -1; }
}   // namespace ns_AIProcess_GetOccupiedFurnitureMarkerID

// @f4 0x140e75350  game/ai/AIProcess_MiddleHigh.cpp:4710
namespace ns_AIProcess_SetFurnitureMarkerID {
class AIProcess;
struct TargetObject
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t unk_field_97;
    uint64_t unk_field_98;
    uint64_t unk_field_99;
    uint64_t unk_field_100;
    uint64_t unk_field_101;
    uint64_t unk_field_102;
    uint64_t unk_field_103;
    uint64_t unk_field_104;
    uint64_t unk_field_105;
    uint64_t unk_field_106;
    uint64_t unk_field_107;
    uint64_t unk_field_108;
    uint64_t unk_field_109;
    uint64_t unk_field_110;
    uint64_t unk_field_111;
    uint64_t unk_field_112;
    uint64_t unk_field_113;
    uint64_t unk_field_114;
    uint64_t unk_field_115;
    uint64_t unk_field_116;
    uint64_t unk_field_117;
    uint64_t unk_field_118;
    uint64_t unk_field_119;
    uint64_t unk_field_120;
    uint64_t unk_field_121;
    uint64_t unk_field_122;
    uint64_t unk_field_123;
    uint64_t unk_field_124;
    uint64_t unk_field_125;
    uint64_t unk_field_126;
    uint64_t unk_field_127;
    uint64_t unk_field_128;
    uint64_t unk_field_129;
    uint64_t unk_field_130;
    uint64_t unk_field_131;
    uint64_t unk_field_132;
    uint64_t unk_field_133;
    uint64_t unk_field_134;
    uint64_t unk_field_135;
    uint64_t unk_field_136;
    uint64_t unk_field_137;
    uint64_t unk_field_138;
    uint64_t unk_field_139;
    uint64_t unk_field_140;
    uint64_t unk_field_141;
    uint64_t unk_field_142;
    uint64_t unk_field_143;
    uint32_t unk478;
};

extern "C" void AIProcess_SetFurnitureMarkerID(AIProcess* rcx, uint32_t aiId)
{

    struct Container
    {
        uint64_t unk00;
        TargetObject* target;
    };

    Container* container = (Container*)rcx;
    TargetObject* target = container->target;

    if (target != nullptr)
    {
        target->unk478 = aiId;
    }
}
}   // namespace ns_AIProcess_SetFurnitureMarkerID

// @f4 0x140e75370  game/ai/AIProcess_MiddleHigh.cpp:4717
namespace ns_AIProcess_GetCurrentFurniture {
// name: callers IsCurrentFurnitureRef/Obj, CurrentFurnitureHasKeyword

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (returns the value at offset 0x3a4 of the object held at +8, or a global default)
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* self, uint32_t* out)
{
    char* obj = *(char**)((char*)self + 8);
    uint32_t* value;
    if (obj) {
        value = (uint32_t*)(obj + 0x3a4);
    } else {
        value = &BSUntypedPointerHandle_21_5_hNull;
    }
    *out = *value;
    return out;
}
}   // namespace ns_AIProcess_GetCurrentFurniture

// @f4 0x140e753a0  game/ai/AIProcess_MiddleHigh.cpp:4722
namespace ns_AIProcess_GetOccupiedFurniture {
// A 32-bit handle with a copy constructor.
struct Handle {
    uint32_t value;

    Handle(const Handle& other) : value(other.value) {}
};

extern const Handle BSUntypedPointerHandle_21_5_hNull;  // the empty handle

struct AIProcess {
    uint64_t pMiddleLow;
    char* pMiddleHigh;

    Handle AIProcess_GetOccupiedFurniture() const;
};

// AIProcess_GetOccupiedFurniture: the handle at +0x3a8 of the linked object, or the empty handle when nothing is linked.  src: reasoned name (placeholder kept)
Handle AIProcess::AIProcess_GetOccupiedFurniture() const
{
    const Handle* source = pMiddleHigh ? (const Handle*)(pMiddleHigh + 0x3a8) : &BSUntypedPointerHandle_21_5_hNull;
    return *source;
}
}   // namespace ns_AIProcess_GetOccupiedFurniture

// @f4 0x140e755e0  game/ai/AIProcess_MiddleHigh.cpp:4754
namespace ns_AIProcess_SetStartedFurnitureAnimation {
// The part's setting at +0x4b7.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4b7];
    uint8_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetStartedFurnitureAnimation();
};

// Sets the part's setting to 1, if there is a part.
void AIProcess::AIProcess_SetStartedFurnitureAnimation()
{
    if (pMiddleHigh)
        pMiddleHigh->setting = 1;
}
}   // namespace ns_AIProcess_SetStartedFurnitureAnimation

// @f4 0x140e75600  game/ai/AIProcess_MiddleHigh.cpp:4762
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B7(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1207]) {
        return true;
    }
    return false;
}

// @f4 0x140e75620  game/ai/AIProcess_MiddleHigh.cpp:4768
namespace ns_AIProcess_GetFurnitureEntryPosition {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0xdc.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0xdc];
    NiPoint3 member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    NiPoint3* AIProcess_GetFurnitureEntryPosition() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_GetFurnitureEntryPosition() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_GetFurnitureEntryPosition

// @f4 0x140e75640  game/ai/AIProcess_MiddleHigh.cpp:4773
void AIProcess_SetFurnitureEntryPosition(uint64_t self, uint64_t arPoint)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arPoint);
        *reinterpret_cast<uint32_t*>(value1 + 0xdc) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arPoint + 0x4);
        *reinterpret_cast<uint32_t*>(value1 + 0xe0) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arPoint + 0x8);
        *reinterpret_cast<uint32_t*>(value1 + 0xe4) = value6;
    }
}

// @f4 0x140e75670  game/ai/AIProcess_MiddleHigh.cpp:4787
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset418(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[262];
    }
    return 0.0f;
}

// @f4 0x140e75690  game/ai/AIProcess_MiddleHigh.cpp:4780
namespace ns_AIProcess_SetFurnitureEntryAngle {
// AIProcess_SetFurnitureEntryAngle: sets the float at +0x418 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    float    value;  // 418
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetFurnitureEntryAngle(float a_value);
};

void AIProcess::AIProcess_SetFurnitureEntryAngle(float afAngle)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afAngle;
    }
}
}   // namespace ns_AIProcess_SetFurnitureEntryAngle

// @f4 0x140e756b0  game/ai/AIProcess_MiddleHigh.cpp:4800
namespace ns_AIProcess_GetFurnitureEntryFootstepDeltaTarget {
extern "C" {
extern float real_bf800000;
}

struct MiddleHighProcessData {
    char precedingFields[0x41c];
    float fFurnitureEntryFootstepDeltaTarget;
};

class MiddleLowProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    float GetFurnitureEntryFootstepDeltaTarget();
};

// AIProcess_GetFurnitureEntryFootstepDeltaTarget: returns the owner's value, or a default when there is no owner.
float AIProcess::GetFurnitureEntryFootstepDeltaTarget()
{
    MiddleHighProcessData* owner = pMiddleHigh;
    if (owner)
        return owner->fFurnitureEntryFootstepDeltaTarget;
    return real_bf800000;
}
}   // namespace ns_AIProcess_GetFurnitureEntryFootstepDeltaTarget

// @f4 0x140e756e0  game/ai/AIProcess_MiddleHigh.cpp:4793
namespace ns_AIProcess_SetFurnitureEntryFootstepDeltaTarget {
// AIProcess_SetFurnitureEntryFootstepDeltaTarget: sets the float at +0x41C of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint32_t fFurnitureAngle;  // 418
    float    value;  // 41C
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetFurnitureEntryFootstepDeltaTarget(float a_value);
};

void AIProcess::AIProcess_SetFurnitureEntryFootstepDeltaTarget(float afNewTimeTargetC)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afNewTimeTargetC;
    }
}
}   // namespace ns_AIProcess_SetFurnitureEntryFootstepDeltaTarget

// @f4 0x140e75700  game/ai/AIProcess_MiddleHigh.cpp:4807
namespace ns_AIProcess_GetFurnitureSubgraphID {
struct AIProcess {
    uint64_t pMiddleLow;
    char* pMiddleHigh;
    bool GetFurnitureSubgraphID(void** result);
};

// AIProcess_GetFurnitureSubgraphID: copies the pointer at +0x470 of the linked object and reports whether it is set.  src: reasoned name (placeholder kept)
bool AIProcess::GetFurnitureSubgraphID(void** arFurnitureSubgraphID)
{
    if (pMiddleHigh)
        *arFurnitureSubgraphID = *(void**)(pMiddleHigh + 0x470);
    return pMiddleHigh && *arFurnitureSubgraphID;
}
}   // namespace ns_AIProcess_GetFurnitureSubgraphID

// @f4 0x140e75730  game/ai/AIProcess_MiddleHigh.cpp:4816
struct AIProcess_SetFurnitureSubgraphID_Struct
{
    uint64_t unk00;
    uint64_t* unk08;
};

extern "C" void AIProcess_SetFurnitureSubgraphID(AIProcess_SetFurnitureSubgraphID_Struct* self, uint64_t* val_rdx)
{
    uint64_t* r8 = self->unk08;

    if (r8 != nullptr)
    {
        uint64_t rax = *val_rdx;
        uint64_t* target = r8;
        target[0x470 / 8] = rax;
    }
}

// @f4 0x140e75750  game/ai/AIProcess_MiddleHigh.cpp:4823
namespace ns_AIProcess_GetFurnitureIndex {
struct AIProcess {
    char m_pad_0x0[0x8];
    char* pMiddleHigh;
    int GetFurnitureIndex();
};

int AIProcess::GetFurnitureIndex() { return pMiddleHigh ? *(int*)(pMiddleHigh + 0x478) : 0; }
}   // namespace ns_AIProcess_GetFurnitureIndex

// @f4 0x140e75770  game/ai/AIProcess_MiddleHigh.cpp:4829
namespace ns_AIProcess_SetFurnitureIndex {
class AIProcess;
struct TargetObject
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    uint64_t unk_field_97;
    uint64_t unk_field_98;
    uint64_t unk_field_99;
    uint64_t unk_field_100;
    uint64_t unk_field_101;
    uint64_t unk_field_102;
    uint64_t unk_field_103;
    uint64_t unk_field_104;
    uint64_t unk_field_105;
    uint64_t unk_field_106;
    uint64_t unk_field_107;
    uint64_t unk_field_108;
    uint64_t unk_field_109;
    uint64_t unk_field_110;
    uint64_t unk_field_111;
    uint64_t unk_field_112;
    uint64_t unk_field_113;
    uint64_t unk_field_114;
    uint64_t unk_field_115;
    uint64_t unk_field_116;
    uint64_t unk_field_117;
    uint64_t unk_field_118;
    uint64_t unk_field_119;
    uint64_t unk_field_120;
    uint64_t unk_field_121;
    uint64_t unk_field_122;
    uint64_t unk_field_123;
    uint64_t unk_field_124;
    uint64_t unk_field_125;
    uint64_t unk_field_126;
    uint64_t unk_field_127;
    uint64_t unk_field_128;
    uint64_t unk_field_129;
    uint64_t unk_field_130;
    uint64_t unk_field_131;
    uint64_t unk_field_132;
    uint64_t unk_field_133;
    uint64_t unk_field_134;
    uint64_t unk_field_135;
    uint64_t unk_field_136;
    uint64_t unk_field_137;
    uint64_t unk_field_138;
    uint64_t unk_field_139;
    uint64_t unk_field_140;
    uint64_t unk_field_141;
    uint64_t unk_field_142;
    uint64_t unk_field_143;
    uint32_t unk478;
};

extern "C" void AIProcess_SetFurnitureIndex(AIProcess* rcx, uint32_t aiIndex)
{

    struct Container
    {
        uint64_t unk00;
        TargetObject* target;
    };

    Container* container = (Container*)rcx;
    TargetObject* target = container->target;

    if (target != nullptr)
    {
        target->unk478 = aiIndex;
    }
}
}   // namespace ns_AIProcess_SetFurnitureIndex

// @f4 0x140e75790  game/ai/AIProcess_MiddleHigh.cpp:4837
namespace ns_AIProcess_GetFurnitureEntryLeftFootFirst {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x4b6.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4b6];
    bool flag;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    bool AIProcess_GetFurnitureEntryLeftFootFirst() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_GetFurnitureEntryLeftFootFirst() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetFurnitureEntryLeftFootFirst

// @f4 0x140e757b0  game/ai/AIProcess_MiddleHigh.cpp:4843
namespace ns_AIProcess_SetFurnitureEntryLeftFootFirst {
// The part's byte setting at +0x4b6.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4b6];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetFurnitureEntryLeftFootFirst(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetFurnitureEntryLeftFootFirst(bool bLeftFootFirst)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = bLeftFootFirst;
}
}   // namespace ns_AIProcess_SetFurnitureEntryLeftFootFirst

// @f4 0x140e757d0  game/ai/AIProcess_MiddleHigh.cpp:4850
void AIProcess_SetCurrentFurnitureToOccupied(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x3a4);
        *reinterpret_cast<uint32_t*>(value1 + 0x3a8) = value2;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + 0x478);
        *reinterpret_cast<uint32_t*>(value4 + 0x47c) = value5;
    }
}

// @f4 0x140e76090  game/ai/AIProcess_MiddleHigh.cpp:4859
namespace ns_AIProcess_SetPlayerBed {
// src: RTTI (class key)
class TESObjectREFR;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleLowProcessData {
public:
    uint8_t pad000[0x3A4];
    BSPointerHandle<TESObjectREFR> playerBed;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetPlayerBed(BSPointerHandle<TESObjectREFR> handle);

    uint8_t pad00[0x8];
    MiddleLowProcessData* middleLow;
};

// Stores the handle when the process has its middleLow part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetPlayerBed(BSPointerHandle<TESObjectREFR> ahBed)
{
    if (middleLow) {
        middleLow->playerBed = ahBed;
    }
}
}   // namespace ns_AIProcess_SetPlayerBed

// @f4 0x140e760b0  game/ai/AIProcess_MiddleHigh.cpp:5081
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B1(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1201]) {
        return true;
    }
    return false;
}

// @f4 0x140e760d0  game/ai/AIProcess_MiddleHigh.cpp:5087
namespace ns_AIProcess_SetHostileGuard {
// The part's byte setting at +0x4b1.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4b1];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetHostileGuard(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetHostileGuard(bool abHostileGuard)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abHostileGuard;
}
}   // namespace ns_AIProcess_SetHostileGuard

// @f4 0x140e760f0  game/ai/AIProcess_MiddleHigh.cpp:5119
namespace ns_AIProcess_GetActorMountEntryPosition {
// Settings block stored inside the owner data.
struct NiPoint3
{
    uint64_t values[2];
};

// Owner data; the settings live at 0xd0.
struct MiddleHighProcessData
{
    uint8_t unknown00[0xd0];
    NiPoint3 settings;  // 0xd0
};

extern NiPoint3 NiPoint3_ZERO;

class MiddleLowProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* data;  // 0x08

    NiPoint3* AIProcess_GetActorMountEntryPosition();
};

// Returns the owner's settings, or the shared defaults when there is no owner data.
NiPoint3* AIProcess::AIProcess_GetActorMountEntryPosition()
{
    return data ? &data->settings : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_GetActorMountEntryPosition

// @f4 0x140e767f0  game/ai/AIProcess_MiddleHigh.cpp:5274
void AIProcess_SetHorseMountEntryPosition(uint64_t self, uint64_t arPoint)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arPoint);
        *reinterpret_cast<uint32_t*>(value1 + 0xd0) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arPoint + 0x4);
        *reinterpret_cast<uint32_t*>(value1 + 0xd4) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arPoint + 0x8);
        *reinterpret_cast<uint32_t*>(value1 + 0xd8) = value6;
    }
}

// @f4 0x140e76820  game/ai/AIProcess_MiddleHigh.cpp:5279
namespace ns_AIProcess_HasBeenAttacked {
class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;
    void* pMiddleHigh;
    bool AIProcess_HasBeenAttacked() const;
};

// True when the attached object exists and its flag byte at +0x4a6 is set.
bool AIProcess::AIProcess_HasBeenAttacked() const
{
    if (pMiddleHigh && *(static_cast<const uint8_t*>(pMiddleHigh) + 0x4a6))
        return true;
    return false;
}
}   // namespace ns_AIProcess_HasBeenAttacked

// @f4 0x140e76840  game/ai/AIProcess_MiddleHigh.cpp:5284
namespace ns_AIProcess_SetBeenAttacked {
// The part's byte setting at +0x4a6.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4a6];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetBeenAttacked(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetBeenAttacked(bool abFlag)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abFlag;
}
}   // namespace ns_AIProcess_SetBeenAttacked

// @f4 0x140e76860  game/ai/AIProcess_MiddleHigh.cpp:5289
struct RuntimeEffect {
    unsigned char effectState[0x444];
    float magnitude;
};

struct EffectHandle {
    const void* dispatch;
    const RuntimeEffect* effect;
};

float AIProcess_QTorchEvalTimer(const EffectHandle* handle)
{
    return handle->effect ? handle->effect->magnitude : 0.0f;
}

// @f4 0x140e76880  game/ai/AIProcess_MiddleHigh.cpp:5294
namespace ns_AIProcess_ModTorchEvalTimer {
extern float appTimer_fDelta;

void AIProcess_ModTorchEvalTimer(AIProcess* self)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->pMiddleHigh);
    if (!(value1 == 0)) {
        const float value2 = *reinterpret_cast<const float*>(value1 + 0x444);
        const float value3 = appTimer_fDelta;
        *reinterpret_cast<float*>(value1 + 0x444) = (value2 - value3);
    }
}
}   // namespace ns_AIProcess_ModTorchEvalTimer

// @f4 0x140e768b0  game/ai/AIProcess_MiddleHigh.cpp:5299
namespace ns_AIProcess_SetTorchEvalTimer {
// AIProcess_SetTorchEvalTimer: sets the float at +0x444 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint32_t fAnimGraphEventTimeout;  // 440
    float    value;  // 444
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetTorchEvalTimer(float a_value);
};

void AIProcess::AIProcess_SetTorchEvalTimer(float afTime)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetTorchEvalTimer

// @f4 0x140e768d0  game/ai/AIProcess_MiddleHigh.cpp:5304
namespace ns_AIProcess_SetSleepingTimer {
// AIProcess_SetSleepingTimer: sets the float at +0x450 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    float    value;  // 450
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetSleepingTimer(float a_value);
};

void AIProcess::AIProcess_SetSleepingTimer(float afTime)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetSleepingTimer

// @f4 0x140e768f0  game/ai/AIProcess_MiddleHigh.cpp:9752
namespace ns_AIProcess_UpdateSleepTimer {
// Seconds since the last update.
extern float appTimer_fDelta;

// The first part of the actor.
class ActorFirstPart {
public:
    virtual ~ActorFirstPart();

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
};

// The state part of the actor; only the function that gives the current state is used here.
class ActorStatePart {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual int32_t GetState();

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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint32_t unk438;
    uint32_t unk43C_0 : 8;
    uint32_t waiting : 1;
    uint32_t unk43C_9 : 8;
    uint32_t finished : 1;
};

struct Actor : ActorFirstPart, ActorStatePart {};

// What holds the countdown.
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;
    uint64_t InventoryEventSource_pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t spPoseBound;
    uint64_t RunOncePackage_PackageLock;
    uint64_t RunOncePackage_pPackage;
    uint64_t RunOncePackage_pData;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t DeadDetectList_pBuffer;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t RefListChairBed_m_item;
    uint64_t RefListChairBed_m_pkNext;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t spAnimResponse;
    uint64_t CommandedActorsA_pBuffer;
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
    uint64_t pWeaponBone;
    uint64_t pHeadNode;
    uint64_t pTorsoNode;
    uint64_t pFaceTargetSourceNode;
    uint64_t pFaceNodeSkinned;
    uint64_t pLightingProperty;
    uint64_t pListItemstoEquipUnequip;
    uint64_t pLastHitData;
    uint64_t pHeadDeferredHideLimb;
    uint64_t ActiveEffects_DataA_pBuffer;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t spAnimationGraphManager;
    uint64_t pAnimationVariableCache;
    uint64_t SubGraphIdleManagerRootA_pBuffer;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t EquippedItemsLock;
    uint64_t EquippedItems_pBuffer;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t ClothExtraDataCacheA_pBuffer;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t SubGraphHandleA_pBuffer;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t spStanceData;
    uint64_t NodeLocationArray_pBuffer;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t pCurrentIdle;
    uint64_t unk3B8;
    uint64_t pFurnitureIdle;
    uint64_t pFaceAnimationData;
    uint64_t pCurrentPackageSpell;
    uint64_t pLastBoundWeapon;
    uint64_t spCharController;
    uint64_t spPenetrationDetectUtil;
    uint64_t spBodyPartPreload;
    uint64_t pLastIdlePlayed;
    uint64_t pPerkData;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    float remaining;
};

// Counts a timer down while the actor is in state 7.
struct AIProcess {
    void AIProcess_UpdateSleepTimer(Actor* actor);

    uint64_t pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// While the actor is in state 7, takes the elapsed time off the owner's timer; when it runs out, clears the
// actor's waiting flag and sets its finished flag.
void AIProcess::AIProcess_UpdateSleepTimer(Actor* apActor)
{
    if (pMiddleHigh && apActor->GetState() == 7) {
        if (pMiddleHigh->remaining > 0.0f) {
            pMiddleHigh->remaining -= appTimer_fDelta;
            if (pMiddleHigh->remaining <= 0.0f) {
                apActor->waiting = 0;
                apActor->finished = 1;
            }
        }
    }
}
}   // namespace ns_AIProcess_UpdateSleepTimer

// @f4 0x140e76a20  game/ai/AIProcess_MiddleHigh.cpp:5314
namespace ns_AIProcess_SetLightingShaderProperty {
struct BSLightingShaderProperty {
    void* vtable;
    volatile long refCount;
};

struct AIProcess {
    uint64_t pMiddleLow;
    uint8_t* pMiddleHigh;
};

extern "C" void AIProcess_SetLightingShaderProperty(AIProcess* self, BSLightingShaderProperty* apProp)
{
    uint8_t* obj = self->pMiddleHigh;
    if (obj == nullptr) {
        return;
    }
    BSLightingShaderProperty* old = *reinterpret_cast<BSLightingShaderProperty**>(obj + 0x218);
    if (old == apProp) {
        return;
    }
    if (apProp != nullptr) {
        _InterlockedIncrement(&apProp->refCount);
    }
    *reinterpret_cast<BSLightingShaderProperty**>(obj + 0x218) = apProp;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(BSLightingShaderProperty*)>(vtbl[1])(old);
        }
    }
}
}   // namespace ns_AIProcess_SetLightingShaderProperty

// @f4 0x140e76f00  game/ai/AIProcess_MiddleHigh.cpp:5409
namespace ns_AIProcess_CalculateDynamicLightValue {
class AIProcess;
void AIProcess_ForEachEquippedItem_lambda_813b97e1(void* object, char id, void* arguments);

// Asks the object for value 0x2b, written through a pointer chain to a float.
float AIProcess_CalculateDynamicLightValue(void* object)
{
    float   fresult = 0.0f;
    float*  out = &fresult;
    float** arguments = &out;
    AIProcess_ForEachEquippedItem_lambda_813b97e1(object, 0x2b, &arguments);
    return fresult;
}
}   // namespace ns_AIProcess_CalculateDynamicLightValue

// @f4 0x140e76f40  game/ai/AIProcess_MiddleHigh.cpp:5430
namespace ns_AIProcess_SetShouldCalculateLight {
// The part's setting at +0x4ac.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4ac];
    uint8_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetShouldCalculateLight();
};

// Sets the part's setting to 1, if there is a part.
void AIProcess::AIProcess_SetShouldCalculateLight()
{
    if (pMiddleHigh)
        pMiddleHigh->setting = 1;
}
}   // namespace ns_AIProcess_SetShouldCalculateLight

// @f4 0x140e77520  game/ai/AIProcess_MiddleHigh.cpp:5519
namespace ns_AIProcess_ClearCurrentDataforProcess {
// Resets an actor's movement/package state: clears the queued entries and
// owned lists, releases the current owners and, when an actor is given and
// the state data exists, restarts its processing.

extern int MemoryManager_Instance_uiinitFence;
extern int BSUntypedPointerHandle_21_5_hNull;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct Owner;
Owner* ReleaseOwner(Owner* owner, unsigned int flags);

struct SharedData {
    ~SharedData() { ExtraDataList_dtor(); }
    void ExtraDataList_dtor();
    long refCount;
    static void operator delete(void* memory) { HeapFree(memory); }
};

struct QueuedEntry {
    ~QueuedEntry()
    {
        if (shared && _InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    static void operator delete(void* memory) { HeapFree(memory); }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    SharedData* shared;                     // +0x18
};

struct EntryNode {
    void BSSimpleList_ObjectstoAcquire_dtor();
    static void operator delete(void* memory) { HeapFree(memory); }
    QueuedEntry* item;
    EntryNode* next;
};

struct EntryList {
    bool IsEmpty() const { return !head.next && !head.item; }
    void Remove(QueuedEntry* entry)
    {
        EntryNode* first = head.next;
        if (!first && !head.item)
            return;
        EntryNode* node = &head;
        EntryNode* prev = &head;
        while (node) {
            if (node->item == entry) {
                if (node == &head) {
                    if (first) {
                        head.next = first->next;
                        head.item = first->item;
                        first->next = 0;
                        first->BSSimpleList_ObjectstoAcquire_dtor();
                        HeapFree(first);
                    } else {
                        head.item = 0;
                    }
                } else {
                    prev->next = node->next;
                    node->next = 0;
                    node->BSSimpleList_ObjectstoAcquire_dtor();
                    HeapFree(node);
                }
                return;
            }
            prev = node;
            node = node->next;
        }
    }
    void BSSimpleList_ObjectstoAcquire_Remove(Owner** owner, uint64_t a3, uint64_t a4);
    EntryNode head;
};

struct OwnedNode {
    ~OwnedNode() { BSSimpleList_TESObjectREFR_RemoveAll(0, 0); }
    void BSSimpleList_TESObjectREFR_RemoveAll(uint64_t a2, uint64_t a3);
    static void operator delete(void* memory) { HeapFree(memory); }
    uint64_t unk00;
    OwnedNode* next;                        // +0x08
};

struct OwnedList {
    void Clear()
    {
        while (head) {
            OwnedNode* next = head->next;
            head->next = 0;
            delete head;
            head = next;
        }
        count = 0;
    }
    uint64_t count;
    OwnedNode* head;                        // +0x08
};

struct MoveData {
    uint64_t unk000[21];
    OwnedList owned;                        // +0xa8
    uint32_t unk0B8[187];
    int32_t unk3A4;                         // +0x3a4
    uint64_t unk3A8;
    uint64_t unk3B0;                        // +0x3b0
    uint64_t unk3B8[3];
    uint64_t unk3D0;                        // +0x3d0
    uint64_t unk3D8[23];
    uint32_t unk490;
    uint16_t unk494;                        // +0x494
    uint16_t unk496;
    uint32_t unk498;
    uint8_t unk49C;                         // +0x49c
    uint8_t unk49D[6];
    uint8_t unk4A3;                         // +0x4a3
    uint8_t unk4A4;                         // +0x4a4
    uint8_t unk4A5[6];
    uint8_t unk4AB;                         // +0x4ab
};

struct OwnerRef {
    void Release()
    {
        if (ptr) {
            ReleaseOwner(ptr, 1);
            ptr = 0;
        }
    }
    Owner* ptr;
};

struct StateFlags {
    void Clear(uint32_t mask) { bits &= ~mask; }
    uint32_t bits;
};

class ActorState {
public:
    virtual void V00(); virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation();
    virtual void DoGetEulerAngles(); virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed(); virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain(); virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter();
    virtual void DoCanRotate(); virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation(); virtual void DoGetSprinting();
    virtual void DoIsHovering(); virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState();
    virtual int DoGetSitSleepState();
    StateFlags flags;                       // +0x08
};

struct Actor {
    bool IsInActiveCombat();
    void ClearLookAtTarget();
    uint64_t unk000[37];
    ActorState state;                       // +0x128
};

struct AIProcess {
    void AIProcess_ClearCurrentDataforProcess(Actor* actor);

    void AIProcess_StopCurrentIdle(Actor* actor, uint64_t a3, bool a4);
    void AIProcess_SetCurrentActionComplete(uint64_t a2);
    void AIProcess_ClearTarget();
    void AIProcess_ClearMovementStopped();
    void AIProcess_SetPackageIdleDone(uint64_t a2);
    void AIProcess_SetTargetActivated(uint64_t a2);
    void MiddleHighUtil_ClearReservation(MoveData* data);
    void AIProcess_ClearFurniture(Actor* actor, int type);
    void AIProcess_ClearProcedureHeadTrackTarget(Actor* actor, bool a3);

    uint64_t pMiddleLow;
    MoveData* data;                         // +0x08
    uint64_t unk010[11];
    EntryList entries;                      // +0x68
    OwnedList owned;                        // +0x78
    OwnerRef owner;                         // +0x88
    Owner* pSavedAcquireObject;          // +0x90
    uint64_t unk098[5];
    int32_t hGenericLocation;                          // +0xc0
};

void AIProcess::AIProcess_ClearCurrentDataforProcess(Actor* apActor)
{
    if (data) {
        data->unk494 = 2;
        if (apActor && data && data->unk4AB) {
            AIProcess_StopCurrentIdle(apActor, 0, true);
            if (data)
                data->unk4AB = 0;
        }
        AIProcess_SetCurrentActionComplete(0);
        AIProcess_ClearTarget();
        AIProcess_ClearMovementStopped();
        AIProcess_SetPackageIdleDone(0);
        data->unk3D0 = 0;
        if (owner.ptr)
            ReleaseOwner(owner.ptr, 1);
        owner.ptr = 0;
        data->unk49C = 0;
        EntryNode* list = &entries.head;
        while (list->next || list->item) {
            QueuedEntry* entry = list->item;
            if (entry) {
                SharedData* shared = entry->shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->ExtraDataList_dtor();
                    HeapFree(shared);
                }
                HeapFree(entry);
                EntryNode* first = list->next;
                if (first || list->item) {
                    EntryNode* node = &entries.head;
                    EntryNode* prev = &entries.head;
                    while (node) {
                        if (node->item == entry) {
                            if (node == list) {
                                if (first) {
                                    list->next = first->next;
                                    list->item = first->item;
                                    first->next = 0;
                                    first->BSSimpleList_ObjectstoAcquire_dtor();
                                    HeapFree(first);
                                } else {
                                    list->item = 0;
                                }
                            } else {
                                prev->next = node->next;
                                node->next = 0;
                                node->BSSimpleList_ObjectstoAcquire_dtor();
                                HeapFree(node);
                            }
                            break;
                        }
                        prev = node;
                        node = node->next;
                    }
                }
            }
        }
        data->unk3B0 = 0;
        data->unk4A3 = 0;
        data->unk4A4 = 0;
        OwnedList* dataOwned = &data->owned;
        while (dataOwned->head) {
            OwnedNode* next = dataOwned->head->next;
            dataOwned->head->next = 0;
            OwnedNode* dead = dataOwned->head;
            if (dead) {
                dead->BSSimpleList_TESObjectREFR_RemoveAll(0, 0);
                HeapFree(dead);
            }
            dataOwned->head = next;
        }
        dataOwned->count = 0;
        while (owned.head) {
            OwnedNode* next = owned.head->next;
            owned.head->next = 0;
            OwnedNode* dead = owned.head;
            if (dead) {
                dead->BSSimpleList_TESObjectREFR_RemoveAll(0, 0);
                HeapFree(dead);
            }
            owned.head = next;
        }
        owned.count = 0;
        hGenericLocation = BSUntypedPointerHandle_21_5_hNull;
        if (apActor && !apActor->IsInActiveCombat()) {
            MiddleHighUtil_ClearReservation(data);
            apActor->ClearLookAtTarget();
            ActorState* state = &apActor->state;
            state->flags.Clear(0x40000000);
            if (state->DoGetSitSleepState() == 0) {
                const int& value = data ? data->unk3A4 : BSUntypedPointerHandle_21_5_hNull;
                if (value != 0)
                    AIProcess_ClearFurniture(apActor, SIT_SLEEP_COUNT);
            }
        }
        AIProcess_ClearProcedureHeadTrackTarget(apActor, true);
    } else {
        AIProcess_SetCurrentActionComplete(0);
        AIProcess_SetPackageIdleDone(0);
        AIProcess_SetTargetActivated(0);
        AIProcess_ClearTarget();
        hGenericLocation = 0;
        owner.Release();
        if (pSavedAcquireObject) {
            entries.BSSimpleList_ObjectstoAcquire_Remove(&pSavedAcquireObject, 0, 0);
            if (pSavedAcquireObject)
                ReleaseOwner(pSavedAcquireObject, 1);
            pSavedAcquireObject = 0;
        }
        EntryNode* list = &entries.head;
        while (list->next || list->item) {
            QueuedEntry* entry = list->item;
            if (entry) {
                SharedData* shared = entry->shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->ExtraDataList_dtor();
                    HeapFree(shared);
                }
                HeapFree(entry);
                EntryNode* first = list->next;
                if (first || list->item) {
                    EntryNode* node = &entries.head;
                    EntryNode* prev = &entries.head;
                    while (node) {
                        if (node->item == entry) {
                            if (node == list) {
                                if (first) {
                                    list->next = first->next;
                                    list->item = first->item;
                                    first->next = 0;
                                    first->BSSimpleList_ObjectstoAcquire_dtor();
                                    HeapFree(first);
                                } else {
                                    list->item = 0;
                                }
                            } else {
                                prev->next = node->next;
                                node->next = 0;
                                node->BSSimpleList_ObjectstoAcquire_dtor();
                                HeapFree(node);
                            }
                            break;
                        }
                        prev = node;
                        node = node->next;
                    }
                }
            }
        }
        while (owned.head) {
            OwnedNode* next = owned.head->next;
            owned.head->next = 0;
            OwnedNode* dead = owned.head;
            if (dead) {
                dead->BSSimpleList_TESObjectREFR_RemoveAll(0, 0);
                HeapFree(dead);
            }
            owned.head = next;
        }
        owned.count = 0;
    }
}
}   // namespace ns_AIProcess_ClearCurrentDataforProcess

// @f4 0x140e77ba0  game/ai/AIProcess_MiddleHigh.cpp:5601
namespace ns_AIProcess_SetCommandingActor {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};
class AIProcess;
class ActiveEffect;
class Actor : public TESObjectREFR {
public:
  char refData[0x300 - 0x30];
  AIProcess *currentProcess;
  char actorData[0x43c - 0x308];
  unsigned uiFlags;
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
struct CommandedActorData {
  ActorHandle hActor;
  ActiveEffect *pEffect;
  CommandedActorData(ActiveEffect *apEffect) : pEffect(apEffect) {}
};
struct MiddleHighProcessData {
  char data[0x3b8];
  ActorHandle hCommandingActor;
};
struct SaveLoadManager {
  char saveLoadState[0x360];
  unsigned iGlobalFlags;
  bool GetFlag(unsigned bit) const { return ((iGlobalFlags >> bit) & 1) != 0; }
};
extern SaveLoadManager *pSaveLoadGame;
extern BSSpinLock CommandedActorDataSpinLock;
class MiddleLowProcessData;
class AIProcess {
public:
  MiddleLowProcessData* pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  void SetCommandingActor(ActorHandle ahCommandingActor, Actor *apProcessOwner, ActiveEffect *apCommandEffect);
private:
  void RemoveCommandedActor(CommandedActorData &arCommandedActorData) throw();
  void AddCommandedActor(CommandedActorData &arCommandedActorData, Actor *apProcessOwner) throw();
};
// src: PC_PDB_2019 0x140e77ba0
void AIProcess::SetCommandingActor(ActorHandle ahCommandingActor, Actor *apProcessOwner, ActiveEffect *apCommandEffect) {
  if (pMiddleHigh) {
    BSAutoLock<BSSpinLock> lock(CommandedActorDataSpinLock);
    if (pMiddleHigh->hCommandingActor.iBits != ahCommandingActor.iBits || pSaveLoadGame->GetFlag(1)) {
      CommandedActorData cad(apCommandEffect);
      cad.hActor = apProcessOwner ? ActorHandle(apProcessOwner->GetHandle()) : *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_21_5_hNull);
      NiPointer<Actor> spoldCommander;
      ActorManager::GetSmartPointer(pMiddleHigh->hCommandingActor, spoldCommander);
      if (spoldCommander && spoldCommander->currentProcess)
        spoldCommander->currentProcess->RemoveCommandedActor(cad);
      if (ahCommandingActor.iBits != BSUntypedPointerHandle_21_5_hNull)
        apProcessOwner->uiFlags |= 0x10000;
      else
        apProcessOwner->uiFlags &= ~0x10000;
      pMiddleHigh->hCommandingActor = ahCommandingActor;
      NiPointer<Actor> spnewCommander;
      ActorManager::GetSmartPointer(ahCommandingActor, spnewCommander);
      if (spnewCommander && spnewCommander->currentProcess)
        spnewCommander->currentProcess->AddCommandedActor(cad, spnewCommander);
    }
  }
}
}   // namespace ns_AIProcess_SetCommandingActor

// @f4 0x140e77d60  game/ai/AIProcess_MiddleHigh.cpp:5634
namespace ns_AIProcess_GetCommandingActor {
struct Target
{
    char pad00[0x3b8];
    uint32_t value;                   // 0x3b8
};

struct Holder
{
    char pad00[8];
    Target* target;         // 0x08
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint32_t* AIProcess_GetCommandingActor(Holder* self, uint32_t* out)
{
    const uint32_t* p;
    if (self->target)
        p = &self->target->value;
    else
        p = &BSUntypedPointerHandle_21_5_hNull;
    *out = *p;
    return out;
}
}   // namespace ns_AIProcess_GetCommandingActor

// @f4 0x140e77d90  game/ai/AIProcess_MiddleHigh.cpp:5725
namespace ns_AIProcess_InvalidateCommandedActorEffect {
// addr: 0x140e77d90

// src: PC_PDB_2019 0x140e77d90
// src: public symbol name, PC_PDB_2019 0x140e77d90 AIProcess::InvalidateCommandedActorEffect

class ActiveEffect;

// One commanded-actor entry: the actor that is commanded and the effect that commands it.
// src: PC_PDB_2019 (element size 0x10, the effect pointer at +8)
struct CommandedActorData {
    uint32_t hActor;
    uint32_t uiUnused;
    ActiveEffect* pEffect;
};

class CommandedActorDataArray {
public:
    typedef CommandedActorData* iterator;
    CommandedActorData* data;
    uint32_t uiCapacity;
    uint32_t uiUnused;
    uint32_t size;
    bool empty() const { return size == 0; }
    iterator begin() { return empty() ? 0 : data; }
    iterator end() { return empty() ? 0 : data + size; }
};

class MiddleHighProcessData {
public:
    unsigned char ucUnused[0x108];
    CommandedActorDataArray CommandedActors;
};

class AIProcess {
public:
    unsigned char ucUnused[8];
    MiddleHighProcessData* pMiddleHigh;
public:
    void AIProcess_InvalidateCommandedActorEffect(ActiveEffect* apCommandEffect);
};

extern BSSpinLock CommandedActorDataSpinLock;

void AIProcess::AIProcess_InvalidateCommandedActorEffect(ActiveEffect* apCommandEffect)
{
    if (pMiddleHigh)
    {
        BSAutoLock<BSSpinLock> lock(CommandedActorDataSpinLock);
        CommandedActorDataArray& rArray = pMiddleHigh->CommandedActors;
        CommandedActorDataArray::iterator it = rArray.begin();
        CommandedActorDataArray::iterator itEnd = rArray.end();
        for (; it != itEnd; ++it)
        {
            if (it->pEffect == apCommandEffect)
                it->pEffect = 0;
        }
    }
}
}   // namespace ns_AIProcess_InvalidateCommandedActorEffect

// @f4 0x140e77e70  game/ai/AIProcess_MiddleHigh.cpp:5741
namespace ns_AIProcess_GetLastBoundWeapon {
// The part's value at +0x3d8.  src: reasoned name
class TESObjectWEAP;
struct MiddleHighProcessData {
    char unknown000[0x3d8];
    TESObjectWEAP* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    TESObjectWEAP* AIProcess_GetLastBoundWeapon() const;
};

// The part's value, or null when there is no part.
TESObjectWEAP* AIProcess::AIProcess_GetLastBoundWeapon() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetLastBoundWeapon

// @f4 0x140e77e90  game/ai/AIProcess_MiddleHigh.cpp:5748
namespace ns_AIProcess_SetFurniture {
struct AIProcess;
struct MiddleHighProcessData;
struct Arg2;
struct Actor;

struct AIProcess
{
	char pad00[0x8];
	MiddleHighProcessData* pMiddleHigh;
    void SetFurniture(Actor& apArg1, Arg2* apArg2);
};

struct MiddleHighProcessData
{
	char pad00[0x3a4];
	unsigned int hCurrentFurniture;
};

struct Arg2
{
	unsigned int u0;
};

class ActorState
{
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual unsigned int V36();
};

struct Actor
{
	char pad00[0x128];
	ActorState k128;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
void AIProcess_ClearFurniture(AIProcess*, Actor*, unsigned int);

void AIProcess::SetFurniture(Actor& arActor, Arg2* ahRef)
{
	if (pMiddleHigh)
	{
	if (ahRef->u0 != BSUntypedPointerHandle_21_5_hNull)
	{
	unsigned int r0 = arActor.k128.V36();
	if ((unsigned int)r0 != 9)
	{
	unsigned int v0 = ahRef->u0;
	pMiddleHigh->hCurrentFurniture = v0;
	return;
	}
	}
	AIProcess_ClearFurniture(this, &arActor, SIT_SLEEP_COUNT);
	}
}
}   // namespace ns_AIProcess_SetFurniture

// @f4 0x140e77f20  game/ai/AIProcess_MiddleHigh.cpp:5784
namespace ns_AIProcess_SetBeginIdlesPlayed {
// The part's byte setting at +0x4a3.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4a3];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetBeginIdlesPlayed(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetBeginIdlesPlayed(bool abFlag)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abFlag;
}
}   // namespace ns_AIProcess_SetBeginIdlesPlayed

// @f4 0x140e77f40  game/ai/AIProcess_MiddleHigh.cpp:5790
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A3(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1187]) {
        return true;
    }
    return false;
}

// @f4 0x140e77f60  game/ai/AIProcess_MiddleHigh.cpp:5796
namespace ns_AIProcess_SetEndIdlesPlayed {
// The part's byte setting at +0x4a4.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4a4];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetEndIdlesPlayed(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetEndIdlesPlayed(bool abFlag)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abFlag;
}
}   // namespace ns_AIProcess_SetEndIdlesPlayed

// @f4 0x140e77f80  game/ai/AIProcess_MiddleHigh.cpp:5802
bool AIProcess_GetEndIdlesPlayed(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  const char *nested = *reinterpret_cast<char *const *>(bytes + 8);
  if (nested && *(nested + 0x4a4)) {
    return true;
  }
  return false;
}

// @f4 0x140e77fa0  game/ai/AIProcess_MiddleHigh.cpp:5808
namespace ns_AIProcess_GetAlphaMult {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x448.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x448];
    float value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    float AIProcess_GetAlphaMult() const;
};

// The part's value, or the default when there is no part.
float AIProcess::AIProcess_GetAlphaMult() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_AIProcess_GetAlphaMult

// @f4 0x140e77fd0  game/ai/AIProcess_MiddleHigh.cpp:5814
namespace ns_AIProcess_SetAlphaMult {
// AIProcess_SetAlphaMult: sets the float at +0x448 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    float    value;  // 448
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetAlphaMult(float a_value);
};

void AIProcess::AIProcess_SetAlphaMult(float afAlpha)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afAlpha;
    }
}
}   // namespace ns_AIProcess_SetAlphaMult

// @f4 0x140e77ff0  game/ai/AIProcess_MiddleHigh.cpp:5820
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset44C(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[275];
    }
    return 0.0f;
}

// @f4 0x140e78010  game/ai/AIProcess_MiddleHigh.cpp:5825
namespace ns_AIProcess_SetScriptRefractionPower {
// AIProcess_SetScriptRefractionPower: sets the float at +0x44C of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint32_t fAlphaMult;  // 448
    float    value;  // 44C
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetScriptRefractionPower(float a_value);
};

void AIProcess::AIProcess_SetScriptRefractionPower(float afRefractPower)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afRefractPower;
    }
}
}   // namespace ns_AIProcess_SetScriptRefractionPower

// @f4 0x140e78030  game/ai/AIProcess_MiddleHigh.cpp:5830
namespace ns_AIProcess_ShouldCheckFlare {
// src: PC_PDB_2019 0x140e78030
class EffectSetting;
class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

namespace MagicSystem
{
    enum FlareType { kNone = 0 };
    FlareType CheckEffectFlares(const EffectSetting* apEffect);
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T> class EffectArray
{
public:
    T* begin() const { return size == 0 ? NULL : data; }
    T* end() const { return size == 0 ? NULL : data + size; }
    T* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

class ActiveEffectList
{
public:
    EffectArray<BSTSmartPointer<ActiveEffect> > DataA; // +0x00
    unsigned char ucIterating;                                 // +0x18
};

struct MiddleHighProcessData
{
    char pad[0x48c];
    unsigned int uiFlareFlags;   // +0x48c
    char pad490[0xf];
    bool bFlaresDirty;           // +0x49f
};

class MiddleLowProcessData;
class AIProcess
{
public:
    bool ShouldCheckFlare(ActiveEffectList* apList, MagicSystem::FlareType aeFlareType);
    MiddleLowProcessData* pMiddleLow;                      // +0x00
    MiddleHighProcessData* pMiddleHigh;    // +0x08
};

bool AIProcess::ShouldCheckFlare(ActiveEffectList* apList, MagicSystem::FlareType aeFlareType)
{
    bool bResult = false;
    if (pMiddleHigh)
    {
        unsigned int uiFlags = pMiddleHigh->uiFlareFlags;
        if (pMiddleHigh->bFlaresDirty && apList)
        {
            ++apList->ucIterating;
            for (BSTSmartPointer<ActiveEffect>* it = apList->DataA.begin(), *last = apList->DataA.end(); it != last; ++it)
                uiFlags |= MagicSystem::CheckEffectFlares((*it)->QEffectSetting());
            --apList->ucIterating;
            pMiddleHigh->bFlaresDirty = false;
        }
        pMiddleHigh->uiFlareFlags = uiFlags;
        bResult = (aeFlareType & uiFlags) > 0;
    }
    return bResult;
}
}   // namespace ns_AIProcess_ShouldCheckFlare

// @f4 0x140e78100  game/ai/AIProcess_MiddleHigh.cpp:5854
namespace ns_AIProcess_SetRefreshFlareFlags {
// The part's setting at +0x49f.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x49f];
    uint8_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetRefreshFlareFlags();
};

// Sets the part's setting to 1, if there is a part.
void AIProcess::AIProcess_SetRefreshFlareFlags()
{
    if (pMiddleHigh)
        pMiddleHigh->setting = 1;
}
}   // namespace ns_AIProcess_SetRefreshFlareFlags

// @f4 0x140e78120  game/ai/AIProcess_MiddleHigh.cpp:5860
namespace ns_AIProcess_SetForceNextUpdate {
// The part's byte setting at +0x4a2.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4a2];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetForceNextUpdate(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetForceNextUpdate(bool abForce)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abForce;
}
}   // namespace ns_AIProcess_SetForceNextUpdate

// @f4 0x140e78140  game/ai/AIProcess_MiddleHigh.cpp:5866
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A2(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1186]) {
        return true;
    }
    return false;
}

// @f4 0x140e78160  game/ai/AIProcess_MiddleHigh.cpp:5872
namespace ns_AIProcess_SetIsSummonedCreature {
// The part's byte setting at +0x4a1.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4a1];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetIsSummonedCreature(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetIsSummonedCreature(bool abValue)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abValue;
}
}   // namespace ns_AIProcess_SetIsSummonedCreature

// @f4 0x140e78180  game/ai/AIProcess_MiddleHigh.cpp:5878
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A1(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1185]) {
        return true;
    }
    return false;
}

// @f4 0x140e781a0  game/ai/AIProcess_MiddleHigh.cpp:9950
namespace ns_AIProcess_CreateMuzzleFlash {
class AIProcess;
class TESObjectREFR;
struct Projectile;
struct Object2;
struct Object3;
struct Object4;

struct Projectile
{
    uint8_t pad0[0x250];
    int EquipIndex; // +0x250
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    uint8_t pad8[0x20];
    void* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x1c];
    void* m28; // +0x28
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AIProcess_GetEquippedWeaponData(void*, int, void*);
void* MuzzleFlash_ctor(void*, void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AIProcess_CreateMuzzleFlash(AIProcess* apArg1, Projectile* apArg2, TESObjectREFR* apParentRef)
{
    Object2* spequippedWeaponData;
    int value = apArg2->EquipIndex;
    spequippedWeaponData = 0;
    AIProcess_GetEquippedWeaponData(apArg1, value, &spequippedWeaponData);
    void* value13 = 0;
    void* value14 = spequippedWeaponData;
    if (spequippedWeaponData != 0)
    {
        void* value9 = 0;
        Object4* value10 = (Object4*)spequippedWeaponData;
        if (spequippedWeaponData->m28 == 0)
        {
            Object3* value5 = (Object3*)spequippedWeaponData;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                void* value3 = spequippedWeaponData;
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                value5 = (Object3*)value3;
            }
            void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0);
            void* value8 = 0;
            if (result3 != 0)
            {
                void* result4 = MuzzleFlash_ctor(result3, apArg2, apParentRef);
                value8 = result4;
            }
            value5->m28 = value8;
            value9 = value8;
            value10 = (Object4*)value5;
        }
        void* value11 = value10->m28;
        long count0 = _InterlockedDecrement((long*)&value10->m8);
        if (count0 == 0)
        {
            spequippedWeaponData->vf1();
        }
        value13 = value11;
        value14 = value10;
    }
    return value13;
}
}   // namespace ns_AIProcess_CreateMuzzleFlash

// @f4 0x140e782a0  game/ai/AIProcess_MiddleHigh.cpp:9962
namespace ns_AIProcess_ClearMuzzleFlash {
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
}

struct ResultObject
{
    virtual void unk00();
    virtual void unk08();
    long refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* allocation;
};

bool AIProcess_GetEquippedWeaponData(void* source, void* context, void** out);
void MuzzleFlash_dtor(void* allocation);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

void AIProcess_ClearMuzzleFlash(void* source, void* aEquipIndex, void* extra)
{
    void* spequippedWeaponData = 0;
    bool ok = AIProcess_GetEquippedWeaponData(source, aEquipIndex, &spequippedWeaponData);
    ResultObject* result = (ResultObject*)spequippedWeaponData;
    if (ok)
    {
        void* allocation = result->allocation;
        if (allocation)
        {
            MuzzleFlash_dtor(allocation);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, 0);
        }
        result->allocation = 0;
    }
    if (result && _InterlockedDecrement(&result->refCount) == 0)
        ((ResultObject*)spequippedWeaponData)->unk08();
}
}   // namespace ns_AIProcess_ClearMuzzleFlash

// @f4 0x140e78340  game/ai/AIProcess_MiddleHigh.cpp:9973


extern "C" void AIProcess_ForEachEquippedItem_lambda_8f8fe562(void* object, uint8_t count, void** items);

void AIProcess::ClearMuzzleFlashes()
{
    void* items[1];
    uint8_t data[1] = {};
    items[0] = data;
    AIProcess_ForEachEquippedItem_lambda_8f8fe562(this, 0x2b, items);
}


// @f4 0x140e783c0  game/ai/AIProcess_MiddleHigh.cpp:5908
namespace ns_AIProcess_StoreNodes {
class NiAVObject
{
};

class NiNode : public NiAVObject
{
};
class BGSBodyPart;
class MiddleHighProcessData;

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO = 0,
    LIMB_HEAD1 = 1,
    LIMB_FACE_TARGET_SOURCE = 0x19
};
}

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

namespace ActorUtils
{
NiAVObject* GetBodyPart3D(const BGSBodyPartData* bodyPartData, NiAVObject& root, const BGSBodyPartDefs::LIMB_ENUM& limb, bool searchRoot);
}

// Stores each body part's damage root node into the process data (src: symbol map, `anonymous namespace'::DamageRootNodeSetter).
struct DamageRootNodeSetter
{
    MiddleHighProcessData* data;
    NiNode* root;
};

// BGSBodyPartData::ForEachPart<DamageRootNodeSetter> (the functor type lives in an anonymous namespace).
void BGSBodyPartData_ForEachPart_DamageRootNodeSetter(BGSBodyPartData* bodyPartData, DamageRootNodeSetter& setter);


class MiddleHighProcessData
{
public:
    char pad0[0x1f8];
    NiAVObject* headNode;               // 1f8
    NiAVObject* torsoNode;              // 200
    NiAVObject* faceTargetSourceNode;   // 208
};

class AIProcess
{
public:
    void StoreNodes(NiNode* root, BGSBodyPartData* bodyPartData);

    char pad0[0x8];
    MiddleHighProcessData* middleHigh;   // 08
};

// src: symbol map (?StoreNodes@AIProcess@@QEAAXPEAVNiNode@@PEAVBGSBodyPartData@@@Z)
void AIProcess::StoreNodes(NiNode* apNode, BGSBodyPartData* apBodyPartData)
{
    if (middleHigh && apNode && apBodyPartData)
    {
        DamageRootNodeSetter setDamageRootNodes = { middleHigh, apNode };
        BGSBodyPartData_ForEachPart_DamageRootNodeSetter(apBodyPartData, setDamageRootNodes);
        middleHigh->headNode = ActorUtils::GetBodyPart3D(apBodyPartData, *apNode, BGSBodyPartDefs::LIMB_HEAD1, true);
        middleHigh->torsoNode = ActorUtils::GetBodyPart3D(apBodyPartData, *apNode, BGSBodyPartDefs::LIMB_TORSO, true);
        if (apBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_FACE_TARGET_SOURCE))
            middleHigh->faceTargetSourceNode = ActorUtils::GetBodyPart3D(apBodyPartData, *apNode, BGSBodyPartDefs::LIMB_FACE_TARGET_SOURCE, false);
    }
}
}   // namespace ns_AIProcess_StoreNodes

// @f4 0x140e784b0  game/ai/AIProcess_MiddleHigh.cpp:5927
namespace ns_AIProcess_StoreDismemberedLimbNode {
struct MiddleHighProcessData
{
    char pad[0x120];
    uint64_t slots[15];
    char padSlots[0x1f8 - 0x198];
    uint64_t reset1;            // 0x1f8 (slots[15])
    uint64_t reset0;            // 0x200
};

struct AIProcess
{
    uint64_t pMiddleLow;
    MiddleHighProcessData* data;       // 0x08

    void AIProcess_StoreDismemberedLimbNode(int index, uint64_t value);
};

void AIProcess::AIProcess_StoreDismemberedLimbNode(int aeLimb, uint64_t apNode)
{
    if (data)
    {
        data->slots[aeLimb] = apNode;
        if (aeLimb == BGSBodyPartDefs::LIMB_HEAD_1)
            data->reset1 = 0;
        else if (aeLimb == BGSBodyPartDefs::LIMB_TORSO)
            data->reset0 = 0;
    }
}
}   // namespace ns_AIProcess_StoreDismemberedLimbNode

// @f4 0x140e78500  game/ai/AIProcess_MiddleHigh.cpp:5940
namespace ns_AIProcess_GetDamageNode {
class MiddleHighProcessData;
struct AIProcess
{
    uint8_t unk00[0x8];
    MiddleHighProcessData* pMiddleHigh;
};

struct ArrayData
{
    uint8_t unk00[0x120];
    uint64_t elements[1];
};

extern "C" uint64_t AIProcess_GetDamageNode(const AIProcess* self, int32_t aeIndex)
{
    ArrayData* array = (ArrayData*)self->pMiddleHigh;

    if (array != nullptr)
    {
        return array->elements[aeIndex];
    }

    return 0;
}
}   // namespace ns_AIProcess_GetDamageNode

// @f4 0x140e78520  game/ai/AIProcess_MiddleHigh.cpp:5946
namespace ns_AIProcess_GetHeadNode {
// The part's value at +0x1f8.  src: reasoned name
class NiAVObject;
struct MiddleHighProcessData {
    char unknown000[0x1f8];
    NiAVObject* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    NiAVObject* AIProcess_GetHeadNode() const;
};

// The part's value, or null when there is no part.
NiAVObject* AIProcess::AIProcess_GetHeadNode() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetHeadNode

// @f4 0x140e78540  game/ai/AIProcess_MiddleHigh.cpp:5952
namespace ns_AIProcess_GetTorsoNode {
// The part's value at +0x200.  src: reasoned name
class NiAVObject;
struct MiddleHighProcessData {
    char unknown000[0x200];
    NiAVObject* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    NiAVObject* AIProcess_GetTorsoNode() const;
};

// The part's value, or null when there is no part.
NiAVObject* AIProcess::AIProcess_GetTorsoNode() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetTorsoNode

// @f4 0x140e78560  game/ai/AIProcess_MiddleHigh.cpp:5959
namespace ns_AIProcess_GetFaceTargetSourceNode {
// The part's value at +0x208.  src: reasoned name
class NiAVObject;
struct MiddleHighProcessData {
    char unknown000[0x208];
    NiAVObject* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    NiAVObject* AIProcess_GetFaceTargetSourceNode() const;
};

// The part's value, or null when there is no part.
NiAVObject* AIProcess::AIProcess_GetFaceTargetSourceNode() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetFaceTargetSourceNode

// @f4 0x140e78580  game/ai/AIProcess_MiddleHigh.cpp:5966
namespace ns_AIProcess_TryReserveProjectileClones {
class AIProcess;
extern "C" void AIProcess_ForEachEquippedItem_lambda_0d0b60ed(void* object, uint8_t count, void** items);

void AIProcess_TryReserveProjectileClones(AIProcess* object)
{
    void* items[1];
    uint8_t data[1] = {};
    items[0] = data;
    AIProcess_ForEachEquippedItem_lambda_0d0b60ed(object, 0x2b, items);
}
}   // namespace ns_AIProcess_TryReserveProjectileClones

// @f4 0x140e785d0  game/ai/AIProcess_MiddleHigh.cpp:3672
namespace ns_AIProcess_GetArchetypeChangeType {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x499.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x499];
    bool flag;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    bool AIProcess_GetArchetypeChangeType() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_GetArchetypeChangeType() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetArchetypeChangeType

// @f4 0x140e785f0  game/ai/AIProcess_MiddleHigh.cpp:3678
struct AIProcess_SetArchetypeChangeType_Target
{
    uint64_t unk00;
    uint64_t target_ptr;
};

extern "C" void AIProcess_SetArchetypeChangeType(AIProcess_SetArchetypeChangeType_Target* self, uint8_t* val_rdx)
{
    uint64_t r8_val = self->target_ptr;

    if (r8_val != 0)
    {
        uint8_t rdx_val = *val_rdx;
        uint8_t* target = (uint8_t*)r8_val;
        target[0x499] = rdx_val;
    }
}

// @f4 0x140e78890  game/ai/AIProcess_MiddleHigh.cpp:6065
struct OwnedData
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220;
    void* result;       // 0x228
};
struct DataHolder
{
    uint64_t unk00;
    OwnedData* data;    // 0x08
};

// Returns the pointer at 0x228 of the held data, or null without data.
void* AIProcess_GetLastHitData(const DataHolder* holder)
{
    OwnedData* data = holder->data;
    return data ? data->result : nullptr;
}

// @f4 0x140e78970  game/ai/AIProcess_MiddleHigh.cpp:6083
namespace ns_AIProcess_ClearLastHitData {
struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};

// src: reasoned (stand-in layouts)
class HitData {
public:
    HitData() throw();
    void ClearData();
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemAccess::Update();
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char pad[0xe0];
};

class MiddleHighProcessData {
public:
    char pad[0x228];
    HitData* pLastHitData;
};

class AIProcess {
public:
    char pad0[8];
    MiddleHighProcessData* pMiddleHigh;
    void ClearLastHitData();
};

// src: PC_PDB_2019 0x140e78970
void AIProcess::ClearLastHitData()
{
    if (pMiddleHigh) {
        if (!pMiddleHigh->pLastHitData)
            pMiddleHigh->pLastHitData = new HitData();
        else
            pMiddleHigh->pLastHitData->ClearData();
    }
}
}   // namespace ns_AIProcess_ClearLastHitData

// @f4 0x140e78a10  game/ai/AIProcess_MiddleHigh.cpp:6094
namespace ns_AIProcess_GetFaceSkinnedNode {
// The part's value at +0x210.  src: reasoned name
class BSFaceGenNiNode;
struct MiddleHighProcessData {
    char unknown000[0x210];
    BSFaceGenNiNode* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    BSFaceGenNiNode* AIProcess_GetFaceSkinnedNode() const;
};

// The part's value, or null when there is no part.
BSFaceGenNiNode* AIProcess::AIProcess_GetFaceSkinnedNode() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetFaceSkinnedNode

// @f4 0x140e78b00  game/ai/AIProcess_MiddleHigh.cpp:6113
struct FlagObject {
    uint8_t pad0[0x2C];
    uint32_t flags; // 0x2C
};

struct VTable58 {
    void* unk0;
    float (*func8)(void* self, void* arg);
    float (*func10)(void* self, void* arg);
};

struct Obj58 {
    VTable58* vtbl;
};

struct Param2 {
    uint8_t pad0[0x58];
    Obj58 obj58;       // 0x58
    uint8_t pad60[0x100 - 0x60];
    void* ptr100;      // 0x100
};

struct ThisType {
    uint8_t pad0[0x8];
    void* ptr8;        // 0x08
    uint8_t pad10[0x58 - 0x10];
    FlagObject* flagObj; // 0x58
};

struct Singleton {
    uint8_t pad0[0xD8];
    void* fieldD8; // 0xD8
};

extern Singleton* BSTSingletonImplicit_ActorValue_QInstance();
extern bool ExtraDataList_GetGhost(void* arg);

// AIProcess_CheckCachedValueFlags
void AIProcess_CheckCachedValueFlags(ThisType* self, Param2* param) {
    if (self->ptr8 == 0) {
        return;
    }

    void* rbx = BSTSingletonImplicit_ActorValue_QInstance()->fieldD8;
    void* rdi = BSTSingletonImplicit_ActorValue_QInstance()->fieldD8;

    float first = param->obj58.vtbl->func8(&param->obj58, rbx);
    float second = param->obj58.vtbl->func10(&param->obj58, rdi);

    bool above = second > first;

    FlagObject* flagObj = self->flagObj;
    if (flagObj != 0) {
        if (above) {
            flagObj->flags |= 0x200000;
        } else {
            flagObj->flags &= ~0x200000u;
        }
    }

    bool result = ExtraDataList_GetGhost(param->ptr100);

    FlagObject* flagObj2 = self->flagObj;
    if (flagObj2 != 0) {
        if (result) {
            flagObj2->flags |= 0x100000;
        } else {
            flagObj2->flags &= ~0x100000u;
        }
    }
}

// @f4 0x140e78bf0  game/ai/AIProcess_MiddleHigh.cpp:1459
namespace ns_AIProcess_OpenEyes {
struct Result0;

struct Result0
{
	char pad00[0x2db];
	unsigned char u2db;
};

Result0* AIProcess_GetFaceAnimationData();
void BSFaceGenAnimationData_SetDead(Result0*, unsigned int, unsigned int);

void AIProcess_OpenEyes()
{
	Result0* faceAnimationData = AIProcess_GetFaceAnimationData();
	Result0* v0 = faceAnimationData;
	if (v0)
	{
	if (v0->u2db)
	{
	BSFaceGenAnimationData_SetDead(v0, 0, 0);
	return;
	}
	}
}
}   // namespace ns_AIProcess_OpenEyes

// @f4 0x140e78c30  game/ai/AIProcess_MiddleHigh.cpp:1470
namespace ns_AIProcess_CloseEyes {
struct Result0;

struct Result0
{
	char pad00[0x2db];
	unsigned char u2db;
};

Result0* AIProcess_GetFaceAnimationData();
void BSFaceGenAnimationData_SetDead(Result0*, unsigned char, unsigned int);

void AIProcess_CloseEyes()
{
	Result0* faceAnimationData = AIProcess_GetFaceAnimationData();
	Result0* v0 = faceAnimationData;
	if (v0)
	{
	if (!v0->u2db)
	{
	BSFaceGenAnimationData_SetDead(v0, 1, 0);
	return;
	}
	}
}
}   // namespace ns_AIProcess_CloseEyes

// @f4 0x140e78c70  game/ai/AIProcess_MiddleHigh.cpp:1480
namespace ns_AIProcess_CloseEyesInstantly {
class BSFaceGenNiNode
{
public:
    // Face node state flags at +0x17C.
    uint16_t& FaceFlags() { return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x17C); }
};

class Actor
{
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
};

class AIProcess
{
public:
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& arActor);
    void CloseEyesInstantly(Actor& arActor);
};

// Puts the face animation into its dead state at once and marks the skinned face node.
// src: PC_PDB_2019 0x140e78c70
void AIProcess::CloseEyesInstantly(Actor& arActor)
{
    BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(arActor);
    if (pFaceData)
        pFaceData->SetDead(true, true);
    BSFaceGenNiNode* pFaceNode = arActor.GetFaceNodeSkinned();
    if (pFaceNode)
        pFaceNode->FaceFlags() |= 0x100;
}
}   // namespace ns_AIProcess_CloseEyesInstantly

// @f4 0x140e78cc0  game/ai/AIProcess_MiddleHigh.cpp:1495
namespace ns_AIProcess_TransitionToExpression {
unsigned __int64 AIProcess_GetFaceAnimationData();
unsigned char BSFaceGenAnimationData_TransitionToExpression(unsigned __int64, unsigned __int64);

unsigned char AIProcess_TransitionToExpression(void*, void*, unsigned __int64 arExpression)
{
	unsigned __int64 faceAnimationData = AIProcess_GetFaceAnimationData();
	unsigned __int64 v0 = faceAnimationData;
	if (v0)
	{
	return BSFaceGenAnimationData_TransitionToExpression(v0, arExpression);

	}
	return 1;
}
}   // namespace ns_AIProcess_TransitionToExpression

// @f4 0x140e78d00  game/ai/AIProcess_MiddleHigh.cpp:1507
namespace ns_AIProcess_GetCurrentEmotionalExpression {
extern "C" void* AIProcess_GetFaceAnimationData();
extern "C" void* BSFaceGenAnimationData_GetEmotionalExpression(void* self);
extern "C" void BSFixedString_ctor_char(void* self, void* name);
extern "C" void atexit_atonexit(void* self);
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" char BSFixedString_QEmptyString_empty;
extern "C" char str_empty;
extern "C" char atexit_BSFixedString_QEmptyString_empty;

extern "C" void* AIProcess_GetCurrentEmotionalExpression()
{
    void* result = AIProcess_GetFaceAnimationData();
    if (result != nullptr) {
        return BSFaceGenAnimationData_GetEmotionalExpression(result);
    }
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
    return &BSFixedString_QEmptyString_empty;
}
}   // namespace ns_AIProcess_GetCurrentEmotionalExpression

// @f4 0x140e78d60  game/ai/AIProcess_MiddleHigh.cpp:1515
namespace ns_AIProcess_ResetFaceData {
unsigned __int64 AIProcess_GetFaceAnimationData();
void BSFaceGenAnimationData_ResetCurrentMorphs(unsigned __int64, float);

void AIProcess_ResetFaceData(void*, void*, float afOverTime)
{
	unsigned __int64 faceAnimationData = AIProcess_GetFaceAnimationData();
	unsigned __int64 v0 = faceAnimationData;
	if (v0)
	{
	BSFaceGenAnimationData_ResetCurrentMorphs(v0, afOverTime);
	}
}
}   // namespace ns_AIProcess_ResetFaceData

// @f4 0x140e78da0  game/ai/AIProcess_MiddleHigh.cpp:1523
namespace ns_AIProcess_DidFaceChangeLastUpdate {
struct UnkStruct {
    uint8_t unk00[0x2d8];
    uint8_t unk2d8;
};

extern "C" UnkStruct* AIProcess_GetFaceAnimationData();

extern "C" uint8_t AIProcess_DidFaceChangeLastUpdate()
{
    UnkStruct* ptr = AIProcess_GetFaceAnimationData();

    if (ptr != nullptr)
    {
        return ptr->unk2d8;
    }

    return 0;
}
}   // namespace ns_AIProcess_DidFaceChangeLastUpdate

// @f4 0x140e78dd0  game/ai/AIProcess_MiddleHigh.cpp:6124
namespace ns_AIProcess_GetReactedToDeadBody {
class Actor;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }
private:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    int Find(const T& value) const
    {
        int found = -1;
        for (uint32_t i = 0; i < size && found == -1; ++i) {
            if (static_cast<const T*>(data)[i] == value)
                found = i;
        }
        return found;
    }
};

struct MiddleLowProcessData;
struct MiddleHighProcessData
{
    char middleHighState[0x90];
    BSTArray<ActorHandle> reactedToDeadBodies;
};

class AIProcess
{
public:
    bool GetReactedToDeadBody(ActorHandle deadBody) const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e78dd0
bool AIProcess::GetReactedToDeadBody(ActorHandle pHandle) const
{
    return pMiddleHigh && pMiddleHigh->reactedToDeadBodies.Find(pHandle) != -1;
}
}   // namespace ns_AIProcess_GetReactedToDeadBody

// @f4 0x140e78e40  game/ai/AIProcess_MiddleHigh.cpp:6130
namespace ns_AIProcess_AddActorToDeadBodyArray {
// src: reasoned name — an array of 32-bit values.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned name — the owner of the array.
struct MiddleHighProcessData
{
    uint8_t m_auGap00[0x90];
    IntArray DeadDetectList;  // 0x90
};

// src: reasoned name
struct AIProcess
{
    uint8_t m_auGap00[8];
    MiddleHighProcessData* pMiddleHigh;  // 0x08
    void AddActorToDeadBodyArray(int32_t* value);
};

// src: reasoned name — appends one value when the owner exists.
void AIProcess::AddActorToDeadBodyArray(int32_t* pHandle)
{
    MiddleHighProcessData* object = pMiddleHigh;
    if (!object)
        return;

    IntArray* array = &object->DeadDetectList;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, capacity, 4);
    if (index != (uint32_t)-1)
    {
        int32_t* slot = (int32_t*)((char*)array->data + (size_t)index * 4);
        if (slot)
            *slot = *pHandle;
    }
}
}   // namespace ns_AIProcess_AddActorToDeadBodyArray

// @f4 0x140e78f50  game/ai/AIProcess_MiddleHigh.cpp:9782
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// A static hkRefPtr (one reference-counted Havok object pointer).
extern hkReferencedObject* spPoseBoundUnitBoxShape;

// src: reasoned name (drops the static pointer's reference and clears it)
void ReleaseHavokReference()
{
    if (spPoseBoundUnitBoxShape)
        spPoseBoundUnitBoxShape->removeReference();
    spPoseBoundUnitBoxShape = 0;
}

// @f4 0x140e79140  game/ai/AIProcess_MiddleHigh.cpp:10149
uint64_t AIProcess_AccessClothExtraDataCache();
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

void AIProcess_ClearClothExtraDataCache()
{
    const uint64_t callResult1 = AIProcess_AccessClothExtraDataCache();
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1);
    if (value2 == 0) {
        return;
    }
    BSTArrayHeapAllocator_Deallocate(callResult1);
    *reinterpret_cast<uint32_t*>(callResult1 + 0x10) = 0;
    return;
}

// @f4 0x140e79180  game/ai/AIProcess_MiddleHigh.cpp:10163
namespace ns_AIProcess_GetClothExtraDataCache {
void AIProcess_AccessClothExtraDataCache();

void AIProcess_GetClothExtraDataCache(void)
{
    AIProcess_AccessClothExtraDataCache();
    return;
}
}   // namespace ns_AIProcess_GetClothExtraDataCache

// @f4 0x140e79190  game/ai/AIProcess_MiddleHigh.cpp:10024
namespace ns_AIProcess_SetWeaponIdleSound {
uint64_t AIProcess_GetEquippedWeaponData(uint64_t, uint64_t, uint64_t, uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void AIProcess_SetWeaponIdleSound(uint64_t self, uint64_t aEquipIndex, uint64_t ahSound, uint64_t arg4)
{
    uint64_t spequippedWeaponData;
    spequippedWeaponData = 0;
    const uint64_t callResult231 = AIProcess_GetEquippedWeaponData(self, aEquipIndex, reinterpret_cast<uintptr_t>(&spequippedWeaponData), arg4);
    const uint64_t value281 = spequippedWeaponData;
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(ahSound);
        *reinterpret_cast<uint64_t*>(value281 + 0x70) = value371;
    }
    if (!(value281 == 0)) {
        const uint32_t atomicValue491 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value281 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue491 != 0)) {
            const uint64_t value551 = spequippedWeaponData;
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value551);
            reinterpret_cast<NiRefObject*>(value551)->Invoke();
        }
    }
}
}   // namespace ns_AIProcess_SetWeaponIdleSound

// @f4 0x140e791e0  game/ai/AIProcess_MiddleHigh.cpp:10012
namespace ns_AIProcess_GetWeaponIdleSound {
// src: PC_PDB_2019 0x140e791e0
struct BGSEquipIndex
{
    uint32_t uiIndex;
};


struct EquippedWeaponData
{
    virtual void Slot0();
    virtual void Release();
    int32_t refCount;
    uint8_t pad_0C[4];
    uint8_t pad_10[0x60];
    BSSoundHandle soundHandle;
};

class AIProcess
{
public:
    void GetWeaponIdleSound(BGSEquipIndex aEquipIndex, BSSoundHandle& arhResult) const;
};


extern bool AIProcess_GetEquippedWeaponData(const AIProcess* self, BGSEquipIndex aEquipIndex, EquippedWeaponData** ppData);
void AIProcess::GetWeaponIdleSound(BGSEquipIndex aEquipIndex, BSSoundHandle& arhResult) const
{
    struct { EquippedWeaponData* p; uint64_t pad; } spequippedWeaponData;
    spequippedWeaponData.p = NULL;
    if (AIProcess_GetEquippedWeaponData(this, aEquipIndex, &spequippedWeaponData.p))
    {
        arhResult = spequippedWeaponData.p->soundHandle;
    }
    else
    {
        arhResult.iSoundID = 0xffffffff;
        arhResult.bAssumeSuccess = false;
        arhResult.eState = 0;
    }
    if (spequippedWeaponData.p && _InterlockedDecrement((long*)&spequippedWeaponData.p->refCount) == 0)
    {
        spequippedWeaponData.p->Release();
    }
}
}   // namespace ns_AIProcess_GetWeaponIdleSound

// @f4 0x140e79240  game/ai/AIProcess_MiddleHigh.cpp:10035
namespace ns_AIProcess_SetupFireSounds {
uint64_t AIProcess_GetEquippedWeaponData(uint64_t, uint32_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t EquippedWeaponData_SetupFireSounds(uint64_t, uint64_t, uint64_t);

uint64_t AIProcess_SetupFireSounds(uint64_t self, uint64_t arFiringActor, uint64_t arWeapon, uint64_t aEquipIndex)
{
    uint64_t spequippedWeaponData;
    spequippedWeaponData = 0;
    const uint64_t callResult381 = AIProcess_GetEquippedWeaponData(self, static_cast<uint32_t>(aEquipIndex), reinterpret_cast<uintptr_t>(&spequippedWeaponData));
    const uint64_t value431 = spequippedWeaponData;
    if (static_cast<uint8_t>(callResult381) == 0) {
        if (value431 == 0) {
            return callResult381;
        } else {
            const uint32_t atomicValue711 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value));
            if (atomicValue711 != 0) {
                return callResult381;
            } else {
                const uint64_t value771 = spequippedWeaponData;
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value771);
                const uint64_t callResult851 = reinterpret_cast<NiRefObject*>(value771)->Invoke();
                return callResult851;
            }
        }
    } else {
        const uint64_t callResult611 = EquippedWeaponData_SetupFireSounds(value431, arFiringActor, arWeapon);
        if (value431 == 0) {
            return callResult611;
        } else {
            const uint32_t atomicValue711 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value));
            if (atomicValue711 != 0) {
                return callResult611;
            } else {
                const uint64_t value771 = spequippedWeaponData;
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value771);
                const uint64_t callResult851 = reinterpret_cast<NiRefObject*>(value771)->Invoke();
                return callResult851;
            }
        }
    }
}
}   // namespace ns_AIProcess_SetupFireSounds

// @f4 0x140e792b0  game/ai/AIProcess_MiddleHigh.cpp:10045
namespace ns_AIProcess_PlayFireSounds {
// src: PC_PDB_2019 0x140e792b0 AIProcess::PlayFireSounds
class Actor;
class TESForm;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    volatile long refCount;
};
class BGSEquipIndex { public: uint32_t index; };
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data) throw();
    ~BGSObjectInstance() throw() { TBO_InstanceData* d = data; if (d) { if (_InterlockedDecrement(&d->refCount) == 0) delete d; } }
    TESForm* form;
    TBO_InstanceData* data;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() throw() : BGSObjectInstance(0, 0) {}
};
class EquippedWeaponData {
public:
    virtual void Unknown0();
    virtual void DeleteThis() throw();
    volatile long refCount;
    void PlayFireSounds(const Actor& arFiringActor, const BGSObjectInstanceT<TESObjectWEAP>& aObject) throw();
};
class BGSEquipSlot;
class EquippedWeapon : public BGSObjectInstanceT<TESObjectWEAP> {
public:
    EquippedWeapon() throw() : a(0), idx(0xFFFFFFFF), data(0) {}
    ~EquippedWeapon() throw() { EquippedWeaponData* d = data; if (d) { if (_InterlockedDecrement(&d->refCount) == 0) d->DeleteThis(); } }
    BGSEquipSlot* a;
    uint32_t idx;
    EquippedWeaponData* data;
};
class AIProcess {
public:
    bool GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) const throw();
    void PlayFireSounds(const Actor& arFiringActor, BGSEquipIndex aEquipIndex) const throw();
};
void AIProcess::PlayFireSounds(const Actor& arFiringActor, BGSEquipIndex aEquipIndex) const throw()
{
    EquippedWeapon weapon;
    if (GetEquippedWeapon(aEquipIndex, weapon) && weapon.data) {
        weapon.data->PlayFireSounds(arFiringActor, weapon);
    }
}
}   // namespace ns_AIProcess_PlayFireSounds

// @f4 0x140e79360  game/ai/AIProcess_MiddleHigh.cpp:6148
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A7(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1191]) {
        return true;
    }
    return false;
}

// @f4 0x140e79380  game/ai/AIProcess_MiddleHigh.cpp:6154
namespace ns_AIProcess_SetAlwaysHit {
// The part's byte setting at +0x4a7.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4a7];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetAlwaysHit(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetAlwaysHit(bool abAlwaysHit)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abAlwaysHit;
}
}   // namespace ns_AIProcess_SetAlwaysHit

// @f4 0x140e793a0  game/ai/AIProcess_MiddleHigh.cpp:6160
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A8(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1192]) {
        return true;
    }
    return false;
}

// @f4 0x140e793c0  game/ai/AIProcess_MiddleHigh.cpp:6166
namespace ns_AIProcess_SetDoNoDamage {
// The part's byte setting at +0x4a8.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4a8];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetDoNoDamage(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetDoNoDamage(bool abDoNoDamage)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abDoNoDamage;
}
}   // namespace ns_AIProcess_SetDoNoDamage

// @f4 0x140e793e0  game/ai/AIProcess_MiddleHigh.cpp:6172
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AD(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1197]) {
        return true;
    }
    return false;
}

// @f4 0x140e79400  game/ai/AIProcess_MiddleHigh.cpp:6178
namespace ns_AIProcess_SetPreventCombat {
// The part's byte setting at +0x4ad.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4ad];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetPreventCombat(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetPreventCombat(bool abPreventCombat)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abPreventCombat;
}
}   // namespace ns_AIProcess_SetPreventCombat

// @f4 0x140e79420  game/ai/AIProcess_MiddleHigh.cpp:6184
namespace ns_AIProcess_SetFaceAnimationData {
// The part's setting at +0x3c8.  src: reasoned name
class BSFaceGenAnimationData;
struct MiddleHighProcessData {
    char unknown000[0x3c8];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetFaceAnimationData(BSFaceGenAnimationData* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetFaceAnimationData(BSFaceGenAnimationData* apAnimData)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = apAnimData;
}
}   // namespace ns_AIProcess_SetFaceAnimationData

// @f4 0x140e79440  game/ai/AIProcess_MiddleHigh.cpp:6190
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset434(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[269];
    }
    return 0.0f;
}

// @f4 0x140e79460  game/ai/AIProcess_MiddleHigh.cpp:6196
namespace ns_AIProcess_SetBleedoutRate {
// AIProcess_SetBleedoutRate: sets the float at +0x434 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint32_t fBleedoutTimer;  // 430
    float    value;  // 434
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetBleedoutRate(float a_value);
};

void AIProcess::AIProcess_SetBleedoutRate(float afRate)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afRate;
    }
}
}   // namespace ns_AIProcess_SetBleedoutRate

// @f4 0x140e79480  game/ai/AIProcess_MiddleHigh.cpp:6202
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset430(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[268];
    }
    return 0.0f;
}

// @f4 0x140e794a0  game/ai/AIProcess_MiddleHigh.cpp:6208
namespace ns_AIProcess_SetBleedoutTimer {
// AIProcess_SetBleedoutTimer: sets the float at +0x430 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    float    value;  // 430
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetBleedoutTimer(float a_value);
};

void AIProcess::AIProcess_SetBleedoutTimer(float afTimer)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afTimer;
    }
}
}   // namespace ns_AIProcess_SetBleedoutTimer

// @f4 0x140e794c0  game/ai/AIProcess_MiddleHigh.cpp:6214
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset438(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[270];
    }
    return 0.0f;
}

// @f4 0x140e794e0  game/ai/AIProcess_MiddleHigh.cpp:6220
namespace ns_AIProcess_SetBleedoutMaxHealth {
// AIProcess_SetBleedoutMaxHealth: sets the float at +0x438 of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    float    value;  // 438
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetBleedoutMaxHealth(float a_value);
};

void AIProcess::AIProcess_SetBleedoutMaxHealth(float afValue)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afValue;
    }
}
}   // namespace ns_AIProcess_SetBleedoutMaxHealth

// @f4 0x140e79500  game/ai/AIProcess_MiddleHigh.cpp:6226
namespace ns_AIProcess_SetBleedoutAttacker {
// src: RTTI (class key)
class Actor;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleLowProcessData {
public:
    uint8_t pad000[0xF4];
    BSPointerHandle<Actor> bleedoutAttacker;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetBleedoutAttacker(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x8];
    MiddleLowProcessData* middleLow;
};

// Stores the handle when the process has its middleLow part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetBleedoutAttacker(BSPointerHandle<Actor> ahAttacker)
{
    if (middleLow) {
        middleLow->bleedoutAttacker = ahAttacker;
    }
}
}   // namespace ns_AIProcess_SetBleedoutAttacker

// @f4 0x140e79520  game/ai/AIProcess_MiddleHigh.cpp:6232
// name: ref handle with null-handle default

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (reads a 32-bit value from a member object, or a global default when absent)
uint32_t* AIProcess_GetMiddleHighRefHandle(void* self, uint32_t* out)
{
    void* member = *(void**)((char*)self + 8);
    uint32_t* value;
    if (member) {
        value = (uint32_t*)((char*)member + 0xf4);
    } else {
        value = &BSUntypedPointerHandle_21_5_hNull;
    }
    *out = *value;
    return out;
}

// @f4 0x140e79550  game/ai/AIProcess_MiddleHigh.cpp:9677
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AE(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1198]) {
        return true;
    }
    return false;
}

// @f4 0x140e79570  game/ai/AIProcess_MiddleHigh.cpp:9682
namespace ns_AIProcess_SetDyingFromBleedout {
// The part's byte setting at +0x4ae.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4ae];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetDyingFromBleedout(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetDyingFromBleedout(bool abValue)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abValue;
}
}   // namespace ns_AIProcess_SetDyingFromBleedout

// @f4 0x140e79590  game/ai/AIProcess_MiddleHigh.cpp:5093
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B3(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1203]) {
        return true;
    }
    return false;
}

// @f4 0x140e795b0  game/ai/AIProcess_MiddleHigh.cpp:5100
namespace ns_AIProcess_SetKillQueued {
// The part's byte setting at +0x4b3.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4b3];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetKillQueued(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetKillQueued(bool abValue)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abValue;
}
}   // namespace ns_AIProcess_SetKillQueued

// @f4 0x140e795d0  game/ai/AIProcess_MiddleHigh.cpp:5106
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B4(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1204]) {
        return true;
    }
    return false;
}

// @f4 0x140e795f0  game/ai/AIProcess_MiddleHigh.cpp:5113
namespace ns_AIProcess_SetRagdollInstant {
// The part's byte setting at +0x4b4.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4b4];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetRagdollInstant(bool value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetRagdollInstant(bool abValue)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = abValue;
}
}   // namespace ns_AIProcess_SetRagdollInstant

// @f4 0x140e79610  game/ai/AIProcess_MiddleHigh.cpp:6238
namespace ns_AIProcess_SetWardState {
// The part's setting at +0xf8.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0xf8];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetWardState(uint32_t value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetWardState(uint32_t aeState)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = aeState;
}
}   // namespace ns_AIProcess_SetWardState

// @f4 0x140e79630  game/ai/AIProcess_MiddleHigh.cpp:6244
namespace ns_AIProcess_GetWardState {
struct AIProcess {
    char m_pad_0x0[0x8];
    char* pMiddleHigh;
    int GetWardState();
};

int AIProcess::GetWardState() { return pMiddleHigh ? *(int*)(pMiddleHigh + 0xf8) : 0; }
}   // namespace ns_AIProcess_GetWardState

// @f4 0x140e79650  game/ai/AIProcess_MiddleHigh.cpp:6250
namespace ns_AIProcess_GetMaxWardPower {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x43c.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x43c];
    float value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    float AIProcess_GetMaxWardPower() const;
};

// The part's value, or the default when there is no part.
float AIProcess::AIProcess_GetMaxWardPower() const
{
    return part ? part->value : -1.0f;
}
}   // namespace ns_AIProcess_GetMaxWardPower

// @f4 0x140e79680  game/ai/AIProcess_MiddleHigh.cpp:6256
namespace ns_AIProcess_SetMaxWardPower {
// AIProcess_SetMaxWardPower: sets the float at +0x43C of the object held at +0x08, if there is one.
// src: reasoned (name unknown)
struct MiddleHighProcessData {
    uint64_t InventoryEventSource_mLock;  // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t spPoseBound;  // 58
    uint64_t RunOncePackage_PackageLock;  // 60
    uint64_t RunOncePackage_pPackage;  // 68
    uint64_t RunOncePackage_pData;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t DeadDetectList_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t RefListChairBed_m_item;  // A8
    uint64_t RefListChairBed_m_pkNext;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spAnimResponse;  // 100
    uint64_t CommandedActorsA_pBuffer;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t pWeaponBone;  // 1F0
    uint64_t pHeadNode;  // 1F8
    uint64_t pTorsoNode;  // 200
    uint64_t pFaceTargetSourceNode;  // 208
    uint64_t pFaceNodeSkinned;  // 210
    uint64_t pLightingProperty;  // 218
    uint64_t pListItemstoEquipUnequip;  // 220
    uint64_t pLastHitData;  // 228
    uint64_t pHeadDeferredHideLimb;  // 230
    uint64_t ActiveEffects_DataA_pBuffer;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t spAnimationGraphManager;  // 258
    uint64_t pAnimationVariableCache;  // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t EquippedItemsLock;  // 280
    uint64_t EquippedItems_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t ClothExtraDataCacheA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t SubGraphHandleA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t CurrentDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t RequestedDefaultSubGraphID_ExtendedBuffer_Core_Buffer;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t CurrentWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t RequestedWeaponSubGraphID_ExtendedBuffer_Core_Buffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t spStanceData;  // 350
    uint64_t NodeLocationArray_pBuffer;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t pCurrentIdle;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t pFurnitureIdle;  // 3C0
    uint64_t pFaceAnimationData;  // 3C8
    uint64_t pCurrentPackageSpell;  // 3D0
    uint64_t pLastBoundWeapon;  // 3D8
    uint64_t spCharController;  // 3E0
    uint64_t spPenetrationDetectUtil;  // 3E8
    uint64_t spBodyPartPreload;  // 3F0
    uint64_t pLastIdlePlayed;  // 3F8
    uint64_t pPerkData;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint32_t fBleedoutMaxHealth;  // 438
    float    value;  // 43C
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    MiddleHighProcessData* pMiddleHigh;  // 08

    void AIProcess_SetMaxWardPower(float a_value);
};

void AIProcess::AIProcess_SetMaxWardPower(float afVal)
{
    if (pMiddleHigh) {
        pMiddleHigh->value = afVal;
    }
}
}   // namespace ns_AIProcess_SetMaxWardPower

// @f4 0x140e796a0  game/ai/AIProcess_MiddleHigh.cpp:6262
namespace ns_AIProcess_GetNextExtraArrow3DUpdate {
struct MiddleHighProcessData
{
    uint8_t unk00[0x480];
    void* uiNextExtraArrow3DUpdate;
};

struct AIProcess
{
    uint8_t unk00[0x8];
    MiddleHighProcessData* pMiddleHigh;
};

extern "C" void* AIProcess_GetNextExtraArrow3DUpdate(const AIProcess* self)
{
    MiddleHighProcessData* target = self->pMiddleHigh;

    if (target != nullptr)
    {
        return target->uiNextExtraArrow3DUpdate;
    }
    else
    {
        return (void*)-1;
    }
}
}   // namespace ns_AIProcess_GetNextExtraArrow3DUpdate

// @f4 0x140e796c0  game/ai/AIProcess_MiddleHigh.cpp:6268
namespace ns_AIProcess_SetNextExtraArrow3DUpdate {
// The part's setting at +0x480.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x480];
    void* setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_SetNextExtraArrow3DUpdate(void* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetNextExtraArrow3DUpdate(void* auiNext)
{
    if (pMiddleHigh)
        pMiddleHigh->setting = auiNext;
}
}   // namespace ns_AIProcess_SetNextExtraArrow3DUpdate

// @f4 0x140e796e0  game/ai/AIProcess_MiddleHigh.cpp:6274
namespace ns_AIProcess_HandleExtraArrow3DUpdate {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
extern "C" void Actor_UpdateExtraArrows3D(void* self, int a);

class MiddleHighProcessData;
struct AIProcess {
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
};

struct Cls_ctx {
    uint8_t unk00[0x480];
    unsigned long long unk480;
};

extern "C" void AIProcess_HandleExtraArrow3DUpdate(AIProcess* self, void* apActor)
{
    if (apActor == nullptr) {
        return;
    }
    unsigned long long now = GetTickCount64();
    void* r8 = self->pMiddleHigh;
    unsigned long long limit;
    if (r8 != nullptr) {
        limit = reinterpret_cast<Cls_ctx*>(r8)->unk480;
    } else {
        limit = 0xFFFFFFFFFFFFFFFFULL;
    }
    if (now >= limit) {
        Actor_UpdateExtraArrows3D(apActor, 0);
        void* rcx = self->pMiddleHigh;
        if (rcx != nullptr) {
            reinterpret_cast<Cls_ctx*>(rcx)->unk480 = now + 0x3e8ULL;
        }
    }
}
}   // namespace ns_AIProcess_HandleExtraArrow3DUpdate

// @f4 0x140e79760  game/ai/AIProcess_MiddleHigh.cpp:6291
extern "C" void* BGSPerk_FindPerkInRanksVisitor_vftable;
extern "C" void Actor_ForEachPerk(void* self, void* visitor);

struct FindPerkInRanksVisitor {
    void* vtable;
    void* unk08;
    void* unk10;
};

extern "C" uint8_t AIProcess_GetPerkRank(void* self, void* apActor, void* apPerk)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) != nullptr) {
        FindPerkInRanksVisitor visitor;
        visitor.vtable = &BGSPerk_FindPerkInRanksVisitor_vftable;
        visitor.unk08 = apPerk;
        visitor.unk10 = nullptr;
        Actor_ForEachPerk(apActor, &visitor);
        void* result = visitor.unk10;
        if (result != nullptr) {
            return *(reinterpret_cast<uint8_t*>(result) + 8);
        }
    }
    return 0;
}

// @f4 0x140e79900  game/ai/AIProcess_MiddleHigh.cpp:6325
namespace ns_AIProcess_RemovePerkEntry {
class Form
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t GetKind();  // 20

	uint64_t unk08;     // 08
	uint8_t  formType;  // 10
};

class AIPerkData
{
public:
	void BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Remove(uint32_t a_index, uint32_t a_count);  // remove range

	uint32_t IndexOf(Form* const& a_item) const
	{
		uint32_t index = static_cast<uint32_t>(-1);
		for (uint32_t i = 0; i < size && index == static_cast<uint32_t>(-1); ++i) {
			if (data[i] == a_item)
				index = i;
		}
		return index;
	}

	Form**   data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
	uint32_t pad14;     // 14
};

struct MiddleHighProcessData
{
	uint8_t    unk000[0x400];
	AIPerkData* arrays;  // 400
};

class AIProcess
{
public:
	void AIProcess_RemovePerkEntry(Form* a_form);

	uint64_t     pMiddleLow;    // 00
	MiddleHighProcessData* storage;  // 08
};

void AIProcess::AIProcess_RemovePerkEntry(Form* apPerkEntry)
{
	if (storage && storage->arrays && apPerkEntry && apPerkEntry->GetKind() == 2 && apPerkEntry->formType < 0x9E) {
		AIPerkData& array = storage->arrays[apPerkEntry->formType];
		uint32_t index = array.IndexOf(apPerkEntry);
		if (index < array.size)
			array.BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Remove(index, 1);
	}
}
}   // namespace ns_AIProcess_RemovePerkEntry

// @f4 0x140e799b0  game/ai/AIProcess_MiddleHigh.cpp:6344
namespace ns_AIProcess_HasPerkEntries {
struct Entry
{
    uint32_t count;
    uint8_t unknown004[0x14];
};

struct AIPerkData
{
    uint8_t unknown000[0x10];
    Entry entries[0x9e];
};

struct MiddleHighProcessData
{
    uint8_t unknown000[0x400];
    AIPerkData* pPerkData;
};

struct AIProcess
{
    uint8_t unknown000[8];
    MiddleHighProcessData* pMiddleHigh;
    bool HasPerkEntries(uint8_t index);
};

bool AIProcess::HasPerkEntries(uint8_t acEntryPoint)
{
    MiddleHighProcessData* middle = pMiddleHigh;
    if (middle != nullptr)
    {
        AIPerkData* container = middle->pPerkData;
        if (container != nullptr)
        {
            if (acEntryPoint < 0x9e && container->entries[acEntryPoint].count > 0)
                return true;
        }
    }
    return false;
}
}   // namespace ns_AIProcess_HasPerkEntries

// @f4 0x140e799f0  game/ai/AIProcess_MiddleHigh.cpp:6354
namespace ns_AIProcess_ForEachPerkEntry {
class AIProcess;
extern "C" void BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_PerkEntryVisitor(void* self, void* arg);

struct Entry {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

struct Inner {
    uint8_t unk000[0x10];
    Entry entries[0x9e];
};

struct Outer {
    uint8_t unk000[0x400];
    Inner* unk400;
};

extern "C" void AIProcess_ForEachPerkEntry(AIProcess* self, uint8_t acEntryPoint, void* arVisitor)
{
    Outer* outer = *reinterpret_cast<Outer**>(reinterpret_cast<uint8_t*>(self) + 8);
    if (outer == nullptr) {
        return;
    }
    Inner* inner = outer->unk400;
    if (inner == nullptr) {
        return;
    }
    if (acEntryPoint >= 0x9E) {
        return;
    }
    Entry* entry = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(inner) + static_cast<uint64_t>(acEntryPoint) * 0x18);
    if (entry->unk10 > 0) {
        BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_PerkEntryVisitor(entry, arVisitor);
    }
}
}   // namespace ns_AIProcess_ForEachPerkEntry

// @f4 0x140e79a30  game/ai/AIProcess_MiddleHigh.cpp:6363
uint64_t Actor_GetActorBase(uint64_t);
uint64_t BGSPerkRankArray_ForEachPerk(uint64_t, uint64_t);

extern unsigned char BGSPerk_ApplyPerksVisitor_vftable[];

void AIProcess_ApplyPerksFromBase(uint64_t self, uint64_t apOwner)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = Actor_GetActorBase(apOwner);
    if (callResult1 == 0) {
        return;
    }
    localState1.value2 = apOwner;
    localState1.value1 = reinterpret_cast<uintptr_t>(BGSPerk_ApplyPerksVisitor_vftable);
    BGSPerkRankArray_ForEachPerk(callResult1 + 0x188, reinterpret_cast<uintptr_t>(&localState1));
    return;
}

// @f4 0x140e79a80  game/ai/AIProcess_MiddleHigh.cpp:9767
namespace ns_AIProcess_ClearPerks {
struct Part;
void MiddleHighUtil_ClearPerks(Part* part);

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    Part* pMiddleHigh;

    void AIProcess_ClearPerks();
};

// Hands the part on when there is one.
void AIProcess::AIProcess_ClearPerks()
{
    if (pMiddleHigh)
        MiddleHighUtil_ClearPerks(pMiddleHigh);
}
}   // namespace ns_AIProcess_ClearPerks

// @f4 0x140e79aa0  game/ai/AIProcess_MiddleHigh.cpp:6376
namespace ns_AIProcess_NotifyInventoryEvent {
struct Part;
void BSTEventSource_ActorInventoryEvent_Notify(Part* part);

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    Part* pMiddleHigh;

    void AIProcess_NotifyInventoryEvent();
};

// Hands the part on when there is one.
void AIProcess::AIProcess_NotifyInventoryEvent()
{
    if (pMiddleHigh)
        BSTEventSource_ActorInventoryEvent_Notify(pMiddleHigh);
}
}   // namespace ns_AIProcess_NotifyInventoryEvent

// @f4 0x140e79ac0  game/ai/AIProcess_MiddleHigh.cpp:6383
namespace ns_AIProcess_RegisterActorInventoryEventSink {
struct Part;
void BSTEventSource_ActorInventoryEvent_RegisterSink(Part* part);

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    Part* pMiddleHigh;

    void AIProcess_RegisterActorInventoryEventSink();
};

// Hands the part on when there is one.
void AIProcess::AIProcess_RegisterActorInventoryEventSink()
{
    if (pMiddleHigh)
        BSTEventSource_ActorInventoryEvent_RegisterSink(pMiddleHigh);
}
}   // namespace ns_AIProcess_RegisterActorInventoryEventSink

// @f4 0x140e79ae0  game/ai/AIProcess_MiddleHigh.cpp:6390
namespace ns_AIProcess_UnregisterActorInventoryEventSink {
struct Part;
void BSTEventSource_ActorInventoryEvent_UnregisterSink(Part* part);

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    Part* part;

    void AIProcess_UnregisterActorInventoryEventSink();
};

// Hands the part on when there is one.
void AIProcess::AIProcess_UnregisterActorInventoryEventSink()
{
    if (part)
        BSTEventSource_ActorInventoryEvent_UnregisterSink(part);
}
}   // namespace ns_AIProcess_UnregisterActorInventoryEventSink

// @f4 0x140e79b00  game/ai/AIProcess_MiddleHigh.cpp:6396
namespace ns_AIProcess_TrapSoul {
// The part's setting at +0x4a9.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x4a9];
    uint8_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_TrapSoul();
};

// Sets the part's setting to 1, if there is a part.
void AIProcess::AIProcess_TrapSoul()
{
    if (pMiddleHigh)
        pMiddleHigh->setting = 1;
}
}   // namespace ns_AIProcess_TrapSoul

// @f4 0x140e79b20  game/ai/AIProcess_MiddleHigh.cpp:6402
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4A9(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1193]) {
        return true;
    }
    return false;
}

// @f4 0x140e79b40  game/ai/AIProcess_MiddleHigh.cpp:6410
namespace ns_AIProcess_StartDeferredKill {
extern "C" float fBetaDeferredKillTimer_uValue_str;

struct AIProcess {
    uint64_t pMiddleLow;
    uint8_t* pMiddleHigh;
};

extern "C" void AIProcess_StartDeferredKill(AIProcess* self, bool abFromScript)
{
    uint8_t* p = self->pMiddleHigh;
    if (p != nullptr) {
        if (*reinterpret_cast<uint32_t*>(p + 0x488) == 0) {
            *reinterpret_cast<uint32_t*>(p + 0x488) = 1;
        }
        p = self->pMiddleHigh;
        p[0x4B5] |= abFromScript;
        p = self->pMiddleHigh;
        if (p != nullptr && *reinterpret_cast<uint32_t*>(p + 0x488) > 0) {
            *reinterpret_cast<float*>(p + 0x454) = fBetaDeferredKillTimer_uValue_str;
        }
    }
}
}   // namespace ns_AIProcess_StartDeferredKill

// @f4 0x140e79b90  game/ai/AIProcess_MiddleHigh.cpp:6426
namespace ns_AIProcess_AddDeferredKill {
// A 4-byte value passed by value as the last argument of the action setup.
struct ActionValue {
    float value;

    ActionValue(float initial) : value(initial) {}
};

// An event-name string handle: set up and released by out-of-line helpers.
struct Name {
    void BSFixedString_ctor();
    void BSFixedString_dtor();

    void* data;
};

extern const char BGSActionData_vftable[];   // the BGSActionData vtable
extern const char TESActionData_vftable[];   // the TESActionData vtable

// Action data built on the stack: the ActionInput part is set up and torn down by out-of-line helpers.
struct ActionData {
    void ActionInput_ctor(uint32_t kind, void* subject, void* action, void* target, ActionValue value);
    void ActionInput_dtor();

    const void* vtable;
    char input08[0x28 - 0x08];
    Name animEvent;
    Name targetEvent;
    uint32_t unk38;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

void TESActionData_DoIt(ActionData* data);

struct MiddleHighProcessData {
    char pad00[0x488];
    int32_t count;
};

// Runs a one-off action the first time the counter of the owner's target is raised past 1.
class MiddleLowProcessData;
struct AIProcess {
    void* AnimationSystemUtils_GetDefaultObjectForActionDeferredKill();
    void AIProcess_AddDeferredKill(void* subject);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* target;
};

void AIProcess::AIProcess_AddDeferredKill(void* arActor)
{
    if (!target || !target->count)
        return;
    if (target->count == 1) {
        ActionValue value(0.0f);
        void* action = AnimationSystemUtils_GetDefaultObjectForActionDeferredKill();
        ActionData actionData;
        actionData.ActionInput_ctor(2, arActor, action, 0, value);
        actionData.animEvent.BSFixedString_ctor();
        actionData.targetEvent.BSFixedString_ctor();
        actionData.unk38 = 0;
        actionData.unk40 = _mm_setzero_si128();
        actionData.unk50 = 0;
        actionData.unk58 = 0;
        actionData.vtable = TESActionData_vftable;
        TESActionData_DoIt(&actionData);
        actionData.vtable = BGSActionData_vftable;
        actionData.targetEvent.BSFixedString_dtor();
        actionData.animEvent.BSFixedString_dtor();
        actionData.ActionInput_dtor();
    }
    ++target->count;
}
}   // namespace ns_AIProcess_AddDeferredKill

// @f4 0x140e79ca0  game/ai/AIProcess_MiddleHigh.cpp:6446
namespace ns_AIProcess_EndDeferredKill {
struct MiddleHighProcessData
{
    char pad000[0x488];
    uint32_t count;             // 0x488
    char pad48c[0x4b5 - 0x48c];
    uint8_t mode;               // 0x4b5
};

class MiddleLowProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* state;     // 0x08

    void AIProcess_EndDeferredKill(bool mode, void* target);
};

extern void* pPlayer_2;

void Actor_Kill(void* target, void* global, float value, bool a, bool b);

void AIProcess::AIProcess_EndDeferredKill(bool abFromScript, void* arActor)
{
    if (state && abFromScript == state->mode)
    {
        if (state->count > 1)
        {
            state->count = 0;
            Actor_Kill(arActor, pPlayer_2, 0.0f, true, false);
        }
        else
            state->count = 0;
        state->mode = 0;
    }
}
}   // namespace ns_AIProcess_EndDeferredKill

// @f4 0x140e79d00  game/ai/AIProcess_MiddleHigh.cpp:6478
struct AIProcess_IsDeferredKill_State
{
    uint8_t  unk000[0x488];
    uint32_t count; // 0x488
};

// Reasoned: whether the state exists and has a nonzero count.
struct AIProcess_IsDeferredKill_Owner
{
    bool AIProcess_IsDeferredKill() const;

    uint64_t             unk00;
    AIProcess_IsDeferredKill_State* state; // 0x08
};

bool AIProcess_IsDeferredKill_Owner::AIProcess_IsDeferredKill() const
{
    if (state && state->count > 0)
        return true;
    return false;
}

// @f4 0x140e79d20  game/ai/AIProcess_MiddleHigh.cpp:6484
namespace ns_AIProcess_ResetDeferredKillStatus {
// The part's setting at +0x488.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x488];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_ResetDeferredKillStatus();
};

// Sets the part's setting to 0, if there is a part.
void AIProcess::AIProcess_ResetDeferredKillStatus()
{
    if (pMiddleHigh)
        pMiddleHigh->setting = 0;
}
}   // namespace ns_AIProcess_ResetDeferredKillStatus

// @f4 0x140e79d40  game/ai/AIProcess_MiddleHigh.cpp:6493
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B5(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1205]) {
        return true;
    }
    return false;
}

// @f4 0x140e79d60  game/ai/AIProcess_MiddleHigh.cpp:6542
extern "C" {
    extern float fKillMoveMaxDuration_uValue_str;
}

struct AIProcess_StartKillMoveTimer_Object {
    uint8_t unk00[0x8];
    void* ptr;
};

extern "C" void AIProcess_StartKillMoveTimer(AIProcess_StartKillMoveTimer_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = fKillMoveMaxDuration_uValue_str;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x458) = val;
    }
}

// @f4 0x140e79d90  game/ai/AIProcess_MiddleHigh.cpp:6568
extern "C" {
    extern float fStaggerMaxDuration_uValue_str;
}

struct AIProcess_StartStaggerTimer_Object {
    uint8_t unk00[0x8];
    void* ptr;
};

extern "C" void AIProcess_StartStaggerTimer(AIProcess_StartStaggerTimer_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = fStaggerMaxDuration_uValue_str;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(target) + 0x45c) = val;
    }
}

// @f4 0x140e79dc0  game/ai/AIProcess_MiddleHigh.cpp:6593
extern "C" {
    extern float fMountDismountTimeoutG_uValue_str;
}

struct AIProcess_StartMountDismountTimer_Target {
    uint8_t unk00[0x8];
    void* ptr;
};

extern "C" void AIProcess_StartMountDismountTimer(AIProcess_StartMountDismountTimer_Target* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = fMountDismountTimeoutG_uValue_str;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(target) + 0x460) = val;
    }
}

// @f4 0x140e79df0  game/ai/AIProcess_MiddleHigh.cpp:6600
namespace ns_AIProcess_ClearMountDismountTimer {
// The part's setting at +0x460.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x460];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* pMiddleHigh;

    void AIProcess_ClearMountDismountTimer();
};

// Sets the part's setting to 4286578687, if there is a part.
void AIProcess::AIProcess_ClearMountDismountTimer()
{
    if (pMiddleHigh)
        pMiddleHigh->setting = 4286578687;
}
}   // namespace ns_AIProcess_ClearMountDismountTimer

// @f4 0x140e79e10  game/ai/AIProcess_MiddleHigh.cpp:6607
namespace ns_AIProcess_StartRangeWaypointIdleTimer {
extern float fAIRangeStartIdlingCooldown_uValue_str;
extern float AITimer_fTimer;

struct MiddleHighProcessData
{
    uint8_t unk00[0x464];
    float   value; // 0x464
};

// Reasoned: sets the target's value to the base value plus the global offset.
struct AIProcess
{
    void AIProcess_StartRangeWaypointIdleTimer();

    uint8_t           unk00[0x08];
    MiddleHighProcessData*    pMiddleHigh; // 0x08
};

void AIProcess::AIProcess_StartRangeWaypointIdleTimer()
{
    if (pMiddleHigh)
        pMiddleHigh->value = AITimer_fTimer + fAIRangeStartIdlingCooldown_uValue_str;
}
}   // namespace ns_AIProcess_StartRangeWaypointIdleTimer

// @f4 0x140e79e40  game/ai/AIProcess_MiddleHigh.cpp:6619
extern "C" {
    extern float real_ff7fffff;
}

struct AIProcess_ClearRangeWaypointIdleTimer_Object {
    uint64_t unk00;
    uint64_t target_ptr;
};

extern "C" void AIProcess_ClearRangeWaypointIdleTimer(AIProcess_ClearRangeWaypointIdleTimer_Object* self) {
    uint64_t rdx_val = self->target_ptr;

    if (rdx_val != 0) {
        float val = real_ff7fffff;
        uint32_t* target = reinterpret_cast<uint32_t*>(rdx_val);
        target[0x464 / 4] = *reinterpret_cast<uint32_t*>(&val);
    }
}

// @f4 0x140e79e70  game/ai/AIProcess_MiddleHigh.cpp:6613
extern "C" {
extern float AITimer_fTimer;
}

// AIProcess_GetRangeWaypointIdleTimeRemaining: return the offset value, or zero when unbound.
float AIProcess_GetRangeWaypointIdleTimeRemaining(void* self)
{
    void* obj = *(void* *)&((fields::AIProcess *)self)->pMiddleHigh;
    float result = 0.0f;
    if (obj) result = *(float*)((char*)obj + 0x464) - AITimer_fTimer;
    return result;
}

// @f4 0x140e79ed0  game/ai/AIProcess_MiddleHigh.cpp:6650
namespace ns_AIProcess_ClearNodes {
extern "C" void* memset_2(void* dest, int value, size_t count);

struct AIProcess {
    uint8_t unk00[8];
    uint8_t* pMiddleHigh;
};

extern "C" void AIProcess_ClearNodes(AIProcess* self)
{
    uint8_t* p = self->pMiddleHigh;
    if (p != nullptr) {
        memset_2(p + 0x120, 0, 0xD0);
        uint8_t* q = self->pMiddleHigh;
        *reinterpret_cast<uint64_t*>(q + 0x1F8) = 0;
        q = self->pMiddleHigh;
        *reinterpret_cast<uint64_t*>(q + 0x200) = 0;
        q = self->pMiddleHigh;
        *reinterpret_cast<uint64_t*>(q + 0x208) = 0;
    }
}
}   // namespace ns_AIProcess_ClearNodes

// @f4 0x140e7a360  game/ai/AIProcess_MiddleHigh.cpp:6722
namespace ns_AIProcess_LoadCharController {
// src: PC_PDB_2019 0x140e7a360  AIProcess::LoadCharController (Game/AI/AIProcess_MiddleHigh.cpp)

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};
class hkVector4f {  // src: reasoned (stand-in for hkVector4f)
public:
    __m128 m_quad;
    hkVector4f() {}
    hkVector4f(const NiPoint3& p) { m_quad.m128_f32[0] = p.x; m_quad.m128_f32[1] = p.y; m_quad.m128_f32[2] = p.z; m_quad.m128_f32[3] = 0.0f; }
    hkVector4f(const NiPoint3& p, float scale_) {
        const float scale = scale_;
        m_quad.m128_f32[0] = scale * p.x;
        m_quad.m128_f32[1] = scale * p.y;
        m_quad.m128_f32[2] = p.z * scale;
        m_quad.m128_f32[3] = 0.0f;
    }
};

class hknpCharacterState {
public:
    enum hknpCharacterStateType { };
};

class bhkCharacterController {
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42(); virtual void VSlot43();
    virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46(); virtual void VSlot47();
    virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50(); virtual void VSlot51();
    virtual void VSlot52(); virtual void VSlot53(); virtual void VSlot54(); virtual void VSlot55();
    virtual void VSlot56(); virtual void VSlot57();
    virtual void SetLinearVelocityImpl(const hkVector4f& v);   // slot 58 (+0x1d0)  // src: reasoned

    void SetTrueState(hknpCharacterState::hknpCharacterStateType s);
    void SetPosition(const NiPoint3& p);
    void SetBumperEnabled(bool b);

    char pad008[0x160 - 8];
    char unk160[0x10];      // +0x160
    char pad170[0x10];
    char unk180[0x10];      // +0x180
    char pad190[0x1e0 - 0x190];
    hkVector4f unk1e0;      // +0x1e0
    char pad1f0[0x250 - 0x1f0];
    char unk250[0xc];       // +0x250
    char pad25c[0x300 - 0x25c];
    uint32_t flags;         // +0x300
    uint32_t wantState;     // +0x304
    char pad308[0x324 - 0x308];
    float fJumpHeight;
    float fFallStartHeight;
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
};

class MiddleHighProcessData {
public:
    char pad[0x3e0];
    bhkCharacterController* pCharController;   // +0x3e0
};

class ActorState {
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual int GetKnockState();   // slot 36 (+0x120)  // src: reasoned
};

class Actor {
public:
    virtual void VSlot0();
    void SetChaseBip(bool b);
    char pad008[0x128 - 8];
    ActorState state;    // +0x128
};

class Actor_V {   // vtable view of Actor for slot 90 (+0x2d0)
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42(); virtual void VSlot43();
    virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46(); virtual void VSlot47();
    virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50(); virtual void VSlot51();
    virtual void VSlot52(); virtual void VSlot53(); virtual void VSlot54(); virtual void VSlot55();
    virtual void VSlot56(); virtual void VSlot57(); virtual void VSlot58(); virtual void VSlot59();
    virtual void VSlot60(); virtual void VSlot61(); virtual void VSlot62(); virtual void VSlot63();
    virtual void VSlot64(); virtual void VSlot65(); virtual void VSlot66(); virtual void VSlot67();
    virtual void VSlot68(); virtual void VSlot69(); virtual void VSlot70(); virtual void VSlot71();
    virtual void VSlot72(); virtual void VSlot73(); virtual void VSlot74(); virtual void VSlot75();
    virtual void VSlot76(); virtual void VSlot77(); virtual void VSlot78(); virtual void VSlot79();
    virtual void VSlot80(); virtual void VSlot81(); virtual void VSlot82(); virtual void VSlot83();
    virtual void VSlot84(); virtual void VSlot85(); virtual void VSlot86(); virtual void VSlot87();
    virtual void VSlot88(); virtual void VSlot89();
    virtual bool IsInAir();   // slot 90 (+0x2d0)  // src: reasoned
};

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apBuffer, unsigned int auiSize, unsigned int auiElemSize);
    char pad[40];
};

class BGSLoadFormData {
public:
    Actor* GetActor();
    char pad[40];
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

class MiddleLowProcessData;
class AIProcess {
public:
    void LoadCharController(BGSLoadFormBuffer* apLoadGameBuffer);
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

extern const float fBS2HkScaleSC_AIProcess_MiddleHigh;        // fBS2HkScaleSC
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern const __m128 xmm_000000003f8000000000000000000000;

void AIProcess::LoadCharController(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* pActor = apLoadGameBuffer->GetActor();
    if (pMiddleHigh) {
        bhkCharacterController* pController = pMiddleHigh->pCharController;
        if (pController) {
            unsigned char cstate = 0;
            apLoadGameBuffer->LoadDataEndian(&cstate, 1, 1);
            pController->SetTrueState((hknpCharacterState::hknpCharacterStateType)cstate);

            unsigned char cwantState = 0;
            apLoadGameBuffer->LoadDataEndian(&cwantState, 1, 1);
            pController->wantState = cwantState;

            uint32_t iflags = 0;
            apLoadGameBuffer->LoadDataEndian(&iflags, 4, 4);
            pController->flags &= 0x40000000;
            pController->flags |= iflags;
            if (iflags & 0x800) {
                NiPoint3 pos;
                apLoadGameBuffer->LoadDataEndian(&pos, 12, 4);
                pController->SetPosition(pos);
            }

            if (pActor && pActor->state.GetKnockState() == 0)
                pActor->SetChaseBip(false);

            apLoadGameBuffer->LoadDataEndian(pController->unk160, 16, 4);
            apLoadGameBuffer->LoadDataEndian(pController->unk180, 16, 4);
            apLoadGameBuffer->LoadDataEndian(pController->unk250, 12, 4);

            NiPoint3 linearVelocity;
            apLoadGameBuffer->LoadDataEndian(&linearVelocity, 12, 4);
            pController->SetLinearVelocityImpl(hkVector4f(linearVelocity, fBS2HkScaleSC_AIProcess_MiddleHigh));

            float ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            if (pActor) {
                pController->fJumpHeight = ftemp;
                apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
                pController->fFallStartHeight = ftemp;
            } else {
                pController->fGravity = ftemp;
            }
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->fFallTime = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->fPitchAngle = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->fPitchMult = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->fRollAngle = ftemp;

            bool btemp;
            apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
            pController->SetBumperEnabled(btemp);

            if (pActor) {
                int knock = pActor->state.GetKnockState();
                if (knock == 3 || knock == 7) {
                    pController->SetTrueState((hknpCharacterState::hknpCharacterStateType)(((Actor_V*)pActor)->IsInAir() ? 6 : 0));
                    pController->SetLinearVelocityImpl(g_vectorfConstants_2_m128_f32_0);
                    pController->unk1e0.m_quad = xmm_000000003f8000000000000000000000;
                }
            }
        }
    }
}
}   // namespace ns_AIProcess_LoadCharController

// @f4 0x140e7a7b0  game/ai/AIProcess_MiddleHigh.cpp:9802
void MiddleHighUtil_AddActorWeaponsToTargetKeywords(void* object, void* argument);

void AIProcess_GetCurrentEquipmentArray(void* unused, void* object, void* argument)
{
    if (object != NULL)
    {
        MiddleHighUtil_AddActorWeaponsToTargetKeywords(object, argument);
    }
}

// @f4 0x140e7a7d0  game/ai/AIProcess_MiddleHigh.cpp:9896
namespace ns_AIProcess_SetWeaponBonesCulled {
unsigned __int64 AIProcess_CullWeapons(unsigned __int64, unsigned int);
unsigned __int64 AIProcess_UncullWeapons(unsigned __int64, unsigned int);
unsigned char SetWeaponBonesCulledHelper(unsigned __int64, unsigned int);

unsigned char AIProcess_SetWeaponBonesCulled(unsigned __int64 auiArg0, unsigned __int64 arActor, bool aCullStateToSet, unsigned int aeWeaponCullType)
{
	unsigned __int64 v0;
	if ((unsigned char)aCullStateToSet)
	{
	unsigned __int64 cullWeapons = AIProcess_CullWeapons(auiArg0, (unsigned int)aeWeaponCullType);
	v0 = cullWeapons;
	}
	else
	{
	unsigned __int64 uncullWeapons = AIProcess_UncullWeapons(auiArg0, (unsigned int)aeWeaponCullType);
	v0 = uncullWeapons;
	}
	unsigned __int64 v1;
	v1 = v0;
	if ((unsigned char)v0)
	{
	unsigned char r2 = SetWeaponBonesCulledHelper(arActor, (unsigned char)((unsigned char)aCullStateToSet));
	if ((unsigned char)r2)
	{
	return 1;
	}
	v1 = r2;
	}
	return 0;
}
}   // namespace ns_AIProcess_SetWeaponBonesCulled

// @f4 0x140e7a830  game/ai/AIProcess_MiddleHigh.cpp:9909
namespace ns_AIProcess_UpdateWeaponCullState {
extern "C" void SetWeaponBonesCulledHelper(void* self, uint8_t flag);

struct AIProcess {
    uint64_t pMiddleLow;
    uint8_t* pMiddleHigh;
};

extern "C" void AIProcess_UpdateWeaponCullState(AIProcess* self, void* arActor)
{
    uint8_t* ptr = self->pMiddleHigh;
    uint32_t flag;
    if (ptr != nullptr && ptr[0x498] <= 0) {
        flag = 0;
    } else {
        flag = 1;
    }
    SetWeaponBonesCulledHelper(arActor, (uint8_t)flag);
}
}   // namespace ns_AIProcess_UpdateWeaponCullState

// @f4 0x140e7a870  game/ai/AIProcess_MiddleHigh.cpp:9914
struct AIProcess_ResetCullWeapons_State
{
    uint8_t unk000[0x498];
    uint8_t mode;  // 0x498
    uint8_t unk499;
    uint8_t ready; // 0x49a
};

// Reasoned: resets the state to mode 2.
struct AIProcess_ResetCullWeapons_Owner
{
    void AIProcess_ResetCullWeapons();

    uint64_t             unk00;
    AIProcess_ResetCullWeapons_State* state; // 0x08
};

void AIProcess_ResetCullWeapons_Owner::AIProcess_ResetCullWeapons()
{
    if (state)
    {
        state->ready = 0;
        state->mode = 2;
    }
}

// @f4 0x140e7a8a0  game/ai/AIProcess_MiddleHigh.cpp:9923
struct AIProcess_GetShouldWeaponsBeCulled_State
{
    uint8_t unk000[0x498];
    uint8_t mode; // 0x498
};

// Reasoned: whether there is no state (0x08) or its mode is nonzero.
struct AIProcess_GetShouldWeaponsBeCulled_Owner
{
    bool AIProcess_GetShouldWeaponsBeCulled() const;

    uint64_t             unk00;
    AIProcess_GetShouldWeaponsBeCulled_State* state; // 0x08
};

bool AIProcess_GetShouldWeaponsBeCulled_Owner::AIProcess_GetShouldWeaponsBeCulled() const
{
    if (!state || state->mode > 0)
        return true;
    return false;
}

// @f4 0x140e7a8c0  game/ai/AIProcess_MiddleHigh.cpp:9930
namespace ns_AIProcess_QAnimWeaponCulled {
struct MiddleHighProcessData
{
    uint8_t unk00[0x498];
    uint8_t ucWeaponCullCounter;
};

struct AIProcess
{
    uint8_t unk00[0x8];
    MiddleHighProcessData* pMiddleHigh;
};

extern "C" bool AIProcess_QAnimWeaponCulled(const AIProcess* self)
{
    if (self->pMiddleHigh != nullptr)
    {
        if (self->pMiddleHigh->ucWeaponCullCounter & 1)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_AIProcess_QAnimWeaponCulled

// @f4 0x140e7a8e0  game/ai/AIProcess_MiddleHigh.cpp:9937
namespace ns_AIProcess_QCodeWeaponCulled {
class MiddleHighProcessData;
struct AIProcess
{
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
};

struct DataStruct
{
    uint8_t unk00[0x498];
    uint8_t unk498;
};

extern "C" uint8_t AIProcess_QCodeWeaponCulled(const AIProcess* self)
{
    void* data_ptr = self->pMiddleHigh;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk498;
    }

    return 1;
}
}   // namespace ns_AIProcess_QCodeWeaponCulled

// @f4 0x140e7a900  game/ai/AIProcess_MiddleHigh.cpp:3468
namespace ns_AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh {
// src: PC_PDB_2019 0x140e7a900

class Actor;
class TESPackage;
class AIProcess;

// The two interrupt slots of a package's interrupt data list.
enum PACK_INTERRUPT_SLOT {
    kInterruptSlot_Reference = 4
};

// A typed reference handle: the raw number handed out by the handle manager.
struct BSPointerHandle {
    unsigned int iBits;
};

class BGSPackageDataList {
};

struct BGSPackageData {
    unsigned char m_pad00[8];
    BGSPackageDataList m_interruptData;
};

struct PACKAGE_DATA {
    unsigned char m_pad00[4];
    unsigned char cPackType;
};

class TESPackage {
public:
    unsigned char m_pad00[0x20];
    PACKAGE_DATA PackData;
};

class AIProcess {
public:
    unsigned char m_pad00[0x28];
    BGSPackageData* m_packageData;

    void InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage,
                                                           TESObjectREFR* apTarget);
};

class Actor {
public:
    unsigned char m_pad00[0x300];
    AIProcess* pCurrentProcess;
    unsigned char m_pad308[0x134];
    unsigned int uiFlags;
};

extern "C" unsigned int TESPackage_QInterruptOverrideType(TESPackage* a_package);
extern "C" void TESPackage_SetInterruptOverrideType(TESPackage* a_package, int a_type);
extern "C" void Actor_EndInterruptPackage(Actor* a_actor, bool a_end);
extern "C" void TESPackage_InitializeChosenPackage(TESPackage* a_package, Actor* a_actor);
extern "C" void AIProcess_StartNewPackage(AIProcess* a_this, Actor* a_actor, TESPackage* a_package);
extern "C" void AIProcess_SetCurrentPackage(AIProcess* a_this, TESPackage* a_package, Actor* a_actor);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(BSPointerHandle* a_handle, TESObjectREFR* a_refr);
extern "C" void BGSPackageDataList_RemapInterruptData(BGSPackageDataList* a_list, unsigned int a_target,
                             unsigned int a_location, BSPointerHandle* a_handle);

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

// AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh  // src: PC_PDB_2019 0x140e7a900
void AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage,
                                                                 TESObjectREFR* apTarget)
{
    if (TESPackage_QInterruptOverrideType(&arPackage) != kInterruptSlot_Reference)
        TESPackage_SetInterruptOverrideType(&arPackage, kInterruptSlot_Reference);
    arActor.uiFlags &= ~1u;
    Actor_EndInterruptPackage(&arActor, false);

    if (TESPackage_QInterruptOverrideType(&arPackage) != kInterruptSlot_Reference)
        TESPackage_SetInterruptOverrideType(&arPackage, kInterruptSlot_Reference);
    arActor.uiFlags &= ~1u;
    Actor_EndInterruptPackage(&arActor, false);

    AIProcess* pCurrentProcess = arActor.pCurrentProcess;
    if (pCurrentProcess != nullptr)
    {
        TESPackage_InitializeChosenPackage(&arPackage, &arActor);
        AIProcess_StartNewPackage(this, &arActor, &arPackage);
        AIProcess_SetCurrentPackage(this, &arPackage, &arActor);
        if (arPackage.PackData.cPackType == 18)
        {
            BGSPackageData* pData = pCurrentProcess->m_packageData;
            if (pData != nullptr)
            {
                BSPointerHandle htarget;
                unsigned int iBits;
                if (apTarget != nullptr && (apTarget->m_uiRefCount & 0x3FF) == 0)
                    iBits = BSUntypedPointerHandle_21_5_hNull;
                else
                {
                    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&htarget, apTarget);
                    iBits = htarget.iBits;
                }
                htarget.iBits = iBits;
                BGSPackageDataList_RemapInterruptData(&pData->m_interruptData, kInterruptSlot_Reference,
                              kInterruptSlot_Reference, &htarget);
            }
        }
    }
}
}   // namespace ns_AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh

// @f4 0x140e7aa10  game/ai/AIProcess_MiddleHigh.cpp:9691
namespace ns_AIProcess_SetupCharacterControllerForSitSleep {
class NiAVObject;
class bhkWorld;
class TESObjectCELL;
class MiddleHighProcessData;

enum COL_LAYER { COL_LAYER_30 = 30, COL_LAYER_33 = 33 };

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7f); }
    unsigned int uiFilter;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const throw();
};

struct hknpMotionPropertiesId {
    enum Preset { STATIC, DYNAMIC, KEYFRAMED };
};
enum BIPED_PART { BIPED_PART_20 = 20 };

class TaskQueueInterface {
public:
    void QueueHavokMotionChange(NiAVObject *__restrict ap3D, hknpMotionPropertiesId::Preset aeType, bool abForce) throw();
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject *apColObj, unsigned int auiFilter) throw();
    void QueueHavokCollisionLayerGroupChange(NiAVObject *__restrict ap3D, COL_LAYER aeLayer, unsigned int aiGroup) throw();
    void QueueHavokAdd(NiAVObject *__restrict ap3D, bhkWorld *apWorld, unsigned int auiGroup, BIPED_PART aIgnorePart) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class RagdollFurnitureModifier {
public:
    void SetRagdollInFurnitureForScene(NiAVObject &arObject, bool abInFurniture) throw();
};
extern RagdollFurnitureModifier *BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier;

namespace RagdollSystemUtils {
struct SetPhysicsWorldFunctor {
    bhkWorld *pWorld;
    bool bAdd;
};
}

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager() throw();
    template <class F> void ForEachAnimationGraph(F &arFunctor) throw();
    long refCount;
};

struct ManagerPtr {
    BSAnimationGraphManager *ptr;
    ManagerPtr() : ptr(0) {}
    BSAnimationGraphManager *operator->() const { return ptr; }
    ~ManagerPtr() {
        BSAnimationGraphManager *object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

class IAnimationGraphManagerHolder {
public:
    virtual void vf00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr &arManager) const;
    bool GetAnimationGraphManager(ManagerPtr &arManager) const throw() {
        bool bResult = GetAnimationGraphManagerImpl(arManager);
        return bResult;
    }
};

class TESObjectREFR;
class Actor;
extern NiAVObject *TESObjectREFR_Get3D(TESObjectREFR const *self) throw();
extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self) throw();

class TESObjectREFR {
public:
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x48 - 0x1b];
    IAnimationGraphManagerHolder animHolder;
    char pad50[0xb8 - 0x50];
    TESObjectCELL *parentCell;
};

class Actor : public TESObjectREFR {
public:
    char padc0[0x43c - 0xc0];
    unsigned int uiFlags43c;
    bool GetFlag(unsigned int bit) const { return ((uiFlags43c >> bit) & 1) != 0; }
    CFilter GetCollisionFilter() const throw();
};

static __forceinline Actor *AsActor(TESObjectREFR *p) { return p->formType == 0x41 ? static_cast<Actor *>(p) : 0; }

class MiddleHighProcessData {
public:
    char pad[0x3e0];
    bhkNPCollisionObject *pCharController;
};

class MiddleLowProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    bool ShouldDisableCharController(const TESObjectREFR *apFurnitureRef, unsigned int aiFurnitureNum) const throw();
    void SetupCharacterControllerForSitSleep(Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID);
};

// src: PC_PDB_2019 0x140e7aa10
void AIProcess::SetupCharacterControllerForSitSleep(Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID) {
    if (pMiddleHigh) {
        Actor *pFurnitureActor = apFurniture ? AsActor(apFurniture) : 0;
        bool bActorFurniture = pFurnitureActor ? pFurnitureActor->GetFlag(1) : false;
        NiAVObject *p3D = TESObjectREFR_Get3D(&arActor);
        if (bActorFurniture || ShouldDisableCharController(apFurniture, aiFurnitureID)) {
            bhkWorld *pWorld = arActor.parentCell ? TESObjectCELL_GetbhkWorld(arActor.parentCell) : 0;
            unsigned int uiGroup = arActor.GetCollisionFilter().GetSystemGroup();
            if (bActorFurniture)
                uiGroup = AsActor(apFurniture)->GetCollisionFilter().GetSystemGroup();
            if (p3D)
                BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier->SetRagdollInFurnitureForScene(*p3D, true);
            RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc;
            setWorldFunc.pWorld = 0;
            setWorldFunc.bAdd = false;
            {
                ManagerPtr spManager;
                if (arActor.animHolder.GetAnimationGraphManager(spManager))
                    spManager->ForEachAnimationGraph(setWorldFunc);
            }
            TaskQueueInterface_pInstance->QueueHavokMotionChange(p3D, hknpMotionPropertiesId::KEYFRAMED, false);
            bhkNPCollisionObject *pColObj = pMiddleHigh ? pMiddleHigh->pCharController : 0;
            if (pColObj) {
                CFilter filter = pColObj->GetCollisionFilterInfo();
                if (filter.GetLayer() == COL_LAYER_30)
                    filter.uiFilter |= 0x8000;
                TaskQueueInterface_pInstance->QueueHavokCollisionFilterChange(pColObj, filter.uiFilter);
            }
            TaskQueueInterface_pInstance->QueueHavokCollisionLayerGroupChange(p3D, COL_LAYER_33, uiGroup);
            TaskQueueInterface_pInstance->QueueHavokAdd(p3D, pWorld, 0, BIPED_PART_20);
        }
    }
}
}   // namespace ns_AIProcess_SetupCharacterControllerForSitSleep

// @f4 0x140e7ace0  game/ai/AIProcess_MiddleHigh.cpp:9788
namespace ns_AIProcess_GetEquippedItemArrayLock {
class MiddleHighProcessData;
struct AIProcess
{
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
};

extern "C" void* AIProcess_GetEquippedItemArrayLock(const AIProcess* self)
{
    void* data_ptr = self->pMiddleHigh;

    if (data_ptr != nullptr)
    {
        return (void*)((uintptr_t)data_ptr + 0x280);
    }

    return nullptr;
}
}   // namespace ns_AIProcess_GetEquippedItemArrayLock

// @f4 0x140e7ad00  game/ai/AIProcess_MiddleHigh.cpp:9794
namespace ns_AIProcess_GetEquippedItemArray {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x288.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x288];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    Member* AIProcess_GetEquippedItemArray() const;
};

// The part's member, or the default when there is no part.
Member* AIProcess::AIProcess_GetEquippedItemArray() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_AIProcess_GetEquippedItemArray

// @f4 0x140e7b970  game/ai/AIProcess_MiddleHigh.cpp:3097
struct AIProcess_SetAnimActionSuccess_Data
{
    uint8_t  unk000[0x494];
    uint16_t value; // 0x494
};

// Reasoned: updates the 16-bit value of the optional data at 0x8.
struct AIProcess_SetAnimActionSuccess_Owner
{
    void AIProcess_SetAnimActionSuccess(uint16_t v);

    uint8_t        unk00[0x8];
    AIProcess_SetAnimActionSuccess_Data* data; // 0x8
};

void AIProcess_SetAnimActionSuccess_Owner::AIProcess_SetAnimActionSuccess(uint16_t v)
{
    if (data)
        data->value = v;
}

// @f4 0x140e7c040  game/ai/AIProcess_MiddleHigh.cpp:5681
namespace ns_AIProcess_RemoveCommandedActor {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // The index of the first element equal to the item, or -1.
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < size && uiIndex == static_cast<uint32_t>(-1); ++i)
        {
            if (static_cast<const T*>(Allocator::data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (CommandedActorData, 16 bytes: the commanded actor's handle first)
class ActiveEffect;
struct CommandedActorData
{
    uint32_t uiActorHandle;   // 0x00
    uint32_t uiPad04;
    ActiveEffect* pCommand;           // 0x08

    bool operator==(const CommandedActorData& arOther) const { return uiActorHandle == arOther.uiActorHandle; }
};

// src: PC_PDB_2019 (MiddleHighProcessData: its commanded actors at 0x108)
struct MiddleHighProcessData
{
    char cData00[0x108];
    BSTArray<CommandedActorData> CommandedActors;   // 0x108
};

// src: PC_PDB_2019 (AIProcess: the middle-high data at 0x08)
class MiddleLowProcessData;
class AIProcess
{
private:
    void RemoveCommandedActor(CommandedActorData& arCommandedActorData);

    MiddleLowProcessData* pCachedValues;                       // 0x00
    MiddleHighProcessData* pMiddleHigh;        // 0x08
};

// Removes the actor from the ones this process commands.
// src: PC_PDB_2019 0x140e7c040
void AIProcess::RemoveCommandedActor(CommandedActorData& arCommandedActorData)
{
    if (pMiddleHigh)
    {
        const uint32_t uiIndex = pMiddleHigh->CommandedActors.Find(arCommandedActorData);
        if (uiIndex < pMiddleHigh->CommandedActors.size)
            pMiddleHigh->CommandedActors.RemoveFast(uiIndex);
    }
}
}   // namespace ns_AIProcess_RemoveCommandedActor

// @f4 0x140e7c0e0  game/ai/AIProcess_MiddleHigh.cpp:5693
namespace ns_AIProcess_DispelCommandedActor {
class AIProcess;
extern "C" void ActiveEffect_Dispel(void* self, uint32_t flags);
extern "C" void AIProcess_RemoveCommandedActor(void* self, void* arg);

extern "C" void AIProcess_DispelCommandedActor(AIProcess* self, CommandedActorData* arCommandedActorData)
{
    void* inner = arCommandedActorData->pActiveEffect;
    if (inner != nullptr) {
        ActiveEffect_Dispel(inner, 0);
    }
    AIProcess_RemoveCommandedActor(self, arCommandedActorData);
}
}   // namespace ns_AIProcess_DispelCommandedActor

// @f4 0x140e7c950  game/ai/AIProcess_MiddleHigh.cpp:7480
namespace ns_AIProcess_ProcessNotify {
class Actor;
extern "C" void AIProcess_SetTargetForPackage(void* self);
extern "C" void AIProcess_AddToProcedureIndexRunning(void* self, void* a, uint32_t b);

extern "C" void AIProcess_ProcessNotify(AIProcess* self, Actor* apActor)
{
    if (self->pMiddleHigh != nullptr
        && self->hTarget.iBits == 0) {
        AIProcess_SetTargetForPackage(self);
    }
    AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
}
}   // namespace ns_AIProcess_ProcessNotify

// @f4 0x140e7c9a0  game/ai/AIProcess_MiddleHigh.cpp:7835
namespace ns_AIProcess_UpdateAnimGraphEventTimeout {
struct MiddleHighProcessData;
struct ActorState;

struct MiddleHighProcessData
{
    uint8_t pad0[0x440];
    float fAnimGraphEventTimeout;
};

struct ActorState
{
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35();
    virtual unsigned int vf36();
};

struct Actor
{
    uint8_t pad0[0x128];
    ActorState animGraphEventInterface;
};

class AIProcess
{
public:
    uint8_t pad0[8];
    MiddleHighProcessData* pMiddleHigh;
public:
    void UpdateAnimGraphEventTimeout(Actor& arActor, float afDeltaTime);
};

extern "C" void Actor_StopInteractingQuick(Actor*, bool, bool, bool);
extern "C" void Actor_HandleFailedInteractionPackage(Actor*);

// src: PC_PDB_2019 0x140e7c9a0  AIProcess::UpdateAnimGraphEventTimeout(Actor&, float)
void AIProcess::UpdateAnimGraphEventTimeout(Actor& arActor, float afDeltaTime)
{
    Actor* actor = &arActor;
    AIProcess* process = this;
    MiddleHighProcessData* data = process->pMiddleHigh;
    if (data)
    {
        float timeout = data->fAnimGraphEventTimeout;
        if (timeout > 0.0f)
        {
            timeout -= afDeltaTime;
            if (!(timeout > 0.0f))
            {
                timeout = 0.0f;
                Actor_HandleFailedInteractionPackage(actor);
                int index = (int)(actor->animGraphEventInterface.vf36() - 1);
                if ((unsigned int)index <= 7)
                {
                    switch (index)
                    {
                    case 0: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 1: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 2: break;
                    case 3: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 4: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 5: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 6: break;
                    case 7: Actor_StopInteractingQuick(actor, true, true, true); break;
                    }
                }
            }
            process->pMiddleHigh->fAnimGraphEventTimeout = timeout;
        }
    }
}
}   // namespace ns_AIProcess_UpdateAnimGraphEventTimeout

// @f4 0x140e7ca70  game/ai/AIProcess_MiddleHigh.cpp:8526
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_FindBedChairs {
#define NIPOINT3_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
class TESObjectCELL;
class TESBoundObject;
class MiddleLowProcessData;

// src: PC_PDB_2019 (the reference's base classes and object data).
class BSHandleRefObject : public NiRefObject {};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingRemovals;
    BSSpinLock lock;
    bool notifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};


struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BGSInventoryListEvent {
public:
    struct Event;
};
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

struct __declspec(align(16)) OBJ_REFR {
    __declspec(align(16)) NiPoint3 angle;
    __declspec(align(16)) NiPoint3 location;
    TESBoundObject* objectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESForm* GetOwner() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 (package query symbols).
class PackageLocation {
public:
    TESObjectCELL* GetAsInteriorCell(Actor& actor) const;
};

// src: modding community (the package type and schedule records).
enum PTYPE : unsigned char {
    kEat = 3
};

struct PackageSchedule {
    signed char month;
    signed char dayOfWeek;
    unsigned char date;
    signed char hour;
    int duration;
    int reserved;
};

class TESPackage : public TESForm {
public:
    bool GetAcquireRadius(Actor* actor, float& radius);
    unsigned int GetLocationRadius(Actor* actor);
    const NiPoint3 GetLocationCoord(Actor* actor);

    unsigned int packageFlags;
    PTYPE packageType;
    unsigned char interruptOverride;
    unsigned char preferredSpeed;
    unsigned short packageTypeFlags;
    unsigned short interruptFlags;
    PackageSchedule schedule;
    PackageLocation* packageLocation;
};

// src: PC_PDB_2019 (reference enumeration signature).
class TESDataHandler {
public:
    void EnumReferencesCloseToPoint(TESObjectCELL* cell, const NiPoint3& point, float radius,
                                    const NiPoint3& secondPoint, float secondRadius,
                                    bool (*callback)(TESObjectREFR*, __int64), __int64 context);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern SettingT<GameSettingCollection> fAIFindBedChairsDistance;
extern const float real_7f7fffff;

typedef BSSimpleList<TESObjectREFR*> FurnitureList;
void BSSimpleList_TESObjectREFR_RemoveAll(FurnitureList* list, void (*callback)(FurnitureList*, void*), void* context);
bool EvaluateReferenceforSitSleep(TESObjectREFR* reference, __int64 context);

// src: PC_PDB_2019 (array and process class names).
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index)
    {
        return static_cast<T*>(QBuffer())[index];
    }
};

// src: reasoned name (the furniture search callback's context).
struct BedChairSearchResults {
    Actor* actor;
    BSScrapArray<TESObjectREFR*> references;
    bool sit;
};

struct MiddleHighProcessData {
    // src: reasoned name (the process state preceding the furniture list).
    std::aligned_storage<0xa8, 8>::type processState;
    FurnitureList bedChairs;  // src: reasoned name (candidate furniture for the process).
};

class AIProcess {
    TESPackage* GetPackageThatIsRunning();
    void FindBedChairs(Actor* apActor, bool abSit, TESObjectREFR* apRefLoc);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: reasoned name (a newly allocated furniture list entry).
struct FurnitureListEntry : FurnitureList {
    explicit FurnitureListEntry(TESObjectREFR* const& item)
    {
        TESObjectREFR* previous = item;
        m_pkNext = 0;
        m_item = previous;
    }
};

// src: PC_PDB_2019 0x140e7ca70
void AIProcess::FindBedChairs(Actor* apActor, bool abSit, TESObjectREFR* apRefLoc)
{
    const NiPoint3& actorPosition = apActor->data.location;
    NiPoint3 pointB(actorPosition.x, actorPosition.y, actorPosition.z);
    TESObjectCELL* cell = apActor->pParentCell;
    TESPackage* package = GetPackageThatIsRunning();
    if (!package)
        return;

    // Q14: Keep the package location lookup before the radius initialization.
    PackageLocation* location = package->packageLocation;
    float facquireDist = 0.0f;
    if (package->packageType == kEat) {
        if (location && location->GetAsInteriorCell(*apActor))
            facquireDist = real_7f7fffff;
        else
            facquireDist = static_cast<float>(package->GetLocationRadius(apActor));
    } else if (!package->GetAcquireRadius(apActor, facquireDist)) {
        if (location && location->GetAsInteriorCell(*apActor))
            facquireDist = real_7f7fffff;
        else
            facquireDist = fAIFindBedChairsDistance.uValue.f;
    }

    BedChairSearchResults results;
    BSTArrayBase_ctor(&results.references);
    results.actor = apActor;
    results.sit = abSit;
    if (apRefLoc) {
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(apRefLoc->pParentCell, apRefLoc->data.location,
            facquireDist, apRefLoc->data.location, facquireDist, EvaluateReferenceforSitSleep,
            reinterpret_cast<__int64>(&results));
    } else {
        TESDataHandler* handler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        handler->EnumReferencesCloseToPoint(cell, pointB, facquireDist,
            package->GetLocationCoord(apActor), facquireDist, EvaluateReferenceforSitSleep,
            reinterpret_cast<__int64>(&results));
    }

    MiddleHighProcessData* process = pMiddleHigh;
    while (process->bedChairs.m_pkNext) {
        FurnitureList* next = process->bedChairs.m_pkNext->m_pkNext;
        process->bedChairs.m_pkNext->m_pkNext = 0;
        FurnitureList* node = process->bedChairs.m_pkNext;
        if (node) {
            BSSimpleList_TESObjectREFR_RemoveAll(node, 0, 0);
            MemoryManager::Instance().Deallocate(node, false);
        }
        process->bedChairs.m_pkNext = next;
    }
    process->bedChairs.m_item = 0;

    for (unsigned int index = 0; index < results.references.size; ++index) {
        TESObjectREFR*& reference = results.references[index];
        FurnitureList* list = &pMiddleHigh->bedChairs;
        TESObjectREFR* item = reference;
        if (!item)
            continue;

        if (list->m_item) {
            void* storage = MemoryManager::Instance().Allocate(sizeof(FurnitureList), 0, false);
            FurnitureList* node = storage ? new (storage) FurnitureListEntry(list->m_item) : 0;
            node->m_pkNext = list->m_pkNext;
            list->m_pkNext = node;
            list->m_item = reference;
        } else {
            list->m_item = item;
        }
    }

    FurnitureList* head = &pMiddleHigh->bedChairs;
    if (head) {
        bool swapped = true;
        for (; head && swapped; head = head->m_pkNext) {
            swapped = false;
            for (FurnitureList* node = head; node; node = node->m_pkNext) {
                TESObjectREFR* first = head->m_item;
                TESObjectREFR* second = node->m_item;
                if (!first->GetOwner() && second->GetOwner()) {
                    if (second)
                        head->m_item = second;
                    if (first)
                        node->m_item = first;
                    swapped = true;
                }
            }
        }
    }

    if (results.references.data) {
        results.references.Deallocate();
        results.references.size = 0;
    }
    BSTArrayBase_dtor(&results.references);
}
}   // namespace ns_AIProcess_FindBedChairs
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140e7cdf0  game/ai/AIProcess_MiddleHigh.cpp:9811
namespace ns_AIProcess_CullWeapons {
extern unsigned int WeaponCullBooleanNumBits;
extern unsigned char WeaponCullBooleanMask;

enum WEAPON_CULL_TYPE {
    WEAPON_CULL_TYPE_REFCOUNT = 0
};

struct MiddleHighProcessData {
    unsigned char pad0[0x498];
    unsigned char ucWeaponCull;
};

class MiddleLowProcessData;
class AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;

    bool AreWeaponsCulled() const {
        return !pMiddleHigh || pMiddleHigh->ucWeaponCull > 0;
    }

    bool CullWeapons(WEAPON_CULL_TYPE aWeaponCullType);
};

// src: PC_PDB_2019 0x140e7cdf0
bool AIProcess::CullWeapons(WEAPON_CULL_TYPE aWeaponCullType) {
    bool bResult = !AreWeaponsCulled();
    if (pMiddleHigh) {
        if (aWeaponCullType == WEAPON_CULL_TYPE_REFCOUNT) {
            unsigned char count = pMiddleHigh->ucWeaponCull >> WeaponCullBooleanNumBits;
            pMiddleHigh->ucWeaponCull = (unsigned char)((pMiddleHigh->ucWeaponCull & WeaponCullBooleanMask) | ((unsigned char)(count + 1) << WeaponCullBooleanNumBits));
        } else {
            pMiddleHigh->ucWeaponCull |= (unsigned char)aWeaponCullType;
        }
        bResult &= (pMiddleHigh->ucWeaponCull > 0);
    }
    return bResult;
}
}   // namespace ns_AIProcess_CullWeapons

// @f4 0x140e7ce80  game/ai/AIProcess_MiddleHigh.cpp:9832
namespace ns_AIProcess_UncullWeapons {
enum WEAPON_CULL_TYPE { kCountedCull = 0 };
extern unsigned int WeaponCullBooleanNumBits;
extern uint8_t WeaponCullBooleanMask;

struct MiddleHighProcessData {
    uint8_t& WeaponCullCode()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0x498);
    }
};
class AIProcess {
public:
    bool WeaponsCulled() const { return !pMiddleHigh || pMiddleHigh->WeaponCullCode() > 0; }
private:
    bool UncullWeapons(WEAPON_CULL_TYPE type);
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e7ce80
bool AIProcess::UncullWeapons(WEAPON_CULL_TYPE aWeaponCullType)
{
    bool changed = WeaponsCulled();
    if (pMiddleHigh) {
        uint8_t& code = pMiddleHigh->WeaponCullCode();
        if (aWeaponCullType == kCountedCull) {
            uint8_t count = code >> static_cast<uint8_t>(WeaponCullBooleanNumBits);
            if (count > 0) {
                --count;
                code = (count << WeaponCullBooleanNumBits) | (code & WeaponCullBooleanMask);
            }
        } else {
            code &= ~static_cast<uint8_t>(aWeaponCullType);
        }
        changed &= pMiddleHigh->WeaponCullCode() == 0;
    }
    return changed;
}
}   // namespace ns_AIProcess_UncullWeapons

// @f4 0x140e7cf10  game/ai/AIProcess_MiddleHigh.cpp:6513
namespace ns_AIProcess_StartDeferredKillTimer {
extern float fBetaDeferredKillTimer_uValue_str;

void AIProcess_StartDeferredKillTimer(AIProcess* self)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->pMiddleHigh);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x488);
    if (value2 <= 0) {
        return;
    }
    const float value3 = fBetaDeferredKillTimer_uValue_str;
    *reinterpret_cast<float*>(value1 + 0x454) = value3;
    return;
}
}   // namespace ns_AIProcess_StartDeferredKillTimer

// @f4 0x140e7cf40  game/ai/AIProcess_MiddleHigh.cpp:6524
namespace ns_AIProcess_UpdateDeferredKillTimer {
struct MiddleHighProcessData {
    uint8_t unk00[0x454];
    float fDeferredKillTimer;
    uint8_t unk458[0x30];
    uint32_t uiDeferredKill;
    uint8_t unk48c[0x29];
    uint8_t bScriptDeferredKill;
};

struct AIProcess {
    uint8_t unk00[8];
    MiddleHighProcessData* middleHigh;
};

struct Actor {
    uint8_t unk00[0x130];
    uint32_t flags130;
};

extern "C" void AIProcess_EndDeferredKill(AIProcess* self, uint32_t unk, Actor* actor);

// src: PC_PDB_2019 0x140e7cf40
void target(AIProcess* self, Actor* arActor, float afDelta) {
    MiddleHighProcessData* mh = self->middleHigh;
    if (!mh || mh->uiDeferredKill <= 0) {
        return;
    }
    if ((arActor->flags130 & 0x1c000) != 0) {
        return;
    }
    if (mh->bScriptDeferredKill != 0) {
        return;
    }
    mh->fDeferredKillTimer -= afDelta;
    if (self->middleHigh->fDeferredKillTimer <= 0.0f) {
        self->middleHigh->fDeferredKillTimer = 0.0f;
        AIProcess_EndDeferredKill(self, 0, arActor);
    }
}
}   // namespace ns_AIProcess_UpdateDeferredKillTimer

// @f4 0x140e7cfb0  game/ai/AIProcess_MiddleHigh.cpp:6552
void AIProcess_UpdateKillMoveTimer(uint64_t self, uint64_t arActor, float afDelta)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x458);
    if (!(value2 > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x458) = (value2 - afDelta);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const float value5 = *reinterpret_cast<const float*>(value4 + 0x458);
    if (!(_mm_cvtss_f32(_mm_setzero_ps()) >= value5)) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value4 + 0x458) = 0;
    *reinterpret_cast<uint32_t*>(arActor + 0x43c) = (*reinterpret_cast<const uint32_t*>(arActor + 0x43c) & 0xffffbfffu);
    return;
}

// @f4 0x140e7d000  game/ai/AIProcess_MiddleHigh.cpp:6578
void AIProcess_UpdateStaggerTimer(uint64_t self, uint64_t arActor, float afDelta)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x45c);
    if (!(value2 > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x45c) = (value2 - afDelta);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const float value5 = *reinterpret_cast<const float*>(value4 + 0x45c);
    if (!(_mm_cvtss_f32(_mm_setzero_ps()) >= value5)) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value4 + 0x45c) = 0;
    *reinterpret_cast<uint32_t*>(arActor + 0x134) = (*reinterpret_cast<const uint32_t*>(arActor + 0x134) & 0xfffffdffu);
    return;
}

// @f4 0x140e7d050  game/ai/AIProcess_MiddleHigh.cpp:6633
namespace ns_AIProcess_UpdateMountDismountTimer {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
			DeleteThis();
	}
};

class NiPointerActor_AIProcess_UpdateMountDismountTimer;

class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool GetMount(NiPointerActor_AIProcess_UpdateMountDismountTimer& arMount) const throw();   // Actor::GetMount
	void SetMountDismount(bool abFlag) throw();                                    // Actor::SetMountDismount
	bool IsDismountable() throw();                                               // Actor::IsDismountable
};

class NiPointerActor_AIProcess_UpdateMountDismountTimer
{
public:
	NiPointerActor_AIProcess_UpdateMountDismountTimer() throw() : m_pObject(0) {}
	~NiPointerActor_AIProcess_UpdateMountDismountTimer() throw()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	Actor* operator->() const throw() { return m_pObject; }

	Actor* m_pObject;
};

struct MiddleHighProcessData
{
	char pad[0x460];
	float fMountDismountTimer;
};

class MiddleLowProcessData;
class AIProcess
{
public:
	void UpdateMountDismountTimer(Actor& arActor, float afDelta);
	MiddleLowProcessData* pMiddleLow;
	MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e7d050
void AIProcess::UpdateMountDismountTimer(Actor& arActor, float afDelta)
{
	if (!pMiddleHigh)
		return;
	if (0.0f >= pMiddleHigh->fMountDismountTimer)
		return;
	NiPointerActor_AIProcess_UpdateMountDismountTimer spmount;
	if (!arActor.GetMount(spmount) || spmount->IsDismountable())
		pMiddleHigh->fMountDismountTimer -= afDelta;
	if (pMiddleHigh->fMountDismountTimer <= 0.0f) {
		pMiddleHigh->fMountDismountTimer = -FLT_MAX;
		arActor.SetMountDismount(false);
	}
}
}   // namespace ns_AIProcess_UpdateMountDismountTimer

// @f4 0x140e7e530  game/ai/AIProcess_MiddleHigh.cpp:2543
namespace ns_AIProcess_ProcessFollow_MiddleHigh {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
  public:
    NiPoint3A(float xValue, float yValue, float zValue) {
        x = xValue;
        y = yValue;
        z = zValue;
    }
    float SqrLength() const {
        __m128 v = _mm_load_ps(&x);
        v = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(v, v, 0x99);
        v = _mm_add_ss(v, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(v, yz));
    }
};
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    class TESBoundObject *pObjectReference;
};
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
  public:
    void ReleaseHandleRef() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
  public:
    unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->ReleaseHandleRef();
    }
    NiPointer &operator=(T *other) {
        if (ptr != other) {
            T *old = ptr;
            if (other)
                other->IncRefCount();
            ptr = other;
            if (old)
                old->ReleaseHandleRef();
        }
        return *this;
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    char refBases[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool, bool) const;
    TESWorldSpace *GetWorldspace();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<T *>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandles;
class ActorState {};
extern bool ActorState_DoSetMoveMode(ActorState *, unsigned short);
class Actor : public TESObjectREFR {
  public:
    char actorComponents[0x128 - sizeof(TESObjectREFR)];
    ActorState actorState;
};
class PlayerCharacter : public Actor {
  public:
    bool IsPlayerFollower(Actor *);
    int GetNumberOfFollowers();
};
extern PlayerCharacter *pPlayer_2;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;
extern float fAIMoveDistanceToRecalcFollowPath_uValue_str;
enum PACK_LOC_TYPE {};
class PackageLocation {
  public:
    PACK_LOC_TYPE GetLocType() const;
};
struct PACKAGE_DATA {
    unsigned iPackFlags;
    char cPackType, cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
class TESPackage : public TESForm {
  public:
    virtual bool IsActorAtLocation(Actor *, bool, float, bool);
    PACKAGE_DATA PackData;
    class TESPackageData *pPackData;
    PackageLocation *pPackLoc;
    void SetWaiting(bool);
    bool GetIsCreated() const;
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
};
class ActorPackage {
  public:
    BSSpinLock PackageLock;
    TESPackage *pPackage;
    void Clear(Actor &);
};
class MiddleHighProcessData {
  public:
    char packageState[0x60];
    ActorPackage RunOncePackage;
    char followState[0xe8 - 0x70];
    NiPoint3 lastSeenPosition;
};
class AIProcess {
  public:
    class MiddleLowProcessData *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    char packageState[0xbc - 0x10];
    BSPointerHandle<TESObjectREFR> hTarget;
    TESPackage *GetPackageThatIsRunning();
    bool SetTargetForPackage(Actor *);
    void AddToProcedureIndexRunning(Actor *, int);
    void SetEvalTimer(float);
    void SetProcedureEvalTimer(float);
    void SetupNewPackage();
    bool CheckforNewPackage(Actor *, bool);
    void ClearCurrentPackage(Actor &);

  private:
    bool SetupPathFinding(Actor *, const NiPoint3 &, TESObjectCELL *, TESWorldSpace *);
    void ProcessFollow_MiddleHigh(Actor *apActor, bool abflag, int emovemode) throw();
};
extern bool Actor_IsPathingComplete(const Actor *);
// src: PC_PDB_2019 0x140e7e530
void AIProcess::ProcessFollow_MiddleHigh(Actor *apActor, bool abflag, int emovemode) throw() {
    TESPackage *package = GetPackageThatIsRunning();
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (package && ((package->PackData.iPackFlags >> 16) & 1)) {
        if (!pPlayer_2->IsPlayerFollower(apActor)) {
            int limit = iNumberActorsAllowedToFollowPlayer_uValue_str;
            if (pPlayer_2->GetNumberOfFollowers() < limit)
                package->SetWaiting(false);
            else
                return;
        } else
            return;
    }
    if (!sptarget.ptr || sptarget.ptr->IsDeleted()) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
        if (sptarget.ptr)
            pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
    }
    if (sptarget.ptr) {
        if (package && package->PackData.cPackType == 1 && package->pPackLoc &&
            package->pPackLoc->GetLocType() < 2 && package->IsActorAtLocation(apActor, false, -1.0f, false)) {
            if (abflag) {
                AddToProcedureIndexRunning(apActor, 1);
                if (package->GetIsCreated()) {
                    if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
                        TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
                        pMiddleHigh->RunOncePackage.Clear(*apActor);
                        SetEvalTimer(0);
                        SetProcedureEvalTimer(0);
                        if (previous)
                            SetupNewPackage();
                    } else
                        ClearCurrentPackage(*apActor);
                    CheckforNewPackage(apActor, false);
                } else
                    Actor_IsPathingComplete(apActor);
            }
        } else {
            float distance = apActor->GetDistanceSqFromReference(sptarget.ptr, false, false, true);
            float radius = 0.0f;
            if (package)
                radius = package->GetPackageRadiusActorToRefTarget(apActor, false);
            const NiPoint3 &from = pMiddleHigh->lastSeenPosition;
            const NiPoint3 &to = sptarget.ptr->data.Location;
            NiPoint3A delta(from.x - to.x, from.y - to.y, from.z - to.z);
            if (delta.SqrLength() > fAIMoveDistanceToRecalcFollowPath_uValue_str * fAIMoveDistanceToRecalcFollowPath_uValue_str ||
                (distance > radius * radius && Actor_IsPathingComplete(apActor))) {
                ActorState_DoSetMoveMode(&apActor->actorState, static_cast<unsigned short>(emovemode));
                TESObjectCELL *cell = sptarget.ptr->pParentCell;
                TESWorldSpace *world = sptarget.ptr->GetWorldspace();
                if (SetupPathFinding(apActor, sptarget.ptr->data.Location, cell, world))
                    pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
            }
        }
    } else if (abflag)
        AddToProcedureIndexRunning(apActor, 1);
}
}   // namespace ns_AIProcess_ProcessFollow_MiddleHigh

// @f4 0x140e7e8b0  game/ai/AIProcess_MiddleHigh.cpp:9396
namespace ns_AIProcess_ProcessFollowOneHour_MiddleHigh {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(float xValue, float yValue, float zValue) {
    x = xValue;
    y = yValue;
    z = zValue;
  }
  float SqrLength() const {
    __m128 v = _mm_load_ps(&x);
    v = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(v, v, 0x99);
    v = _mm_add_ss(v, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(v, yz));
  }
};
struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
  class TESBoundObject *pObjectReference;
};
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
  NiPointer &operator=(T *other) {
    if (ptr != other) {
      T *old = ptr;
      if (other)
        other->IncRefCount();
      ptr = other;
      if (old)
        old->ReleaseHandleRef();
    }
    return *this;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refBases[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
  float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool,
                                   bool) const;
  TESWorldSpace *GetWorldspace();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned bits = aHandle.handle;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<T *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
  bool IsPlayerFollower(Actor *);
  int GetNumberOfFollowers();
};
extern PlayerCharacter *pPlayer_2;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;
extern float fAIMoveDistanceToRecalcFollowPath_uValue_str;
enum PACK_LOC_TYPE {};
class PackageLocation {
public:
  PACK_LOC_TYPE GetLocType() const;
};
struct PACKAGE_DATA {
  unsigned iPackFlags;
  char cPackType, cInterruptOverrideType;
  unsigned char ucMaxSpeed;
  unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
class TESPackage : public TESForm {
public:
  virtual bool IsActorAtLocation(Actor *, bool, float, bool);
  PACKAGE_DATA PackData;
  class TESPackageData *pPackData;
  PackageLocation *pPackLoc;
  void SetWaiting(bool);
  bool GetIsCreated() const;
  float GetPackageRadiusActorToRefTarget(Actor *, bool);
};
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  void Clear(Actor &);
};
class MiddleHighProcessData {
public:
  char packageState[0x60];
  ActorPackage RunOncePackage;
  char followState[0xe8 - 0x70];
  NiPoint3 lastSeenPosition;
};
class AIProcess {
public:
  class MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  char packageState[0xbc - 0x10];
  BSPointerHandle<TESObjectREFR> hTarget;
  TESPackage *GetPackageThatIsRunning();
  bool SetTargetForPackage(Actor *);
  void AddToProcedureIndexRunning(Actor *, int);
  void SetEvalTimer(float);
  void SetProcedureEvalTimer(float);
  void SetupNewPackage();
  bool CheckforNewPackage(Actor *, bool);
  void ClearCurrentPackage(Actor &);

private:
  bool SetupPathFinding(Actor *, const NiPoint3 &, TESObjectCELL *,
                        TESWorldSpace *);
  bool ProcessFollowOneHour_MiddleHigh(Actor *apActor,
                                       bool abInterateIndex) throw();
};
extern bool Actor_IsPathingComplete(const Actor *);
// src: PC_PDB_2019 0x140e7e8b0
bool AIProcess::ProcessFollowOneHour_MiddleHigh(Actor *apActor,
                                                bool abInterateIndex) throw() {
  TESPackage *package = GetPackageThatIsRunning();
  if (package && ((package->PackData.iPackFlags >> 16) & 1)) {
    if (!pPlayer_2->IsPlayerFollower(apActor)) {
      int limit = iNumberActorsAllowedToFollowPlayer_uValue_str;
      if (pPlayer_2->GetNumberOfFollowers() < limit)
        package->SetWaiting(false);
      else
        return false;
    } else
      return false;
  }
  NiPointer<TESObjectREFR> sptarget;
  ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr || sptarget.ptr->IsDeleted()) {
    SetTargetForPackage(apActor);
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (sptarget.ptr)
      pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
  }
  if (sptarget.ptr) {
    if (package) {
      if (package->PackData.cPackType == 1 && package->pPackLoc &&
          package->pPackLoc->GetLocType() < 2 &&
          package->IsActorAtLocation(apActor, false, -1.0f, false)) {
        if (abInterateIndex) {
          AddToProcedureIndexRunning(apActor, 1);
          if (package->GetIsCreated()) {
            if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
              TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
              pMiddleHigh->RunOncePackage.Clear(*apActor);
              SetEvalTimer(0);
              SetProcedureEvalTimer(0);
              if (previous)
                SetupNewPackage();
            } else
              ClearCurrentPackage(*apActor);
            CheckforNewPackage(apActor, false);
          } else
            Actor_IsPathingComplete(apActor);
        }
      } else {
        float distance = apActor->GetDistanceSqFromReference(
            sptarget.ptr, false, false, true);
        float radius =
            package->GetPackageRadiusActorToRefTarget(apActor, false);
        const NiPoint3 &from = pMiddleHigh->lastSeenPosition;
        const NiPoint3 &to = sptarget.ptr->data.Location;
        NiPoint3A delta(from.x - to.x, from.y - to.y, from.z - to.z);
        if (delta.SqrLength() > fAIMoveDistanceToRecalcFollowPath_uValue_str * fAIMoveDistanceToRecalcFollowPath_uValue_str ||
            (distance > radius * radius && Actor_IsPathingComplete(apActor))) {
          TESObjectCELL *cell = sptarget.ptr->pParentCell;
          TESWorldSpace *world = sptarget.ptr->GetWorldspace();
          if (!SetupPathFinding(apActor, sptarget.ptr->data.Location, cell,
                                world))
            return true;
          pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
        }
      }
    }
  } else if (abInterateIndex)
    AddToProcedureIndexRunning(apActor, 1);
  return false;
}
}   // namespace ns_AIProcess_ProcessFollowOneHour_MiddleHigh

// @f4 0x140e80650  game/ai/AIProcess_MiddleHigh.cpp:6812
namespace ns_AIProcess_CheckforNewPackage_MiddleHigh {
class Actor;
class TESObjectREFR : public TESForm {
public:
  void InitDefaultWorn(bool, bool);
};
struct SitSleepMethods {
  void *movementMethods[36];
  unsigned (*DoGetSitSleepState)(const class ActorState *);
};
class ActorState {
public:
  SitSleepMethods *methods;
  unsigned GetSitSleepState() const {
    return methods->DoGetSitSleepState(this);
  }
};
class TESPackage : public TESForm {
public:
  struct {
    unsigned iPackFlags;
    unsigned char cPackType;
  } PackData;
};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x128 - sizeof(TESObjectREFR)];
  ActorState State;
  bool IsinDialogue();
  bool IsAlarmed();
  bool IsRunningRunOnce();
  TESPackage *GetCurrentPackage() const;
  void RememberPackageStartLocation();
};
class Calendar;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern float Calendar_GetHour(const Calendar *);
struct ObjectstoAcquire;
extern void *ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire *, unsigned);
extern void BSSimpleList_ObjectstoAcquire_dtor(BSSimpleList<ObjectstoAcquire *> *);
class ActorPackageData;
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  ActorPackageData *pData;
  unsigned hTarget;
  int iCurrentProcedureIndex;
  float fPackageStartTime;
  unsigned iModifiedPackageFlag;
  unsigned short iModifiedInterruptFlag;
  unsigned char ucActorPackageFlags, ucPreferredSpeed;
  void Clear(Actor &);
  bool HasFlag(unsigned bit) const { return (iModifiedPackageFlag >> bit) & 1; }
};
class MiddleHighProcessData {
public:
  char inventoryState[0x60];
  ActorPackage RunOncePackage;
  char animationState[0x494 - 0x90];
  short iAnimActionSuccess;
};
struct MiddleLowProcessData {
  int iHourPackageEvaluated;
};
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  BSSimpleList_ObjectstoAcquire_dtor(node);
  MemoryManager::Instance().Deallocate(node, false);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
template <class T>
__forceinline void RemoveItem(BSSimpleList<T> *head, const T &item) {
  BSSimpleList<T> *node = 0, *predecessor = 0;
  if (head->m_pkNext || head->m_item) {
    node = head;
    predecessor = head;
  }
  for (; node; node = node->m_pkNext) {
    if (node->m_item == item)
      break;
    predecessor = node;
  }
  if (node) {
    if (node == head) {
      RemoveHead(head);
    } else {
      predecessor->m_pkNext = node->m_pkNext;
      ReleaseNode(node);
    }
  }
}

class HighProcessData;
class AIProcess {
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  ActorPackage CurrentPackage;
  char cachedState[0x68 - 0x48];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  ActorPackage *GetCurrentActorPackage() {
    return CurrentPackage.pPackage ? &CurrentPackage : 0;
  }
  bool CheckforNewPackage_Priv(Actor *, bool);
  bool CheckforNewPackage_MiddleHigh(Actor *, bool);

public:
  void SetEvalTimer(float);
  void SetProcedureEvalTimer(float);
  void SetupNewPackage();
  void SetContinuingPackage(bool);
  void SetCurrentActionComplete(bool);
};
extern void AIProcess_SetPackageIdleDone(AIProcess *, bool);
extern void AIProcess_SetTargetActivated(AIProcess *, bool);
// src: PC_PDB_2019 0x140e80650
bool AIProcess::CheckforNewPackage_MiddleHigh(Actor *apActor, bool abFlag) {
  if (apActor->IsinDialogue() || apActor->IsAlarmed() ||
      apActor->IsRunningRunOnce())
    return false;
  switch (apActor->State.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
    TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
    pMiddleHigh->RunOncePackage.Clear(*apActor);
    SetEvalTimer(0);
    SetProcedureEvalTimer(0);
    if (previous)
      SetupNewPackage();
  }
  float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
  TESPackage *package = apActor->GetCurrentPackage();
  ActorPackage *current = GetCurrentActorPackage();
  bool wasSleeping = package && (package->PackData.cPackType == 4 ||
                                 (current && current->HasFlag(21)));
  bool changed = CheckforNewPackage_Priv(apActor, abFlag);
  pMiddleLow->iHourPackageEvaluated = static_cast<int>(hour);
  if (changed) {
    pMiddleHigh->iAnimActionSuccess = 2;
    SetContinuingPackage(false);
    SetCurrentActionComplete(false);
    AIProcess_SetPackageIdleDone(this, false);
    AIProcess_SetTargetActivated(this, false);
    BSSimpleList<ObjectstoAcquire *> *head = &ObjectList;
    while (head->m_pkNext || head->m_item) {
      ObjectstoAcquire *item = head->m_item;
      if (item) {
        ObjectstoAcquire_scalar_deleting_dtor(item, 1);
        RemoveItem(&ObjectList, item);
      }
    }
    if (wasSleeping) {
      current = GetCurrentActorPackage();
      apActor->InitDefaultWorn(!(current && current->HasFlag(21)), true);
    }
    apActor->RememberPackageStartLocation();
  }
  return changed;
}
}   // namespace ns_AIProcess_CheckforNewPackage_MiddleHigh

// @f4 0x140e80940  game/ai/AIProcess_MiddleHigh.cpp:8104
namespace ns_AIProcess_ProcessFleeNonCombat_MiddleHigh {
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleRef() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned handle;
};
template<class T, class Handle = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) { handle = rhs.handle; }
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->ReleaseHandleRef(); }
    NiPointer& operator=(T* other) {
        if (ptr != other) {
            T* old = ptr;
            if (other) other->IncRefCount();
            ptr = other;
            if (old) old->ReleaseHandleRef();
        }
        return *this;
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    TESWorldSpace* GetWorldspace();
};
template<class T,class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> GetHandle(T*);
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x14000ab60
template<class T,class Manager>
bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<T*>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;
class Actor : public TESObjectREFR {
public:
    void InitiateFlee(TESObjectREFR* fleeRef, bool runOnce, bool knows, bool combat, TESObjectCELL* cell,
                      TESObjectREFR* destination, float fromDistance, float toDistance) {
        struct VTable {
            void* precedingMethods[248];
            void (*InitiateFlee)(Actor*, TESObjectREFR*, bool, bool, bool, TESObjectCELL*, TESObjectREFR*, float, float);
        };
        (*reinterpret_cast<VTable**>(this))->InitiateFlee(this, fleeRef, runOnce, knows, combat, cell, destination, fromDistance, toDistance);
    }
};
class PackageTarget {
public:
    int GetTargValue() const;
};
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    char packageData[0x20];
    PackageTarget* pPackTarg;
    unsigned GetLocationRadius(Actor*);
    const NiPoint3 GetLocationCoord(Actor*);
};
class FleePackage : public TESPackage {
public:
    void AddAvoidedRef(BSPointerHandle<TESObjectREFR>);
};
class AIProcess {
    char processData[0xbc];
    BSPointerHandle<TESObjectREFR> hTarget;
public:
    bool SetTargetForPackage(Actor*);
    TESObjectREFR* SetLocationForPackage(Actor*, bool);
    void SetActorsAnimation(Actor*, int, bool);
private:
    bool SetupPathFinding(Actor*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*);
    void ProcessFleeNonCombat_MiddleHigh(Actor* apActor) throw();
};
extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess*);
extern TESObjectCELL* TESPackage_GetLocationCell(TESPackage*, Actor*);
extern bool Actor_IsPathingComplete(const Actor*);

// src: PC_PDB_2019 0x140e80940
void AIProcess::ProcessFleeNonCombat_MiddleHigh(Actor* apActor) throw()
{
    TESPackage* package = AIProcess_GetPackageThatIsRunning_2(this);
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.ptr) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    }
    SetLocationForPackage(apActor, false);
    float radius = package->pPackTarg ? static_cast<float>(package->pPackTarg->GetTargValue()) :
                                        static_cast<float>(package->GetLocationRadius(apActor));
    if ((sptarget.ptr && apActor->GetDistanceSqFromReference(sptarget.ptr, false, false, true) > radius * radius) ||
        (!sptarget.ptr && !package->IsActorAtLocation(apActor, false, -1.0f, false))) {
        if (sptarget.ptr) {
            apActor->InitiateFlee(apActor, true, true, true, 0, 0, -1.0f, -1.0f);
            FleePackage* flee = dynamic_cast<FleePackage*>(AIProcess_GetPackageThatIsRunning_2(this));
            Actor* targetActor = sptarget.ptr->cFormType == 0x41 ? static_cast<Actor*>(sptarget.ptr) : 0;
            if (flee && targetActor)
                flee->AddAvoidedRef(ReferenceHandles::GetHandle(targetActor));
        } else {
            TESObjectCELL* cell = TESPackage_GetLocationCell(package, apActor);
            NiPoint3 point = package->GetLocationCoord(apActor);
            if (Actor_IsPathingComplete(apActor))
                SetupPathFinding(apActor, point, cell, apActor->GetWorldspace());
            else
                SetActorsAnimation(apActor, 0x81, true);
        }
    } else {
        Actor_IsPathingComplete(apActor);
    }
}
}   // namespace ns_AIProcess_ProcessFleeNonCombat_MiddleHigh

// @f4 0x140e82780  game/ai/AIProcess_MiddleHigh.cpp:8295
namespace ns_AIProcess_ProcessEat_MiddleHigh {
class Actor;
class TESIdleForm;
class HandleManager;
class MiddleLowProcessData;
class AIProcess;
class TESPackage;

// src: Reasoned names for the idle used by the eat procedure and the furniture states.
enum DEFAULT_OBJECT { kDefaultEatIdle = 0x35 };
enum SIT_SLEEP_STATE { kNotSitting = 0, kSitting = 3, kExitFurniture = 9 };

// src: PC_PDB_2019, reference handle template names and arguments.
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
protected:
    explicit BSUntypedPointerHandle(unsigned int value) : handle(value) {}
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    explicit BSPointerHandle(unsigned int value) : Handle(value) {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }

    bool IsValid() const { return this->handle != 0; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

// src: RTTI, the reference-counted base of an object reference.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int GetRefCount() const { return NiRefObject::GetRefCount() & 0x3ff; }

    void DecRefCount()
    {
        const long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019, GetOwner and the TESObjectREFR base classes.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESForm* GetOwner() const;

private:
    // Unresolved reference data preceding the next Actor base.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* object);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

// src: Reasoned name for the reference slot written by GetSmartPointer.
struct FurnitureReferenceOutput
{
    TESObjectREFR* object;
};

// src: PC_PDB_2019, GetSmartPointer updates the reference owned by the output pointer.
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, FurnitureReferenceOutput& output);

// src: Reasoned name. A reference with no live handles cannot be assigned a handle.
inline ObjectRefHandle MakeFurnitureHandle(TESObjectREFR* furniture)
{
    if (furniture && furniture->BSHandleRefObject::GetRefCount() == 0)
        return ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);
    return ObjectRefHandleManager::CreateHandle(furniture);
}

typedef BSSimpleList<TESObjectREFR*> FurnitureList;
typedef void (*FurnitureListCallback)(FurnitureList*, void*);

void BSSimpleList_TESObjectREFR_Remove(FurnitureList* list, TESObjectREFR* const& item, FurnitureListCallback callback, void* context);
void BSSimpleList_TESObjectREFR_RemoveAll(FurnitureList* list, FurnitureListCallback callback, void* context);

// src: Reasoned name for deleting one detached list node.
inline void DeleteFurnitureNode(FurnitureList* node)
{
    if (node)
    {
        BSSimpleList_TESObjectREFR_RemoveAll(node, nullptr, nullptr);
        MemoryManager::Instance().Deallocate(node, false);
    }
}

// src: Reasoned names for the list operations on the embedded head.
inline bool IsFurnitureListEmpty(const FurnitureList& list)
{
    return !list.m_pkNext && !list.m_item;
}

inline int CountFurniture(const FurnitureList* node)
{
    int count = 0;
    for (; node; node = node->m_pkNext)
    {
        if (node->m_item)
            ++count;
    }
    return count;
}

inline TESObjectREFR* GetFurnitureAt(const FurnitureList* node, int index)
{
    for (int current = 0; current < index; ++current)
        node = node->m_pkNext;
    return node->m_item;
}

// src: PC_PDB_2019, the process data type. Member names describe their use in the eat procedure.
struct MiddleHighProcessData
{
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    FurnitureList furnitureCandidates;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint32_t : 32;
    ObjectRefHandle hCurrentFurniture;
};

// src: PC_PDB_2019, Actor base names and positions.
class MagicTarget
{
protected:
    virtual ~MagicTarget();
    uint64_t : 64;
    uint64_t : 64;
};

class ActorState
{
protected:
    virtual ~ActorState();
    virtual void UnresolvedSlot01();
    virtual void UnresolvedSlot02();
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void UnresolvedSlot09();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual void UnresolvedSlot29();
    virtual void UnresolvedSlot30();
    virtual void UnresolvedSlot31();
    virtual void UnresolvedSlot32();
    virtual void UnresolvedSlot33();
    virtual void UnresolvedSlot34();
    virtual void UnresolvedSlot35();
public:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};

// src: PC_PDB_2019, Actor bases and called members.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    TESBoundObject* GetBestFoodItem() const;
    void Eat(TESBoundObject* food, unsigned int count);
    void StopSneaking();
};

TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* process);
bool Actor_DidPathingFail(const Actor* actor);

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int maximum);
}

// src: PC_PDB_2019, called members and process data fields.
class AIProcess
{
public:
    bool GetCurrentActionComplete() const;
    bool SetupSpecialIdle(Actor& actor, DEFAULT_OBJECT idle, TESIdleForm* idleForm,
                          bool play, TESObjectREFR* target);
    void SetTarget(Actor* actor, ObjectRefHandle target);
    void SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state);
    void ClearFurniture(Actor& actor, SIT_SLEEP_STATE state);
    void SetCurrentActionComplete(bool complete);

private:
    void ProcessEat_MiddleHigh(Actor& arActor);
    void FindBedChairs(Actor* actor, bool findChairs, TESObjectREFR* target);
    bool ProcessActivate_MiddleHigh(Actor* actor, bool activate);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e82780
void AIProcess::ProcessEat_MiddleHigh(Actor& arActor)
{
    AIProcess_GetPackageThatIsRunning_2(this);
    TESBoundObject* food = arActor.GetBestFoodItem();
    if (GetCurrentActionComplete())
    {
        SetupSpecialIdle(arActor, kDefaultEatIdle, nullptr, true, nullptr);
        return;
    }

    FurnitureReferenceOutput spcurrentFurniture = { nullptr };
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    const SIT_SLEEP_STATE sitSleepState = arActor.DoGetSitSleepState();
    if (sitSleepState == kNotSitting && !spcurrentFurniture.object &&
        IsFurnitureListEmpty(pMiddleHigh->furnitureCandidates))
    {
        FindBedChairs(&arActor, true, nullptr);
    }

    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    FurnitureReferenceOutput currentFurniture;
    bool readyToEat;
    if (sitSleepState == kSitting)
    {
        currentFurniture = spcurrentFurniture;
        readyToEat = true;
    }
    else
    {
        currentFurniture = spcurrentFurniture;
        if (!currentFurniture.object && CountFurniture(&pMiddleHigh->furnitureCandidates) != 0)
        {
            pMiddleHigh->hCurrentFurniture = MakeFurnitureHandle(pMiddleHigh->furnitureCandidates.m_item);
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
            currentFurniture = spcurrentFurniture;
            if (currentFurniture.object->GetOwner())
            {
                TESObjectREFR* const removedFurniture = currentFurniture.object;
                BSSimpleList_TESObjectREFR_Remove(&pMiddleHigh->furnitureCandidates, removedFurniture, nullptr, nullptr);
            }
            else
            {
                const int count = CountFurniture(&pMiddleHigh->furnitureCandidates);
                int index = static_cast<int>(BSRandom::UnsignedInt(UINT32_MAX) % count);
                if (index >= count)
                    index = count;
                pMiddleHigh->hCurrentFurniture =
                    MakeFurnitureHandle(GetFurnitureAt(&pMiddleHigh->furnitureCandidates, index));
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                currentFurniture = spcurrentFurniture;
            }
        }

        SetTarget(&arActor, pMiddleHigh->hCurrentFurniture);
        if (pMiddleHigh->hCurrentFurniture.IsValid())
            ProcessActivate_MiddleHigh(&arActor, false);

        if (Actor_DidPathingFail(&arActor))
        {
            SetSitSleepState(&arActor, kNotSitting);
            ClearFurniture(arActor, kExitFurniture);
        }
        readyToEat = !currentFurniture.object && IsFurnitureListEmpty(pMiddleHigh->furnitureCandidates);
    }

    if (readyToEat)
    {
        if (food)
            arActor.Eat(food, 0);
        SetCurrentActionComplete(true);
        FurnitureList& list = pMiddleHigh->furnitureCandidates;
        while (list.m_pkNext)
        {
            FurnitureList* next = list.m_pkNext->m_pkNext;
            list.m_pkNext->m_pkNext = nullptr;
            DeleteFurnitureNode(list.m_pkNext);
            list.m_pkNext = next;
        }
        list.m_item = nullptr;
    }

    SetupSpecialIdle(arActor, kDefaultEatIdle, nullptr, true, nullptr);
    arActor.StopSneaking();
    if (currentFurniture.object)
        currentFurniture.object->DecRefCount();
}
}   // namespace ns_AIProcess_ProcessEat_MiddleHigh

// @f4 0x140e82b70  game/ai/AIProcess_MiddleHigh.cpp:9477
namespace ns_AIProcess_ProcessEatOneHour_MiddleHigh {
class AIProcess;
class Actor;
void* Actor_GetBestFoodItem(void*);
void Actor_Eat(void*, void*, int);
void AIProcess_AddToProcedureIndexRunning(void*, void*, uint32_t);

uint8_t AIProcess_ProcessEatOneHour_MiddleHigh(AIProcess* object, Actor* apActor)
{
    void* result = Actor_GetBestFoodItem(apActor);
    if (result != 0) {
        Actor_Eat(apActor, result, 0);
        AIProcess_AddToProcedureIndexRunning(object, apActor, 1);
    }
    return 0;
}
}   // namespace ns_AIProcess_ProcessEatOneHour_MiddleHigh

// @f4 0x140e833e0  game/ai/AIProcess_MiddleHigh.cpp:8830
namespace ns_AIProcess_ProcessDialogueActivate_MiddleHigh {
// src: PC_PDB_2019 0x140e833e0
// AIProcess::ProcessDialogueActivate_MiddleHigh

class Actor;
class TESObjectREFR;
class AIProcess;
class TESPackage;
class BGSLocation;
class BGSStoryEventManager;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class ObjectstoAcquire;
class CachedValues;
class TESBoundObject;
class HandleManager;

// The handle types and the smart pointer the handle manager fills
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}

    T* _ptr;
};

// Without aliasing: the callers of the game keep the resolved pointer in a register across their later calls
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& a_handle, NiPointer<T>& a_ptr);
};

// A reference can also be resolved through a handle the caller may change
template <class Manager>
class BSPointerHandleManagerInterface<TESObjectREFR, Manager>
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<TESObjectREFR>& a_handle, NiPointer<TESObjectREFR>& a_ptr);
};

// The handle reference count every reference object carries
class BSHandleRefObject
{
public:
    virtual void Destroy();   // slot 0
    virtual void DeleteThis();   // slot 1

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;   // 0x8
};

class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject handleRefObject;   // 0x20

    BGSLocation* GetCurrentLocation() const;
};

struct ActorVTable
{
    void* unused000[0xf5];
    bool (*InitiateDialogue)(TESObjectREFR* apThis, Actor* apTarget, void* apFirst, void* apSecond);   // slot 0xf5
    void (*EndDialogue)(TESObjectREFR* apThis);   // slot 0xf6
};

class Actor : public TESObjectREFR {};

struct TESPackageVTable
{
    void* unused000[0x4a];
    bool (*IsActorAtLocation)(TESPackage* apThis, Actor* apActor, bool abIgnoreDistance, float afExtraRadius, bool abInFurniture);   // slot 0x4a
};

class TESPackage
{
public:
    const TESPackageVTable* vtable;   // 0x0
    unsigned char unused008[0x1c];
    unsigned char type;   // 0x24
    unsigned char unused025[0xb7];
    float fEventWaitTimer;   // 0xdc
};

struct ActorPackage { unsigned char unused000[0x30]; };

class AIProcess
{
private:
    bool ProcessDialogueActivate_MiddleHigh(Actor* apActor);

public:
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int aiProcedureIndex);
    void ProcessTravel(Actor* apActor, bool abFirst, bool abSecond, int aiProcedureIndex, bool abLast);

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR> hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR> hTarget;   // 0xbc
};

// A dialogue between two references at a location
class BGSDialogueEvent
{
public:
    BGSDialogueEvent() {}
    BGSDialogueEvent(BGSLocation* apLocation, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget);

    BGSLocation* pLocation;   // 0x0
    BSPointerHandle<TESObjectREFR> hSpeaker;   // 0x8
    BSPointerHandle<TESObjectREFR> hTarget;   // 0xc
};

class BGSStoryEventManager
{
protected:
    friend class AIProcess;
    unsigned int AddEvent(unsigned int auiIndex, const void* apEvent);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

extern TESObjectREFR* pPlayer_2;   // the player
extern const float real_bf800000;   // extra radius
extern float fAISocialTimerToWaitForEvent_uValue_str;   // wait timer
extern unsigned int BGSDialogueEvent_uiIndex;   // event index

// Functions of the game that the shared map does not name yet
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* apThis);   // AIProcess::GetPackageThatIsRunning
BSPointerHandle<Actor>* DialoguePackage_GetActorStartedConversation(const TESPackage* apThis, BSPointerHandle<Actor>* apTarget);   // DialoguePackage::GetTargetOfConversation

// Hands the actor's current target to whoever started a conversation with it: a dialogue
// package re-checks its own location, anything else starts or ends the dialogue.
bool AIProcess::ProcessDialogueActivate_MiddleHigh(Actor* apActor)
{
    BGSDialogueEvent actordialogueevent;
    NiPointer<TESObjectREFR> sptarget;
    NiPointer<Actor> pstartedconversation;
    TESPackage* pRunningPackage = AIProcess_GetPackageThatIsRunning_2(this);

    sptarget._ptr = nullptr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);

    if (sptarget._ptr == nullptr)
    {
        SetTargetForPackage(apActor);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    }

    if (sptarget._ptr != nullptr)
    {
        TESObjectREFR* pTarget = sptarget._ptr;

        if (pRunningPackage != nullptr)
        {
            if (pRunningPackage->type == 28)
            {
                BSPointerHandle<Actor> startedConversationHandle;
                BSPointerHandle<Actor>* pStartedHandle = DialoguePackage_GetActorStartedConversation(pRunningPackage, &startedConversationHandle);

                pstartedconversation._ptr = nullptr;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(*pStartedHandle, pstartedconversation);
                Actor* pStartedActor = pstartedconversation._ptr;

                if (apActor == pStartedActor)
                {
                    if (!pRunningPackage->vtable->IsActorAtLocation(pRunningPackage, pStartedActor, false, real_bf800000, true))
                    {
                        ProcessTravel(apActor, false, false, -1, false);
                    }
                    else
                    {
                        AddToProcedureIndexRunning(apActor, 1);

                        if (pTarget != pPlayer_2)
                        {
                            BGSDialogueEvent dialogueEvent(apActor->GetCurrentLocation(), apActor, pTarget);
                            BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(BGSDialogueEvent_uiIndex, &dialogueEvent);
                            pRunningPackage->fEventWaitTimer = fAISocialTimerToWaitForEvent_uValue_str;
                        }
                    }
                }

                if (pStartedActor != nullptr)
                {
                    pStartedActor->handleRefObject.DecRefHandle();
                    pTarget = sptarget._ptr;
                }
            }
            else if (pTarget == pPlayer_2)
            {
                ProcessTravel(apActor, false, false, -1, false);
            }
            else
            {
                Actor* pDialogueTarget = nullptr;
                if (pTarget != nullptr && pTarget->cFormType == 65)
                    pDialogueTarget = static_cast<Actor*>(pTarget);
                (*reinterpret_cast<const ActorVTable* const*>(apActor))->InitiateDialogue(apActor, pDialogueTarget, nullptr, nullptr);
            }
        }
        else
        {
            (*reinterpret_cast<const ActorVTable* const*>(apActor))->EndDialogue(apActor);
        }

        if (pTarget != nullptr)
            pTarget->handleRefObject.DecRefHandle();
    }
    else
    {
        (*reinterpret_cast<const ActorVTable* const*>(apActor))->EndDialogue(apActor);
    }

    return true;
}
}   // namespace ns_AIProcess_ProcessDialogueActivate_MiddleHigh

// @f4 0x140e83950  game/ai/AIProcess_MiddleHigh.cpp:9017
namespace ns_AIProcess_ShouldPickPackIdle {
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 1,
    SIT_SLEEP_STATE_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_STATE_IS_SITTING = 3,
};

// src: PC_PDB_2019 (the reference part of an actor, up to its ActorState base at 0x128)
class TESObjectREFRPart
{
public:
    virtual ~TESObjectREFRPart();

    char cData[0x120];
};

// src: PC_PDB_2019 (ActorState: DoGetSitSleepState in vtable slot 36)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;   // slot 36 (+0x120)
};

// src: PC_PDB_2019 (Actor, 1168 bytes: ActorState at 0x128)
class Actor : public TESObjectREFRPart, public ActorState
{
public:
    bool IsInActiveCombat() const;
    bool IsPathing() const;   // Actor::IsPathing
};

// src: PC_PDB_2019 (MiddleHighProcessData: the current idle at 0x3b0; name assumed)
class TESIdleForm;
struct MiddleHighProcessData
{
    char cData[0x3b0];
    TESIdleForm* pCurrentIdle;
};

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class MiddleLowProcessData;
class AIProcess
{
public:
    bool ShouldPickPackIdle(Actor* apActor);
    bool GetPickNewIdle() const;
    bool GetPackageIdleDone() const;   // AIProcess::GetPackageIdleDone

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// Whether the actor should pick an idle of its package now: not when the package idle is done, while the current
// idle still runs, in combat, or while pathing (unless sitting).
// src: PC_PDB_2019 0x140e83950
bool AIProcess::ShouldPickPackIdle(Actor* apActor)
{
    bool bResult = false;
    if (!GetPackageIdleDone() && pMiddleHigh)
    {
        if ((!pMiddleHigh->pCurrentIdle || GetPickNewIdle()) && !apActor->IsInActiveCombat())
        {
            if (!apActor->IsPathing() || apActor->GetSitSleepState() == SIT_SLEEP_STATE_IS_SITTING)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_AIProcess_ShouldPickPackIdle

// @f4 0x140e839e0  game/ai/AIProcess_MiddleHigh.cpp:10174
namespace ns_AIProcess_AccessClothExtraDataCache {
extern "C" bool TESObjectREFR_GetEditorDead(void* self);
extern "C" void* NiObjectNET_GetExtraData(void* self, void* type);
extern "C" void* EditorDeadClothCacheExtraData_ExtraDataStr;

struct AIProcess {
    uint8_t unk00[8];
    uint8_t* pMiddleHigh;
};

struct Vtbl {
    uint8_t unk00[0x458];
    void* (*unk458)(void* self, int a);
};

extern "C" void* AIProcess_AccessClothExtraDataCache(const AIProcess* self, void* arActor)
{
    uint8_t* rbx = self->pMiddleHigh;
    if (rbx != nullptr) {
        rbx += 0x2a0;
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (!TESObjectREFR_GetEditorDead(arActor)) {
        return rbx;
    }
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(arActor);
    void* rax = vtbl->unk458(arActor, 0);
    if (rax == nullptr) {
        return rbx;
    }
    void* result = NiObjectNET_GetExtraData(rax, &EditorDeadClothCacheExtraData_ExtraDataStr);
    if (result == nullptr) {
        return rbx;
    }
    return reinterpret_cast<uint8_t*>(result) + 0x18;
}
}   // namespace ns_AIProcess_AccessClothExtraDataCache

// @f4 0x140e83f60  game/ai/AIProcess.h:1380
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int AIProcess_MiddleHigh_lambda_18ba0da5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140e83f90  game/ai/AIProcess.h:1395
namespace ns_AIProcess_MiddleHigh_lambda_a9325546_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int AIProcess_MiddleHigh_lambda_a9325546_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_a9325546_operator_call

// @f4 0x140e84950  game/ai/AIProcess_MiddleHigh.cpp:1159
namespace ns_MiddleHighProcessData_dtor {
struct MiddleHighProcessData;
namespace PendingHeadTrackQueue {
void RemovePending(MiddleHighProcessData *) throw();
}
namespace MiddleHighUtil {
void ClearAnimationInfo(MiddleHighProcessData &) throw();
void ClearPerks(MiddleHighProcessData &) throw();
} // namespace MiddleHighUtil
class IOManager;
class IOTask;
static inline void FreeStorage(void *) throw();
class HitData {
public:
  static void operator delete(void *ptr) throw() { FreeStorage(ptr); }

public:
  ~HitData() throw();
};
extern void BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink(void *, void *) throw();
extern void BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink(void *, void *) throw();
extern void BSSimpleList_TESObjectREFR_RemoveAll(void *, void *, void *) throw();
extern void BSSimpleList_TESObjectREFR_dtor(void *) throw();
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void MemoryManager_Deallocate(void *, void *, bool) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern IOManager *pIOManager_2;
extern void IOManager_CancelTask(IOManager *, IOTask *, void *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *) throw();
extern void BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_dtor(void *) throw();
extern void BSTArray_EquippedItem_BSTArrayHeapAllocator_dtor(void *) throw();
extern void BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_dtor(void *) throw();
extern void ActiveEffectList_Revert(void *, void *) throw();
extern void BSTArray_dtor_ActiveEffect(void *) throw();
extern void BSTEventSource_ActorInventoryEvent_dtor(void *) throw();
static inline void FreeStorage(void *p) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
}
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  long count;
  void Release() throw() {
    unsigned newRefCount = _InterlockedDecrement(&count);
    if (newRefCount == 0)
      DeleteThis();
  }
};
struct IntrusiveObject {
  virtual ~IntrusiveObject();
  long count;
  long DecRef() { return _InterlockedDecrement(&count); }
};
class IOTask {
public:
  virtual ~IOTask();
  char taskState[0x28];
  long count;
  long DecRef() { return _InterlockedDecrement(&count); }
};
template <class T> struct OwnedPtr {
  T *ptr;
  void clear() throw() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      old->Release();
    }
  }
  ~OwnedPtr() throw() {
    if (ptr)
      ptr->Release();
  }
};
template <class T> struct CountedPtr {
  T *ptr;
  ~CountedPtr() throw() {
    T *p = ptr;
    if (p && p->DecRef() == 0)
      delete p;
  }
};
struct EventSinkOwner {
  char body[0x150];
  char moveFinished[0x10];
  char stateChanged[8];
};
class bhkCharacterController : public NiObject {
public:
  char characterState[0x30 - 0x10];
  char moveFinishSource[0xb0];
  char stateChangeSource[0x300];
  EventSinkOwner *owner;
  void ReleaseCachedCollisionObjects() throw();
};
class TESPackage;
class ActorPackage {
public:
  void *lock;
  TESPackage* package;
  char state[0x20];
  void NullOut() throw();
  ~ActorPackage() throw();
};
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Clear() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  ~HeapArray() throw() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct SmallAllocator {
  unsigned capacity;
  union {
    char local[16];
    void *heap;
  };
  void *GetData() {
    return capacity & 0x80000000u ? local : heap;
  }
};
struct GraphIDs : SmallAllocator, BSTArrayBase {
  ~GraphIDs() throw() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct ChairList : BSSimpleList<TESObjectREFR *> {
  __forceinline void Clear() throw() {
    while (m_pkNext) {
      BSSimpleList<TESObjectREFR *> *next = m_pkNext->m_pkNext;
      m_pkNext->m_pkNext = 0;
      BSSimpleList<TESObjectREFR *> *node = m_pkNext;
      if (node) {
        BSSimpleList_TESObjectREFR_RemoveAll(node, 0, 0);
        FreeStorage(node);
      }
      m_pkNext = next;
    }
    m_item = 0;
  }
  __forceinline ~ChairList() throw() {
    while (m_pkNext) {
      BSSimpleList<TESObjectREFR *> *next = m_pkNext->m_pkNext;
      m_pkNext->m_pkNext = 0;
      BSSimpleList<TESObjectREFR *> *node = m_pkNext;
      if (node) {
        BSSimpleList_TESObjectREFR_dtor(node);
        FreeStorage(node);
      }
      m_pkNext = next;
    }
    m_item = 0;
  }
};
struct DeferredHideLimb {
  static void operator delete(void *ptr) throw() { FreeStorage(ptr); }
  void *limb;
  OwnedPtr<NiObject> node, object;
  DeferredHideLimb *next;
};
struct QueuedItem {
  static void operator delete(void *ptr) throw() { FreeStorage(ptr); }
  QueuedItem *next;
  char state[0x28];
  CountedPtr<IOTask> task;
};
struct ActiveEffectList {
  char data[0x20];
  ~ActiveEffectList() throw() {
    ActiveEffectList_Revert(this, 0);
    BSTArray_dtor_ActiveEffect(this);
  }
};
struct EquippedArray {
  char data[24];
  ~EquippedArray() throw() { BSTArray_EquippedItem_BSTArrayHeapAllocator_dtor(this); }
};
struct IdleRootArray {
  char data[24];
  ~IdleRootArray() throw() { BSTArray_SubGraphIdleRootData_BSTArrayHeapAllocator_dtor(this); }
};
struct GraphHandleArray {
  char data[24];
  ~GraphHandleArray() throw() { BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_dtor(this); }
};
struct ItemArray {
  char data[24];
  ~ItemArray() throw();
};
struct InventoryEvents {
  char data[0x58];
  ~InventoryEvents() throw() { BSTEventSource_ActorInventoryEvent_dtor(this); }
};
class BSFaceGenNiNode;
class BSAnimationGraphVariableCache;
class BSFaceGenAnimationData;
struct MiddleHighProcessData {
  InventoryEvents InventoryEventSource;
  OwnedPtr<NiObject> spPoseBound;
  ActorPackage RunOncePackage;
  HeapArray DeadDetectList;
  ChairList RefListChairBed;
  char motion[0x100 - 0xb8];
  CountedPtr<IntrusiveObject> spAnimResponse;
  HeapArray CommandedActorsA;
  char nodes[0x210 - 0x120];
  BSFaceGenNiNode* pFaceNodeSkinned;
  OwnedPtr<NiObject> pLightingProperty;
  QueuedItem *pListItemstoEquipUnequip;
  HitData *pLastHitData;
  DeferredHideLimb *pHeadDeferredHideLimb;
  ActiveEffectList ActiveEffects;
  CountedPtr<IntrusiveObject> spAnimationGraphManager;
  BSAnimationGraphVariableCache* pAnimationVariableCache;
  IdleRootArray SubGraphIdleManagerRootA;
  BSSpinLock EquippedItemsLock;
  EquippedArray EquippedItems;
  HeapArray ClothExtraDataCacheA;
  GraphHandleArray SubGraphHandleA;
  GraphIDs CurrentDefaultSubGraphID, RequestedDefaultSubGraphID,
      CurrentWeaponSubGraphID, RequestedWeaponSubGraphID;
  CountedPtr<IntrusiveObject> spStanceData;
  ItemArray NodeLocationArray;
  char animation[0x3c8 - 0x370];
  BSFaceGenAnimationData* pFaceAnimationData;
  char equipment[16];
  OwnedPtr<bhkCharacterController> spCharController;
  CountedPtr<IntrusiveObject> spPenetrationDetectUtil;
  CountedPtr<IOTask> spBodyPartPreload;
  ~MiddleHighProcessData() throw();
};
// src: PC_PDB_2019 0x140e84950
MiddleHighProcessData::~MiddleHighProcessData() throw() {
  CommandedActorsA.Clear();
  PendingHeadTrackQueue::RemovePending(this);
  if (spCharController.ptr) {
    spCharController.ptr->ReleaseCachedCollisionObjects();
    EventSinkOwner *owner = spCharController.ptr->owner;
    if (owner) {
      BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink(spCharController.ptr->moveFinishSource,
                    owner->moveFinished);
      BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink(spCharController.ptr->stateChangeSource,
                    owner->stateChanged);
    }
  }
  spCharController.clear();
  if (RunOncePackage.package)
    RunOncePackage.NullOut();
  DeadDetectList.Clear();
  pLightingProperty.clear();
  RefListChairBed.Clear();
  for (DeferredHideLimb *limb = pHeadDeferredHideLimb; limb;) {
    DeferredHideLimb *old = limb;
    limb = limb->next;
    delete old;
  }
  delete pLastHitData;
  pFaceNodeSkinned = 0;
  pFaceAnimationData = 0;
  MiddleHighUtil::ClearAnimationInfo(*this);
  MiddleHighUtil::ClearPerks(*this);
  while (QueuedItem *item = pListItemstoEquipUnequip) {
    if (item->task.ptr)
      IOManager_CancelTask(pIOManager_2, item->task.ptr, 0);
    pListItemstoEquipUnequip = item->next;
    delete item;
  }
}
}   // namespace ns_MiddleHighProcessData_dtor

// @f4 0x140e84f30  game/ai/AIProcess_MiddleHigh.cpp:394
namespace ns_MiddleHighUtil_ClearAnimationInfo {
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);

struct ArrayField {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
    uint32_t unk1c;
};

struct MiddleHighProcessData {
    uint8_t unk000[0x2d0];
    ArrayField CurrentDefaultSubGraphID;
    ArrayField RequestedDefaultSubGraphID;
    ArrayField CurrentWeaponSubGraphID;
    ArrayField RequestedWeaponSubGraphID;
};

static inline void ClearArray(ArrayField* field)
{
    void* data;
    if (field->flags & 0x80000000)
        data = (void*)((uint8_t*)field + 8);
    else
        data = field->data;

    if (data != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(field);
        field->size = 0;
    }
}

void MiddleHighUtil_ClearAnimationInfo(MiddleHighProcessData& arData)
{
    ClearArray(&arData.CurrentDefaultSubGraphID);
    ClearArray(&arData.RequestedDefaultSubGraphID);
    ClearArray(&arData.CurrentWeaponSubGraphID);
    ClearArray(&arData.RequestedWeaponSubGraphID);
}
}   // namespace ns_MiddleHighUtil_ClearAnimationInfo

// @f4 0x140e85020  game/ai/AIProcess_MiddleHigh.cpp:416
namespace ns_MiddleHighUtil_AddActorWeaponsToTargetKeywords {
// src: PC_PDB_2019 0x140e85020

class IKeywordFormBase;
class TESObjectWEAP;

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
    uint32_t m_uiPad;
    void Deallocate();
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
};

struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

class TESForm;
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<void> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

struct MiddleHighProcessData {
    char pad000[0x280];
    BSSpinLock kEquippedLock;
    char kEquippedItems[0x18];
};

struct AIProcess {
    char pad00[0x8];
    MiddleHighProcessData* pMiddleHigh;
};

class Actor {
public:
    char pad000[0x300];
    AIProcess* pCurrentProcess;
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const throw();
};

struct LambdaCapture {
    BSScrapArray<IKeywordFormBase const*>* arKeywordBaseA;
};

extern "C" bool BSTArrayBase_SetAllocSize(void* self, BSTArrayBase::IAllocatorFunctor const& allocator, uint32_t capacity, uint32_t minCount, uint32_t itemSize) throw();
extern "C" bool BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9c73b281(void* equippedItems, LambdaCapture const& lambda) throw();

namespace MiddleHighUtil {
    void AddItemToTargetKeywords(BGSObjectInstance const& arItem, BSScrapArray<IKeywordFormBase const*>& arKeywordBaseA) throw();
    void AddActorWeaponsToTargetKeywords(Actor const& arActor, BSScrapArray<IKeywordFormBase const*>& arKeywordBaseA) throw();
}

// src: PC_PDB_2019 0x140e85020
void MiddleHighUtil::AddActorWeaponsToTargetKeywords(Actor const& arActor, BSScrapArray<IKeywordFormBase const*>& arKeywordBaseA) throw()
{
    uint32_t needed = arKeywordBaseA.size + 2;
    if (needed > arKeywordBaseA.m_uiCapacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)&arKeywordBaseA);
        BSTArrayBase_SetAllocSize((BSTArrayBase*)&arKeywordBaseA, functor, arKeywordBaseA.m_uiCapacity, needed, 8);
    }

    AIProcess* process = arActor.pCurrentProcess;
    uint32_t oldSize = arKeywordBaseA.size;

    {
        MiddleHighProcessData* mid = process->pMiddleHigh;
        LambdaCapture cap = { &arKeywordBaseA };
        BSAutoLock<BSSpinLock> lock(mid ? &mid->kEquippedLock : 0);
        MiddleHighProcessData* mid2 = process->pMiddleHigh;
        void* items = mid2 ? &mid2->kEquippedItems : 0;
        if (items) {
            BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9c73b281(items, cap);
        }
    }

    if (arKeywordBaseA.size == oldSize) {
        AddItemToTargetKeywords(arActor.GetUnarmedWeapon(), arKeywordBaseA);
    }
}
}   // namespace ns_MiddleHighUtil_AddActorWeaponsToTargetKeywords

// @f4 0x140e85150  game/ai/AIProcess_MiddleHigh.cpp:449
namespace ns_MiddleHighUtil_ClearShootingAction {
struct MiddleHighProcessData;

struct MiddleHighProcessData
{
	char pad00[0x49b];
	unsigned char bAimingTarget;
};

unsigned __int64 Actor_ClearLookAtTarget(unsigned __int64);

void MiddleHighUtil_ClearShootingAction(MiddleHighProcessData& arData, unsigned __int64 arActor)
{
	unsigned __int64 clearLookAtTarget = Actor_ClearLookAtTarget(arActor);
	unsigned __int64 v0 = clearLookAtTarget;
	arData.bAimingTarget = 0;
}
}   // namespace ns_MiddleHighUtil_ClearShootingAction

// @f4 0x140e85180  game/ai/AIProcess_MiddleHigh.cpp:455
namespace ns_MiddleHighUtil_ClearDeferredHideLimbs {
struct MiddleHighProcessData;
struct Object2;
struct NiRefObject;
struct Object4;

class DeferredHideLimb;
struct MiddleHighProcessData
{
    uint8_t pad0[0x230];
    void* pHeadDeferredHideLimb;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object4* m8;
    NiRefObject* m10;
    Object2* m18;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

void MiddleHighUtil_ClearDeferredHideLimbs(MiddleHighProcessData& apArg1)
{
    Object2* value = (Object2*)apArg1.pHeadDeferredHideLimb;
    if (value != 0)
    {
        do
        {
            Object2* cur = value;
            value = cur->m18;
            if (cur->m10 != 0)
            {
                NiRefObject* ptr = cur->m10;
                long count0 = _InterlockedDecrement((long*)&ptr->m_uiRefCount);
                if (count0 == 0)
                {
                    ptr->vf1();
                }
            }
            if (cur->m8 != 0)
            {
                Object4* ptr2 = cur->m8;
                if (_InterlockedDecrement((long*)&ptr2->m8) == 0)
                {
                    ptr2->vf1();
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, cur, 0);
        } while (value != 0);
        apArg1.pHeadDeferredHideLimb = value;
        return;
    }
    apArg1.pHeadDeferredHideLimb = 0;
}
}   // namespace ns_MiddleHighUtil_ClearDeferredHideLimbs

// @f4 0x140e85250  game/ai/AIProcess_MiddleHigh.cpp:437
namespace ns_MiddleHighUtil_ClearPerks {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct AIPerkData {
    BSTArrayHeapAllocator allocator;
    uint32_t unk10;
    uint32_t unk14;
};

struct MiddleHighProcessData {
    uint8_t unk00[0x400];
    AIPerkData* pPerkData;
};

void MiddleHighUtil_ClearPerks(MiddleHighProcessData& arData)
{
    if (arData.pPerkData == 0)
        return;

    for (uint32_t i = 0; i < 0x9e; ++i) {
        AIPerkData* elem = &arData.pPerkData[i];
        if (elem->allocator.data != 0) {
            elem->allocator.Deallocate();
            elem->unk10 = 0;
        }
    }

    AIPerkData* base = arData.pPerkData;
    if (base != 0) {
        AIPerkData* elem = base + 0x9e;
        for (int i = 0x9d; i >= 0; --i) {
            --elem;
            if (elem->allocator.data != 0) {
                elem->allocator.Deallocate();
                elem->unk10 = 0;
            }
            BSTArrayBase_dtor(&elem->unk10);
            BSTArrayHeapAllocator_dtor(elem);
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, base, 0);
    }
    arData.pPerkData = 0;
}
}   // namespace ns_MiddleHighUtil_ClearPerks

// @f4 0x140e85350  game/ai/AIProcess_MiddleHigh.cpp:466
namespace ns_MiddleHighUtil_ClearCommandedActors {
// A BSTArray: the heap block first, then the element count.  src: modding community (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void MiddleHighUtil_ClearCommandedActors();
};

// Frees the array's block and empties it.
template <class T>
void BSTArray<T>::MiddleHighUtil_ClearCommandedActors()
{
    if (data) {
        Deallocate();
        size = 0;
    }
}

struct Element;
template class BSTArray<Element*>;
}   // namespace ns_MiddleHighUtil_ClearCommandedActors

// @f4 0x140e85380  game/ai/AIProcess_MiddleHigh.cpp:490
namespace ns_MiddleHighUtil_SaveQueuedItems {
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* self, void* a, uint32_t b);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void ObjectEquipParams_SaveGame(void* self, void* writer);

class TESBoundObject;
struct QueuedItem {
    QueuedItem* pNext;
    TESBoundObject* pObject;
    uint32_t EquipParams_uiStackID;
    uint8_t unk14[0x24];
    uint8_t bEquip;
};

struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" uint32_t MiddleHighUtil_SaveQueuedItems(QueuedItem* apHead, BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t count = 0;
    if (apHead != nullptr) {
        do {
            BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, apHead->pObject, 0);
            uint32_t edi = apSaveGameBuffer->iBufferPosition + 4;
            uint32_t r15d = apHead->EquipParams_uiStackID;
            if (edi > apSaveGameBuffer->iBufferSize) {
                BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, edi);
            }
            uint32_t ecx = apSaveGameBuffer->iBufferPosition;
            uint8_t* rax = apSaveGameBuffer->Buffer;
            *reinterpret_cast<uint32_t*>(rax + ecx) = r15d;
            apSaveGameBuffer->iBufferPosition = edi;
            uint8_t r15b = apHead->bEquip;
            ++edi;
            if (edi > apSaveGameBuffer->iBufferSize) {
                BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, edi);
            }
            uint32_t r8d = apSaveGameBuffer->iBufferPosition;
            uint8_t* rdx = apSaveGameBuffer->Buffer;
            *(rdx + r8d) = r15b;
            apSaveGameBuffer->iBufferPosition = edi;
            ObjectEquipParams_SaveGame(&apHead->EquipParams_uiStackID, apSaveGameBuffer);
            apHead = apHead->pNext;
            ++count;
        } while (apHead != nullptr);
    }
    return count;
}
}   // namespace ns_MiddleHighUtil_SaveQueuedItems

// @f4 0x140e85440  game/ai/AIProcess_MiddleHigh.cpp:502
namespace ns_MiddleHighUtil_LoadQueuedItems {
class BGSLoadFormBuffer;

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int formID);
};
class TESBoundObject : public TESForm {};

class BGSLoadGameBuffer {
public:
    bool LoadFormID(unsigned int& formID);
    void LoadDataEndian(void* data, unsigned int size, unsigned int endian);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

class ObjectEquipParams {
public:
    void LoadGame(BGSLoadFormBuffer* buffer);
    unsigned int formID;    // +0x00 in params (item +0x10)
    unsigned int count;     // +0x04
    unsigned __int64 pEquipSlot; // +0x08
    unsigned __int64 pSlotBeingReplaced; // +0x10
    unsigned int unk18;     // +0x18
    unsigned short unk1c;   // +0x1c
    char pad1e[2];
};

class QueuedItem {
public:
    QueuedItem* pNext;              // +0x00
    TESBoundObject* pObject;        // +0x08
    ObjectEquipParams EquipParams;  // +0x10 (0x20 bytes)
    unsigned __int64 spQueuedFiles; // +0x30
    bool bEquip;                    // +0x38
};

extern "C" void MemoryManager_UpdateInitState(char* manager, int* state);

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char TESForm_RTTI_Type_Descriptor;
extern char TESBoundObject_RTTI_Type_Descriptor;

class MiddleHighUtil {
public:
    static void LoadQueuedItems(QueuedItem*& arpItem, unsigned int auiCount, BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140e85440
void MiddleHighUtil::LoadQueuedItems(QueuedItem*& arpItem, unsigned int auiCount, BGSLoadFormBuffer* apLoadGameBuffer)
{
    QueuedItem* head = arpItem;
    QueuedItem* item = head;

    if (auiCount != 0)
    {
        unsigned int remaining = auiCount;
        BGSLoadFormBuffer* buf = apLoadGameBuffer;
        do
        {
            --remaining;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            QueuedItem* p = static_cast<QueuedItem*>(reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(0x40, 0, false));
            if (p)
            {
                p->pNext = 0;
                p->pObject = 0;
                p->EquipParams.formID = 0xffffffff;
                p->EquipParams.count = 1;
                p->EquipParams.pEquipSlot = 0;
                p->EquipParams.pSlotBeingReplaced = 0;
                p->EquipParams.unk18 = 0x10000;
                p->EquipParams.unk1c = 0;
                p->spQueuedFiles = 0;
                p->bEquip = 0;
                item = p;
            }
            else
                item = 0;

            unsigned int formID = 0;
            buf->LoadFormID(formID);
            TESForm* form = TESForm::GetFormByNumericID(formID);
            item->pObject = static_cast<TESBoundObject*>(__RTDynamicCast(form, 0,
                &TESForm_RTTI_Type_Descriptor, &TESBoundObject_RTTI_Type_Descriptor, 0));
            buf->LoadDataEndian(&item->EquipParams, 4, 4);
            buf->LoadDataEndian(&item->bEquip, 1, 1);
            item->EquipParams.LoadGame(buf);
            item->pNext = head;
            head = item;
        } while (remaining != 0);
    }

    arpItem = head;
}
}   // namespace ns_MiddleHighUtil_LoadQueuedItems

// @f4 0x140e855a0  game/ai/AIProcess_MiddleHigh.cpp:515
namespace ns_MiddleHighUtil_InitLoadGame_QueuedItems {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

class QueuedFile
{
public:
    virtual void Destroy(uint32_t flags);

    char pad08[0x28];
    volatile long refCount;             // 0x30
};

struct QueuedItem
{
    QueuedItem* pNext;               // 0x00
    uint64_t pObject;                   // 0x08
    char pad10[0x20];
    QueuedFile* spQueuedFiles;         // 0x30
};

struct BGSLoadFormBuffer
{
    char pad00[0x28];
    char target[8];                     // 0x28
};

void* BGSLoadFormData_GetActor(void* target) throw();
void QueuedItem_QueueFiles(QueuedItem* node, void* value) throw();

void MiddleHighUtil_InitLoadGame_QueuedItems(QueuedItem** arpHead, BGSLoadFormBuffer* apLoadGameBuffer)
{
    QueuedItem* node = *arpHead;
    while (node)
    {
        if (node->pObject == 0)
        {
            *arpHead = node->pNext;
            QueuedFile* payload = node->spQueuedFiles;
            if (payload && AtomicDecrement(&payload->refCount) == 0)
                payload->Destroy(1);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(node, false);
        }
        else
        {
            QueuedItem_QueueFiles(node, BGSLoadFormData_GetActor(apLoadGameBuffer->target));
            arpHead = &node->pNext;
        }
        node = *arpHead;
    }
}
}   // namespace ns_MiddleHighUtil_InitLoadGame_QueuedItems

// @f4 0x140e85b00  game/ai/AIProcess_MiddleHigh.cpp:405
namespace ns_MiddleHighUtil_AddItemToTargetKeywords {
struct BSTArrayAllocatorFunctor {
    void* m_o0;
    void* m_o8;
};

class TESForm;
class TBO_InstanceData;
struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct LocalS2 {
    uint8_t m_o0[8];
    void** m_o8;
    uint32_t m_o10;
    uint8_t m_o14[4];
    uint8_t m_o18;
};

extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BGSKeywordForm_GetFormAsKeywordForm(void*);
extern void* BGSKeywordForm_GetInstanceKeywordData(void*, void*);
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

void MiddleHighUtil_AddItemToTargetKeywords(const BGSObjectInstance& arItem, LocalS2* arKeywordBaseA) {
    void* v1 = BGSKeywordForm_GetFormAsKeywordForm(arItem.pObject);
    if (v1) {
        void* v2 = BGSKeywordForm_GetInstanceKeywordData(v1, arItem.spInstanceData);
        if (v2) {
            void* v3 = (char*)v2 + 8;
            if (v3) {
                BSTArrayAllocatorFunctor functor;
                functor.m_o0 = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.m_o8 = arKeywordBaseA;
                uint32_t idx = BSTArrayBase_AddUninitialized(&arKeywordBaseA->m_o18, &functor, arKeywordBaseA->m_o10, 8);
                if (idx != (uint32_t)-1) {
                    void** slot = &arKeywordBaseA->m_o8[idx];
                    if (slot) {
                        *slot = v3;
                    }
                }
            }
        }
    }
}
}   // namespace ns_MiddleHighUtil_AddItemToTargetKeywords

// @f4 0x140e85ba0  game/ai/AIProcess_MiddleHigh.cpp:423
namespace ns_AIProcess_MiddleHigh_lambda_9c73b281_operator_call {
extern "C" void MiddleHighUtil_AddItemToTargetKeywords(void* self, void* obj, uint32_t val);

struct AIProcess_MiddleHigh_lambda_9c73b281_operator_call_Param {
    uint8_t unk00[0x38];
    uint32_t flags;
};

struct AIProcess_MiddleHigh_lambda_9c73b281_operator_call_Obj {
    uint8_t unk00[0x10];
    AIProcess_MiddleHigh_lambda_9c73b281_operator_call_Param* param;
};

extern "C" int AIProcess_MiddleHigh_lambda_9c73b281_operator_call(void* self, AIProcess_MiddleHigh_lambda_9c73b281_operator_call_Obj* arEquippedItem)
{
    AIProcess_MiddleHigh_lambda_9c73b281_operator_call_Param* param = arEquippedItem->param;
    uint32_t val = param->flags >> 2;
    if ((val & 1) != 0) {
        void* rdx_val = *(void**)self;
        MiddleHighUtil_AddItemToTargetKeywords(arEquippedItem, rdx_val, val);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_9c73b281_operator_call

// @f4 0x140e85c20  game/ai/AIProcess_MiddleHigh.cpp:538
namespace ns_QueuedItem_QueueFiles {
extern void *AllocateDefaultAlignedBytes(unsigned __int64 size) throw();

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY priority, QueuedFile *parent, bool queued) throw();
  virtual ~QueuedFile() throw();
  void QueueMe() throw();
  static void *operator new(unsigned __int64 size) { return AllocateDefaultAlignedBytes(size); }
  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  T *operator->() const { return ptr; }
  BSTSmartPointer &operator=(T *next) {
    if (ptr != next) {
      T *old = ptr;
      if (next)
        _InterlockedIncrement(&next->refCount);
      ptr = next;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

class TESModel {
public:
  char data[8];
};

struct BSModelDB {
  struct DBTraits {
    struct ArgsType {
      int lod;
      unsigned loadLevel;
      unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1,
          createFadeNode : 1, loadTextures : 1;
      ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false,
               bool aErrorMarker = true, bool aProcess = true, bool aFade = false, bool aTextures = true)
          : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen),
            useErrorMarker(aErrorMarker), performProcess(aProcess), createFadeNode(aFade),
            loadTextures(aTextures) {}
    };
  };
};

namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {
public:
  void AddRequest(TESModel *apTESModel, const BSModelDB::DBTraits::ArgsType &arArgs) throw();
};
} // namespace TESModelDB

template <class T> class BSAutoQueuedResourceCollection {
public:
  explicit BSAutoQueuedResourceCollection(QueuedFile *aParent, unsigned priority)
      : spHandles(), parent(aParent), flags(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spHandles.ptr)
      spHandles.ptr->QueueMe();
  }
  T &operator*() throw();
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->() throw();
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spHandles;
  QueuedFile *parent;
  unsigned flags;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles {};
} // namespace AnimationSystemUtils
typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> ModelQueue;
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {};
class TESRace;
class Actor : public TESObjectREFR {
public:
  char actorData[0x418 - sizeof(TESForm)];
  TESRace *pRace;
};
class BGSObjectInstanceExtra;
class ExtraDataList;
class BGSInventoryItem;
class TESObjectARMA;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
struct RangedData {
  TESBoundObject *pOverrideProjectile;
};
class Data : public TBO_InstanceData {
public:
  char weaponSettings[0x98 - sizeof(TBO_InstanceData)];
  RangedData *pRangedData;
};
class TESObjectWEAP : public TESBoundObject {
public:
  char weaponComponents[0x198 - sizeof(TESBoundObject)];
  TESBoundObject *GetOverrideProjectile(const Data *data) const {
    if (data && data->pRangedData)
      return data->pRangedData->pOverrideProjectile;
    if (WeaponData.pRangedData)
      return WeaponData.pRangedData->pOverrideProjectile;
    return 0;
  }
  Data WeaponData;
};
class TESAmmo : public TESBoundObject {
public:
  char ammoComponents[0x160 - sizeof(TESBoundObject)];
  TESBoundObject *pProjectile;
};
class TESObjectARMO : public TESBoundObject {
public:
  char armorComponents[0x2a8 - sizeof(TESBoundObject)];
  struct Addon {
    unsigned short index;
    TESObjectARMA *pArmorAddon;
  } *addons;
  unsigned capacity;
  unsigned allocationState;
  unsigned count;
};
namespace ModelLoader {
class BoundObjectInfo {
public:
  TESModel *model;
  int eLODFadeMult;
  bool bUseFirstPersonModelIfAvailable;
  BoundObjectInfo(TESBoundObject *, TESObjectREFR *, bool) throw();
};
} // namespace ModelLoader
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSInventoryItem const *TESObjectREFR_GetInventoryItem(TESObjectREFR const *, TESBoundObject const *) throw();
extern ExtraDataList *BGSInventoryItem_GetExtraDataAt(BGSInventoryItem const *, unsigned) throw();
extern BGSObjectInstanceExtra *ExtraDataList_GetExtraData(ExtraDataList const *, unsigned char) throw();
extern TBO_InstanceData *ExtraDataList_GetInstanceData(ExtraDataList const *) throw();
extern bool TESObjectARMA_UseModel(TESObjectARMA *, TESRace *) throw();
extern int Actor_GetSex(Actor const *) throw();
extern TESModel *TESObjectARMA_GetBipedTESModel(TESObjectARMA *, int) throw();
extern unsigned BGSObjectInstanceExtra_Queue_TESModelDB_TESQueuedHandles(BGSObjectInstanceExtra const *, TESModelDB::TESQueuedHandles &,
                              BSModelDB::DBTraits::ArgsType &, bool) throw();
class QueuedItem {
public:
  QueuedItem *pNext;
  TESBoundObject *pObject;
  struct {
    unsigned uiStackID;
    char equipState[28];
  } EquipParams;
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spQueuedFiles;
  bool bEquip;
  bool QueueFiles(Actor *) throw();
};
// src: PC_PDB_2019 0x140e85c20
bool QueuedItem::QueueFiles(Actor *apActor) throw() {
  if (!apActor || !pObject || !bEquip)
    return false;
  int type = pObject->cFormType;
  if (type != 29 && type != 34 && type != 43 && type != 44)
    return false;
  IO_TASK_PRIORITY priority = static_cast<IO_TASK_PRIORITY>(apActor != TESObjectREFR_pPlayerRefr);
  spQueuedFiles = new QueuedFile(priority, 0, true);
  ModelQueue queued(spQueuedFiles.ptr, priority);
  ModelLoader::BoundObjectInfo info(pObject, apActor, false);
  BSModelDB::DBTraits::ArgsType args(info.eLODFadeMult);
  const BGSInventoryItem *item = TESObjectREFR_GetInventoryItem(apActor, pObject);
  BGSObjectInstanceExtra *extra = 0;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerGamebryoRefCount> instance;
  if (item) {
    ExtraDataList *list = BGSInventoryItem_GetExtraDataAt(item, EquipParams.uiStackID);
    extra = list ? ExtraDataList_GetExtraData(list, 0x35) : 0;
    if (list)
      instance = ExtraDataList_GetInstanceData(list);
  }
  TESBoundObject *object = pObject;
  if (object->cFormType == 34) {
    queued->AddRequest(info.model, args);
  } else if (object->cFormType == 43) {
    args.createFadeNode = true;
    queued->AddRequest(info.model, args);
    TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(pObject);
    Data *data = static_cast<Data *>(instance.ptr);
    if (TESBoundObject *projectile = weapon->GetOverrideProjectile(data)) {
      ModelLoader::BoundObjectInfo projinfo(projectile, apActor, false);
      queued->AddRequest(info.model, args);
    }
  } else if (object->cFormType == 44) {
    queued->AddRequest(info.model, args);
    TESBoundObject *projectile = static_cast<TESAmmo *>(pObject)->pProjectile;
    if (projectile) {
      ModelLoader::BoundObjectInfo projinfo(projectile, apActor, false);
      queued->AddRequest(info.model, args);
    }
  } else {
    TESRace *race = apActor->pRace;
    BSModelDB::DBTraits::ArgsType armorargs(info.eLODFadeMult, 0, false);
    TESObjectARMO *armor = static_cast<TESObjectARMO *>(object);
    for (unsigned i = 0; i < armor->count; ++i) {
      TESObjectARMA *addon = armor->addons[i].pArmorAddon;
      if (TESObjectARMA_UseModel(addon, race))
        queued->AddRequest(TESObjectARMA_GetBipedTESModel(addon, Actor_GetSex(apActor)), armorargs);
    }
  }
  if (extra)
    BGSObjectInstanceExtra_Queue_TESModelDB_TESQueuedHandles(extra, *queued, args, apActor == TESObjectREFR_pPlayerRefr);
  return true;
}
}   // namespace ns_QueuedItem_QueueFiles

// @f4 0x140e85fb0  game/ai/AIProcess_MiddleHigh.cpp:654
namespace ns_QueuedItem_InitLoadGame {
struct BGSLoadFormBuffer;

struct Member28_Arg1
{
	char data[0x8];
};

struct BGSLoadFormBuffer
{
	char pad00[0x28];
	Member28_Arg1 k28;
};

unsigned __int64 BGSLoadFormData_GetActor(void*);
void QueuedItem_QueueFiles(unsigned __int64, unsigned __int64);

void QueuedItem_InitLoadGame(unsigned __int64 auiArg0, BGSLoadFormBuffer* apLoadGameBuffer)
{
	unsigned __int64 k282 = BGSLoadFormData_GetActor(&apLoadGameBuffer->k28);
	QueuedItem_QueueFiles(auiArg0, k282);
}
}   // namespace ns_QueuedItem_InitLoadGame

// @f4 0x140e85fe0  game/ai/AIProcess_MiddleHigh.cpp:634
namespace ns_QueuedItem_SaveGame {
// Grows the writer's buffer to hold at least the requested size.  src: reasoned name
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

// Begins the nested value written from the object's pointer at 0x08.  src: reasoned name
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* writer, void* value, void* unused);

// Finishes the value written from the object's dword at 0x10.  src: reasoned name
extern "C" void ObjectEquipParams_SaveGame(void* value, void* writer);

// A byte buffer with a write cursor: data at 0x08, capacity at 0x10, position at 0x14.  src: reasoned name
struct Writer {
    char pad00[8];
    uint8_t* data;       // 0x08
    uint32_t capacity;   // 0x10
    uint32_t position;   // 0x14

    void AppendU32(uint32_t value)
    {
        uint32_t next = position + 4;
        if (next > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, next);
        *(uint32_t*)(data + position) = value;
        position = next;
    }

    void AppendU8(uint8_t value)
    {
        uint32_t next = position + 1;
        if (next > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, next);
        *(data + position) = value;
        position = next;
    }
};

// The serialized object: a pointer at 0x08, a dword at 0x10 and a byte at 0x38.  src: reasoned name
struct SerializedObject {
    char pad00[8];
    void* field08;       // 0x08
    uint32_t field10;    // 0x10
    char pad14[0x24];    // 0x14
    uint8_t field38;     // 0x38
};

// Writes the object's nested value, its dword and its byte into the writer.  src: reasoned name
void SerializeObject(SerializedObject* self, Writer* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, self->field08, NULL);
    apSaveGameBuffer->AppendU32(self->field10);
    apSaveGameBuffer->AppendU8(self->field38);
    ObjectEquipParams_SaveGame(&self->field10, apSaveGameBuffer);
}
}   // namespace ns_QueuedItem_SaveGame

// @f4 0x140e86090  game/ai/AIProcess_MiddleHigh.cpp:644
namespace ns_QueuedItem_LoadGame {
// src: PC_PDB_2019 0x140e86090

class BGSLoadGameBuffer {
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiCount);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESBoundObject : public TESForm {
public:
    virtual ~TESBoundObject();
};

struct ObjectEquipParams {
    uint32_t m_field00;
    uint8_t m_reserved04[0x24];
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class QueuedItem {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    QueuedItem* m_pReference;
    TESBoundObject* m_pObject;
    ObjectEquipParams m_equipParams;
    uint8_t m_byte38;
};

void QueuedItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    {
        uint32_t formID = 0;
        apLoadGameBuffer->LoadFormID(formID);
        this->m_pObject = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(formID));
    }
    apLoadGameBuffer->LoadDataEndian(&this->m_equipParams.m_field00, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&this->m_byte38, 1, 1);
    this->m_equipParams.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_QueuedItem_LoadGame

// @f4 0x140e86160  game/ai/AIProcess_MiddleHigh.cpp:1918
namespace ns_CompareSubGraphIdleRootDataByID {
class NiObject {
public:
    bool CompareSubGraphIdleRootDataByID(const NiObject* other);

    void* vtable;
};

bool NiObject::CompareSubGraphIdleRootDataByID(const NiObject* arSubGraphID)
{
    return vtable == arSubGraphID->vtable;
}
}   // namespace ns_CompareSubGraphIdleRootDataByID

// @f4 0x140e86170  game/ai/AIProcess_MiddleHigh.cpp:1987
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint8_t unk10;
    uint8_t unk11;
};

extern "C" bool AIProcess_MiddleHigh_lambda_b16b6260_operator_call(void* rcx, TargetStruct* rdx)
{
    if (rdx->unk10 != 0 && rdx->unk11 != 0)
    {
        return true;
    }

    return false;
}

// @f4 0x140e86190  game/ai/AIProcess_MiddleHigh.cpp:1987
namespace ns_AIProcess_MiddleHigh_lambda_b16b6260_helper_func_cdecl {
struct SubGraphIdleRootData
{
    uint8_t unk00[0x10];
    uint8_t cCount;
    uint8_t cActiveCount;
};

extern "C" bool AIProcess_MiddleHigh_lambda_b16b6260_helper_func_cdecl(SubGraphIdleRootData* arSubgraphData)
{
    if (arSubgraphData->cCount != 0 && arSubgraphData->cActiveCount != 0)
    {
        return true;
    }

    return false;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_b16b6260_helper_func_cdecl

// @f4 0x140e861b0  game/ai/AIProcess_MiddleHigh.cpp:1987
namespace ns_AIProcess_MiddleHigh_lambda_b16b6260_operator_cast_bool_cdecl_SubGraphIdleRootData_unsigned_int {
extern "C" void AIProcess_MiddleHigh_lambda_b16b6260_helper_func_cdecl();

// src: reasoned - return the address bound at AIProcess_MiddleHigh_lambda_b16b6260_helper_func_cdecl
void* AIProcess_MiddleHigh_lambda_b16b6260_operator_cast_bool_cdecl_SubGraphIdleRootData_unsigned_int()
{
    return (void*)&AIProcess_MiddleHigh_lambda_b16b6260_helper_func_cdecl;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_b16b6260_operator_cast_bool_cdecl_SubGraphIdleRootData_unsigned_int

// @f4 0x140e861c0  game/ai/AIProcess_MiddleHigh.cpp:2093
struct UnkObject {
    void* unk00;
};

// Stores a pointer in the object and returns the object.
UnkObject* AIProcess_MiddleHigh_lambda_13756b5e_ctor(UnkObject* obj, void* value)
{
    obj->unk00 = value;
    return obj;
}

// @f4 0x140e861d0  game/ai/AIProcess_MiddleHigh.cpp:2090
namespace ns_AIProcess_MiddleHigh_lambda_13756b5e_operator_call {
extern "C" void* BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Reserve(void* a);

extern "C" int AIProcess_MiddleHigh_lambda_13756b5e_operator_call(void** a, void** arIdentifier)
{
    void* result = BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Reserve(*a);
    if (result)
        *(void**)result = *arIdentifier;
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_13756b5e_operator_call

// @f4 0x140e86210  game/ai/AIProcess_MiddleHigh.cpp:2098
namespace ns_AIProcess_MiddleHigh_lambda_78bb82ff_operator_call {
uint64_t BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Reserve(uint64_t);

uint32_t AIProcess_MiddleHigh_lambda_78bb82ff_operator_call(uint64_t self, uint64_t arIdentifier)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult1 = BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_Reserve(value1);
    if (!(callResult1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arIdentifier);
        *reinterpret_cast<uint64_t*>(callResult1) = value3;
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_78bb82ff_operator_call

// @f4 0x140e86250  game/ai/AIProcess_MiddleHigh.cpp:2204
namespace ns_AIProcess_MiddleHigh_lambda_c5ad06f0_operator_call {
struct A { void* p0; };
struct B { uint8_t unknown0[0x18]; uint32_t f18; void* f20; };
void EquippedWeaponData_GenerateFireLocationData(void* a, void* b, B* c, uint32_t d);
// Dispatches the pair through the resolver.
int AIProcess_MiddleHigh_lambda_c5ad06f0_operator_call(A* a, B* arEquippedWeapon)
{
    EquippedWeaponData_GenerateFireLocationData(arEquippedWeapon->f20, a->p0, arEquippedWeapon, arEquippedWeapon->f18);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_c5ad06f0_operator_call

// @f4 0x140e86280  game/ai/AIProcess_MiddleHigh.cpp:2224
namespace ns_AIProcess_MiddleHigh_lambda_282d8ff6_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    uint8_t pad48[0x8];
    int m50; // +0x50
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void AnimationStanceFireLocationData_NiPoint3_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);

int AIProcess_MiddleHigh_lambda_282d8ff6_operator_call(void* apArg1, Object* arEquippedWeapon)
{
    void* value8 = arEquippedWeapon->m20;
    void* value9 = arEquippedWeapon->m20->m40;
    if (arEquippedWeapon->m20->m40 != 0)
    {
        Object2* value6 = arEquippedWeapon->m20;
        void* value7 = arEquippedWeapon->m20->m40;
        if (arEquippedWeapon->m20->m50 != 0)
        {
            void* value = arEquippedWeapon->m20;
            void* value2 = &arEquippedWeapon->m20->m40->m8;
            int value3 = arEquippedWeapon->m20->m50;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                AnimationStanceFireLocationData_NiPoint3_dtor(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = (Object2*)value;
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&value6->m40);
        value6->m50 = 0;
        value8 = value6;
        value9 = value7;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_282d8ff6_operator_call

// @f4 0x140e862f0  game/ai/AIProcess_MiddleHigh.cpp:2224
namespace ns_AIProcess_MiddleHigh_lambda_282d8ff6_helper_func_cdecl {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct EquippedWeapon;
struct Object2;
struct Object3;

struct EquippedWeapon
{
    uint8_t pad0[0x20];
    Object2* spData; // +0x20
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    uint8_t pad48[0x8];
    int m50; // +0x50
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void AnimationStanceFireLocationData_NiPoint3_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);

// src: PC_PDB_2019 names this the helper_func_cdecl of a lambda in AIProcess_MiddleHigh.cpp (parameter
// arEquippedWeapon), which has no name a source can spell, so the placeholder stays
int AIProcess_MiddleHigh_lambda_282d8ff6_helper_func_cdecl(EquippedWeapon* arEquippedWeapon)
{
    void* value8 = arEquippedWeapon->spData;
    void* value9 = arEquippedWeapon->spData->m40;
    if (arEquippedWeapon->spData->m40 != 0)
    {
        Object2* value6 = arEquippedWeapon->spData;
        void* value7 = arEquippedWeapon->spData->m40;
        if (arEquippedWeapon->spData->m50 != 0)
        {
            void* value = arEquippedWeapon->spData;
            void* value2 = &arEquippedWeapon->spData->m40->m8;
            int value3 = arEquippedWeapon->spData->m50;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                AnimationStanceFireLocationData_NiPoint3_dtor(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = (Object2*)value;
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&value6->m40);
        value6->m50 = 0;
        value8 = value6;
        value9 = value7;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_282d8ff6_helper_func_cdecl

// @f4 0x140e86510  game/ai/AIProcess_MiddleHigh.cpp:3637
namespace ns_AIProcess_MiddleHigh_lambda_3eca36aa_operator_call {
uint64_t AIProcess_EnterCombat(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t AIProcess_MiddleHigh_lambda_3eca36aa_operator_call(uint64_t self, uint64_t arspRider)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspRider);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x300);
    if (value2 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value3);
    AIProcess_EnterCombat(value2, value1, value5, value6);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_3eca36aa_operator_call

// @f4 0x140e86550  game/ai/AIProcess_MiddleHigh.cpp:3835
namespace ns_DoKnockAction {
extern void* TESObjectREFR_pPlayerRefr;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* TESActionData_vftable[];
extern void* BGSActionData_vftable[];

struct GameState {
    uint8_t unk00[0x358];
    void* field358;
};

union FloatBits {
    float f;
    uint32_t u;
};

struct ActionData {
    void* vtable;
    uint8_t unk08[0x20];
    void* string28;
    void* string30;
    uint32_t unk38;
    uint32_t unk3c;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

extern "C" void PlayerCamera_StartBleedoutMode(void* obj);
extern "C" GameState* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern "C" void ActionInput_ctor(void* action, uint32_t type, void* arg, void* field, uint64_t zero, uint32_t floatBits);
extern "C" void BSFixedString_ctor(void* str);
extern "C" void TESActionData_DoIt(void* action);
extern "C" void ActionInput_dtor(void* action);
extern "C" void BSFixedString_dtor(void* str);

// src: PC_PDB_2019 0x140e86550
void DoKnockAction(void* arg)
{
    if (arg == TESObjectREFR_pPlayerRefr)
        PlayerCamera_StartBleedoutMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera);

    GameState* state = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

    ActionData knockdownAction;
    FloatBits zeroBits;
    zeroBits.f = 0.0f;

    ActionInput_ctor(&knockdownAction, 2, arg, state->field358, 0, zeroBits.u);

    BSFixedString_ctor(&knockdownAction.string28);
    BSFixedString_ctor(&knockdownAction.string30);

    void* tesVtable = TESActionData_vftable;
    knockdownAction.unk40 = _mm_castps_si128(_mm_setzero_ps());
    knockdownAction.vtable = tesVtable;
    knockdownAction.unk38 = 0;
    knockdownAction.unk50 = 0;
    knockdownAction.unk58 = 0;

    TESActionData_DoIt(&knockdownAction);

    knockdownAction.vtable = BGSActionData_vftable;

    BSFixedString_dtor(&knockdownAction.string30);
    BSFixedString_dtor(&knockdownAction.string28);

    ActionInput_dtor(&knockdownAction);
}
}   // namespace ns_DoKnockAction

// @f4 0x140e86740  game/ai/AIProcess_MiddleHigh.cpp:4050
extern "C" void* Actor_GetCharController();
extern "C" void bhkCharacterController_UpdateState(void* self);
extern "C" uint32_t hknpCharacterContext_getState(void* self);
extern "C" void* hknpCharacterStateManager_getState(void* self, uint32_t index);
extern "C" __m128 hkVector4fComparison_maskToComparison_16_AIProcess_MiddleHigh;
extern "C" float fHk2BSScaleSC_AIProcess_MiddleHigh;

struct Cls {
    uint8_t unk00[0x2a0];
    uint8_t unk2a0[0x18];
    void* unk2b8;
    uint8_t unk2c0[0x40];
    uint32_t unk300;
    uint32_t unk304;
    uint8_t unk308[0x20];
    float unk328;
    uint32_t unk32c;
};

extern "C" void SetupKnockOutCharController()
{
    void* obj = Actor_GetCharController();
    if (obj == nullptr) {
        return;
    }
    Cls* self = static_cast<Cls*>(obj);
    self->unk304 = 2;
    bhkCharacterController_UpdateState(self);
    void** vtbl = *reinterpret_cast<void***>(self);
    self->unk300 &= 0xfffffeffU;
    __m128 tmp;
    self->unk32c = 0;
    reinterpret_cast<void(*)(void*, __m128*, uint8_t)>(vtbl[0x33])(self, &tmp, 1);
    void* rbx = self->unk2b8;
    __m128 v = _mm_and_ps(hkVector4fComparison_maskToComparison_16_AIProcess_MiddleHigh, tmp);
    __m128 s1 = _mm_shuffle_ps(v, v, 0x4e);
    __m128 o1 = _mm_or_ps(s1, v);
    __m128 s2 = _mm_shuffle_ps(o1, o1, 0xb1);
    __m128 o2 = _mm_or_ps(s2, o1);
    float scale = _mm_cvtss_f32(o2) * fHk2BSScaleSC_AIProcess_MiddleHigh;
    self->unk328 = scale;
    uint32_t idx = hknpCharacterContext_getState(&self->unk2a0);
    void* res = hknpCharacterStateManager_getState(rbx, idx);
    void** vtbl2 = *reinterpret_cast<void***>(res);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[9])(res, self);
}

// @f4 0x140e86f60  game/ai/AIProcess_MiddleHigh.cpp:4380
namespace ns_AIProcess_MiddleHigh_lambda_2811bfb7_operator_call {
struct Local10;
class bhkNPCollisionObject;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

class bhkNPCollisionObject
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48(unsigned int);
};

void bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject*, void*);
void bhkNPCollisionObject_SetMotionType(bhkNPCollisionObject*, unsigned int);

unsigned int AIProcess_MiddleHigh_lambda_2811bfb7_operator_call(void*, bhkNPCollisionObject* apArg1)
{
	Local10 kLocal10;
	bhkNPCollisionObject_GetCollisionFilterInfo(apArg1, &kLocal10);
	unsigned int v0 = (kLocal10.u0 & 0xffffff88) | 8;
	kLocal10.u0 = v0;
	apArg1->V48(v0);
	bhkNPCollisionObject_SetMotionType(apArg1, 2);
	return BSVisit::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_2811bfb7_operator_call

// @f4 0x140e86fb0  game/ai/AIProcess_MiddleHigh.cpp:4386
namespace ns_AIProcess_MiddleHigh_lambda_2811bfb7_helper_func_cdecl {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, uint32_t* out);
extern "C" void bhkNPCollisionObject_SetMotionType(void* self, uint32_t value);

extern "C" int32_t AIProcess_MiddleHigh_lambda_2811bfb7_helper_func_cdecl(void* self)
{
    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(self, &flags);
    flags = (flags & 0xFFFFFF88U) | 8U;
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*VFunc)(void*, uint32_t);
    VFunc func = reinterpret_cast<VFunc>(vtable[0x180 / 8]);
    func(self, flags);
    bhkNPCollisionObject_SetMotionType(self, 2);
    return BSVisit::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_2811bfb7_helper_func_cdecl

// @f4 0x140e87020  game/ai/AIProcess_MiddleHigh.cpp:5414
namespace ns_AIProcess_MiddleHigh_lambda_de09f20b_operator_call {
// Tuning constants shared by the movement sampler.  src: reasoned name
extern "C" float fLightLevelMuzzleFlashTimeThreshold_uValue_str;
extern "C" float fLightLevelMuzzleFlashRadiusMin_uValue_str;
extern "C" float fLightLevelMuzzleFlashRadiusMax_uValue_str;
extern "C" float fLightLevelMuzzleFlashRadiusMultMin_uValue_str;
extern "C" float fLightLevelMuzzleFlashRadiusMultMax_uValue_str;
extern "C" const float real_3ea8f5c3;

float CombatAIFormulas_Interpolate_2(float a, float b, float c, float d, float e);

// Four state floats sampled from the moving target.  src: reasoned name
struct SampleSource {
    char pad000[0x12c];
    float f12c;
    float f130;
    float f134;
    float f138;
};

// Per-node sampling state; only active nodes are sampled.  src: reasoned name
struct SampleNode {
    uint8_t active;
    char pad001[3];
    float limit;
    char pad008[0x18];
    SampleSource* source;
};

// Link from the root to a sample node.  src: reasoned name
struct ChainLink {
    char pad000[0x28];
    SampleNode* node;
};

// Root of the sampling chain.  src: reasoned name
struct ChainRoot {
    char pad000[0x20];
    ChainLink* link;
};

// Adds one movement sample to the accumulated value.  src: reasoned name
int AIProcess_MiddleHigh_lambda_de09f20b_operator_call(float** accum, ChainRoot* arEquippedWeapon)
{
    SampleNode* node = arEquippedWeapon->link->node;
    if (!node)
        return BSContainer::Continue;

    SampleSource* src = node->source;
    if (!src)
        return BSContainer::Continue;

    // Inactive nodes are skipped unless they are still closer than the limit.
    if (!node->active) {
        float limit = -fLightLevelMuzzleFlashTimeThreshold_uValue_str;
        if (limit >= node->limit)
            return BSContainer::Continue;
    }

    float* dst = *accum;
    float a = src->f12c;
    float b = src->f130;
    float c = src->f134;
    *dst += CombatAIFormulas_Interpolate_2(src->f138, fLightLevelMuzzleFlashRadiusMin_uValue_str, fLightLevelMuzzleFlashRadiusMax_uValue_str, fLightLevelMuzzleFlashRadiusMultMin_uValue_str, fLightLevelMuzzleFlashRadiusMultMax_uValue_str)
            * ((b + a + c) * real_3ea8f5c3);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_de09f20b_operator_call

// @f4 0x140e87420  game/ai/AIProcess_MiddleHigh.cpp:5837
namespace ns_AIProcess_MiddleHigh_lambda_d9fb5679_operator_call {
struct Arg1;
struct Object;
struct Type2_0;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned int u0;
};

unsigned __int64 ActiveEffect_QEffectSetting(unsigned __int64);
unsigned int MagicSystem_CheckEffectFlares(unsigned __int64);

unsigned int AIProcess_MiddleHigh_lambda_d9fb5679_operator_call(Object* apThis, Arg1* arspEffect)
{
	unsigned __int64 r0 = ActiveEffect_QEffectSetting(arspEffect->u0);
	unsigned __int64 v0 = r0;
	unsigned int checkEffectFlares = MagicSystem_CheckEffectFlares(v0);
	apThis->p0->u0 = apThis->p0->u0 | (unsigned int)checkEffectFlares;
	return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_d9fb5679_operator_call

// @f4 0x140e87570  game/ai/AIProcess_MiddleHigh.cpp:8490
namespace ns_EvaluateReferenceforSitSleep {
struct Actor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125();
    virtual bool IsRestricted();                    // +0x3f0
};
struct Obj {
    char pad0[16];
    unsigned int flags;                             // +0x10
    char pad14[204];
    __int64 location;                               // +0xe0
};
struct Query {
    Actor* ref;                                       // +0x00
    char set[32];                                   // +0x08
    bool strict;                                    // +0x28
};

bool BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add(void*, Obj**);
bool TESFurniture_CanSitOn(__int64);
bool TESFurniture_CanSleepOn(__int64);
__int64 TESObjectREFR_GetSpace(void*);
bool TESObjectREFR_HasFreeMarker(Obj*, int);
bool TESObjectREFR_IsFurniture(Obj*);
bool TESObjectREFR_IsAnOwner(Obj*, Actor*, bool, int);
bool Actor_CanChildUseObject(Actor*, Obj*);
bool IsInArray_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR(void*, Obj**);

bool EvaluateReferenceforSitSleep(Obj* apRef, Query* aiFilterData)
{
    Obj* self = apRef;     // obj's own slot is address-taken below
    if (aiFilterData == 0)
        return false;
    if (self == 0)
        return false;
    unsigned int flags = self->flags;
    if ((unsigned char)(flags >> 5) & 1)
        return false;
    if ((unsigned char)(flags >> 14) & 1)
        return false;
    if ((unsigned char)(flags >> 11) & 1)
        return false;
    if (aiFilterData->ref->IsRestricted() && !Actor_CanChildUseObject(aiFilterData->ref, self))
        return false;
    if (IsInArray_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR(aiFilterData->set, &apRef))
        return false;
    if (!TESObjectREFR_IsFurniture(self) || !TESObjectREFR_HasFreeMarker(self, 0) || !TESObjectREFR_IsAnOwner(self, aiFilterData->ref, true, 0))
        return false;
    __int64 refCell = TESObjectREFR_GetSpace(aiFilterData->ref);
    if (TESObjectREFR_GetSpace(self) != refCell)
        return false;
    __int64 loc = self->location;
    if (aiFilterData->strict) {
        if (TESFurniture_CanSitOn(loc))
            goto add;
        if (aiFilterData->strict)
            return false;
    }
    if (!TESFurniture_CanSleepOn(loc))
        return false;
add:
    BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add(aiFilterData->set, &apRef);
    return false;
}
}   // namespace ns_EvaluateReferenceforSitSleep

// @f4 0x140e876b0  game/ai/AIProcess_MiddleHigh.cpp:8899
namespace ns_FindDoorsToSendYellAlarm {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned); // src: symbol map (MemoryManager::Allocate)

struct TESBoundObject {
	uint8_t unk00[0x1a];
	uint8_t cFormType; // 1a
};

struct TESObjectREFR {
	uint8_t unk00[0x10];
	uint32_t iFormFlags; // 10
	uint8_t unk14[0xcc];
	TESBoundObject* data_pObjectReference; // e0
};

struct Node {
	Node(TESObjectREFR* item) : form(item), next(0) {}
	TESObjectREFR* form; // 00
	Node* next; // 08
};

extern TESObjectREFR* MiddleHighProcessData_DoorRefListCrime;
extern Node* MiddleHighProcessData_DoorRefListCrime_m_pkNext;

void* TESObjectREFR_GetTeleport(TESObjectREFR* form);

bool FindDoorsToSendYellAlarm(TESObjectREFR* apRef)
{
	if (apRef && !((uint8_t)(apRef->iFormFlags >> 5) & 1) && !((uint8_t)(apRef->iFormFlags >> 14) & 1) &&
	    apRef->data_pObjectReference->cFormType == 0x20 && TESObjectREFR_GetTeleport(apRef)) {
		if (MiddleHighProcessData_DoorRefListCrime) {
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
			Node* node = memory ? new (memory) Node(MiddleHighProcessData_DoorRefListCrime) : 0;
			node->next = MiddleHighProcessData_DoorRefListCrime_m_pkNext;
			MiddleHighProcessData_DoorRefListCrime_m_pkNext = node;
		}
		MiddleHighProcessData_DoorRefListCrime = apRef;
	}
	return false;
}
}   // namespace ns_FindDoorsToSendYellAlarm

// @f4 0x140e87960  game/ai/AIProcess_MiddleHigh.cpp:9976
namespace ns_AIProcess_MiddleHigh_lambda_72b2000f_operator_call {
// src: reasoned layout from this function: the object whose +0x28 value is released
struct ReleasedValueHolder {
    uint8_t unk00[0x28];
    void* value;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct ReleasedValueEvent {
    uint8_t unk00[0x20];
    ReleasedValueHolder* holder;   // 20
};

void DeferredDeleter_Add_MuzzleFlash(void* value);   // releases the value

// src: the function's name is not known. Releases the holder's +0x28 value (DeferredDeleter_Add_MuzzleFlash), clears it and returns 1.
uint32_t AIProcess_MiddleHigh_lambda_72b2000f_operator_call(void* owner, ReleasedValueEvent* arEquippedWeapon)
{
    ReleasedValueHolder* holder = arEquippedWeapon->holder;
    DeferredDeleter_Add_MuzzleFlash(holder->value);
    holder->value = 0;
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_72b2000f_operator_call

// @f4 0x140e87990  game/ai/AIProcess_MiddleHigh.cpp:9988
namespace ns_AIProcess_MiddleHigh_lambda_72b2000f_helper_func_cdecl {
uint64_t DeferredDeleter_Add_MuzzleFlash(uint64_t);

uint32_t AIProcess_MiddleHigh_lambda_72b2000f_helper_func_cdecl(uint64_t arEquippedWeapon)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arEquippedWeapon + 0x20);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x28);
    DeferredDeleter_Add_MuzzleFlash(value2);
    *reinterpret_cast<uint64_t*>(value1 + 0x28) = 0;
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_72b2000f_helper_func_cdecl

// @f4 0x140e879f0  game/ai/AIProcess_MiddleHigh.cpp:10088
namespace ns_AIProcess_MiddleHigh_lambda_c0f2f1cc_operator_call {
uint64_t NiObjectNET_GetExtraData(uint64_t, uint64_t);
uint64_t BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Reserve(uint64_t);

extern unsigned char BSClothExtraData_ExtraDataStr[];

uint32_t AIProcess_MiddleHigh_lambda_c0f2f1cc_operator_call(uint64_t self, uint64_t apObj)
{
    const uint64_t callResult1 = NiObjectNET_GetExtraData(apObj, reinterpret_cast<uintptr_t>(BSClothExtraData_ExtraDataStr));
    if (callResult1 == 0) {
        return BSVisit::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t callResult2 = BSTObjectArena_BSClothExtraData_BSTObjectArenaScrapAlloc_32_Reserve(value2);
    if (callResult2 == 0) {
        return BSVisit::Continue;
    }
    *reinterpret_cast<uint64_t*>(callResult2) = callResult1;
    return BSVisit::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_c0f2f1cc_operator_call

// @f4 0x140e87a50  game/ai/AIProcess_MiddleHigh.cpp:10106
namespace ns_AIProcess_MiddleHigh_lambda_8fe55e6d_operator_call {
// The third argument's record; only the pointer at +0x30 is used.
// src: reasoned name
struct TargetRecord {
    char pad00[0x30];  // +0x00
    void* target;      // +0x30
};

// The holder whose first field is the value to report.  src: reasoned name
struct ValueHolder {
    void* value;  // +0x00
};

// Reports a value to the target.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(void* target, void** value);

// Reports the holder's value through the record's target.  src: reasoned name
bool ReportValue(ValueHolder* self, void* unused, TargetRecord* arBipedObj)
{
    void* value = self->value;
    BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(arBipedObj->target, &value);
    return true;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_8fe55e6d_operator_call

// @f4 0x140e87a90  game/ai/AIProcess_MiddleHigh.cpp:10109
namespace ns_AIProcess_MiddleHigh_lambda_6edc2712_operator_call {
class NiExtraData;
class BSClothExtraData;

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};

class NiAVObject : public NiObjectNET
{
};

enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

class lambda_6edc271223f5d7331bb7f2dac675c051;

class ScrapHeap;
struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pAllocator;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(T* apCur, Page* apPage) : pCur(apCur), pPage(apPage) {}
        iterator(const iterator& aRhs) : pCur(aRhs.pCur), pPage(aRhs.pPage) {}
        T& operator*() const { return *pCur; }
        bool operator==(const iterator& aRhs) const { return pCur == aRhs.pCur; }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        iterator& operator++()
        {
            ++pCur;
            if (pCur >= pPage->kItems + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pCur = pPage->kItems;
            }
            return *this;
        }

        T* pCur;
        Page* pPage;
    };

    T* NormalizedEnd() const
    {
        T* pEnd = pWrite;
        if (pTail && pEnd >= pTail->kItems + N && pTail->pNext)
            pEnd = pTail->pNext->kItems;
        return pEnd;
    }

    iterator end() const { return iterator(NormalizedEnd(), 0); }
    iterator begin() const
    {
        return pRead == pWrite ? end() : iterator(pHead ? pRead : 0, pHead);
    }

    __forceinline unsigned int Find(const T aItem) const
    {
        unsigned int uiIndex = 0;
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++uiIndex, ++it) {
            if (*it == aItem)
                return uiIndex;
        }
        return (unsigned int)-1;
    }

private:
    friend class lambda_6edc271223f5d7331bb7f2dac675c051;
    void* Reserve();
public:

    Page* pHead;     // +0x08
    void* pUnk10;    // +0x10
    Page* pTail;     // +0x18
    void* pUnk20;    // +0x20
    T* pWrite;       // +0x28
    T* pRead;        // +0x30
};

extern BSFixedString BSClothExtraData_ExtraDataStr;

class lambda_6edc271223f5d7331bb7f2dac675c051
{
public:
    BSVisitControl operator()(NiAVObject* apObj) const;

    BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32>& kArena;
};

// src: PC_PDB_2019 0x140e87a90
BSVisitControl lambda_6edc271223f5d7331bb7f2dac675c051::operator()(NiAVObject* apObj) const
{
    BSClothExtraData* pExtra = (BSClothExtraData*)apObj->GetExtraData(BSClothExtraData_ExtraDataStr);
    if (pExtra && kArena.Find(pExtra) == (unsigned int)-1) {
        void* pSlot = kArena.Reserve();
        if (pSlot)
            *(BSClothExtraData**)pSlot = pExtra;
    }
    return BSVISIT_CONTINUE;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_6edc2712_operator_call

// @f4 0x140e87bb0  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AIProcess_MiddleHigh_lambda_254947d6_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x140e87c30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_MiddleHigh_lambda_a63e5e22_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AIProcess_MiddleHigh_lambda_a63e5e22_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_a63e5e22_operator_call

// @f4 0x140e87cb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_MiddleHigh_lambda_0144167e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AIProcess_MiddleHigh_lambda_0144167e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_0144167e_operator_call

// @f4 0x140e87d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_MiddleHigh_lambda_4cff9954_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_MiddleHigh_lambda_4cff9954_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AIProcess_MiddleHigh_lambda_4cff9954_operator_call

// @f4 0x140e87db0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_MiddleHigh_lambda_4cff9954_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_MiddleHigh_lambda_4cff9954_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AIProcess_MiddleHigh_lambda_4cff9954_helper_func_cdecl

// @f4 0x140e87e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_MiddleHigh_lambda_73d12bbc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AIProcess_MiddleHigh_lambda_73d12bbc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_73d12bbc_operator_call

// @f4 0x140e87e50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_MiddleHigh_lambda_73d12bbc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool AIProcess_MiddleHigh_lambda_73d12bbc_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_73d12bbc_helper_func_cdecl

// @f4 0x140e87e80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_MiddleHigh_lambda_bef645e3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_MiddleHigh_lambda_bef645e3_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AIProcess_MiddleHigh_lambda_bef645e3_operator_call

// @f4 0x140e87ed0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_MiddleHigh_lambda_bef645e3_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140e87f90  game/ai/AIProcess.h:1441
namespace ns_AIProcess_MiddleHigh_lambda_75c03154_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int AIProcess_MiddleHigh_lambda_75c03154_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_75c03154_operator_call

// @f4 0x140e87fd0  game/ai/AIProcess.h:1453
namespace ns_AIProcess_MiddleHigh_lambda_ff7ce290_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int AIProcess_MiddleHigh_lambda_ff7ce290_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_ff7ce290_operator_call

// @f4 0x140e88060  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_AIProcess_MiddleHigh_lambda_b0ccfa3f_operator_call {
// src: PC_PDB_2019 0x140e88060
// <lambda_b0ccfa3fc6b75fb6191ae534292a3eac>::operator()  (Game/AI/AIProcess_MiddleHigh.cpp)

struct StreamState {
    uint8_t unk00[0x20];
    uint32_t windowBits;
};

struct StreamHeader {
    void* buffer;
    StreamState* state;
};

struct StreamSource {
    uint32_t windowBits;
    uint32_t pad04;
    void* buffer;
};

struct StreamMarker {
    void* buffer;
};

extern uint8_t InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage[];
extern uint8_t InventoryUserUIUtils_ItemChangeComparator_iAmmoValue[];
void InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(StreamHeader* header, void* unused, void* a, void* b);

struct StreamPair {
    int32_t AIProcess_MiddleHigh_lambda_b0ccfa3f_operator_call(const StreamSource* source);

    StreamHeader* header;
    StreamMarker* marker;
};

int32_t StreamPair::AIProcess_MiddleHigh_lambda_b0ccfa3f_operator_call(const StreamSource* apContObj) {
    int32_t result = 1;
    if (apContObj) {
        StreamHeader* current = header;
        void* buffer = apContObj->buffer;
        uint32_t bits = apContObj->windowBits;
        current->buffer = buffer;
        if (current->state) {
            current->state->windowBits = bits < 1 ? 1 : bits;
        }
        if (header->buffer == marker->buffer) {
            InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(header, 0, InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage, InventoryUserUIUtils_ItemChangeComparator_iAmmoValue);
            result = 0;
        }
        return result;
    }
    return result;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_b0ccfa3f_operator_call

// @f4 0x140e880e0  game/ai/AIProcess.h:1453
namespace ns_AIProcess_MiddleHigh_lambda_88b1d2a3_operator_call {
struct Object;
struct Type1_0;
struct Arg1;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};

void EquippedWeaponData_GenerateFireLocationData(unsigned __int64, unsigned __int64, Arg1*, unsigned int);

unsigned int AIProcess_MiddleHigh_lambda_88b1d2a3_operator_call(Object* apThis, Arg1* arEquippedItem)
{
	EquippedWeaponData_GenerateFireLocationData(arEquippedItem->u20, apThis->p0->u0, arEquippedItem, arEquippedItem->u18);
	return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_88b1d2a3_operator_call

// @f4 0x140e88120  game/ai/AIProcess.h:1453
namespace ns_AIProcess_MiddleHigh_lambda_92ca0823_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    uint8_t pad48[0x8];
    int m50; // +0x50
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void AnimationStanceFireLocationData_NiPoint3_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);

int AIProcess_MiddleHigh_lambda_92ca0823_operator_call(void* apArg1, Object* arEquippedItem)
{
    void* value8 = arEquippedItem->m20;
    void* value9 = arEquippedItem->m20->m40;
    if (arEquippedItem->m20->m40 != 0)
    {
        Object2* value6 = arEquippedItem->m20;
        void* value7 = arEquippedItem->m20->m40;
        if (arEquippedItem->m20->m50 != 0)
        {
            void* value = arEquippedItem->m20;
            void* value2 = &arEquippedItem->m20->m40->m8;
            int value3 = arEquippedItem->m20->m50;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                AnimationStanceFireLocationData_NiPoint3_dtor(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = (Object2*)value;
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&value6->m40);
        value6->m50 = 0;
        value8 = value6;
        value9 = value7;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_92ca0823_operator_call

// @f4 0x140e88270  game/ai/AIProcess.h:1453
namespace ns_AIProcess_MiddleHigh_lambda_8f8fe562_operator_call {
// src: reasoned layout from this function: the object whose +0x28 value is released
struct ReleasedValueHolder {
    uint8_t unk00[0x28];
    void* value;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct ReleasedValueEvent {
    uint8_t unk00[0x20];
    ReleasedValueHolder* holder;   // 20
};

void DeferredDeleter_Add_MuzzleFlash(void* value);   // releases the value

// src: the function's name is not known. Releases the holder's +0x28 value (DeferredDeleter_Add_MuzzleFlash), clears it and returns 1.
uint32_t AIProcess_MiddleHigh_lambda_8f8fe562_operator_call(void* owner, ReleasedValueEvent* arEquippedItem)
{
    ReleasedValueHolder* holder = arEquippedItem->holder;
    DeferredDeleter_Add_MuzzleFlash(holder->value);
    holder->value = 0;
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_8f8fe562_operator_call

// @f4 0x140e882c0  game/ai/AIProcess.h:1441
namespace ns_AIProcess_MiddleHigh_lambda_67d2b150_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t AIProcess_MiddleHigh_lambda_67d2b150_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_67d2b150_operator_call

// @f4 0x140e88360  game/ai/AIProcess.h:1441
namespace ns_AIProcess_MiddleHigh_lambda_f28200fb_operator_call {
uint64_t EquippedWeaponData_GenerateFireLocationData(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t AIProcess_MiddleHigh_lambda_f28200fb_operator_call(uint64_t self, uint64_t arEquippedItem)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arEquippedItem);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value4 != static_cast<uint8_t>(static_cast<uint32_t>(value3))) {
        return BSContainer::Continue;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arEquippedItem + 0x18);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arEquippedItem + 0x20);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
    EquippedWeaponData_GenerateFireLocationData(value7, value9, arEquippedItem, value6);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_f28200fb_operator_call

// @f4 0x140e88510  game/ai/AIProcess.h:1441
namespace ns_AIProcess_MiddleHigh_lambda_9f6bf713_operator_call {
extern "C" void DeferredDeleter_Add_MuzzleFlash(void* self);

extern "C" int AIProcess_MiddleHigh_lambda_9f6bf713_operator_call(void** self, void** arEquippedItem)
{
    uint8_t* a = reinterpret_cast<uint8_t*>(*self);
    uint8_t* b = reinterpret_cast<uint8_t*>(*arEquippedItem);
    if (b[0x1A] == *a) {
        uint8_t* obj = reinterpret_cast<uint8_t*>(arEquippedItem[4]);
        DeferredDeleter_Add_MuzzleFlash(*reinterpret_cast<void**>(obj + 0x28));
        *reinterpret_cast<void**>(obj + 0x28) = nullptr;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_9f6bf713_operator_call

// @f4 0x140e886e0  bscore/BSTObjectArena.h:234
// A work item whose trailing count is returned after an optional lookup/merge step.
struct WorkItem {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t count38;
};

extern "C" void* BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Reserve(WorkItem* item, void* a2, void* a3, void* a4);
extern "C" void BGSBehaviorRootData_ctor_BSFixedString(void* entry, void* a2, void* a3, void* a4, bool a5);

uint32_t BSTObjectArena_Add_BGSBehaviorRootData(WorkItem* item, void* aP0, void* aP1, void* aP2, bool aP3) {
    void* entry = BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Reserve(item, aP0, aP1, aP2);
    if (entry) {
        BGSBehaviorRootData_ctor_BSFixedString(entry, aP0, aP1, aP2, aP3);
    }
    return item->count38 - 1;
}

// @f4 0x140e88750  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_IKeywordFormBase_BSScrapArrayAllocator {
// The same machine code as AllocateSufficient<BGSHeadPart*,BSScrapArrayAllocator>(BSTArray<BGSHeadPart*,BSScrapArrayAllocator>&,uint) (0x140691190); the declarations below are named after that copy's types.

struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient_IKeywordFormBase_BSScrapArrayAllocator(BGSHeadPartPtrArrayScrap& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, sizeof(BGSHeadPart*));
    }
}
}   // namespace ns_AllocateSufficient_IKeywordFormBase_BSScrapArrayAllocator

// @f4 0x140e889b0  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_SubGraphIdleRootData {
struct SubgraphIdentifier { size_t identifier; };
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
};

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    signed char count, activeCount;
    bool forFirstPerson;

    SubGraphIdleRootData(const SubgraphIdentifier& id, const BSFixedString& name, bool firstPerson)
        : subGraphID(id), idleRootName(name), count(0), activeCount(0), forFirstPerson(firstPerson) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template<> template<>
// src: PC_PDB_2019 0x140e889b0
void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::ConstructItems<const SubgraphIdentifier&, const BSFixedString&, bool>(
    unsigned aiStartIndex, unsigned aiCount, const SubgraphIdentifier& aP0, const BSFixedString& aP1, bool aP2)
{
    SubGraphIdleRootData* next = static_cast<SubGraphIdleRootData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SubGraphIdleRootData(aP0, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_SubGraphIdleRootData

// @f4 0x140e88a80  bscore/BSTObjectArena.h:259
namespace ns_BSTObjectArena_CopyTo_BSClothExtraData {
class BSClothExtraData;
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<BSClothExtraData*,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_BSClothExtraData_BSTArrayHeapAllocator_SetSize(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(BSClothExtraData* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(BSClothExtraData*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSClothExtraData** pSlot = static_cast<BSClothExtraData**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            return BSTArrayBase_SetAllocSize(this, functor, capacity, auiSize, sizeof(BSClothExtraData*));
        }
        return true;
    }
    BSClothExtraData*& operator[](uint32_t auiIndex) { return static_cast<BSClothExtraData**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x140e88a80
class Unknown_Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        BSClothExtraData* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(BSClothExtraData** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        BSClothExtraData* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            BSClothExtraData** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        BSClothExtraData** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        BSClothExtraData** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool BSTObjectArena_CopyTo_BSClothExtraData(Unknown_Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    BSClothExtraData** pCurrAddPos;
    BSClothExtraData** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown_Arena::BSTObjectArena_CopyTo_BSClothExtraData(Unknown_Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.BSTArray_BSClothExtraData_BSTArrayHeapAllocator_SetSize(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSTObjectArena_CopyTo_BSClothExtraData

// @f4 0x140e88d00  bscore/bstarrayalg.h:197
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_ActorInventoryEvent_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}

// @f4 0x140e88d50  bscore/bstarrayalg.h:220
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ActorInventoryEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140e88da0  bscore/bstarrayalg.h:226
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}

// @f4 0x140e88ec0  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride10FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 4 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140e88f10  bscore/bstarrayalg.h:220
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride10(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 4 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140e88f60  bscore/bstarrayalg.h:197
namespace ns_Find_SubGraphIdleRootData {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct SubgraphIdentifier { size_t identifier; };
class BSFixedString { const char* data; };

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    signed char count;
    signed char activeCount;
    bool forFirstPerson;
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x140e88f60
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool RootPredicate(const SubGraphIdleRootData&, const SubgraphIdentifier&);
template unsigned Find<SubGraphIdleRootData, RootPredicate, BSTArrayHeapAllocator, SubgraphIdentifier>(
    const BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>&, const SubgraphIdentifier&, unsigned, RootPredicate&);
}   // namespace ns_Find_SubGraphIdleRootData

// @f4 0x140e89020  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_026f3c46 {
// A 40-byte array entry; its fields are not known yet.
struct Entry {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int AIProcess_MiddleHigh_lambda_026f3c46_operator_call(void* context, Entry* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_026f3c46(Owner* owner, void* functor) {
    Entry* last = 0;
    Entry* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = AIProcess_MiddleHigh_lambda_026f3c46_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_026f3c46

// @f4 0x140e890a0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_13756b5e {
// src: PC_PDB_2019 0x140e890a0

namespace BSContainer {
enum ForEachResult {
    kContinue = 0,
    kStop = 1
};
}

typedef struct {
    void* heap;
    void* Allocate(unsigned int size) const;
} BSTObjectArenaScrapAlloc;

typedef struct {
    void* value;
} SubgraphIdentifier;

template <class T, class Allocator, int PageSize>
class BSTObjectArena : public Allocator {
public:
    typedef struct Page {
        T items[PageSize];
        Page* pNext;
    } Page;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int flags;
    unsigned int pad04;
    void* data;
    unsigned int capacity;
    unsigned int pad14;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> Arena;
typedef struct {
    Arena* arena;
} Lambda;

typedef struct {
    SubgraphIdentifier const* p;
} IterRef;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const
    {
        if (size == 0)
            return 0;
        if (flags & 0x80000000)
            return (T const*)&data;
        return (T const*)data;
    }

    T const* end() const
    {
        if (size == 0)
            return 0;
        T const* base;
        if (flags & 0x80000000)
            base = (T const*)&data;
        else
            base = (T const*)data;
        return base + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor const& functor) const
    {
        IterRef itRef = { begin() };
        const SubgraphIdentifier* endPtr = end();
        for (; itRef.p != endPtr; ++itRef.p)
        {
            Arena* arena = functor.arena;
            if (!arena->pCurr || arena->pCurrAddPos == arena->pCurr->items + 32)
            {
                Arena::Page* page = arena->pAvail;
                if (page)
                {
                    arena->pAvail = page->pNext;
                }
                else
                {
                    page = (Arena::Page*)arena->Allocate(sizeof(Arena::Page));
                }
                if (page)
                {
                    page->pNext = 0;
                    *arena->ppTail = page;
                    arena->ppTail = &page->pNext;
                }
                else
                {
                    page = 0;
                }
                arena->pCurr = page;
                arena->pCurrAddPos = page->items;
                if (!arena->pCurrHeadPos)
                    arena->pCurrHeadPos = page->items;
            }
            SubgraphIdentifier* slot = arena->pCurrAddPos;
            ++arena->Size;
            arena->pCurrAddPos = slot + 1;
            if (slot)
                *slot = *itRef.p;
        }
        return BSContainer::kStop;
    }
};

template BSContainer::ForEachResult BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >::ForEach<Lambda>(Lambda const& functor) const;
}   // namespace ns_BSTArray_ForEach_lambda_13756b5e

// @f4 0x140e891c0  bscore/BSTArray.h:700
namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_ForEach_lambda_3eca36aa {
struct Part {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* handler;      // 300
};

struct Args {
    void** first;
    void** second;
};

struct PartArray {
    void* unk00;
    Part** data;        // 08
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;      // 18
    Part** begin() { return size == 0 ? 0 : data; }
    Part** end() { return size == 0 ? 0 : data + size; }
};

void AIProcess_EnterCombat(void* handler, Part* part, void* a, void* b) throw();

int BSTArray_NiPointer_Actor_BSScrapArrayAllocator_ForEach_lambda_3eca36aa(PartArray* self, Args* functor)
{
    Part** it = self->begin();
    Part** last = self->end();
    while (it != last) {
        if ((*it)->handler)
            AIProcess_EnterCombat((*it)->handler, *it, *functor->first, *functor->second);
        ++it;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_ForEach_lambda_3eca36aa

// @f4 0x140e89230  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_64846c0f {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_64846c0f: hands each item of an array whose object has the filter's type to AIProcess_MiddleHigh_lambda_de09f20b_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t AIProcess_MiddleHigh_lambda_de09f20b_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? AIProcess_MiddleHigh_lambda_de09f20b_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_64846c0f(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_64846c0f(TypeFilter& functor)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_64846c0f

// @f4 0x140e892d0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_75c03154 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, Element& element);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_75c03154(ElementArray* array, Context* functor)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *functor->key)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*functor->receiver, element);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_75c03154

// @f4 0x140e89350  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_78bb82ff {
// src: PC_PDB_2019 0x140e89350

class ScrapHeap;
struct BSTObjectArenaScrapAlloc {
    ScrapHeap* heap;
    void* Allocate(unsigned int size) const;
};

struct SubgraphIdentifier {
    void* value;
};

template <class T, class Allocator, int PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T items[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int flags;
    unsigned int pad04;
    void* data;
    unsigned int capacity;
    unsigned int pad14;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> Arena;
struct ForEachFunctor {
    Arena* arena;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const
    {
        if (size == 0)
            return 0;
        if (flags & 0x80000000)
            return (T const*)&data;
        return (T const*)data;
    }

    T const* end() const
    {
        if (size == 0)
            return 0;
        T const* base;
        if (flags & 0x80000000)
            base = (T const*)&data;
        else
            base = (T const*)data;
        return base + size;
    }
};

struct IterRef {
    SubgraphIdentifier const* p;
};

unsigned int BSTArray_ForEach_lambda_78bb82ff(
    BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > const* self,
    ForEachFunctor const& functor)
{
    IterRef itRef = { self->begin() };
    const SubgraphIdentifier* end = self->end();
    for (; itRef.p != end; ++itRef.p)
    {
        Arena* arena = functor.arena;
        if (!arena->pCurr || arena->pCurrAddPos == arena->pCurr->items + 32)
        {
            Arena::Page* page = arena->pAvail;
            if (page)
            {
                arena->pAvail = page->pNext;
            }
            else
            {
                page = (Arena::Page*)arena->Allocate(sizeof(Arena::Page));
            }
            if (page)
            {
                page->pNext = 0;
                *arena->ppTail = page;
                arena->ppTail = &page->pNext;
            }
            else
            {
                page = 0;
            }
            arena->pCurr = page;
            arena->pCurrAddPos = page->items;
            if (!arena->pCurrHeadPos)
                arena->pCurrHeadPos = page->items;
        }
        SubgraphIdentifier* slot = arena->pCurrAddPos;
        ++arena->Size;
        arena->pCurrAddPos = slot + 1;
        if (slot)
            *slot = *itRef.p;
    }
    return true;
}
}   // namespace ns_BSTArray_ForEach_lambda_78bb82ff

// @f4 0x140e89470  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9c73b281 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESForm;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A keyword list.  src: f4decomp_symbols.json (BGSKeywordForm::GetFormAsKeywordForm)
class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// src: f4decomp_symbols.json (QueryObjectOrFallback)
void* QueryObjectOrFallback(void* apObject, void* apFallback);

// The object the lookup returns; the part the lambda collects sits at 0x08.
class Unknown_Base {
public:
    void* unk00;
};

class Unknown_Part {
public:
    void* unk00;
};

class Unknown_Object : public Unknown_Base, public Unknown_Part {
};

// A BSScrapArray of the collected parts.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(Unknown_Part* apPart)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown_Part*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Part** slot = static_cast<Unknown_Part**>(pBuffer) + index;
            if (slot) {
                *slot = apPart;
            }
        }
    }
};

// A BSTArray<BGSEquipSlot*>.
class Unknown_SlotArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An equip slot.  src: PC_PDB_2019 BGSEquipSlot (uiFlags at 0x38)
class TESFileArray;
class BGSEquipSlot {
public:
    bool GetFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    void* vtable;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    Unknown_SlotArray ParentSlotA;
    uint32_t uiFlags;
};

// An object and its instance data.  src: PC_PDB_2019 BGSObjectInstance
class TBO_InstanceData;
struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// One equipped item.  src: PC_PDB_2019 EquippedItem
class EquippedItemData;
struct EquippedItem {
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    uint32_t EquipIndex;
    EquippedItemData* spData;
};

// The lambda: collects the keyword part of every equipped item whose slot has flag bit 2.
struct Unknown_Lambda {
    void operator()(EquippedItem& arItem) const
    {
        if (arItem.pEquipSlot->GetFlag(2)) {
            Unknown_Array& arParts = *pParts;
            BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordForm(arItem.Item.pObject);
            if (pKeywords) {
                Unknown_Part* pPart = static_cast<Unknown_Object*>(QueryObjectOrFallback(pKeywords, arItem.Item.spInstanceData));
                if (pPart) {
                    arParts.Add(pPart);
                }
            }
        }
    }

    Unknown_Array* pParts;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(EquippedItem* item) : item(item) {}
    EquippedItem& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    EquippedItem* item;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<EquippedItem> on the heap allocator.
class Unknown_Items : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        EquippedItem* first = nullptr;
        if (size) {
            first = static_cast<EquippedItem*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        EquippedItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<EquippedItem*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Calls the lambda on every item.  src: PC_PDB_2019 0x140e89470 (BSTArray<EquippedItem>::ForEach)
    Unknown_Result BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9c73b281(Unknown_Lambda& functor);
};

Unknown_Result Unknown_Items::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9c73b281(Unknown_Lambda& functor)
{
    for (auto& item : *this) {
        functor(item);
    }
    return kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9c73b281

// @f4 0x140e89580  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9f6bf713 {
class MuzzleFlash;

namespace DeferredDeleter {
    void Add(const MuzzleFlash* mf);
}

struct FormObj {
    uint8_t pad00[0x1A];
    uint8_t formType;
};

struct WeaponInstance {
    uint8_t pad00[0x28];
    MuzzleFlash* muzzleFlash;
};

struct EquippedEntry {
    FormObj* form;
    uint8_t pad08[0x18];
    WeaponInstance* instance;
};

struct EquippedArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    EquippedEntry* begin() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<EquippedEntry*>(data);
    }
    EquippedEntry* end() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<EquippedEntry*>(data) + size;
    }
};

struct FilterCtx {
    uint8_t* targetFormType;
};

uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9f6bf713(EquippedArray* arr, FilterCtx* functor) {
    EquippedEntry* it = arr->begin();
    EquippedEntry* end = arr->end();
    for (; it != end; ++it) {
        if (it->form->formType == *functor->targetFormType) {
            WeaponInstance* inst = it->instance;
            DeferredDeleter::Add(inst->muzzleFlash);
            inst->muzzleFlash = nullptr;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9f6bf713

// @f4 0x140e89610  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_b2d0fd8a {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_ef5c1925_lambda_44942d81(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_b2d0fd8a(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_ef5c1925_lambda_44942d81(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_b2d0fd8a

// @f4 0x140e89690  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_57b7808e {
struct Info {
	char pad[0x1a];
	uint8_t kind;
};

struct Entry {
	Info* info;
	char pad[0x20];
};

struct Handler {
	int x;
};

struct Context {
	uint8_t* kind;
	Handler** handler;
};

int AIProcess_MiddleHigh_lambda_98c64b43_operator_call(Handler* handler, Entry* entry);

struct Entries {
	Entry* data;
	uint32_t pad8;
	uint32_t pad0c;
	uint32_t size;

	Entry* begin() { return size == 0 ? 0 : data; }
	Entry* end() { return size == 0 ? 0 : data + size; }

	int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_57b7808e(Context* ctx);
};

int Entries::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_57b7808e(Context* functor)
{
	Entry* it = begin();
	Entry* last = end();
	int result = 1;
	for (; it != last; ++it) {
		if (it->info->kind == *functor->kind)
			result = AIProcess_MiddleHigh_lambda_98c64b43_operator_call(*functor->handler, it);
		else
			result = 1;
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_57b7808e

// @f4 0x140e89730  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_d9fb5679 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A spell, potion, enchantment or other magic item.  src: RTTI
class MagicItem;

// One effect of a magic item.  src: modding community (CommonLibF4, name)
class EffectItem;

// A magic effect form.  src: RTTI
class EffectSetting;

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// An effect that is running on a target.  src: RTTI; layout src: reasoned
class ActiveEffect {
public:
    // ActiveEffect::QEffectSetting  // src: modding community (Buffout 4 PDB)
    EffectSetting* QEffectSetting();
    // ActiveEffect::GetMagnitude  // src: modding community (Buffout 4 PDB)
    float ActiveEffect_GetMagnitude();
    // ActiveEffect::Dispel  // src: modding community (Buffout 4 PDB)
    void ActiveEffect_Dispel(bool force);

    uint8_t pad00[0x48];
    MagicItem* spell;    // src: reasoned (+0x48)
    EffectItem* effect;  // src: reasoned (+0x50)
};

namespace MagicSystem {
// MagicSystem::CheckEffectFlares  // src: modding community (Buffout 4 PDB)
uint32_t MagicSystem_CheckEffectFlares(EffectSetting* effect);
}

// The array of a target's active effects.  src: modding community (Buffout 4 PDB, name)
class ActiveEffectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTSmartPointer<ActiveEffect> Item;

    bool empty() const { return size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(data) + size; }

    // BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<_lambda_x_>  // src: modding community
    // (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_d9fb5679(F& functor);
};

// The lambda of 0x140e89730: gathers the flare flags of the active effects (its type has no name in C++).
struct EffectFlares {
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& item)
    {
        uint32_t flares = MagicSystem::MagicSystem_CheckEffectFlares(item->QEffectSetting());
        flags |= flares;
        return BSContainer::kContinue;
    }

    uint32_t& flags;
};

// Calls the lambda on each active effect until it says to stop.
template <>
BSContainer::ForEachResult ActiveEffectArray::BSTArray_ForEach_lambda_d9fb5679<EffectFlares>(EffectFlares& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Item& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_d9fb5679

// @f4 0x140e897a0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_d9fb5679 {
class EffectSetting;

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

uint32_t MagicSystem_CheckEffectFlares(const EffectSetting*);
namespace MagicSystem
{
    enum FlareType { kNone = 0 };

}

struct ActiveEffectPtr
{
    ActiveEffect* p;
};

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator { ActiveEffectPtr* p; iterator(ActiveEffectPtr* a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } ActiveEffectPtr& operator*() const { return *p; } };
    iterator begin() { return !size ? 0 : (ActiveEffectPtr*)data; }
    iterator end() { return !size ? 0 : (ActiveEffectPtr*)data + size; }
};

class ActiveEffectList
{
public:
    EffectArray DataA;
    uint8_t ucIterating;
};

struct Functor
{
    uint32_t* pFlags;
    void operator()(ActiveEffect* e) const { uint32_t f = MagicSystem_CheckEffectFlares(e->QEffectSetting()); *pFlags |= f; }
};

void ActiveEffectList_ForEach_lambda_d9fb5679(ActiveEffectList* list, const Functor& arFunctor)
{
    ++list->ucIterating;
    for (ActiveEffectPtr& e : list->DataA)
        arFunctor(e.p);
    --list->ucIterating;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_d9fb5679

// @f4 0x140e89820  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e094dfab {
struct Target
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Item
{
    Target* target;   // 0x00
    char pad08[0x20];
};

struct Context;
int AIProcess_MiddleHigh_lambda_fe7b3b38_operator_call(Context* context, Item* item);

struct KindVisitor
{
    const uint8_t* kind;        // 0x00
    Context** context; // 0x08

    int operator()(Item* item)
    {
        int result = 1;
        if (item->target->kind == *kind)
            result = AIProcess_MiddleHigh_lambda_fe7b3b38_operator_call(*context, item);
        return result;
    }
};

struct ItemArray
{
    Item* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Item* begin() { return size == 0 ? 0 : data; }
    Item* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e094dfab(ItemArray* list, KindVisitor& functor)
{
    Item* it = list->begin();
    Item* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (it->target->kind == *functor.kind)
            result = AIProcess_MiddleHigh_lambda_fe7b3b38_operator_call(*functor.context, it);
        else
            result = 1;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e094dfab

// @f4 0x140e898c0  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_e232aac2 {
// A 40-byte array entry; its fields are not known yet.
struct Entry {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int AIProcess_MiddleHigh_lambda_e232aac2_operator_call(void* context, Entry* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_e232aac2(Owner* owner, void* functor) {
    Entry* last = 0;
    Entry* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = AIProcess_MiddleHigh_lambda_e232aac2_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_e232aac2

// @f4 0x140e89940  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3b6c30c {
// src: PC_PDB_2019 0x140e89940

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TESObjectWEAP {
public:
    char pad[0x1a];
    unsigned char type;
};

class AnimationStanceFireLocationData {
public:
    char pad[0x28];
};

struct BSTTuple {
    unsigned int first;
    char pad[4];
    AnimationStanceFireLocationData second;  // +0x08, sizeof tuple = 0x30
};

// The nested BSTArray at component+0x40: data at +0x00, size at +0x10.
struct AnimArray {
    BSTTuple* data;      // +0x00
    uint32_t capacity;   // +0x08
    char pad[4];         // +0x0c
    uint32_t size;       // +0x10
    char pad2[0x28];
};

// Component at +0x20 of EquippedItem.
struct EquippedItemComponentReal {
    char pad[0x40];
    AnimArray array;     // +0x40
};

struct EquippedItem {
    TESObjectWEAP* object;                 // +0x00
    char pad[0x18];                        // +0x08
    EquippedItemComponentReal* component;  // +0x20, sizeof = 0x28
};

struct LambdaFunctor {
    unsigned char const* type;
};

// Single-field wrapper to make the iterator win callee-saved rbx.
struct IterRef {
    EquippedItem* p;
};

extern "C" void AnimationStanceFireLocationData_NiPoint3_dtor(void*);

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3b6c30c(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, LambdaFunctor const& functor)
{
    IterRef itRef = { self->begin() };
    EquippedItem* last = self->end();
    for (; itRef.p != last; ++itRef.p) {
        EquippedItem* it = itRef.p;
        if (it->object->type == *functor.type) {
            AnimArray* a = &it->component->array;
            BSTTuple* p = a->data;
            if (p) {
                unsigned int cnt = a->size;
                if (cnt) {
                    char* q = (char*)p + 8;
                    size_t n = cnt;
                    do {
                        AnimationStanceFireLocationData_NiPoint3_dtor(q);
                        q += 0x30;
                    } while (--n);
                }
                ((BSTArrayHeapAllocator*)a)->Deallocate();
                a->size = 0;
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3b6c30c

// @f4 0x140e89a20  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e7e5ec99 {
// BSTArray_ForEach_lambda_e7e5ec99: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t AIProcess_MiddleHigh_lambda_e7e5ec99_operator_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_lambda_e7e5ec99(EntryArray* entries, void* functor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, functor]() { return AIProcess_MiddleHigh_lambda_e7e5ec99_operator_call(functor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e7e5ec99

// @f4 0x140e89ac0  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_e7e5ec99 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct ExtraInteraction {
    char unk00[0x18];
    char part[8];  // 18
    void ForEach(void* argument);
};

void BSTArray_ForEach_lambda_e7e5ec99(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_e7e5ec99(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_e7e5ec99

// @f4 0x140e89b30  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f28200fb {
struct Actor;
struct Owner;

struct Subject
{
    uint8_t GetType() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1a); }
};

struct Entry
{
    Subject* subject;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    Owner* owner;
};

void EquippedWeaponData_GenerateFireLocationData(Owner* owner, Actor* actor, Entry& entry, uint32_t value);

struct EntryArray
{
    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry* begin()
    {
        Entry* first = 0;
        if (size)
            first = data;
        return first;
    }

    Entry* end()
    {
        Entry* last = 0;
        if (size)
            last = data + size;
        return last;
    }
};

struct MatchCapture
{
    const uint8_t* type;
    Actor*** actor;
};

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f28200fb(EntryArray& entries, const MatchCapture& functor)
{
    for (Entry& entry : entries)
    {
        if (entry.subject->GetType() == *functor.type)
            EquippedWeaponData_GenerateFireLocationData(entry.owner, **functor.actor, entry, entry.unk18);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f28200fb

// @f4 0x140e89bc0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_CanUnequipObjectFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t BGSInventoryList_CanUnequipObjectFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_CanUnequipObjectFunctor(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSInventoryList_CanUnequipObjectFunctor_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CanUnequipObjectFunctor

// @f4 0x140e89c30  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_BGSInventoryList_CanUnequipObjectFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_BGSInventoryList_CanUnequipObjectFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_CanUnequipObjectFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_CanUnequipObjectFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_BGSInventoryList_CanUnequipObjectFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_CanUnequipObjectFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_BGSInventoryList_CanUnequipObjectFunctor

// @f4 0x140e89cd0  bscore/BSTArray.h:676
namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_PerkEntryVisitor {
class Item;

class PerkEntryVisitor
{
public:
    virtual uint32_t unknown000(Item* item);
};

class ItemArray
{
public:
    uint32_t BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_PerkEntryVisitor(PerkEntryVisitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_PerkEntryVisitor(PerkEntryVisitor* functor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        result = functor->unknown000(*element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_PerkEntryVisitor

// @f4 0x140e89df0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_SetAmmoItemInfoFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {

    TESForm* object;
    void* stacks;
};

namespace InventoryUserUIUtils {
// Compares items for the item card.  src: modding community (Buffout 4 PDB)
class ItemChangeComparator {
public:
    // InventoryUserUIUtils::ItemChangeComparator::SetItemInfoHelper  // src: modding community (Buffout 4 PDB)
    static void SetItemInfoHelper(BGSInventoryItem& item, uint32_t stackIndex, float& value, int32_t& count);
};
}

// The ammo value and count shown on the item card.  src: reasoned
extern float InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;
extern int32_t InventoryUserUIUtils_ItemChangeComparator_iAmmoValue;

// Puts the ammo item's information on the item card.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct SetAmmoItemInfoFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (item.object == ammo) {
            InventoryUserUIUtils::ItemChangeComparator::SetItemInfoHelper(item, 0, InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage, InventoryUserUIUtils_ItemChangeComparator_iAmmoValue);
            result = BSContainer::kStop;
        }
        return result;
    }

    TESForm* ammo;
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<SetAmmoItemInfoFunctor>(SetAmmoItemInfoFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SetAmmoItemInfoFunctor

// @f4 0x140e89e90  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_SetAmmoItemInfoFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_SetAmmoItemInfoFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_SetAmmoItemInfoFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_SetAmmoItemInfoFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_SetAmmoItemInfoFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_SetAmmoItemInfoFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_SetAmmoItemInfoFunctor

// @f4 0x140e89fc0  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_ResetRagdollFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_ResetRagdollFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_ResetRagdollFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_ResetRagdollFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_ResetRagdollFunctor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_ResetRagdollFunctor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_ResetRagdollFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_ResetRagdollFunctor

// @f4 0x140e8a0f0  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor

// @f4 0x140e8a140  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ef5c1925_lambda_44942d81 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_ef5c1925_lambda_44942d81(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_ef5c1925_lambda_44942d81(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ef5c1925_lambda_44942d81

// @f4 0x140e8a210  shared/misc/BipedAnim.h:189
namespace ns_BipedAnim_ForEachBipedObject_lambda_8fe55e6d {
struct F4BlkSlot58 {
    void* target;
    unsigned char unk08[0x50];
};

struct BipedAnim {
    unsigned char unk00[0x40];
    F4BlkSlot58 slots[44];
    void ForEachBipedObject(const unsigned __int64* value);
};

void BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(void* target, const unsigned __int64* value);

void BipedAnim::ForEachBipedObject(const unsigned __int64* visitor) {
    for (int i = 0; i < 44; ++i) {
        unsigned __int64 tmp = *visitor;
        BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(slots[i].target, &tmp);
    }
}
}   // namespace ns_BipedAnim_ForEachBipedObject_lambda_8fe55e6d

// @f4 0x140e8a260  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_07aa5aec {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t BGSInventoryList_CanUnequipObjectFunctor_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = BGSInventoryList_CanUnequipObjectFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_07aa5aec(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_07aa5aec

// @f4 0x140e8a2f0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_b0ccfa3f {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

void InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(const BGSInventoryItem& arItem, unsigned int auiStackIndex, float& arfValue, int& ariCount);   // InventoryUserUIUtils::ItemChangeComparator::SetItemInfoHelper (protected)

extern float InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;   // the compared item's value
extern int InventoryUserUIUtils_ItemChangeComparator_iAmmoValue;     // the compared item's count

// The lambda in AIProcess_MiddleHigh.cpp that records the item information of the object.
struct SetItemInfoFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == pObject)
        {
            InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(arItem, 0, InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage, InventoryUserUIUtils_ItemChangeComparator_iAmmoValue);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    TESBoundObject* pObject;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the functor.
class lambda_b0ccfa3fc6b75fb6191ae534292a3eac
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rFunctor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const SetItemInfoFunctor& rFunctor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x140e8a2f0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_b0ccfa3fc6b75fb6191ae534292a3eac>(const lambda_b0ccfa3fc6b75fb6191ae534292a3eac& arFunc);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b0ccfa3f

// @f4 0x140e8a4a0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_18ba0da5 {
// Holds the spin lock for its scope (null lock allowed).
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock)
    {
        if (lock)
            lock->Lock();
    }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Form
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Entry
{
    Form* form;       // 0x00
    char pad08[0x20];
};

struct EntryArray
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

struct MiddleHighProcessData
{
    char pad00[0x280];
    BSSpinLock lock;            // 0x280
    EntryArray entries;   // 0x288
};

struct Visitor;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Visitor* visitor, Entry* entry);

struct AIProcess
{
    char pad00[8];
    MiddleHighProcessData* inner;     // 0x08

    int AIProcess_ForEachEquippedItem_lambda_18ba0da5(uint8_t type, Visitor** visitor);
};

int AIProcess::AIProcess_ForEachEquippedItem_lambda_18ba0da5(uint8_t aeFormType, Visitor** arFunctor)
{
    BSSpinLock* lock;
    if (inner)
    {
        lock = &inner->lock;
        if (lock)
            lock->Lock();
    }
    else
    {
        lock = 0;
    }
    if (inner)
    {
        EntryArray* array = &inner->entries;
        if (array)
        {
            Entry* it = array->begin();
            Entry* last = array->end();
            for (; it != last; ++it)
            {
                if (it->form->type == aeFormType)
                    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*arFunctor, it);
            }
        }
    }
    if (lock)
        lock->Unlock();
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_18ba0da5

// @f4 0x140e8a930  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_9c73b281 {
struct TableBase;
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();
int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9c73b281(TableBase* table, void* key) throw();

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { if (lock) BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Pad { char pad[0x280]; };
struct LockBase : BSSpinLock {};
struct TableBase { char table[8]; };
struct MiddleHighProcessData : Pad, LockBase, TableBase {};

class MiddleLowProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;       // 0x08

    int AIProcess_ForEachEquippedItem_lambda_9c73b281(void* key);
};

int AIProcess::AIProcess_ForEachEquippedItem_lambda_9c73b281(void* arFunctor)
{
    BSAutoLock guard(pMiddleHigh);
    if (pMiddleHigh) {
        TableBase* t = pMiddleHigh;
        if (t)
            return BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9c73b281(t, arFunctor);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_9c73b281

// @f4 0x140e8aad0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_282d8ff6 {
struct Callable {
    uint64_t unk00;
};

struct MiddleHighProcessData {
    uint8_t unk000[0x280];
    BSSpinLock lock;
    Callable EquippedItems;
};

struct AIProcess {
    uint64_t pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    int ForEachEquippedWeapon(void* arg);
};

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
extern "C" int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3b6c30c(Callable* callable, void** args);

int AIProcess::ForEachEquippedWeapon(void* arg)
{
    void* value = arg;
    uint8_t code = 0x2b;

    BSSpinLock* lock = pMiddleHigh ? &pMiddleHigh->lock : 0;
    if (lock)
        BSSpinLock_Lock(lock, 0);

    int result;
    if (pMiddleHigh) {
        Callable* callable = &pMiddleHigh->EquippedItems;
        if (callable) {
            void* args[2];
            args[0] = &code;
            args[1] = &value;
            result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3b6c30c(callable, args);
        } else {
            result = 1;
        }
    } else {
        result = 1;
    }

    if (lock)
        lock->Unlock();
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_282d8ff6

// @f4 0x140e8ab90  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_72b2000f {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_8f8fe562(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_72b2000f(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_8f8fe562(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_72b2000f

// @f4 0x140e8abb0  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_88b1d2a3(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_c5ad06f0(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_88b1d2a3(process, 0x2b, &slot);
}

// @f4 0x140e8abd0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_de09f20b {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_813b97e1(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_de09f20b(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_813b97e1(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_de09f20b

// @f4 0x140e8abf0  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_39f31f38(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_98c64b43(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_39f31f38(process, 0x2b, &slot);
}

// @f4 0x140e8ac10  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_fe7b3b38 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_0d0b60ed(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_fe7b3b38(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_0d0b60ed(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_fe7b3b38

// @f4 0x140e8ad50  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_DamageRootNodeSetter {
struct BGSBodyPart {
    BSFixedString NodeName;
    char pad08[0x10d];
    struct {
        uint8_t cType;
    } Data;
};

struct NiNode;

struct NiAVObject {
    virtual void Unk_00() = 0;
    virtual void DeleteThis() = 0;
    virtual const void* GetRTTI() = 0;
    virtual const NiNode* IsNode_Const() const = 0;
    virtual NiNode* IsNode() = 0;
};

struct MiddleHighProcessData {
    char pad00[0x120];
    NiNode* pDamageRootNode[26];
};

struct DamageRootNodeSetter {
    MiddleHighProcessData* rMiddleHighData;
    NiNode* pRootNode;
};

struct BGSBodyPartData {
    char pad00[0x58];
    BGSBodyPart* pPartArray[26];
};

extern "C" {
    bool BGSBodyPart_IsDamageable(const BGSBodyPart* part);
    const char* BSFixedString_QString(const BSFixedString* str);
    NiAVObject* BSUtilities_GetObjectByName(NiNode* rootNode, const BSFixedString* name, bool param3, bool param4);
}

// BGSBodyPartData::ForEachPart<DamageRootNodeSetter> // src: PDB 1.10.155
void BGSBodyPartData_ForEachPart_DamageRootNodeSetter(BGSBodyPartData* thisPtr, const DamageRootNodeSetter* arFunctor) {
    BGSBodyPart** pPartArray = thisPtr->pPartArray;
    for (size_t i = 26; i != 0; --i) {
        BGSBodyPart* part = *pPartArray;
        if (part != nullptr) {
            NiAVObject* objectByName;
            NiNode* node;
            if (BGSBodyPart_IsDamageable(part) &&
                BSFixedString_QString(&part->NodeName) != nullptr &&
                (objectByName = BSUtilities_GetObjectByName(arFunctor->pRootNode, &part->NodeName, true, true)) != nullptr) {
                node = objectByName->IsNode();
            } else {
                node = nullptr;
            }
            arFunctor->rMiddleHighData->pDamageRootNode[part->Data.cType] = node;
        }
        ++pPartArray;
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_DamageRootNodeSetter

// @f4 0x140e8adf0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ActorInventoryEvent_ArrayEqualFunctor {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorInventoryEvent>*, BSTEventSink<ActorInventoryEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorInventoryEventEqualFunctor {
    bool operator()(const BSTEventSinkActorInventoryEvent* a, const BSTEventSinkActorInventoryEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorInventoryEventPtrArray& arArray, BSTEventSinkActorInventoryEvent*& arValue, BSTEventSinkActorInventoryEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkActorInventoryEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ActorInventoryEvent_ArrayEqualFunctor

// @f4 0x140e8ae50  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ActorInventoryEvent {
struct BSTEventSinkActorInventoryEvent;  // BSTEventSink<ActorInventoryEvent>

// BSTArray<BSTEventSink<ActorInventoryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorInventoryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorInventoryEventPtrArray& arArray, BSTEventSinkActorInventoryEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorInventoryEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ActorInventoryEvent

// @f4 0x140e8aeb0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESObjectREFR_BSScrapArrayAllocator {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESObjectREFR_BSScrapArrayAllocator(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESObjectREFR_BSScrapArrayAllocator(void* const& arValue)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESObjectREFR_BSScrapArrayAllocator

// @f4 0x140e8af10  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR(void* const& arValue)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR
