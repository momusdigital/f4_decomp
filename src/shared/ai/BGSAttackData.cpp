// Functions of shared/ai/BGSAttackData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/OwnedRef.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerList.h"
#include "shared/ScatterEntry.h"
#include "shared/FixedString.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/RefCounted.h"
#include "types/BGSKeyword.h"
#include "types/BGSEquipSlot.h"
#include "types/AttackData.h"
#include "types/BoundAnimationData.h"
#include "types/BGSAttackDataMap.h"
#include "enums/BSContainer.h"

// @f4 0x1406a3670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAttackData_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAttackData_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSAttackData_lambda_3917b636_operator_call

// @f4 0x1406a36c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAttackData_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSAttackData_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSAttackData_lambda_4b841932_operator_call

// @f4 0x1406a3750  shared/ai/BGSAttackData.cpp:37
namespace ns_AttackData_LoadFrom {
struct AttackData {
    float damageMultiplier;
    float attackChance;
    unsigned __int64 attackSpell;
    unsigned flags;
    float attackAngle;
    float strikeAngle;
    int staggerOffset;
    unsigned __int64 attackType;
    float knockdown;
    float recoveryTime;
    float actionPointsMultiplier;
};

struct ScrapStreamer {
    const unsigned char* BufferA;
    unsigned uiSize;
    const unsigned char* pLoc;
    unsigned short usVersion;

    template<class T> void read(T& value) {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        for (unsigned i = 0; i < sizeof(value); ++i) {
            bytes[i] = *pLoc;
            ++pLoc;
        }
    }
};

void AttackData_LoadFrom(AttackData& attack, ScrapStreamer& reader) {
    unsigned spell = 0;
    unsigned type = 0;
    reader.read(attack.damageMultiplier);
    reader.read(attack.attackChance);
    reader.read(spell);
    reader.read(attack.flags);
    reader.read(attack.attackAngle);
    reader.read(attack.strikeAngle);
    if (reader.usVersion < 87)
        reader.pLoc += 4;
    reader.read(type);
    reader.read(attack.knockdown);
    reader.read(attack.recoveryTime);
    reader.read(attack.actionPointsMultiplier);
    attack.attackSpell = spell;
    attack.attackType = type;
    attack.staggerOffset = 0;
    if (reader.usVersion >= 87)
        reader.read(attack.staggerOffset);
}
}   // namespace ns_AttackData_LoadFrom

// @f4 0x1406a3a20  shared/ai/BGSAttackData.cpp:59
namespace ns_BGSAttackData_ctor {
extern long NiRefObject_ms_uiObjects;
extern float fCombatHitConeAngle_uValue_str;

class NiRefObject
{
public:
    NiRefObject() throw() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw() {}
    unsigned refCount;
};

struct BSFixedString
{
    BSFixedString() throw();
    void* pData;
};

struct Pair2 { Pair2() throw() : a(0), b(0) {} void* a; void* b; };

class SpellItem;
class BGSAttackData : public NiRefObject
{
public:
    BGSAttackData() throw();
    virtual ~BGSAttackData() throw() {}
    BSFixedString member;
    float Data_fDamageMult;
    float Data_fAttackChance;
    SpellItem* p20;
    void* p28;
    float Data_fStrikeAngle;
    uint32_t i34;
    BGSKeyword* p38;
    void* p40;
    float Data_fActionPointsMult;
    Pair2 tail;
};

BGSAttackData::BGSAttackData() throw()
    : Data_fDamageMult(1.0f), Data_fAttackChance(1.0f), p20(0), p28(0), Data_fStrikeAngle(fCombatHitConeAngle_uValue_str), i34(0), p38(0), p40(0), Data_fActionPointsMult(1.0f), tail()
{
}
}   // namespace ns_BGSAttackData_ctor

// @f4 0x1406a3ab0  shared/ai/BGSAttackData.cpp:66
namespace ns_BGSAttackData_Copy {

void BSFixedString_operator_assign(FixedString* destination, const FixedString* source);

class BGSEquipSlot;
struct BGSAttackData
{
    const void* dispatch;
    uint64_t recordHeader;
    FixedString name;
    uint8_t properties[0x38];
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;

    void BGSAttackData_Copy(const BGSAttackData& source);
};

void BGSAttackData::BGSAttackData_Copy(const BGSAttackData& apCopy)
{
    BSFixedString_operator_assign(&name, &apCopy.name);
    memcpy_s(properties, sizeof(properties), apCopy.properties, sizeof(apCopy.properties));
    pWeaponEquipSlot = apCopy.pWeaponEquipSlot;
    pRequiredEquipSlot = apCopy.pRequiredEquipSlot;
}
}   // namespace ns_BGSAttackData_Copy

// @f4 0x1406a3b10  shared/ai/BGSAttackData.cpp:90
namespace ns_BGSAttackData_Compare {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

int memcmp_2(const void* first, const void* second, uint64_t count);



class BGSAttackData
{
public:
    bool BGSAttackData_Compare(BGSAttackData* apCompare);

    uint8_t unknown000[0x10];
    BSFixedString Event;
    AttackData Data;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

bool BGSAttackData::BGSAttackData_Compare(BGSAttackData* apCompare)
{
    bool result = false;
    if (*(uint64_t*)&Event != *(uint64_t*)&apCompare->Event)
        result = true;
    else if (memcmp_2(&Data, &apCompare->Data, 0x38) != 0)
        result = true;
    else if (pWeaponEquipSlot != apCompare->pWeaponEquipSlot)
        result = true;
    else if (pRequiredEquipSlot != apCompare->pRequiredEquipSlot)
        result = true;
    return result;
}
}   // namespace ns_BGSAttackData_Compare

// @f4 0x1406a3b90  shared/ai/BGSAttackData.cpp:116
namespace ns_BGSAttackData_GetAttackClipData_char {
class AnimationClipDataSingleton;
namespace BSSubBehaviorUtils { bool CreateID(char const *, SubgraphIdentifier &); }
bool BGSAttackData_GetAttackClipData_char(const char* a1,uint8_t *a2,float *a3,uint8_t *a4, uint8_t *a5);
class AnimationClipDataSingleton {
public:
    class AnimationClipData;
    class AnimationClipData {
    public:
        bool GetEventTime(BSFixedString const &, float &) const;
    };
public:
    bool GetClipInformation(SubgraphIdentifier const &, BSFixedString const &, AnimationClipDataSingleton::AnimationClipData &) const;
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern uint8_t FixedStrings_strHitFrame;
uint8_t SubgraphIdentifier_ctor_BSSubGraphDataTypes(uint8_t *);

uint64_t BSTInterpolatorData_NiPoint3_GetZeroItem(uint8_t *);

bool BGSAttackData_GetAttackClipData_char(const char* apProjectName,uint8_t *arClipName,float *arfHitFrameTime,uint8_t *arHitFrameTranslation, uint8_t *arClipTranslation)
{
    bool v1;
    uint32_t *v2;
    float fhitFrameEventTime [2];
    uint8_t identifier[8];
    struct { int64_t f0; uint8_t *f1; } clipData;

    clipData.f0 = 0;
    clipData.f1 = (uint8_t *)0x0;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(identifier);
    v1 = BSSubBehaviorUtils::CreateID((char const *)(apProjectName), *(SubgraphIdentifier *)(identifier));
    if ((v1) && (v1 = ((AnimationClipDataSingleton *)(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton))->GetClipInformation(*(SubgraphIdentifier const *)(identifier), *(BSFixedString const *)(arClipName), *(AnimationClipDataSingleton::AnimationClipData *)((uint8_t *)&clipData.f0)), v1)) {
        fhitFrameEventTime[0] = 0.0f;
        v1 = ((AnimationClipDataSingleton::AnimationClipData *)((uint8_t *)&clipData.f0))->GetEventTime(*(BSFixedString const *)((uint8_t *)&FixedStrings_strHitFrame), *(float *)(fhitFrameEventTime));
        if (v1) {
            *arfHitFrameTime = (fhitFrameEventTime[0] - *(float *)(clipData.f0 + 0xc)) / *(float *)(clipData.f0 + 8);
            if (*(uint32_t *)(clipData.f1 + 0x10) > (uint32_t)(((uint8_t)~(uint8_t)clipData.f1[8] & 1))) {
                v2 = (uint32_t *)((*(uint64_t *)(clipData.f1 + 8) & 0xfffffffffffffffe) + (uint64_t)(*(uint32_t *)(clipData.f1 + 0x10) - 1) * 0xc);
            }
            else {
                v2 = (uint32_t *)BSTInterpolatorData_NiPoint3_GetZeroItem(clipData.f1 + 8);
            }
            *(uint32_t *)arClipTranslation = *v2;
            *(uint32_t *)(arClipTranslation + 4) = v2[1];
            *(uint32_t *)(arClipTranslation + 8) = v2[2];
            ((BoundAnimationData *)(clipData.f1))->GetTranslationAtTime(fhitFrameEventTime[0], *(NiPoint3 *)(arHitFrameTranslation));
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSAttackData_GetAttackClipData_char

// @f4 0x1406a3cd0  shared/ai/BGSAttackData.cpp:150
namespace ns_BGSAttackData_GetAttackClipData_InteractionUtils {
template <class T>
class BSTInterpolatorData {
public:
    const T& BSTInterpolatorData_NiPoint3_GetZeroItem() const;

    bool IsCompact() const { return (*&uiData & 1) != 0; }
    const T* GetData() const { return reinterpret_cast<const T*>(uiData & ~static_cast<uint64_t>(1)); }
    const T& GetLastValue() const
    {
        if (uiCount > static_cast<uint32_t>(!IsCompact()))
            return GetData()[uiCount - 1];
        return BSTInterpolatorData_NiPoint3_GetZeroItem();
    }

    uint64_t uiData;
    uint32_t uiCount;
};

class BoundAnimationData {
public:
    void GetTranslationAtTime(float afTime, NiPoint3& arTranslation) const;

    uint64_t unk00;
    BSTInterpolatorData<NiPoint3> Translations;
};

struct AnimationClipInfo {
    uint64_t unk00;
    float unk08;
    float unk0C;
    uint8_t unk10;
    bool unk11;
};

namespace AnimationClipDataSingleton {
class AnimationClipData {
public:
    bool GetEventTime(const BSFixedString& arEvent, float& arfTime) const;

    AnimationClipInfo* pInfo;
    BoundAnimationData* pBoundData;
};
}


namespace InteractionUtils {
struct InteractionCombatData {
    AnimationClipDataSingleton::AnimationClipData ClipData;
    SubgraphIdentifier Identifier;
    BSFixedString EventName;
    bool bMotionDriven;
};
}

extern BSFixedString FixedStrings_strHitFrame;

class BGSAttackData {
public:
    static bool GetAttackClipData(const InteractionUtils::InteractionCombatData& arAttackAnimation, float& arfHitFrameTime, NiPoint3& arHitFrameTranslation, NiPoint3& arClipTranslation);
};

// src: PC_PDB_2019 0x1406a3cd0
bool BGSAttackData::GetAttackClipData(const InteractionUtils::InteractionCombatData& arAttackAnimation, float& arfHitFrameTime, NiPoint3& arHitFrameTranslation, NiPoint3& arClipTranslation)
{
    float fhitFrameEventTime = 0.0f;
    bool bResult = false;
    if (arAttackAnimation.ClipData.GetEventTime(FixedStrings_strHitFrame, fhitFrameEventTime)) {
        arfHitFrameTime = (fhitFrameEventTime - arAttackAnimation.ClipData.pInfo->unk0C) / arAttackAnimation.ClipData.pInfo->unk08;
        arClipTranslation = arAttackAnimation.ClipData.pBoundData->Translations.GetLastValue();
        arAttackAnimation.ClipData.pBoundData->GetTranslationAtTime(fhitFrameEventTime, arHitFrameTranslation);
        if (arAttackAnimation.ClipData.pInfo->unk11) {
            arHitFrameTranslation.x = -arHitFrameTranslation.x;
            arClipTranslation.x = -arClipTranslation.x;
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BGSAttackData_GetAttackClipData_InteractionUtils

// @f4 0x1406a3dd0  shared/ai/BGSAttackData.cpp:177
namespace ns_BGSAttackDataMap_ctor {
extern void*         NiRefObject_vftable[]; // ??_7NiRefObject@@6B@
extern void*         BGSAttackDataMap_vftable[]; // ??_7BGSAttackDataMap@@6B@
extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject's live object count
extern uint8_t       BSTScatterTableKernel_deadbeef_BGSAttackData[];

#pragma pack(push, 4)
// The attack-data hash map (same layout as the other maps in this family).
struct Map_1406a3dd0
{
    void Init()
    {
        unk0C = 0;
        unk18 = BSTScatterTableKernel_deadbeef_BGSAttackData;
        unk14 = 0;
        unk28 = 0;
    }

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x1c
    uint32_t unk14; // 0x24
    void*    unk18; // 0x28
    uint8_t  unk20[8];
    uint64_t unk28; // 0x38
};
#pragma pack(pop)

// src: RTTI (BGSAttackDataMap : NiRefObject)
class TESRace;
struct BGSAttackDataMap
{
    BGSAttackDataMap* BGSAttackDataMap_ctor(); // constructor

    void**        vtable;   // 0x00
    volatile long refCount; // 0x08
    uint32_t      unk0C;
    Map_1406a3dd0 map;      // 0x10
    TESRace*         pDefaultDataRace;    // 0x40
};

BGSAttackDataMap* BGSAttackDataMap::BGSAttackDataMap_ctor()
{
    vtable = NiRefObject_vftable;
    refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    vtable = BGSAttackDataMap_vftable;
    map.Init();
    pDefaultDataRace = NULL;
    return this;
}
}   // namespace ns_BGSAttackDataMap_ctor

// @f4 0x1406a3e20  shared/ai/BGSAttackData.cpp:182
namespace ns_BGSAttackDataMap_dtor {
extern "C" void* BGSAttackDataMap_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" void BGSAttackDataMap_Clear(void* self);
extern "C" void BSTScatterTableBase_dtor_BGSAttackData(void* self);
extern "C" volatile long NiRefObject_ms_uiObjects;

struct BGSAttackDataMap {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void BGSAttackDataMap_dtor(BGSAttackDataMap* self)
{
    self->vtable = &BGSAttackDataMap_vftable;
    BGSAttackDataMap_Clear(self);
    BSTScatterTableBase_dtor_BGSAttackData(&self->unk18);
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BGSAttackDataMap_dtor

// @f4 0x1406a3e60  shared/ai/BGSAttackData.cpp:188
namespace ns_BGSAttackDataMap_Clear {
struct BGSAttackDataMap;
struct Object2;
struct NiRefObject;

struct BGSAttackDataMap
{
    bool pad0[0x1c];
    unsigned int AttackDataMap_uiSize;
    int AttackDataMap_uiFree;
    int AttackDataMap_uiLastFree;
    uint8_t pad28[0x10];
    void* AttackDataMap_pTable;
    void BGSAttackDataMap_Clear();
};

struct Object2
{
    uint8_t pad0[0x8];
    NiRefObject* m8;
    void* m10;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1() throw();
    unsigned int m_uiRefCount;
};

void BSTScatterTableKernel_NoOpFunctor_BGSAttackData(void*, void*);
void BSFixedString_dtor(void*);

void BGSAttackDataMap::BGSAttackDataMap_Clear()
{
    int cur2;
    Object2* __restrict cur;
    NiRefObject* __restrict value6;
    if ((&this->AttackDataMap_pTable)[0])
    {
        if (this->AttackDataMap_uiSize == 0)
        {
            goto L_73;
        }
        cur = (Object2*)this->AttackDataMap_pTable;
        cur2 = this->AttackDataMap_uiSize;
        do
        {
            --cur2;
            if (cur->m10)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSAttackData(cur, 8u + ((uint8_t*)cur));
                value6 = (&cur->m8)[0];
                cur->m10 = 0;
                if (value6)
                {
                    int count0;
                    count0 = _InterlockedDecrement((long*)&value6->m_uiRefCount);
                    if (0 == count0)
                    {
                        value6->vf1();
                    }
                }
                BSFixedString_dtor(cur);
            }
            cur = (Object2*)(((uint8_t*)cur) + 0x18);
        } while (0 != (cur2));
    }
    else
    {
        this->AttackDataMap_uiSize = 0;
    }
    L_73: ;
    this->AttackDataMap_uiFree = (&this->AttackDataMap_uiSize)[0];
    this->AttackDataMap_uiLastFree = this->AttackDataMap_uiSize;
}
}   // namespace ns_BGSAttackDataMap_Clear

// @f4 0x1406a3ef0  shared/ai/BGSAttackData.cpp:290
namespace ns_BGSAttackDataMap_Load {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (CHUNK_ID values)
enum CHUNK_ID {
    CHUNK_ATKD = 0x444b5441,
    CHUNK_ATKR = 0x524b5441,
    CHUNK_ATKS = 0x534b5441,
    CHUNK_ATKW = 0x574b5441,
};

// src: modding community
class BSFixedString {
public:
    BSFixedString* BSFixedString_ctor_char(const char* apString);              // constructor
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& arString);     // operator=
    void BSFixedString_dtor();                                            // destructor

    const char* pData;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


class TESRace;

// src: PC_PDB_2019 (layout)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (layout)
class BGSAttackData : public NiRefObject {
public:
    BGSAttackData* BGSAttackData_ctor();                                  // constructor

    BSFixedString strEventName;     // 10
    AttackData Data;                // 18
    BGSEquipSlot* pWeaponEquipSlot;     // 50
    BGSEquipSlot* pRequiredEquipSlot;   // 58
};

// src: modding community (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }

    T* m_pObject;
};

// src: PC_PDB_2019
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool TESFile_GetChunkData_uint(void* apData, uint32_t auiSize);              // GetChunkData
    bool TESFile_GetChunkData_char(char* apData);                                // GetChunkData (string)
    bool TESFile_GetChunkDataStructStream_AttackData(AttackData& arData);                          // GetChunkDataStructStream<AttackData>
};



// src: PC_PDB_2019 (BSTHashMap<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable>)
struct AttackDataTable {
    bool BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_NoOpPreviousValueFunctor(void* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                       const NiPointer<BGSAttackData>& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAt
    void BSTScatterTableBase_Rehash_BGSAttackData();                                                                                // Rehash

    static uint32_t CalcHash(const BSFixedString& arKey)
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, (uint64_t)arKey.pData, 0);
        return uiHash;
    }

    __forceinline void Insert(const BSFixedString& arKey, const NiPointer<BGSAttackData>& arValue)
    {
        const uint32_t uiHash = CalcHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_NoOpPreviousValueFunctor(pEntries, uiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSAttackData();
    }

    uint8_t pad00[0x20];
    void* pEntries;     // 20
};

extern BGSAttackData* plastAttackData;    // plastAttackData

// src: PC_PDB_2019 (layout)
class BGSAttackDataMap : public NiRefObject {
public:
    void Load(TESForm* apOwner, TESFile* apFile);

    uint8_t pad10[0x18 - 0x10];
    AttackDataTable AttackDataMap;  // 18
    TESRace* pDefaultDataRace;      // 40
};

// src: PC_PDB_2019 0x1406a3ef0
void BGSAttackDataMap::Load(TESForm* apOwner, TESFile* apFile)
{
    switch (apFile->GetTESChunk()) {
    case CHUNK_ATKD: {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSAttackData), 0, false);
        BGSAttackData* pData = pMemory ? ((BGSAttackData*)pMemory)->BGSAttackData_ctor() : 0;
        NiPointer<BGSAttackData> spattackData(pData);
        plastAttackData = pData;
        apFile->TESFile_GetChunkDataStructStream_AttackData(pData->Data);
        apFile->NextChunk();
        apFile->GetTESChunk();
        char pstring[1000];
        apFile->TESFile_GetChunkData_char(pstring);
        BSFixedString tmp;
        pData->strEventName.BSFixedString_operator_assign(*tmp.BSFixedString_ctor_char(pstring));
        tmp.BSFixedString_dtor();
        AttackDataMap.Insert(pData->strEventName, spattackData);
        if (_InterlockedDecrement(&pData->m_uiRefCount) == 0)
            pData->DeleteThis();
        break;
    }
    case CHUNK_ATKW: {
        uint32_t uiweaponEquipSlot = 0;
        apFile->TESFile_GetChunkData_uint(&uiweaponEquipSlot, sizeof(uiweaponEquipSlot));
        if (plastAttackData)
            plastAttackData->pWeaponEquipSlot = (BGSEquipSlot*)(uintptr_t)uiweaponEquipSlot;
        break;
    }
    case CHUNK_ATKS: {
        uint32_t uirequiredEquipSlot = 0;
        apFile->TESFile_GetChunkData_uint(&uirequiredEquipSlot, sizeof(uirequiredEquipSlot));
        if (plastAttackData)
            plastAttackData->pRequiredEquipSlot = (BGSEquipSlot*)(uintptr_t)uirequiredEquipSlot;
        break;
    }
    case CHUNK_ATKR: {
        uint32_t uidefaultDataRaceID = 0;
        apFile->TESFile_GetChunkData_uint(&uidefaultDataRaceID, sizeof(uidefaultDataRaceID));
        if (apOwner && apOwner->cFormType != 0x11)
            pDefaultDataRace = (TESRace*)(uintptr_t)uidefaultDataRaceID;
        break;
    }
    }
}
}   // namespace ns_BGSAttackDataMap_Load

// @f4 0x1406a4a30  shared/ai/BGSAttackData.cpp:205
namespace ns_BGSAttackDataMap_FindAttackData {
extern "C" void BSCRC32_GenerateCRC_uint64(void* out, void* data, uint32_t seed);
extern "C" void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData(void* self, void* a, uint32_t hash, void* b, void* c);


extern "C" void BGSAttackDataMap_FindAttackData(BGSAttackDataMap* self, void** arEvent, void* arspAttackData)
{
    uint32_t hash;
    void* p = reinterpret_cast<uint8_t*>(self) + 0x18;
    BSCRC32_GenerateCRC_uint64(&hash, *arEvent, 0);
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData(p, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x20), hash, arEvent, arspAttackData);
}
}   // namespace ns_BGSAttackDataMap_FindAttackData

// @f4 0x1406a4bf0  shared/ai/BGSAttackData.cpp:251
namespace ns_BGSAttackDataMap_CheckAttackEvent {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* s1, const char* s2, size_t n);

extern "C" int BGSAttackDataMap_CheckAttackEvent(const char* apEvent)
{
    if (_strnicmp(apEvent, "melee", 5) == 0) {
        return BGSAttackDataMap::ATTACK;
    }
    return _strnicmp(apEvent, "syncAttack", 10) == 0 ? 5 : 0;
}
}   // namespace ns_BGSAttackDataMap_CheckAttackEvent

// @f4 0x1406a4c60  shared/ai/BGSAttackData.cpp:520
// src: Fallout 4 engine helper that classifies an animation-event name by prefix.
bool BGSAttackDataUtils_IsCombatEvent(const char* name)
{
    int result;
    if (!_strnicmp(name, "melee", 5))
        result = 1;
    else if (!_strnicmp(name, "syncAttack", 10))
        result = 5;
    else
        result = 0;
    return result != 0;
}

// @f4 0x1406a4d10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAttackData_lambda_64ac9ec6_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAttackData_lambda_64ac9ec6_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSAttackData_lambda_64ac9ec6_operator_call

// @f4 0x1406a4d90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAttackData_lambda_4a1b6a17_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAttackData_lambda_4a1b6a17_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSAttackData_lambda_4a1b6a17_operator_call

// @f4 0x1406a4e10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAttackData_lambda_a5ef8a5d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAttackData_lambda_a5ef8a5d_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSAttackData_lambda_a5ef8a5d_operator_call

// @f4 0x1406a4ea0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAttackData_lambda_c9ef81e3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAttackData_lambda_c9ef81e3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAttackData_lambda_c9ef81e3_operator_call

// @f4 0x1406a4ec0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSAttackData_lambda_c9ef81e3_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1406a4ef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAttackData_lambda_884d6b3a_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSAttackData_lambda_884d6b3a_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSAttackData_lambda_884d6b3a_operator_call

// @f4 0x1406a4f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAttackData_lambda_884d6b3a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAttackData_lambda_884d6b3a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAttackData_lambda_884d6b3a_helper_func_cdecl

// @f4 0x1406a4fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAttackData_lambda_4b7d1679_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSAttackData_lambda_4b7d1679_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSAttackData_lambda_4b7d1679_operator_call

// @f4 0x1406a5010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAttackData_lambda_4b7d1679_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAttackData_lambda_4b7d1679_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAttackData_lambda_4b7d1679_helper_func_cdecl

// @f4 0x1406a5110  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a5e123ce {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_631a9d5b_lambda_3f56885d(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a5e123ce(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_631a9d5b_lambda_3f56885d(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a5e123ce

// @f4 0x1406a5190  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_631a9d5b_lambda_3f56885d {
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
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_631a9d5b_lambda_3f56885d(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_631a9d5b_lambda_3f56885d(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_631a9d5b_lambda_3f56885d

// @f4 0x1406a5260  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr
{
    NiRefObject* object;

    RefPtr& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr& out);
};

bool HashTable::Get(HashEntry* apTable, unsigned int auiHashValue, const unsigned __int64* aKey, RefPtr& aValue)
{
    HashEntry* found = 0;
    if (apTable)
    {
        HashEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData

// @f4 0x1406a5300  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_AttackData {
struct SaveReadBuffer;
void BSStreamer_ScrapAllocator_Allocate(SaveReadBuffer* buffer);
void BSStreamer_ScrapAllocator_Free(SaveReadBuffer* buffer);

struct SaveReadBuffer
{
    uint8_t* data;
    uint32_t size;
    uint8_t* cursor;
    uint16_t version;

    void Allocate(uint32_t length)
    {
        size = length;
        BSStreamer_ScrapAllocator_Allocate(this);
    }
};

struct TESFile
{
    bool TESFile_GetChunkDataStructStream_AttackData(void* destination);

    uint16_t Version() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + versionOffset);
    }

    uint32_t DataSize() const
    {
        const size_t sizeOffset = 0x2b8;
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + sizeOffset);
    }
};

bool TESFile_GetChunkData_uint(TESFile* record, uint8_t* data, uint32_t size);
void AttackData_LoadFrom(void* destination, SaveReadBuffer* buffer);

bool TESFile::TESFile_GetChunkDataStructStream_AttackData(void* aStruct)
{
    SaveReadBuffer buffer;
    buffer.Allocate(DataSize());
    buffer.cursor = buffer.data;
    buffer.version = Version();
    const bool read = TESFile_GetChunkData_uint(this, buffer.data, buffer.size);
    if (read)
    {
        AttackData_LoadFrom(aStruct, &buffer);
    }
    BSStreamer_ScrapAllocator_Free(&buffer);
    return read;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_AttackData

// @f4 0x1406a5390  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSEquipSlot {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSEquipSlot_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

bool TESForm_InitItemTT_BGSEquipSlot(uint64_t apData, uint64_t auiID, uint64_t apOwner)
{
    bool result;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(apData);
    *reinterpret_cast<uint32_t*>(auiID) = value101;
    if (!(value101 == 0)) {
        if (!(apOwner == 0)) {
            const uint64_t callResult351 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(auiID) | 0xffffffffu));
            TESForm_AddCompileIndex(auiID, callResult351);
            const uint32_t value511 = *reinterpret_cast<const uint32_t*>(auiID);
            const uint64_t callResult531 = TESForm_GetFormByNumericID(value511);
            const uint64_t callResult851 = RTDynamicCast(callResult531, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSEquipSlot_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(apData) = callResult851;
            result = callResult851 != 0;
        } else {
            result = static_cast<bool>(1);
        }
    } else {
        result = static_cast<bool>(1);
    }
    return result;
}
}   // namespace ns_TESForm_InitItemTT_BGSEquipSlot

// @f4 0x1406a54f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_NoOpPreviousValueFunctor {
struct BSFixedString;
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
};

struct BGSAttackData {
    virtual ~BGSAttackData();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    BGSAttackData* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        BGSAttackData* old = ptr;
        BGSAttackData* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    __forceinline NiPtr(const NiPtr& other) : ptr(other.ptr) {
        BGSAttackData* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BGSAttackData(ScatterEntry* dst, ScatterEntry* next, const BSFixedString* key, const NiPtr* value);

struct ScatterEntry {
    BSFixedString key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const BSFixedString& newKey, const NiPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSAttackData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x1406a54f0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSAttackData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSAttackData(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BGSAttackData(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_NoOpPreviousValueFunctor

// @f4 0x1406a56a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_BGSAttackData(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSAttackData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableKernel

// @f4 0x1406a57d0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSAttackData {
extern "C" void BSFixedString_ctor_2(void* self);

struct Cls {
    void* unk00;
    void* unk08;
};


extern "C" Cls* BSTScatterTableDefaultKVStorage_ctor_BGSAttackData(Cls* self, void* aKey, RefCounted** aValue)
{
    BSFixedString_ctor_2(self);
    RefCounted* p = *aValue;
    self->unk08 = p;
    p = *aValue;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->unk08 = p;
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSAttackData

// @f4 0x1406a5810  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BGSAttackData {
// A pooled, case-insensitive game string.  src: modding community
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

struct Entry {
    uint64_t unk00;
    volatile long refCount;
};

struct SharedPtr {
    SharedPtr(const SharedPtr& other) : object(other.object) {
        Entry* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }

    Entry* object;
};

struct NamedLink {
    NamedLink(void* newOwner, const BSFixedString& newName, const SharedPtr& newTarget)
        : name(newName), target(newTarget), owner(newOwner) {}

    BSFixedString name;
    SharedPtr target;
    void* owner;
};

// Makes a link.
NamedLink BSTScatterTableEntry_ctor_BGSAttackData(void* apNext, const BSFixedString& aKey, const SharedPtr& aValue) {
    return NamedLink(apNext, aKey, aValue);
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSAttackData

// @f4 0x1406a59c0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSAttackData {
extern "C" long _InterlockedDecrement(long* value);

struct BSFixedString
{
    ~BSFixedString();
};

struct BGSAttackData
{
    virtual void unknown000();
    virtual void unknown008();
    long m_uiRefCount;
};

struct Object
{
    BSFixedString text;
    BGSAttackData* refCounted;
};

void BSTScatterTableDefaultKVStorage_dtor_BGSAttackData(Object* object)
{
    BGSAttackData* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->m_uiRefCount) == 0)
        refCounted->unknown008();
    object->text.~BSFixedString();
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSAttackData

// @f4 0x1406a59f0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BGSAttackData {
extern "C" void BSFixedString_dtor(void* self);

struct BSTScatterTableEntry_dtor_BSFaceGenModelMap_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_BGSAttackData(BSTScatterTableEntry_dtor_BSFaceGenModelMap_Struct* self)
{
    self->unk10 = 0;
    void* p = self->unk08;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BGSAttackData

// @f4 0x1406a5a50
namespace ns_BGSAttackData_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;

extern "C" void BGSAttackData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x10);
    *reinterpret_cast<void**>(p) = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BGSAttackData_dtor

// @f4 0x1406a5aa0  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_BGSAttackData {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_operator_assign copies it from another.
struct CopiedBasea5aa0
{
	void* unk00;  // 00

	void BSFixedString_operator_assign(const CopiedBasea5aa0& a_source);
};

// A record over that base: a reference-counted pointer at +8 and a pointer-sized value at +0x10. BSTScatterTableEntry_operator_assign_BGSAttackData is its
// copy assignment: the base part, the pointer as a counted assignment written out, then the value; returns *this.
struct PointerRecorda5aa0 : CopiedBasea5aa0
{
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_value;   // 10

	PointerRecorda5aa0& BSTScatterTableEntry_operator_assign_BGSAttackData(const PointerRecorda5aa0& a_source);
};

PointerRecorda5aa0& PointerRecorda5aa0::BSTScatterTableEntry_operator_assign_BGSAttackData(const PointerRecorda5aa0& aRhs)
{
	CopiedBasea5aa0::BSFixedString_operator_assign(aRhs);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = aRhs.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = aRhs.m_value;
	return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BGSAttackData

// @f4 0x1406a5b00  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BGSAttackData_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1406a5b40  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BGSAttackData_operator_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x1406a5c10  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSEquipSlot_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSEquipSlot.
BGSEquipSlot* TESForm_DefaultFormIDResolver_BGSEquipSlot_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSEquipSlot_operator_call

// @f4 0x1406a5c40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAttackData {
struct Object;
struct BGSAttackData;

struct Object
{
    uint8_t pad0[0x8];
    BGSAttackData* m8; // +0x8
    void* m10; // +0x10
};

struct BGSAttackData
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSAttackData(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        BGSAttackData* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAttackData

// @f4 0x1406a5cc0
namespace ns_BGSAttackData_scalar_deleting_dtor {
struct BGSAttackData;

struct BGSAttackData
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* BGSAttackData_scalar_deleting_dtor(BGSAttackData* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSAttackData_scalar_deleting_dtor

// @f4 0x1406a5d30
namespace ns_BGSAttackDataMap_scalar_deleting_dtor {
struct BGSAttackDataMap;

struct BGSAttackDataMap
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BGSAttackDataMap_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSAttackDataMap_Clear(BGSAttackDataMap*, int);
void* BSTScatterTableBase_dtor_BGSAttackData(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSAttackDataMap_scalar_deleting_dtor(BGSAttackDataMap* apArg1, int apArg2)
{
    apArg1->m0 = BGSAttackDataMap_vftable;
    BGSAttackDataMap_Clear(apArg1, apArg2);
    BSTScatterTableBase_dtor_BGSAttackData(&apArg1->m18);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSAttackDataMap_scalar_deleting_dtor

// @f4 0x1406a5db0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSAttackData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSAttackData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSAttackData

// @f4 0x1406a5f70  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSAttackData {
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Ref {
    uint64_t unk00;
    volatile long refcount;
};

struct Obj {
    uint64_t unk00;
    Ref* ref;
    void* unk10;
};

static __forceinline void SetRef(Ref** dst, Ref** src) {
    Ref* r = *src;
    *dst = r;
    r = *src;
    if (r) {
        _InterlockedIncrement(&r->refcount);
    }
    *dst = r;
}

void target(Obj* apEntry, void* apNext, void* aKey, Ref** aValue) {
    if (!apEntry) {
        return;
    }
    BSFixedString_ctor_2(apEntry, aKey);
    SetRef(&apEntry->ref, aValue);
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSAttackData

// @f4 0x1406a5fd0  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSAttackData(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1406a6010  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BGSAttackData {
extern "C" void BSFixedString_dtor(void* self);

struct BSTScatterTableEntry_dtor_BSFaceGenModelMap_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_DestructEntry_BGSAttackData(BSTScatterTableEntry_dtor_BSFaceGenModelMap_Struct* apEntry)
{
    apEntry->unk10 = 0;
    void* p = apEntry->unk08;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BGSAttackData

// @f4 0x1406a6140  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSAttackData {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BGSAttackData(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSAttackData

// @f4 0x1406a61a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData_2

// @f4 0x1406a6200  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSAttackData {
// BSTScatterTableBase_GetAtImpl_BGSAttackData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BGSAttackData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BGSAttackData(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BGSAttackData(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSAttackData

// @f4 0x1406a62b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAttackData {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSAttackData(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSAttackData

// @f4 0x1406a6310  shared/ai/BGSAttackData.h:163
namespace ns_BGSAttackDataMap_GetNextAttackData {
class BGSAttackDataMap;
struct BGSAttackData
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    long m_uiRefCount;
};

struct RefSlot
{
    BGSAttackData* value;
};

struct Entry
{
    uint8_t unknown000[8];
    BGSAttackData* value;
    uint64_t unknown010;
};

struct Iterator
{
    Entry* current;
    Entry* end;
};

void BGSAttackDataMap_GetNextAttackData(const BGSAttackDataMap* object, Iterator* arIterator, RefSlot* arspAttackData)
{
    Entry* entry = arIterator->current;
    if (entry != NULL)
    {
        BGSAttackData* oldValue = arspAttackData->value;
        BGSAttackData* newValue = entry->value;
        if (oldValue != newValue)
        {
            if (newValue != NULL)
                _InterlockedIncrement(&newValue->m_uiRefCount);
            arspAttackData->value = newValue;
            if (oldValue != NULL && _InterlockedDecrement(&oldValue->m_uiRefCount) == 0)
                oldValue->unknown008();
        }
    }
    Entry* end = arIterator->end;
    do
    {
        ++arIterator->current;
    } while (arIterator->current < end && arIterator->current->unknown010 == 0);
}
}   // namespace ns_BGSAttackDataMap_GetNextAttackData

// @f4 0x1406a64a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAttackData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSAttackData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSAttackData

// @f4 0x1406a64b0  shared/ai/BGSAttackData.h:155
namespace ns_BGSAttackDataMap_QAttackDataCount {
struct BGSAttackDataMap {
    char m_pad_0x0[0x1c];
    int AttackDataMap_uiSize;
    int AttackDataMap_uiFree;
    int QAttackDataCount();
};
int BGSAttackDataMap::QAttackDataCount() { return AttackDataMap_uiSize - AttackDataMap_uiFree; }
}   // namespace ns_BGSAttackDataMap_QAttackDataCount

// @f4 0x1406a64c0  shared/ai/BGSAttackData.h:67
namespace ns_BGSAttackData_QAttackSpell {
class SpellItem;
struct BGSAttackData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Event;
    uint64_t unk18;
    SpellItem* Data_pAttackSpell;
    SpellItem* QAttackSpell();
};

SpellItem* BGSAttackData::QAttackSpell() {
    return Data_pAttackSpell;
}
}   // namespace ns_BGSAttackData_QAttackSpell

// @f4 0x1406a64d0  bsanimation/AnimationClipDataSingleton.h:87
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t AnimationClipDataSingleton_AnimationClipData_QClipData(Owner* p) { return p->value; }

// @f4 0x1406a64e0  bsanimation/AnimationClipDataSingleton.h:296
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource
{
    void* vtable;      // 00
    uint32_t unk08;    // 08
    float unk0C;       // 0C
};

float ClipGeneratorData_QCropStartTime(UnkFloatSource* self)
{
    return self->unk0C;
}

// @f4 0x1406a64f0  shared/ai/BGSAttackData.h:65
// Object whose float payload sits at offset 0x18.
struct FloatSource
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    float unk18;
};

// Returns the float stored at offset 0x18 of the object.
float BGSAttackData_QDamageMult(FloatSource* self)
{
    return self->unk18;
}

// @f4 0x1406a6500  shared/ai/BGSAttackData.h:64
namespace ns_BGSAttackData_QEvent {
struct BGSAttackData {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* QEvent();
};

void* BGSAttackData::QEvent() {
    return &unk10;
}
}   // namespace ns_BGSAttackData_QEvent

// @f4 0x1406a6510  shared/misc/GlobalFunc.h:601
namespace ns_FixedStrings_QHitFrame {
extern void* FixedStrings_strHitFrame;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458d50a8.
void* FixedStrings_QHitFrame()
{
    return &FixedStrings_strHitFrame;
}
}   // namespace ns_FixedStrings_QHitFrame

// @f4 0x1406a6520  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BGSAttackData(void* self) { return self; }

// @f4 0x1406a6530  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSAttackData(void* self) { return self; }

// @f4 0x1406a6540  bsanimation/AnimationClipDataSingleton.h:298
struct ClipGeneratorData {
    uint64_t BoundAnimationName;
    uint64_t unk08;
    uint8_t EventCount;
    uint8_t Mirrored;
    unsigned int QMirrored();
};

unsigned int ClipGeneratorData::QMirrored() {
    return Mirrored;
}

// @f4 0x1406a6550  bsanimation/bslinearinterpolator.h:115
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt0ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) & 0xfffffffffffffffe;
}

// @f4 0x1406a6560  shared/ai/BGSAttackData.h:76
namespace ns_BGSAttackData_QRequiredEquipSlot {
class BGSEquipSlot;
struct BGSAttackData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Event;
    uint64_t unk18;
    uint64_t Data_pAttackSpell;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t Data_pAttackType;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
    BGSEquipSlot* QRequiredEquipSlot();
};

BGSEquipSlot* BGSAttackData::QRequiredEquipSlot() {
    return pRequiredEquipSlot;
}
}   // namespace ns_BGSAttackData_QRequiredEquipSlot

// @f4 0x1406a6570  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BGSAttackData(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1406a6580  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BGSAttackData {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSAttackData(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSAttackData

// @f4 0x1406a6590  bsanimation/AnimationClipDataSingleton.h:295
struct Self {
    void* f000;
    float value;
};

// src: reasoned - field accessor at offset 0x8
float ClipGeneratorData_QSpeed(Self* self)
{
    return self->value;
}

// @f4 0x1406a65a0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSAttackData {
extern void* BSTScatterTableKernel_deadbeef_BGSAttackData;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143734dc4.
void* BSTScatterTableKernel_QTerminatorAddr_BGSAttackData()
{
    return &BSTScatterTableKernel_deadbeef_BGSAttackData;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSAttackData

// @f4 0x1406a65b0  bsanimation/AnimationClipDataSingleton.h:351
namespace ns_BoundAnimationData_QTranslation {
struct BoundAnimationData {
    uint64_t unk00;
    uint8_t unk08;
    void* QTranslation();
};

void* BoundAnimationData::QTranslation() {
    return &unk08;
}
}   // namespace ns_BoundAnimationData_QTranslation

// @f4 0x1406a65c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSAttackData {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSAttackData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSAttackData

// @f4 0x1406a65d0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSAttackData {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSAttackData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSAttackData

// @f4 0x1406a65e0  shared/ai/BGSAttackData.h:75
namespace ns_BGSAttackData_QWeaponEquipSlot {
class BGSEquipSlot;
struct BGSAttackData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Event;
    uint64_t unk18;
    uint64_t Data_pAttackSpell;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t Data_pAttackType;
    uint64_t unk40;
    uint64_t unk48;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* QWeaponEquipSlot();
};

BGSEquipSlot* BGSAttackData::QWeaponEquipSlot() {
    return pWeaponEquipSlot;
}
}   // namespace ns_BGSAttackData_QWeaponEquipSlot

// @f4 0x1406a65f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSAttackData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSAttackData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSAttackData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSAttackData

// @f4 0x1406a6700  bscore/bsthashmap.h:410
void BSTScatterTableBase_RemoveAtImpl_BGSAttackData(void*, void*);

void* BSTHashMapBase_RemoveAt_BGSAttackData(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_BGSAttackData(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}

// @f4 0x1406a6720  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSAttackData {
// Reference-counted object: vtable, then the count; slot 1 deletes it.
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct StringKey {
    const char* data;
};

// One slot of the scatter table: key, value, chain link (null = slot free).
struct ScatterEntry {
    StringKey key;
    NiRefObject* value;
    ScatterEntry* next;
};

struct ScatterTable {
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;
};

struct ScatterIterator {
    ScatterEntry* current;
    ScatterEntry* end;
};

void BSCRC32_GenerateCRC_uint64(unsigned int* hash, const char* data, unsigned int seed);
void BSTScatterTableEntry_operator_assign_BGSAttackData(ScatterEntry* dest, ScatterEntry* source);
void BSFixedString_dtor(StringKey* key);

// Removes the entry an iterator points at and returns an iterator to the next used slot.
// src: PC_PDB_2019 0x1406a6720
// src: reasoned name (scatter-table erase by iterator: unlinks the entry, releases its value and key)
ScatterIterator* BSTScatterTableBase_RemoveAtImpl_BGSAttackData(ScatterTable* table, ScatterIterator* result, ScatterIterator* aWhere)
{
    ScatterEntry* entry = aWhere->current;
    if (entry) {
        ScatterEntry* next = entry->next;
        if (next) {
            if (next == table->sentinel) {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key.data, 0);
                ScatterEntry* bucket = &table->entries[hash & (table->capacity - 1)];
                if (bucket != entry) {
                    while (bucket->next != entry) {
                        bucket = bucket->next;
                    }
                    bucket->next = table->sentinel;
                }
                next = entry;
                ++entry;
            } else {
                BSTScatterTableEntry_operator_assign_BGSAttackData(entry, next);
                if (next < entry) {
                    ++entry;
                }
            }
            NiRefObject* value = next->value;
            next->next = 0;
            if (value && _InterlockedDecrement(&value->m_uiRefCount) == 0) {
                value->DeleteThis();
            }
            BSFixedString_dtor(&next->key);
            ++table->freeCount;
        }
        // Skip over the slots released by the erase above, stopping at the first
        // slot still in use (or at the end of the table).
        bool scanning = true;
        while (scanning) {
            if (entry < aWhere->end && !entry->next) {
                ++entry;
            } else {
                scanning = false;
            }
        }
    }
    result->end = aWhere->end;
    result->current = entry;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSAttackData

// @f4 0x1406a6820  bscore/BSTScatterTable.h:1621
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_operator_assign copies it from another.
struct CopiedBasea6820
{
	void* unk00;  // 00

	void BSFixedString_operator_assign(const CopiedBasea6820& a_source);
};

// A record over that base with a reference-counted pointer at +8. BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData copies the base part, then the pointer
// as a counted assignment written out.
struct PointerRecorda6820 : CopiedBasea6820
{
	NiPointer<NiRefObject> m_object;  // 08

	void BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData(const PointerRecorda6820& a_source);
};

void PointerRecorda6820::BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData(const PointerRecorda6820& aRhs)
{
	CopiedBasea6820::BSFixedString_operator_assign(aRhs);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = aRhs.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData

// @f4 0x1406a6870  bscore/BSTScatterTable.h:1619
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData_2 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_operator_assign copies it from another.
struct BSFixedString
{
	void* pData;  // 00

	void BSFixedString_operator_assign(const BSFixedString& a_source);
};

// A record over that base with a reference-counted pointer at +8. BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData_2 copies the base part from one source
// and takes the pointer from another (a counted assignment written out).
struct PointerRecorda6870 : BSFixedString
{
	NiPointer<NiRefObject> m_object;  // 08

	void BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData_2(const BSFixedString& a_base, const NiPointer<NiRefObject>& a_object);
};

void PointerRecorda6870::BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData_2(const BSFixedString& aKey, const NiPointer<NiRefObject>& aValue)
{
	BSFixedString::BSFixedString_operator_assign(aKey);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = aValue.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BGSAttackData_BGSAttackData_2

// @f4 0x1406a68d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSAttackData(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSAttackData(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableHeapAllocator

// @f4 0x1406a6a20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSAttackData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_NiPointer_BGSAttackData_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSAttackData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_NiPointer_BGSAttackData_BSTScatterTableHeapAllocator

// @f4 0x142a55fb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackData

// @f4 0x142a55fc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackData

// @f4 0x142a55fd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackData

// @f4 0x142a55fe0  shared/ai/BGSAttackData.cpp:27
namespace ns_init_BGSAttackData_spNull {
extern uint8_t atexit_BGSAttackData_spNull;
void* atexit_atonexit(void*);

void* init_BGSAttackData_spNull(void) {
    return atexit_atonexit(&atexit_BGSAttackData_spNull);
}
}   // namespace ns_init_BGSAttackData_spNull

// @f4 0x142a55ff0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSAttackData {
extern float DEG_1_BGSAttackData;
extern float real_41700000;
extern float DEG_15_BGSAttackData;

void init_DEG_15_BGSAttackData()
{
	DEG_15_BGSAttackData = real_41700000 * DEG_1_BGSAttackData;
}
}   // namespace ns_init_DEG_15_BGSAttackData

// @f4 0x142a56010  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSAttackData {
extern float DEG_TO_RAD_BGSAttackData;
extern float DEG_1_BGSAttackData;

void init_DEG_1_BGSAttackData()
{
    DEG_1_BGSAttackData = DEG_TO_RAD_BGSAttackData;
}
}   // namespace ns_init_DEG_1_BGSAttackData

// @f4 0x142a56030  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAttackData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAttackData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAttackData, 0);
}

// @f4 0x142a56040  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAttackData {
extern float DEG_15_BGSAttackData;
extern float fMaxAngleToConsiderForwardC_BGSAttackData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAttackData()
{
    fMaxAngleToConsiderForwardC_BGSAttackData = DEG_15_BGSAttackData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAttackData

// @f4 0x142a56060  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSAttackData {
extern float DEG_1_BGSAttackData;
extern float fSmallAngleS_BGSAttackData;

void init_Movement_Constants_fSmallAngleS_BGSAttackData()
{
    fSmallAngleS_BGSAttackData = DEG_1_BGSAttackData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSAttackData

// @f4 0x142a56080  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAttackData {
extern float DEG_1_BGSAttackData;
extern float fSmallAngleSpeedS_BGSAttackData;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAttackData()
{
    fSmallAngleSpeedS_BGSAttackData = DEG_1_BGSAttackData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAttackData

// @f4 0x142bb83d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackData

// @f4 0x142bb83e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackData

// @f4 0x142bb83f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackData

// @f4 0x142bb8400
namespace ns_atexit_BGSAttackData_spNull {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BGSAttackData_spNull;

void atexit_BGSAttackData_spNull()
{
    NiRefObject* object = BGSAttackData_spNull;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSAttackData_spNull
