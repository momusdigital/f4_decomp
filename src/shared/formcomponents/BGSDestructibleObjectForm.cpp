// Functions of shared/formcomponents/BGSDestructibleObjectForm in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <new>
#include <windows.h>
#include <string.h>
#include <cstring>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include <DirectXMath.h>
#include <stddef.h>
#include "shared/BucketNode.h"
#include "shared/HashMapCtl.h"
#include "shared/ManagedObject.h"
#include "shared/TableEntry.h"
#include "NiPoint4.h"
#include "shared/Form.h"
#include "TESObjectREFR.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Point3.h"
#include "fields/TESObjectREFR.h"
#include "types/BGSDebris.h"
#include "types/DestructibleObjectStage.h"
#include "types/BGSModelMaterialSwap.h"
#include "shared/QueuedFile.h"
#include "types/BGSDestructibleObjectForm.h"
#include "enums/BSVisit.h"
#include "shared/IOTask.h"

// @f4 0x140139240  shared/formcomponents/BGSDestructibleObjectForm.cpp:161
namespace ns_DestructibleObjectStage_dtor {
uint64_t BSFixedString_dtor(uint64_t);
class BGSModelMaterialSwap {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t DestructibleObjectStage_dtor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (value1 == 0) {
        return BSFixedString_dtor(self + 0x28);
    }
    reinterpret_cast<BGSModelMaterialSwap*>(value1)->Invoke(1);
    return BSFixedString_dtor(self + 0x28);
}
}   // namespace ns_DestructibleObjectStage_dtor

// @f4 0x1401392e0  shared/formcomponents/BGSDestructibleObjectForm.cpp:2440
namespace ns_DestructibleObjectStage_Copy {
// Copy-assignment of a polymorphic record with a smart pointer and an owned array.
// src: reasoned name

extern "C" {
    void MemoryManager_UpdateInitState(void* manager, void* state);
    void* MemoryManager_Allocate(void* manager, uint32_t size, uint32_t count, uint32_t flags);
    void* BGSModelMaterialSwap_ctor(void* block);
    void BSFixedString_operator_assign(void* dst, void* src);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

struct BGSModelMaterialSwap {
    virtual void Release(uint32_t amount) = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void vf06() = 0;
    virtual void CopyFrom(void* other) = 0;
};


struct DestructibleObjectStage {
    uint8_t cModelDamageStage;
    uint8_t cHealthPercentage;
    uint8_t cFlags;
    uint8_t pad03;
    uint32_t iSelfDamagePerSecond;
    uint64_t pExplosion;
    uint64_t pDebris;
    uint32_t iDebrisCount;
    uint32_t pad1c;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequenceName;
    void Copy(DestructibleObjectStage* src);
};

void DestructibleObjectStage::Copy(DestructibleObjectStage* apCopy)
{
    if (!apCopy) return;

    cHealthPercentage = apCopy->cHealthPercentage;
    iSelfDamagePerSecond = apCopy->iSelfDamagePerSecond;
    cModelDamageStage = apCopy->cModelDamageStage;
    cFlags = apCopy->cFlags;
    pExplosion = apCopy->pExplosion;
    pDebris = apCopy->pDebris;
    iDebrisCount = apCopy->iDebrisCount;

    if (pReplacementModel) {
        pReplacementModel->Release(1);
        pReplacementModel = nullptr;
    }

    if (apCopy->pReplacementModel) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, 0);
        BGSModelMaterialSwap* clone = nullptr;
        if (block)
            clone = static_cast<BGSModelMaterialSwap*>(BGSModelMaterialSwap_ctor(block));
        pReplacementModel = clone;
        BGSModelMaterialSwap*& target = pReplacementModel;
        target->CopyFrom(apCopy->pReplacementModel);
    }

    BSFixedString_operator_assign(&cSequenceName, &apCopy->cSequenceName);
}
}   // namespace ns_DestructibleObjectStage_Copy

// @f4 0x1401393d0  shared/formcomponents/BGSDestructibleObjectForm.cpp:2471
namespace ns_DestructibleObjectStage_CheckReplacementModel {
int BSFixedString_QLength(const void* holder);


class BGSModelMaterialSwap
{
public:
    virtual void Release(int mode);
    BSFixedString cModel;
};

// Stand-in layout: only the target pointer at 0x20 is used by this function.
class BGSExplosion;
class DestructibleObjectStage
{
public:
    void* unk00;
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    void* unk18;
    BGSModelMaterialSwap* pReplacementModel;
public:
    void CheckReplacementModel();
};

void DestructibleObjectStage::CheckReplacementModel()
{
    if (!pReplacementModel)
        return;
    if (BSFixedString_QLength(&pReplacementModel->cModel) != 0)
        return;
    if (pReplacementModel)
        pReplacementModel->Release(1);
    pReplacementModel = 0;
}
}   // namespace ns_DestructibleObjectStage_CheckReplacementModel

// @f4 0x140139450  shared/formcomponents/BGSDestructibleObjectForm.cpp:128
namespace ns_DestructibleObjectData_dtor {
class BSFixedString {
public:
    ~BSFixedString() throw();
    void* data;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

class BGSModelMaterialSwap {
public:
    virtual void Destroy(uint32_t flags);
};

struct QueuedFile {
    virtual void Destroy(uint32_t flags);
    uint8_t unk08[0x28];
    int32_t iRefCount;
};

struct DestructibleObjectStage {
    uint8_t unk00[0x20];
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequenceName;
};

class DestructibleObjectData {
public:
    void DestructibleObjectData_dtor();
    uint8_t unk00[4];
    uint8_t cNumStages;
    uint8_t unk05[3];
    DestructibleObjectStage** pStagesArray;
    uint8_t unk10[0x10];
    QueuedFile* spPreloadedReplacementModels;
};

void DestructibleObjectData::DestructibleObjectData_dtor()
{
    for (uint32_t i = 0; i < cNumStages; ++i) {
        DestructibleObjectStage* node = pStagesArray[i];
        if (node) {
            if (node->pReplacementModel)
                node->pReplacementModel->Destroy(1);
            node->cSequenceName.~BSFixedString();
            HeapFree(node);
        }
    }
    HeapFree(pStagesArray);
    QueuedFile* old = spPreloadedReplacementModels;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->iRefCount);
        if (remaining == 0)
            old->Destroy(1);
    }
}
}   // namespace ns_DestructibleObjectData_dtor

// @f4 0x140139540  shared/formcomponents/BGSDestructibleObjectForm.cpp:152
namespace ns_DestructibleObjectMapManager_KillSDM {
class PointerMap
{
public:
	void RemoveAll();
};
PointerMap* Destructible_QDestructibleObjects();

void DestructibleObjectMapManager_KillSDM()
{
	Destructible_QDestructibleObjects()->RemoveAll();
}
}   // namespace ns_DestructibleObjectMapManager_KillSDM

// @f4 0x140139560  shared/formcomponents/BGSDestructibleObjectForm.cpp:174
namespace ns_BGSDestructibleObjectForm_ctor {
struct BGSDestructibleObjectForm
{
    virtual void unknown000();
    uint64_t pData;

    BGSDestructibleObjectForm()
    {
        pData = 0;
    }
};

BGSDestructibleObjectForm* BGSDestructibleObjectForm_ctor(BGSDestructibleObjectForm* object)
{
    object->BGSDestructibleObjectForm::BGSDestructibleObjectForm();
    return object;
}
}   // namespace ns_BGSDestructibleObjectForm_ctor

// @f4 0x140139580  shared/formcomponents/BGSDestructibleObjectForm.cpp:178
namespace ns_BGSDestructibleObjectForm_dtor {
// BGSDestructibleObjectForm destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct BGSDestructibleObjectForm;

void BGSDestructibleObjectForm_ClearDataComponent(BGSDestructibleObjectForm* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct BGSDestructibleObjectForm : BaseFormComponent
{
    ~BGSDestructibleObjectForm();
};

BGSDestructibleObjectForm::~BGSDestructibleObjectForm()
{
    BGSDestructibleObjectForm_ClearDataComponent(this);
}
}   // namespace ns_BGSDestructibleObjectForm_dtor

// @f4 0x1401395b0  shared/formcomponents/BGSDestructibleObjectForm.cpp:184
namespace ns_BGSDestructibleObjectForm_KillSDM {
// Does nothing (an empty override or callback).
void BGSDestructibleObjectForm_KillSDM()
{
}
}   // namespace ns_BGSDestructibleObjectForm_KillSDM

// @f4 0x1401395c0  shared/formcomponents/BGSDestructibleObjectForm.cpp:192
namespace ns_BGSDestructibleObjectForm_InitializeDataComponent {
struct BGSDestructibleObjectForm {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void BGSDestructibleObjectForm_InitializeDataComponent(BGSDestructibleObjectForm* self)
{
    self->field08 = 0;
}
}   // namespace ns_BGSDestructibleObjectForm_InitializeDataComponent

// @f4 0x1401395d0  shared/formcomponents/BGSDestructibleObjectForm.cpp:198
namespace ns_BGSDestructibleObjectForm_ClearDataComponent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void DestructibleObjectData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BGSDestructibleObjectForm_ClearDataComponent(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[1]);
    if (ptr != nullptr) {
        DestructibleObjectData_dtor(ptr);
        HeapFree(ptr);
        self[1] = nullptr;
        return;
    }
    self[1] = nullptr;
}
}   // namespace ns_BGSDestructibleObjectForm_ClearDataComponent

// @f4 0x140139950  shared/formcomponents/BGSDestructibleObjectForm.cpp:2083
namespace ns_BGSDestructibleObjectForm_CopyComponent {
// MemoryManager bootstrap state and the shared allocator buffer.  src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* pBuffer, unsigned int* pFence);                       // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* pBuffer, size_t uiSize, unsigned int uiAlign, bool bZeroed); // MemoryManager::Allocate
void MemoryManager_Deallocate(void* pBuffer, void* pBlock, bool bAligned);                // MemoryManager::Deallocate
void BSFixedString_dtor(void* pSelf);                                              // BSFixedString::~BSFixedString
void DestructibleObjectData_dtor(void* pSelf);                                              // DestructibleObjectData::~DestructibleObjectData
void** BGSDestructibleObjectForm_AllocateStages(void* pSelf, unsigned __int8 ucCount);                   // BGSDestructibleObjectForm::AllocateStages
void DestructibleObjectStage_Copy(void* pDest, void* pSource);                                // DestructibleObjectStage::Copy
void BGSTypedFormValuePair_Copy(void** ppDest, void* pSource);                              // BSTArray copy of damage types
void BGSTypedFormValuePair_Clear(void* pDest);                                              // BSTArray clear of damage types


// src: PDB 1.10.155
class BGSExplosion;
class DestructibleObjectStage
{
public:
    unsigned __int8 cModelDamageStage;
    unsigned __int8 cHealthPercentage;
    unsigned __int8 cFlags;
    unsigned int iSelfDamagePerSecond;
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    unsigned int iDebrisCount;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequenceName;
};

// src: PDB 1.10.155
struct DestructibleObjectData
{
    unsigned int iHealth;
    unsigned __int8 cNumStages;
    unsigned __int8 cFlags;
    DestructibleObjectStage** pStagesArray;
    void* pDamageTypesA;
    int iReplacementModelRefCount;
    QueuedFile* spPreloadedReplacementModels;
};


class BGSDestructibleObjectForm;

// src: PC_PDB_2019 0x140139950
class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    DestructibleObjectData* pData;
};

// src: PC_PDB_2019 0x140139950
void BGSDestructibleObjectForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BGSDestructibleObjectForm* pCopy = dynamic_cast<BGSDestructibleObjectForm*>(apCopyFC);
    if (pCopy == nullptr)
        return;

    DestructibleObjectData* pCopyData = pCopy->pData;
    if (pCopyData != nullptr)
    {
        if (this->pData == nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            DestructibleObjectData* pData = (DestructibleObjectData*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
            if (pData != nullptr)
            {
                pData->iHealth = 0;
                pData->cNumStages = 0;
                pData->cFlags = 0;
                pData->pStagesArray = nullptr;
                pData->pDamageTypesA = nullptr;
                pData->iReplacementModelRefCount = 0;
                pData->spPreloadedReplacementModels = nullptr;
            }
            else
            {
                pData = nullptr;
            }
            this->pData = pData;
        }
        else
        {
            for (unsigned int i = 0; i < this->pData->cNumStages; ++i)
            {
                DestructibleObjectStage* pStage = this->pData->pStagesArray[i];
                if (pStage != nullptr)
                {
                    if (pStage->pReplacementModel != nullptr)
                        delete pStage->pReplacementModel;
                    BSFixedString_dtor(&pStage->cSequenceName);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pStage, false);
                }
            }
            DestructibleObjectStage** ppStages = this->pData->pStagesArray;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ppStages, false);
            this->pData->pStagesArray = nullptr;
        }

        this->pData->cFlags = pCopyData->cFlags;
        this->pData->iHealth = pCopyData->iHealth;
        this->pData->cNumStages = pCopyData->cNumStages;
        if (this->pData->cNumStages != 0)
        {
            this->pData->pStagesArray = (DestructibleObjectStage**)BGSDestructibleObjectForm_AllocateStages(this, this->pData->cNumStages);
            for (unsigned int i = 0; i < this->pData->cNumStages; ++i)
                DestructibleObjectStage_Copy(this->pData->pStagesArray[i], pCopyData->pStagesArray[i]);
        }

        if (pCopyData->pDamageTypesA != nullptr)
            BGSTypedFormValuePair_Copy(&this->pData->pDamageTypesA, pCopyData->pDamageTypesA);
        else
            BGSTypedFormValuePair_Clear(&this->pData->pDamageTypesA);
    }
    else
    {
        DestructibleObjectData* pOldData = this->pData;
        if (pOldData != nullptr)
        {
            DestructibleObjectData_dtor(pOldData);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pOldData, false);
        }
        this->pData = nullptr;
    }
}
}   // namespace ns_BGSDestructibleObjectForm_CopyComponent

// @f4 0x140139e00  shared/formcomponents/BGSDestructibleObjectForm.cpp:2322
namespace ns_BGSDestructibleObjectForm_InitHealthFromOwner {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();

struct BGSDestructibleObjectForm {
    uint8_t unk00[8];
    int* pData;
};

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
};

struct Cls_vt {
    uint8_t unk00[8];
    float (*fn08)(void*, void*);
};

struct Cls_130 {
    Cls_vt* vt;
};

extern "C" void BGSDestructibleObjectForm_InitHealthFromOwner(BGSDestructibleObjectForm* self, TESForm* apOwner)
{
    if (self->pData == nullptr) {
        return;
    }
    if (apOwner == nullptr) {
        return;
    }
    if (apOwner->cFormType != 0x2d) {
        return;
    }
    void* rax = BSTSingletonImplicit_ActorValue_QInstance();
    Cls_130* p130 = reinterpret_cast<Cls_130*>(reinterpret_cast<uint8_t*>(apOwner) + 0x130);
    Cls_vt* vt = p130->vt;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd8);
    float result = vt->fn08(p130, rdx);
    int* out = self->pData;
    *out = static_cast<int>(result);
}
}   // namespace ns_BGSDestructibleObjectForm_InitHealthFromOwner

// @f4 0x140139f90  shared/formcomponents/BGSDestructibleObjectForm.cpp:2356
namespace ns_BGSDestructibleObjectForm_SortStages {


class DestructibleObjectData
{
public:
    uint32_t uiHealth;                  // 0x00
    uint8_t cNumStages;                 // 0x04
    DestructibleObjectStage** ppStages;    // 0x08
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void SortStages();

    DestructibleObjectData* pData;   // 0x08
};

// Orders the destruction stages by their stage index.
// src: PC_PDB_2019 0x140139f90
void BGSDestructibleObjectForm::SortStages()
{
    if (pData && pData->cNumStages)
    {
        for (uint32_t i = 0; i < pData->cNumStages - 1u; ++i)
        {
            uint32_t uiFound = i;
            for (uint32_t j = i + 1; j < pData->cNumStages; ++j)
            {
                if (pData->ppStages[j]->cHealthPercentage > pData->ppStages[uiFound]->cHealthPercentage)
                    uiFound = j;
            }
            DestructibleObjectStage* pStage = pData->ppStages[uiFound];
            for (uint32_t k = uiFound; k > i; --k)
                pData->ppStages[k] = pData->ppStages[k - 1];
            pData->ppStages[i] = pStage;
        }
    }
}
}   // namespace ns_BGSDestructibleObjectForm_SortStages

// @f4 0x14013a090  shared/formcomponents/BGSDestructibleObjectForm.cpp:2379
namespace ns_BGSDestructibleObjectForm_AddStage {
// Engine heap; the state word reaches 2 once it is set up.
struct MemoryManager
{
    void UpdateInitState(int* initState);              // finishes setting the heap up
    void Deallocate(void* block, bool aligned);  // frees a block
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int           MemoryManager_Instance_uiinitFence;

struct DestructibleObjectStage
{
    uint8_t cModelDamageStage;
    uint8_t priority;  // 01: higher sorts first
};

// Entry list kept sorted by descending priority.
struct DestructibleObjectData
{
    uint32_t           iHealth;
    uint8_t            count;  // 04
    DestructibleObjectStage** items;  // 08
};

struct BGSDestructibleObjectForm
{
    DestructibleObjectStage** BGSDestructibleObjectForm_AllocateStages(uint8_t capacity);  // allocates an item array
    void BGSDestructibleObjectForm_AddStage(DestructibleObjectStage* entry);

    void*                 unk00;
    DestructibleObjectData* pData;  // 08
};

// Inserts entry ahead of the first item with a lower priority, reallocating the item array.
void BGSDestructibleObjectForm::BGSDestructibleObjectForm_AddStage(DestructibleObjectStage* apNewStage)
{
    uint8_t newCount = pData->count + 1;
    DestructibleObjectStage** newItems = BGSDestructibleObjectForm_AllocateStages(newCount);

    uint32_t written = 0;
    bool inserted = false;
    for (uint32_t index = 0; index < pData->count; ++index) {
        if (apNewStage->priority > pData->items[index]->priority && !inserted) {
            newItems[written++] = apNewStage;
            inserted = true;
        }
        newItems[written++] = pData->items[index];
    }
    if (!inserted) {
        newItems[written] = apNewStage;
    }

    DestructibleObjectStage** oldItems = pData->items;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(oldItems, false);
    pData->count = newCount;
    pData->items = newItems;
}
}   // namespace ns_BGSDestructibleObjectForm_AddStage

// @f4 0x14013a1a0  shared/formcomponents/BGSDestructibleObjectForm.cpp:2412
namespace ns_BGSDestructibleObjectForm_RemoveStage {
// src: PC_PDB_2019 0x14013a1a0


class BGSModelMaterialSwap
{
public:
    virtual void Destroy(int aFlags);
};

class BSFixedString
{
public:
    ~BSFixedString();

private:
    void* m_data;
};

class BGSExplosion;
class DestructibleObjectStage
{
public:
    uint16_t unk00;                        // 0x00
    uint8_t cFlags;                         // 0x02
    uint8_t unk03;                         // 0x03
    uint32_t iSelfDamagePerSecond;                        // 0x04
    BGSExplosion* pExplosion;                           // 0x08
    BGSDebris* pDebris;                           // 0x10
    uint32_t iDebrisCount;                        // 0x18
    uint32_t unk1C;                        // 0x1c
    BGSModelMaterialSwap* pObject;                  // 0x20
    BSFixedString name;                    // 0x28
};

class DestructibleObjectData
{
public:
    uint32_t iHealth;                        // 0x00
    uint8_t numStages;                     // 0x04
    uint8_t cFlags;                         // 0x05
    uint8_t unk06;                         // 0x06
    uint8_t unk07;                         // 0x07
    DestructibleObjectStage** stages;      // 0x08
};

extern "C"
{
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abUnk);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectStage** AllocateStages(unsigned char auiCount);
    void RemoveStage(unsigned int aiIndex);

    DestructibleObjectData* pData;         // 0x08
};

void BGSDestructibleObjectForm::RemoveStage(unsigned int aiIndex)
{
    unsigned char count = this->pData->numStages;
    if (count == 0)
        return;
    if (aiIndex >= count)
        return;

    unsigned char newCount = count - 1;
    DestructibleObjectStage** ppNewStages = this->AllocateStages(newCount);

    unsigned int uiDest = 0;
    for (unsigned int i = 0; i < this->pData->numStages; ++i)
    {
        if (i != aiIndex)
        {
            ppNewStages[uiDest++] = this->pData->stages[i];
        }
        else
        {
            DestructibleObjectStage* pStage = this->pData->stages[i];
            if (pStage)
            {
                if (pStage->pObject)
                    pStage->pObject->Destroy(1);
                pStage->name.~BSFixedString();
                MemoryManager::GetSingleton()->Deallocate(pStage, false);
            }
        }
    }

    DestructibleObjectStage** ppOldStages = this->pData->stages;
    MemoryManager::GetSingleton()->Deallocate(ppOldStages, false);
    this->pData->numStages = newCount;
    this->pData->stages = ppNewStages;
}
}   // namespace ns_BGSDestructibleObjectForm_RemoveStage

// @f4 0x14013a2f0  shared/formcomponents/BGSDestructibleObjectForm.cpp:205
namespace ns_BGSDestructibleObjectForm_IsDestructible {
struct Data { char pad00[4]; uint8_t count; };
struct Entry { char pad00[8]; Data* data; };

Entry* BGSDestructibleObjectForm_GetDestructionForm();

bool BGSDestructibleObjectForm_IsDestructible()
{
    Entry* entry = BGSDestructibleObjectForm_GetDestructionForm();
    if (!entry)
        return false;
    Data* data = entry->data;
    return data && data->count > 0;
}
}   // namespace ns_BGSDestructibleObjectForm_IsDestructible

// @f4 0x14013a330  shared/formcomponents/BGSDestructibleObjectForm.cpp:215
namespace ns_BGSDestructibleObjectForm_GetObjectHealth {
uint64_t BGSDestructibleObjectForm_GetDestructionForm();

uint32_t BGSDestructibleObjectForm_GetObjectHealth()
{
    const uint64_t callResult1 = BGSDestructibleObjectForm_GetDestructionForm();
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2);
            return value3;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_BGSDestructibleObjectForm_GetObjectHealth

// @f4 0x14013a360  shared/formcomponents/BGSDestructibleObjectForm.cpp:229

// src: PC_PDB_2019 0x14013a360
void* LocalFn(Form* f) {
    void* res = 0;
    if (f) {
        switch (f->formType) {
        case 0x21:
            res = (char*)f + 0x140;
            break;
        case 0x30:
            res = (char*)f + 0x158;
            break;
        case 0x1f:
        case 0x2b:
            res = (char*)f + 0xe0;
            break;
        case 0x23:
        case 0x26:
        case 0x2f:
        case 0x8f:
            res = (char*)f + 0xe8;
            break;
        case 0x1e:
            res = (char*)f + 0x100;
            break;
        case 0x1d:
            res = (char*)f + 0xa0;
            break;
        case 0x22:
        case 0x2c:
            res = (char*)f + 0xf0;
            break;
        case 0x1b:
        case 0x1c:
        case 0x20:
        case 0x29:
        case 0x2a:
        case 0x37:
            res = (char*)f + 0xb8;
            break;
        case 0x33:
            res = (char*)f + 0xb0;
            break;
        case 0x2d:
            res = (char*)f + 0x138;
            break;
        default:
            break;
        }
    }
    return res;
}

// @f4 0x14013a4c0  shared/formcomponents/BGSDestructibleObjectForm.cpp:348

class TESForm;
class TESModel;
// An element of the pointer array: the compared key sits at offset 0x20.
struct ArrayEntry14013A4C0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    void* key;
};

// The array object reached through the sub-object returned by BGSDestructibleObjectForm_GetDestructionForm.
struct PointerArray14013A4C0 {
    uint32_t size;
    uint8_t count;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    ArrayEntry14013A4C0** data;
};

struct SubObject14013A4C0 {
    void* unk00;
    PointerArray14013A4C0* array;
};

extern "C" SubObject14013A4C0* BGSDestructibleObjectForm_GetDestructionForm(void* a1);

int BGSDestructibleObjectForm::GetModelSwapIndex(TESForm* apForm, TESModel* apModelSwap)
{
    SubObject14013A4C0* sub = BGSDestructibleObjectForm_GetDestructionForm(apForm);
    if (!sub)
        return -1;

    PointerArray14013A4C0* array = sub->array;
    if (!array)
        return -1;

    uint32_t count = array->count;
    uint32_t index = 0;
    if (!count)
        return -1;

    ArrayEntry14013A4C0** data = array->data;
    for (; index < count; ++index) {
        ArrayEntry14013A4C0* entry = data[index];
        if (entry->key == apModelSwap)
            return index;
    }
    return -1;
}


// @f4 0x14013a520  shared/formcomponents/BGSDestructibleObjectForm.cpp:369
namespace ns_BGSDestructibleObjectForm_GetModelSwap {
class TESForm;
struct ItemEntry {
    uint8_t unk00[0x20];
    void* value;
};

struct ItemList {
    uint8_t unk00[4];
    uint8_t count;
    uint8_t unk05[3];
    ItemEntry** items;
};

struct ItemHolder {
    uint8_t unk00[8];
    ItemList* list;
};

ItemHolder* BGSDestructibleObjectForm_GetDestructionForm(void* owner);

void* BGSDestructibleObjectForm_GetModelSwap(TESForm* apForm, int aiModelSwapIndex)
{
    ItemHolder* holder = BGSDestructibleObjectForm_GetDestructionForm(apForm);
    if (holder == 0 || aiModelSwapIndex == -1)
        return 0;

    ItemList* list = holder->list;
    if (list == 0)
        return 0;

    if (aiModelSwapIndex >= list->count)
        return 0;

    ItemEntry* entry = list->items[aiModelSwapIndex];
    return entry->value;
}
}   // namespace ns_BGSDestructibleObjectForm_GetModelSwap

// @f4 0x14013a590  shared/formcomponents/BGSDestructibleObjectForm.cpp:394
namespace ns_BGSDestructibleObjectForm_GetMaxHealth {
struct BGSDestructibleObjectForm
{
    void* unknown000;
    uint32_t* pData;
};

class Actor
{
public:
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual float ClearDataComponent(uint64_t value);
};

struct TESObjectREFR
{
    uint8_t unknown000[0x1a];
    uint8_t cFormType;
    uint8_t unknown01b[0x3d];
    Actor unknown058;
};

struct Manager
{
    uint8_t unknown000[0xd8];
    uint64_t unknown0d8;
};

Manager* BSTSingletonImplicit_ActorValue_QInstance();

int64_t BGSDestructibleObjectForm_GetMaxHealth(BGSDestructibleObjectForm* context, TESObjectREFR* apRef)
{
    if (apRef != NULL)
    {
        TESObjectREFR* selected = (apRef->cFormType == 0x41) ? apRef : NULL;
        if (selected != NULL)
        {
            Manager* manager = BSTSingletonImplicit_ActorValue_QInstance();
            return (int64_t)selected->unknown058.ClearDataComponent(manager->unknown0d8);
        }
    }
    return *context->pData;
}
}   // namespace ns_BGSDestructibleObjectForm_GetMaxHealth

// @f4 0x14013b870  shared/formcomponents/BGSDestructibleObjectForm.cpp:418
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSDestructibleObjectForm_DamageObject_ActorValueInfo {
// Source: disassembly of 0x14013b870 + PDB function facts (name, parameters) and PDB class layouts of
// BGSDestructibleObjectForm, DestructibleObjectData, BGSDamageType, BGSDamageType::Data,
// BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>, BGSTypedFormValuePair::SharedVal;
// shared BSTArray.h; BSTArray<T, Allocator> as BSTArray_inst.h (flag-only copy, Q5 debt); BaseFormComponent.h, TESForm.h.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class ActorValueInfo;
class MagicItem;


// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer())); }
    // src: reasoned (null when empty, as the disassembly's begin/end test shows)
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + size); }
};

// src: PC_PDB_2019 BGSTypedFormValuePair::SharedVal
struct BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };
};

// src: PC_PDB_2019 BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>
template<class T0, class T1> struct BSTTuple
{
    T0 First;
    T1 Second;
};

// src: PC_PDB_2019 DestructibleObjectData (fields up to the last one used)
class DestructibleObjectData
{
public:
    unsigned int iHealth;
    unsigned char cNumStages;
    unsigned char cFlags;
    DestructibleObjectStage** pStagesArray;
    BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>* pDamageTypesA;
};

// src: PC_PDB_2019 BGSDamageType
class BGSDamageType : public TESForm
{
public:
    // src: PC_PDB_2019 BGSDamageType::Data
    struct Data
    {
        ActorValueInfo* pResistance;
        MagicItem* pSpell;
    };
    Data kData;
};

// src: PC_PDB_2019 BGSDestructibleObjectForm
class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void DamageObject(TESObjectREFR* apRef, float afDamage, bool abSelfDamage);
    void DamageObject(TESObjectREFR* apRef, const ActorValueInfo* apResistance, float afDamage, bool abSelfDamage);

    DestructibleObjectData* pData;
};

void BGSDestructibleObjectForm::DamageObject(TESObjectREFR* apRef, const ActorValueInfo* apResistance, float afDamage, bool abSelfDamage)
{
    if (pData && pData->pDamageTypesA) {
        for (auto& kPair : *pData->pDamageTypesA) {
            TESForm* pForm = kPair.First;
            unsigned int uiValue = kPair.Second.i;
            // src: reasoned (form type 12 = the damage type forms whose kData this reads)
            if (pForm && pForm->cFormType == 12 && uiValue && static_cast<BGSDamageType*>(pForm)->kData.pResistance == apResistance) {
                float fResist = uiValue * 0.01f;
                afDamage *= 1.0f - (fResist > 1.0f ? 1.0f : fResist);   // Q14: clamp written inside the product, as the game's code
            }
        }
    }
    DamageObject(apRef, afDamage, abSelfDamage);
}
}   // namespace ns_BGSDestructibleObjectForm_DamageObject_ActorValueInfo
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14013b930  shared/formcomponents/BGSDestructibleObjectForm.cpp:861
namespace ns_BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes {
class BGSDestructibleObjectForm;
class BGSExplosion;
struct NiType {
  const char *name;
  const NiType *base;
};
extern const NiType BSBlastNode_ms_RTTI;
extern const char *FixedStrings_strRefAttachNode;
struct NiAVObject;
struct SceneNode;
struct ObjectMethods {
  void *lifetime[2];
  const NiType *(*type)(NiAVObject *);
  void *asObject;
  SceneNode *(*asNode)(NiAVObject *);
};
struct NiTransform {
  float row[3][4];
  void assign(const NiTransform &other) {
    for (unsigned i = 0; i < 3; ++i)
      for (unsigned j = 0; j < 4; ++j)
        row[i][j] = other.row[i][j];
  }
};
struct NiAVObject {
  ObjectMethods *methods;
  unsigned __int64 references;
  const char *m_kName;
  char localTransform[0x58];
  NiTransform m_kWorld;
  Point3 worldPosition;
  bool BSRangeNode_SetCurrent(unsigned char stage);
};
struct SceneNode : NiAVObject {
  char sceneState[0x78];
  NiAVObject **children;
  unsigned short capacity, count;
  NiAVObject *child(unsigned i) { return children[i]; }
};
struct TESObjectREFR;
struct ReferenceMethods {
  void *baseMethods[182];
  void *(*getWorldSpace)(TESObjectREFR *);
};
class TESObjectCELL;
struct TESObjectREFR {
  ReferenceMethods *methods;
  char formState[0xb0];
  TESObjectCELL* cell;
};
struct ExplosionPlacement {
  void *explosion;
  void *cell;
  TESObjectREFR *source, *owner;
  void *world, *cause, *target, *effect;
  Point3 position;
  float positionAlignment;
  NiTransform rotation;
  float scale;
  ExplosionPlacement(void *form, TESObjectREFR *reference)
      : explosion(form), cell(0), source(0), owner(0), world(0), cause(0),
        target(0), effect(0), scale(1.0f) {}
};
extern void Explosion_SpawnExplosion(ExplosionPlacement *);
unsigned BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes(BGSDestructibleObjectForm* visitor, NiAVObject *apRoot, BGSExplosion* apExplosion,
                       unsigned aiStageIndex, TESObjectREFR *apRef) {
  if (!apRoot)
    return 0;
  unsigned total = 0;
  const NiType *type = apRoot->methods->type(apRoot);
  bool matched = false;
  for (; type; type = type->base)
    if (type == &BSBlastNode_ms_RTTI) {
      matched = true;
      break;
    }
  if (matched && apRoot->BSRangeNode_SetCurrent(static_cast<unsigned char>(aiStageIndex))) {
    ExplosionPlacement data(apExplosion, apRef);
    data.source = apRef;
    data.world = apRef->methods->getWorldSpace(apRef);
    data.cell = apRef->cell;
    data.owner = apRef;
    data.position = apRoot->worldPosition;
    data.rotation.assign(apRoot->m_kWorld);
    Explosion_SpawnExplosion(&data);
    total = 1;
  }
  SceneNode *node = apRoot->methods->asNode(apRoot);
  if (node && node->m_kName != FixedStrings_strRefAttachNode) {
    for (unsigned i = 0; i < node->count; ++i)
      total += BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes(visitor, node->child(i), apExplosion, aiStageIndex, apRef);
  }
  return total;
}
}   // namespace ns_BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes

// @f4 0x14013bb60  shared/formcomponents/BGSDestructibleObjectForm.cpp:900
namespace ns_BGSDestructibleObjectForm_FindBlastNodes {
struct Type{const char* name;Type* parent;};extern Type BSBlastNode_ms_RTTI;extern void* FixedStrings_strRefAttachNode;
struct Node;
struct Object{virtual void slot0();virtual void DeleteThis();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();unsigned char base[0x13a];unsigned char low,high;};
struct Node:Object{};
struct NodeView{unsigned char base[0x10];void* name;unsigned char middle[0x110];Object** children;unsigned short capacity,count;};
struct Result{void BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode(Object*);};
struct BGSDestructibleObjectForm{void BGSDestructibleObjectForm_FindBlastNodes(Object*,unsigned,Result*);};
inline Object* AsRangeObject(Object* o){Type* type=o->GetType();while(type){if(type==&BSBlastNode_ms_RTTI)return o;type=type->parent;}return 0;}
void BGSDestructibleObjectForm::BGSDestructibleObjectForm_FindBlastNodes(Object* apRoot,unsigned aiStageIndex,Result* arNodeArray){if(apRoot){Object* ranged=AsRangeObject(apRoot);if(ranged&&aiStageIndex>=ranged->low&&aiStageIndex<=ranged->high)arNodeArray->BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode(ranged);NodeView* node=(NodeView*)apRoot->AsNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned i=0;i<node->count;++i)BGSDestructibleObjectForm_FindBlastNodes(node->children[i],aiStageIndex,arNodeArray);}}}
}   // namespace ns_BGSDestructibleObjectForm_FindBlastNodes

// @f4 0x14013bc50  shared/formcomponents/BGSDestructibleObjectForm.cpp:927
namespace ns_BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes {
typedef __int64 (*Callback)(__int64);
extern unsigned char FixedStrings_strRefAttachNode[];
extern unsigned char BSDebrisNode_ms_RTTI[];
int BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes(__int64, __int64, __int64, int, __int64, int);
void BGSDebris_SpawnDebris(__int64, __int64, __int64, int, float, __int64);
float TESObjectREFR_GetScale(__int64);
unsigned char BSRangeNode_SetCurrent(__int64, int);

int BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes(__int64 value, __int64 apRoot, __int64 apDebris, int aiStageIndex, __int64 apRef, int aiNumParticles)
{
    __int64 ptr;
    __int64 value5;
    unsigned int result;
    __int64 ptr2;
    __int64 pParentCell2;
    __int64 ptr3;
    __int64 value7;
    unsigned int spawnDebrisAtDebrisNodes;
    unsigned int value9;
    if (apRoot == 0) {
        return 0;
    }
    ptr = *(__int64*)apRoot;
    value5 = 0;
    result = (unsigned int)value5;
    ptr2 = ((Callback)*(__int64*)(ptr + 0x10))(apRoot);
    if (ptr2 != 0) {
        again:
        if (ptr2 != (__int64)BSDebrisNode_ms_RTTI) {
            ptr2 = *(__int64*)(ptr2 + 8);
            if (ptr2 != 0) goto again;
            goto done;
        }
        if (BSRangeNode_SetCurrent(apRoot, (unsigned int)(unsigned char)(unsigned int)aiStageIndex) != 0) {
            pParentCell2 = *(__int64 *)&((fields::TESObjectREFR *)apRef)->pParentCell;
            BGSDebris_SpawnDebris(apDebris, pParentCell2, apRoot + 160, (unsigned int)aiNumParticles, TESObjectREFR_GetScale(apRef), value5);
            result = 1;
        }
    }
    done:
    ptr3 = ((Callback)*(__int64*)((char*)*(__int64*)apRoot + 0x20))(apRoot);
    if (ptr3 != 0) {
        if (*(__int64*)(ptr3 + 0x10) != *(__int64*)FixedStrings_strRefAttachNode) {
            if ((unsigned short)value5 < *(unsigned short*)(ptr3 + 0x132)) {
                do {
                    value7 = *(__int64*)((char*)*(__int64*)(ptr3 + 0x128) + (__int64)(unsigned int)value5 * 8);
                    spawnDebrisAtDebrisNodes = BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes(value, value7, apDebris, (unsigned int)aiStageIndex, apRef, (unsigned int)aiNumParticles);
                    value9 = *(unsigned short*)(ptr3 + 0x132);
                    value5 = (unsigned int)value5 + 1;
                    result = result + spawnDebrisAtDebrisNodes;
                } while ((unsigned int)value5 < value9);
            }
        }
    }
    return result;
}
}   // namespace ns_BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes

// @f4 0x14013bd90  shared/formcomponents/BGSDestructibleObjectForm.cpp:958
namespace ns_BGSDestructibleObjectForm_FindDebrisNodes {
// Reference: FNV bhkrigidbody.cpp recursive traversal; target RTTI and filtered callback from disassembly.
struct Type {const char* name;const Type* base;};
extern const Type BSDebrisNode_ms_RTTI;
extern void* FixedStrings_strRefAttachNode;
struct Node {virtual void slot0();virtual void DeleteThis();virtual const Type* GetType();virtual void slot3();virtual Node* GetNode();
void* field008;
void* name;
void* field018;
void* field020;
void* field028;
void* field030;
void* field038;
void* field040;
void* field048;
void* field050;
void* field058;
void* field060;
void* field068;
void* field070;
void* field078;
void* field080;
void* field088;
void* field090;
void* field098;
void* field0a0;
void* field0a8;
void* field0b0;
void* field0b8;
void* field0c0;
void* field0c8;
void* field0d0;
void* field0d8;
void* field0e0;
void* field0e8;
void* field0f0;
void* field0f8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
Node** children;unsigned short capacity,count;unsigned int field134;void* field138;unsigned short field140;unsigned char first,last;bool IsKindOf(const Type* wanted){const Type* type=GetType();while(type){if(type==wanted)return true;type=type->base;}return false;}};
struct Context {void BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode(Node*);};
struct BGSDestructibleObjectForm {void BGSDestructibleObjectForm_FindDebrisNodes(Node*,unsigned int,Context*);};
void BGSDestructibleObjectForm::BGSDestructibleObjectForm_FindDebrisNodes(Node* apRoot,unsigned int aiStageIndex,Context* arNodeArray){if(apRoot){if(apRoot->IsKindOf(&BSDebrisNode_ms_RTTI)&&aiStageIndex>=apRoot->first&&aiStageIndex<=apRoot->last)arNodeArray->BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode(apRoot);Node* node=apRoot->GetNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned int i=0;i<node->count;++i)BGSDestructibleObjectForm_FindDebrisNodes(node->children[i],aiStageIndex,arNodeArray);}}}
}   // namespace ns_BGSDestructibleObjectForm_FindDebrisNodes

// @f4 0x14013be80  shared/formcomponents/BGSDestructibleObjectForm.cpp:981
namespace ns_BGSDestructibleObjectForm_UpdateDamageStageNodes {
struct Type{const char* name;Type* parent;};extern Type BSDamageStage_ms_RTTI;extern void* FixedStrings_strRefAttachNode;
struct Node;struct NiAVObject{virtual void slot0();virtual void DeleteThis();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();void BSRangeNode_SetCurrent(unsigned char);};
struct Node{unsigned long long unk00,unk08;void* name;unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120;NiAVObject** children;unsigned short capacity,count;};
inline NiAVObject* AsTarget(NiAVObject* object){Type* type=object->GetType();while(type){if(type==&BSDamageStage_ms_RTTI)return object;type=type->parent;}return 0;}
void BGSDestructibleObjectForm_UpdateDamageStageNodes(NiAVObject* apRoot,unsigned aiStageIndex){if(apRoot){NiAVObject* target=AsTarget(apRoot);if(target)target->BSRangeNode_SetCurrent((unsigned char)aiStageIndex);Node* node=apRoot->AsNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned i=0;i<node->count;++i)BGSDestructibleObjectForm_UpdateDamageStageNodes(node->children[i],aiStageIndex);}}}
}   // namespace ns_BGSDestructibleObjectForm_UpdateDamageStageNodes

// @f4 0x14013bf40  shared/formcomponents/BGSDestructibleObjectForm.cpp:1004
namespace ns_BGSDestructibleObjectForm_FindDamageStageNodes {
struct Type{const char* name;Type* parent;};extern Type BSDamageStage_ms_RTTI;extern void* FixedStrings_strRefAttachNode;
struct Node;
struct Object{virtual void slot0();virtual void DeleteThis();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();unsigned char base[0x13a];unsigned char low,high;};
struct Node:Object{};
struct NodeView{unsigned char base[0x10];void* name;unsigned char middle[0x110];Object** children;unsigned short capacity,count;};
struct Result{void BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage(Object*);};
struct BGSDestructibleObjectForm{void BGSDestructibleObjectForm_FindDamageStageNodes(Object*,unsigned,Result*);};
inline Object* AsRangeObject(Object* o){Type* type=o->GetType();while(type){if(type==&BSDamageStage_ms_RTTI)return o;type=type->parent;}return 0;}
void BGSDestructibleObjectForm::BGSDestructibleObjectForm_FindDamageStageNodes(Object* apRoot,unsigned aiStageIndex,Result* arNodeArray){if(apRoot){Object* ranged=AsRangeObject(apRoot);if(ranged&&aiStageIndex>=ranged->low&&aiStageIndex<=ranged->high)arNodeArray->BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage(ranged);NodeView* node=(NodeView*)apRoot->AsNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned i=0;i<node->count;++i)BGSDestructibleObjectForm_FindDamageStageNodes(node->children[i],aiStageIndex,arNodeArray);}}}
}   // namespace ns_BGSDestructibleObjectForm_FindDamageStageNodes

// @f4 0x14013c2e0  shared/formcomponents/BGSDestructibleObjectForm.cpp:1135
namespace ns_BGSDestructibleObjectForm_FindModelSwapNodes {
struct NiNode;

extern BSFixedString FixedStrings_strRefAttachNode;
extern BSFixedString FixedStrings_strModelSwapNode;

const char* BSFixedString_QString(const BSFixedString* string);

// Scene-graph object.
struct NiAVObject
{
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual NiNode* GetAsNiNode();  // slot 4
};

// Scene-graph node with a name and children.
struct NiNode : NiAVObject
{
    uint8_t pad08[0x10 - 0x08];
    BSFixedString name;             // 0x10
    uint8_t pad18[0x128 - 0x18];
    NiAVObject** children;          // 0x128
    uint16_t childCapacity;         // 0x130
    uint16_t childCount;            // 0x132
};

// BSTArray<NiNode*>: the shared heap block followed by the element count.
struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiNode** items() const { return static_cast<NiNode**>(data); }

};

// Walks a scene graph collecting nodes with a given name.
struct BGSDestructibleObjectForm
{
    void BGSDestructibleObjectForm_FindModelSwapNodes(NiAVObject* object, NodeArray& nodes);
};

// Collects every node under object named FixedStrings_strModelSwapNode, skipping subtrees named FixedStrings_strRefAttachNode.
void BGSDestructibleObjectForm::BGSDestructibleObjectForm_FindModelSwapNodes(NiAVObject* apRoot, NodeArray& arNodeArray)
{
    if (!apRoot)
        return;
    NiNode* node = apRoot->GetAsNiNode();
    if (node && node->name.pData != FixedStrings_strRefAttachNode.pData)
    {
        if (BSFixedString_QString(&node->name) && node->name.pData == FixedStrings_strModelSwapNode.pData)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arNodeArray);
            uint32_t index = arNodeArray.AddUninitialized(allocator, arNodeArray.capacity, sizeof(NiNode*));
            if (index != (uint32_t)-1)
                new (&arNodeArray.items()[index]) NiNode*(node);
        }
        for (uint32_t i = 0; i < node->childCount; ++i)
            BGSDestructibleObjectForm_FindModelSwapNodes(node->children[i], arNodeArray);
    }
}
}   // namespace ns_BGSDestructibleObjectForm_FindModelSwapNodes

// @f4 0x14013c560  shared/formcomponents/BGSDestructibleObjectForm.cpp:1178
namespace ns_BGSDestructibleObjectForm_RemoveDestructibleObject {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out, void* obj);
extern "C" void* Destructible_QDestructibleObjects();
extern "C" void NiTMapBase_RemoveAt_DFALL(void* self, void* arg);


extern "C" void BGSDestructibleObjectForm_RemoveDestructibleObject(TESObjectREFR* obj)
{
    uint32_t value;
    if (obj != nullptr && (obj->m_uiRefCount & 0x3FF) == 0) {
        value = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value, obj);
    }
    void* mgr = Destructible_QDestructibleObjects();
    NiTMapBase_RemoveAt_DFALL(mgr, &value);
}
}   // namespace ns_BGSDestructibleObjectForm_RemoveDestructibleObject

// @f4 0x14013c6d0  shared/formcomponents/BGSDestructibleObjectForm.cpp:1221
namespace ns_BGSDestructibleObjectForm_HideSmallDebris {
class NiAVObject;
void BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160(void* apThis, bool** appResult);

bool BGSDestructibleObjectForm_HideSmallDebris(NiAVObject* ap3D)
{
	bool bhidSomething = false;
	bool* pResult = &bhidSomething;
	BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160(ap3D, &pResult);
	return bhidSomething;
}
}   // namespace ns_BGSDestructibleObjectForm_HideSmallDebris

// @f4 0x14013c950  shared/formcomponents/BGSDestructibleObjectForm.cpp:1268
namespace ns_BGSDestructibleObjectForm_PreloadReplacementModels {
class TESBoundObject;
struct BGSDestructibleObjectForm;
struct DestructibleObjectData;
struct Object3;
struct QueuedFile;

struct BGSDestructibleObjectForm
{
    uint8_t pad0[0x8];
    DestructibleObjectData* pData; // +0x8
    void PreloadReplacementModels(TESBoundObject* apObject);
};

struct DestructibleObjectData
{
    uint8_t pad0[0x18];
    int iReplacementModelRefCount; // +0x18
    uint8_t pad1c[0x4];
    QueuedFile* spPreloadedReplacementModels; // +0x20
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct QueuedFile
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char Destructible_PreloadedModelLock[];
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* BGSDestructibleObjectForm_QueueFiles(BGSDestructibleObjectForm*, void*, int, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object3* QueuedFile_ctor(void*, int, int, unsigned char);
int QueuedFile_GetChildCount(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

void BGSDestructibleObjectForm::PreloadReplacementModels(TESBoundObject* apObject)
{
    if (pData != 0)
    {
        EnterCriticalSection(Destructible_PreloadedModelLock);
        if (pData->spPreloadedReplacementModels == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x60, 0, 0);
            Object3* value5 = (Object3*)result3;
            if (result3 != 0)
            {
                Object3* result4 = (Object3*)(QueuedFile_ctor(result3, 0 + 5, 0, 1));
                value5 = result4;
            }
            if ((void*)pData->spPreloadedReplacementModels != value5)
            {
                DestructibleObjectData* value8 = pData;
                QueuedFile* value9 = pData->spPreloadedReplacementModels;
                if (value5 != 0)
                {
                    void* pData2 = pData;
                    void* value7 = pData->spPreloadedReplacementModels;
                    _InterlockedIncrement((long*)&value5->m30);
                    value8 = (DestructibleObjectData*)pData2;
                    value9 = (QueuedFile*)value7;
                }
                value8->spPreloadedReplacementModels = (QueuedFile*)value5;
                if (value9 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value9->iRefCount);
                    if (count0 == 0)
                    {
                        value9->vf0(1);
                    }
                }
            }
            BGSDestructibleObjectForm_QueueFiles(this, apObject, 5, pData->spPreloadedReplacementModels);
            if (pData->spPreloadedReplacementModels != 0)
            {
                int result7 = QueuedFile_GetChildCount(pData->spPreloadedReplacementModels);
                if (result7 == 0 && pData->spPreloadedReplacementModels != 0)
                {
                    QueuedFile* value14 = pData->spPreloadedReplacementModels;
                    pData->spPreloadedReplacementModels = 0;
                    if (_InterlockedDecrement((long*)&value14->iRefCount) == 0)
                    {
                        value14->vf0(1);
                    }
                }
            }
        }
        if (pData->spPreloadedReplacementModels != 0)
        {
            _InterlockedIncrement((long*)&pData->iReplacementModelRefCount);
        }
        LeaveCriticalSection(Destructible_PreloadedModelLock);
    }
}
}   // namespace ns_BGSDestructibleObjectForm_PreloadReplacementModels

// @f4 0x14013ca90  shared/formcomponents/BGSDestructibleObjectForm.cpp:1289
namespace ns_BGSDestructibleObjectForm_UnloadReplacementModels {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" char Destructible_PreloadedModelLock;

struct BGSDestructibleObjectForm {
    uint8_t unk00[8];
    uint8_t* pData;
};

struct Inner {
    uint8_t unk00[0x18];
    volatile long refCount18;
    uint8_t unk1c[4];
    void* ptr20;
};

struct Ref {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void BGSDestructibleObjectForm_UnloadReplacementModels(BGSDestructibleObjectForm* self)
{
    if (self->pData == nullptr) {
        return;
    }
    EnterCriticalSection(&Destructible_PreloadedModelLock);
    Inner* inner = reinterpret_cast<Inner*>(self->pData);
    if (inner->ptr20 != nullptr) {
        _InterlockedDecrement(&inner->refCount18);
        Inner* inner2 = reinterpret_cast<Inner*>(self->pData);
        if (inner2->refCount18 <= 0) {
            Inner* inner3 = reinterpret_cast<Inner*>(self->pData);
            Ref* ref = static_cast<Ref*>(inner3->ptr20);
            if (ref != nullptr) {
                inner3->ptr20 = nullptr;
                if (_InterlockedDecrement(&ref->refCount30) == 0) {
                    delete reinterpret_cast<IOTask*>(ref);
                }
            }
        }
    }
    LeaveCriticalSection(&Destructible_PreloadedModelLock);
}
}   // namespace ns_BGSDestructibleObjectForm_UnloadReplacementModels

// @f4 0x14013ccc0  shared/formcomponents/BGSDestructibleObjectForm.cpp:1364
namespace ns_BGSDestructibleObjectForm_CalculateDangerousExplosionDamage_uchar {
extern const float real_7f7fffff;
extern const float real_3c23d70a;

struct BGSExplosion {
    uint8_t pad0[0x120];
    float Data_fDamage;
    uint8_t pad124[0x4];
    float Data_fOuterRadius;
};

struct DestructibleObjectStage {
    uint8_t cModelDamageStage;
    uint8_t cHealthPercentage;
    uint8_t pad2[0x6];
    BGSExplosion* pExplosion;
};

struct DestructibleObjectData {
    uint32_t iHealth;
    uint8_t cNumStages;
    uint8_t pad5[0x3];
    DestructibleObjectStage** pStagesArray;
};

struct BGSDestructibleObjectForm {
    uint64_t unk0;
    DestructibleObjectData* pData;
    float CalculateDangerousExplosionDamage(uint8_t level, float maxV, float minV, void** outItem);
};

float BGSDestructibleObjectForm::CalculateDangerousExplosionDamage(uint8_t acCurrentHealthPercentage, float afRequiredRadius, float afRequiredDamage, void** apOutExplosion)
{
    DestructibleObjectData* table = pData;
    float result = real_7f7fffff;
    uint32_t i = 0;
    uint32_t count = table->cNumStages;
    if (count != 0) {
        DestructibleObjectStage** p = table->pStagesArray;
        do {
            DestructibleObjectStage* slot = *p;
            if (slot->cHealthPercentage < acCurrentHealthPercentage) {
                BGSExplosion* item = slot->pExplosion;
                if (item && !(afRequiredRadius > item->Data_fOuterRadius) && !(afRequiredDamage > item->Data_fDamage)) {
                    result = (float)(int)(acCurrentHealthPercentage - slot->cHealthPercentage) * real_3c23d70a * (float)table->iHealth;
                    if (apOutExplosion)
                        *apOutExplosion = slot->pExplosion;
                    break;
                }
            }
            i++;
            p++;
        } while (i < count);
    }
    return result;
}
}   // namespace ns_BGSDestructibleObjectForm_CalculateDangerousExplosionDamage_uchar

// @f4 0x14013d530  shared/formcomponents/BGSDestructibleObjectForm.cpp:1898
namespace ns_BGSDestructibleObjectForm_ClearStages {
// The manager's singleton storage and its initialisation state.
// src: reasoned name (the object passed to every allocation in this unit)
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

// Finishes the manager's one-time initialisation.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);

// A pooled block header: a flag byte, then the payload pointer.  src: reasoned name
struct DestructibleObjectData {
    char pad00[4];
    uint8_t cNumStages;     // +0x04
    char pad05[3];
    void* pStagesArray;    // +0x08
};

// The object whose pool block is released here.  src: reasoned name
struct BGSDestructibleObjectForm {
    char pad00[8];
    DestructibleObjectData* pData;   // +0x08
    void ClearStages();
};

// Clears the block's flag, returns its payload to the heap manager and drops
// the block pointer.  src: reasoned name
void BGSDestructibleObjectForm::ClearStages()
{
    if (pData == NULL)
        return;

    pData->cNumStages = 0;
    void* payload = pData->pStagesArray;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(payload, false);
    pData->pStagesArray = NULL;
}
}   // namespace ns_BGSDestructibleObjectForm_ClearStages

// @f4 0x14013d5b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDestructibleObjectForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDestructibleObjectForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDestructibleObjectForm_lambda_3917b636_operator_call

// @f4 0x14013d600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDestructibleObjectForm_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDestructibleObjectForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSDestructibleObjectForm_lambda_4b841932_operator_call

// @f4 0x14013d650  shared/formcomponents/BGSDestructibleObjectForm.cpp:142
namespace ns_Destructible_QDestructibleObjects {
// Lazily constructed global NiTMap of TESObjectREFR handles.  The thread-local
// slot guards against re-entrant initialization; the global flag records that
// the one-time setup has already run.  src: RTTI (NiTMap vtables)

extern __declspec(thread) int etMemContextS;     // thread-local initialization guard

extern int S19_BGSDestructibleObjectForm;                        // one-time initialization flag
extern unsigned int DestructibleObjects_m_uiHashSize;               // bucket count
extern void* DestructibleObjects;                      // vtable slot of the static map
extern void* DestructibleObjects_m_ppkHashTable;                      // bucket array
extern int DestructibleObjects_at_18;                        // map field

extern char NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint[];                     // NiTMapBase vtable
extern char NiTMap_vftable_uint[];                     // NiTMap vtable

void* NiMalloc_uint64(unsigned __int64 size);
void atexit_atonexit(void (*callback)());
void atexit_Destructible_QDestructibleObjects_DestructibleObjects();

struct TlsSave { int value; };

void* Destructible_QDestructibleObjects()
{
    TlsSave saved;
    saved.value = etMemContextS;
    etMemContextS = 0x56;
    int flags = S19_BGSDestructibleObjectForm;
    if (!(flags & 1)) {
        DestructibleObjects_m_uiHashSize = 37;
        S19_BGSDestructibleObjectForm = flags | 1;
        DestructibleObjects = NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint;
        DestructibleObjects_at_18 = 0;
        void* buckets = NiMalloc_uint64(0x128);
        DestructibleObjects_m_ppkHashTable = buckets;
        memset(buckets, 0, (unsigned __int64)DestructibleObjects_m_uiHashSize * 8);
        DestructibleObjects = NiTMap_vftable_uint;
        atexit_atonexit(&atexit_Destructible_QDestructibleObjects_DestructibleObjects);
    }
    etMemContextS = saved.value;
    return &DestructibleObjects;
}
}   // namespace ns_Destructible_QDestructibleObjects

// @f4 0x14013d7a0  shared/formcomponents/BGSDestructibleObjectForm.cpp:1226
namespace ns_BGSDestructibleObjectForm_lambda_f9d1a160_operator_call {
struct Local18;
struct Result0;
struct Object;
struct Type3_0;
struct Arg1;
class NiAVObject;

struct Local18
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

struct Object
{
	Type3_0* p0;
};

struct Type3_0
{
	unsigned char u0;
};

struct Arg1
{
	char pad00[0x10];
	NiAVObject* p10;
};

class NiAVObject
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled(unsigned char, unsigned int);
};

Result0* bhkNPCollisionObject_GetCollisionFilterInfo(Arg1*, void*);

unsigned int BGSDestructibleObjectForm_lambda_f9d1a160_operator_call(Object* apThis, Arg1* apColObj)
{
	Local18 kLocal18;
	Result0* collisionFilterInfo = bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &kLocal18);
	unsigned int v0 = collisionFilterInfo->u0 & 0x7f;
	if ((unsigned char)(v0) == 0x13)
	{
	apThis->p0->u0 = 1;
	apColObj->p10->SetAppCulled(1, v0);
	}
	return BSVisit::Continue;
}
}   // namespace ns_BGSDestructibleObjectForm_lambda_f9d1a160_operator_call

// @f4 0x14013d810  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDestructibleObjectForm_lambda_18d63374_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14013d890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDestructibleObjectForm_lambda_beba0da3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDestructibleObjectForm_lambda_beba0da3_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDestructibleObjectForm_lambda_beba0da3_operator_call

// @f4 0x14013d910  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDestructibleObjectForm_lambda_995df958_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDestructibleObjectForm_lambda_995df958_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDestructibleObjectForm_lambda_995df958_operator_call

// @f4 0x14013d9a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDestructibleObjectForm_lambda_0e225c59_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDestructibleObjectForm_lambda_0e225c59_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSDestructibleObjectForm_lambda_0e225c59_operator_call

// @f4 0x14013d9f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDestructibleObjectForm_lambda_0e225c59_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14013da70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDestructibleObjectForm_lambda_36de2614_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSDestructibleObjectForm_lambda_36de2614_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDestructibleObjectForm_lambda_36de2614_operator_call

// @f4 0x14013da90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDestructibleObjectForm_lambda_36de2614_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSDestructibleObjectForm_lambda_36de2614_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDestructibleObjectForm_lambda_36de2614_helper_func_cdecl

// @f4 0x14013dac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDestructibleObjectForm_lambda_671860a5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDestructibleObjectForm_lambda_671860a5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSDestructibleObjectForm_lambda_671860a5_operator_call

// @f4 0x14013db10  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDestructibleObjectForm_lambda_671860a5_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x14013dbb0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BGSExplosion {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte entry: an object pointer and a float weight.
struct WeightedEntry {
    void* m_object;
    float m_weight;

    WeightedEntry(void* a_object, float a_weight) :
        m_object(a_object),
        m_weight(a_weight)
    {}
};

// A scrap array of such entries.
struct WeightedEntryArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BGSExplosion(void* a_object, float a_weight);
};

// Appends an entry built from a_object and a_weight (the array grows through the scrap allocator's functor) and
// returns its index; nothing is built when the array could not grow (index -1).
uint32_t WeightedEntryArray::BSTArray_Add_BGSExplosion(void* aP0, float aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(WeightedEntry));
    if (index != 0xFFFFFFFF)
        new (&static_cast<WeightedEntry*>(data)[index]) WeightedEntry(aP0, aP1);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSExplosion

// @f4 0x14013dc20  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode

// @f4 0x14013dc80  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage

// @f4 0x14013dce0  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode

// @f4 0x14013de50  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_e2f88da3 {
extern float real_3f800000;
extern const float real_3c23d70a;

class ActorValueInfo;

struct BGSdamageType : public TESForm {
    ActorValueInfo* pResistance;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T>
class BSTArrayConstIterator {
    const T* item;
public:
    BSTArrayConstIterator() : item(0) {}
    explicit BSTArrayConstIterator(const T* p) : item(p) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* last) const { return item != last; }
    BSTArrayConstIterator& operator++() { ++item; return *this; }
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0) return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }
    const T* end() const {
        if (size == 0) return 0;
        return static_cast<const T*>(this->data) + size;
    }
};

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int i;
        float f;
    };
}

struct ApplyDamageResistance {
    ActorValueInfo* const& pResistance;
    float& fDamage;
};

void BGSTypedFormValuePair_ForEachPair_lambda_e2f88da3(const ApplyDamageResistance& arFunc, const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* apPairs)
{
    if (apPairs) {
        BSTArrayConstIterator<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > current = apPairs->begin();
        const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* end = apPairs->end();
        if (current != end) {
            float fScale = real_3c23d70a;
            float fMax = real_3f800000;
            do {
                const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& pair = *current;
                TESForm* form = pair.first;
                int64_t value = pair.second.i;
                if (form != 0 && form->cFormType == 0x0c && (int)value != 0 &&
                    static_cast<BGSdamageType*>(form)->pResistance == arFunc.pResistance) {
                    float fPercent = (float)value * fScale;
                    if (fPercent > fMax)
                        fPercent = fMax;
                    arFunc.fDamage = (fMax - fPercent) * arFunc.fDamage;
                }
                ++current;
            } while (current != end);
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_e2f88da3

// @f4 0x14013def0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm {
bool BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm

// @f4 0x14013df60  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BGSDestructibleObjectForm_lambda_f9d1a160_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = BGSDestructibleObjectForm_lambda_f9d1a160_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160

// @f4 0x14013e040  bscore/bsautolock.h:99
namespace ns_BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_ctor {
struct Guard{CRITICAL_SECTION* section;Guard* BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_ctor(CRITICAL_SECTION*);};Guard* Guard::BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_ctor(CRITICAL_SECTION* arLock){section=arLock;EnterCriticalSection(section);return this;}
}   // namespace ns_BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_ctor

// @f4 0x14013e070  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_ctor

// @f4 0x14013e0c0  gamebryo/corelibs/nimain/nitmap.h:66
namespace ns_NiTMap_ctor_BGSDestructibleObjectForm {
class TESObjectREFR;
template <uint32_t IndexBits, uint32_t AgeBits> class BSUntypedPointerHandle;
template <class Object, class Handle> class BSPointerHandle;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;

void NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(void* map);
void* NiMalloc_uint64(uint32_t size);
void NiFree_NiMemoryDefines(void* buckets);

template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    NiTMapBase(uint32_t capacity)
    {
        bucketCount = capacity;
        itemCount = 0;
        buckets = static_cast<NiTMapItem<Key, Value>**>(NiMalloc_uint64(capacity * 8));
        memset(buckets, 0, static_cast<size_t>(bucketCount) * 8);
    }

    virtual ~NiTMapBase()
    {
        NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(this);
        NiFree_NiMemoryDefines(buckets);
    }

protected:
    uint32_t bucketCount;
    NiTMapItem<Key, Value>** buckets;
    uint32_t itemCount;
};

template <class Key, class Value>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value>
{
public:
    NiTMap(uint32_t capacity) : NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value>(capacity) {}

    NiTMap* NiTMap_ctor(uint32_t uiHashSize)
    {
        this->NiTMap::NiTMap(uiHashSize);
        return this;
    }
};

template class NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, uint32_t>;
}   // namespace ns_NiTMap_ctor_BGSDestructibleObjectForm

// @f4 0x14013e120  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_ctor_BGSDestructibleObjectForm {
struct HandleMapEntry;

struct HandleMap
{
    const void* const* dispatch;
    uint32_t bucketCount;
    HandleMapEntry** buckets;
    uint32_t itemCount;
};

extern const void* const NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint[];
void* NiMalloc_uint64(uint32_t bytes);

HandleMap* NiTMapBase_ctor_BGSDestructibleObjectForm(HandleMap* map, uint32_t uiHashSize)
{
    map->dispatch = NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint;
    map->bucketCount = uiHashSize;
    map->itemCount = 0;
    map->buckets = static_cast<HandleMapEntry**>(
        NiMalloc_uint64(uiHashSize * static_cast<uint32_t>(sizeof(*map->buckets))));
    std::memset(map->buckets, 0, static_cast<size_t>(map->bucketCount) * sizeof(*map->buckets));
    return map;
}
}   // namespace ns_NiTMapBase_ctor_BGSDestructibleObjectForm

// @f4 0x14013e190  bscore/win32/bscriticalsection_win32.inl:23
namespace ns_BSCriticalSection_ctor {
struct BSCriticalSection:CRITICAL_SECTION{BSCriticalSection* BSCriticalSection_ctor();};BSCriticalSection* BSCriticalSection::BSCriticalSection_ctor(){InitializeCriticalSection(this);return this;}
}   // namespace ns_BSCriticalSection_ctor

// @f4 0x14013e1b0  shared/formcomponents/BGSDestructibleObjectForm.h:69
namespace ns_DestructibleObjectStage_ctor {
extern void BSFixedString_ctor(BSFixedString *string);

struct CachedEntryState {
  CachedEntryState();
  bool selected;
  bool loaded;
  bool enabled;
  uint32_t flags;
  void *first;
  void *second;
  uint32_t count;
  void *owner;
  BSFixedString name;
};

// src: reasoned initialization of entry state and a cached default string.
CachedEntryState::CachedEntryState()
    : selected(false), loaded(false), enabled(false), flags(0), first(0), second(0), count(0), owner(0) {
  BSFixedString_ctor(&name);
}
}   // namespace ns_DestructibleObjectStage_ctor

// @f4 0x14013e220  bscore/bsautolock.h:144
namespace ns_BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_dtor {
struct LockOwner
{
    CRITICAL_SECTION* criticalSection;
};

void BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_dtor(LockOwner* owner)
{
    CRITICAL_SECTION* criticalSection = owner->criticalSection;
    if (criticalSection != NULL)
        LeaveCriticalSection(criticalSection);
}
}   // namespace ns_BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_dtor

// @f4 0x14013e240  bscore/bsautolock.h:50
namespace ns_BSAutoLockDefaultPolicy_BSCriticalSection_dtor {
// Does nothing (an empty override or callback).
void BSAutoLockDefaultPolicy_BSCriticalSection_dtor()
{
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSCriticalSection_dtor

// @f4 0x14013e250  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_dtor {
struct NiNode;  // NiNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiNodePtrArray::BSTArray_NiNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_dtor

// @f4 0x14013e2a0  gamebryo/corelibs/nimain/nitmap.inl:17
namespace ns_NiTMap_dtor_uint {
// NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_vftable_uint[];
extern const void* const NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(NiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> (NiTMapBase destructor inlined)
void DestroyNiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint(NiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint* map)
{
    map->vtable = NiTMap_vftable_uint;
    NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(map);
    map->vtable = NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint;
    NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_dtor_uint

// @f4 0x14013e2e0  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_dtor_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
extern "C" {
    void* NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint[];
    void NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(void* self);
    void NiFree_NiMemoryDefines(void* ptr);
}

struct NiTMapBase {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void NiTMapBase_dtor_TESObjectREFR_uint(NiTMapBase* self)
{
    self->vtable = NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint;
    NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(self);
    NiFree_NiMemoryDefines(self->unk10);
}
}   // namespace ns_NiTMapBase_dtor_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x14013e310  bscore/win32/bscriticalsection_win32.inl:38
namespace ns_BSCriticalSection_dtor {
extern void (*imp_DeleteCriticalSection)(void);

void BSCriticalSection_dtor(void)
{
    imp_DeleteCriticalSection();
    return;
}
}   // namespace ns_BSCriticalSection_dtor

// @f4 0x14013e320
void BGSObjectInstance_operator_assign(void* apThis);

void* BGSObjectInstanceT_TESObjectWEAP_operator_assign(void* apThis)
{
	BGSObjectInstance_operator_assign(apThis);
	return apThis;
}

// @f4 0x14013e380  gamebryo/corelibs/nimain/NiMatrix3.inl:633
namespace ns_NiMatrix3_operator_mul_BGSDestructibleObjectForm {
struct NiPoint4 {
    NiPoint4() {}
    __m128 Packed() const { return _mm_load_ps(&x); }
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }

    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class __declspec(align(16)) NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3(const __m128& arRow0, const __m128& arRow1, const __m128& arRow2)
    {
        _mm_store_ps(&m_pEntry[0].x, arRow0);
        _mm_store_ps(&m_pEntry[1].x, arRow1);
        _mm_store_ps(&m_pEntry[2].x, arRow2);
    }

    NiMatrix3 operator*(const NiMatrix3& mat) const;

    NiPoint4 m_pEntry[3];   // 0x0
};

// src: PC_PDB_2019 0x14013e380
NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    __m128 row0 = mat.m_pEntry[0].Packed();
    __m128 axis0 = m_pEntry[0].Packed();
    __m128 axis1 = m_pEntry[1].Packed();
    __m128 axis2 = m_pEntry[2].Packed();
    __m128 row1 = mat.m_pEntry[1].Packed();
    __m128 out0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axis2));
    __m128 row2 = mat.m_pEntry[2].Packed();
    __m128 out1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axis2));
    __m128 out2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axis2));
    return NiMatrix3(out0, out1, out2);
}
}   // namespace ns_NiMatrix3_operator_mul_BGSDestructibleObjectForm

// @f4 0x14013e430
namespace ns_NiTMap_scalar_deleting_dtor_BGSDestructibleObjectForm {
void NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMap_vftable_uint[];
extern const void* const NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UnsignedInt; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UnsignedInt(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_vftable_uint;
    NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint;
    NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_scalar_deleting_dtor_BGSDestructibleObjectForm

// @f4 0x14013e4b0
namespace ns_NiTMapBase_scalar_deleting_dtor_BGSDestructibleObjectForm {
class TESObjectREFR;
template <uint32_t IndexBits, uint32_t AgeBits> class BSUntypedPointerHandle;
template <class Object, class Handle> class BSPointerHandle;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(void* map);
void NiFree_NiMemoryDefines(void* buckets);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    virtual ~NiTMapBase()
    {
        NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(this);
        NiFree_NiMemoryDefines(buckets);
    }

private:
    uint32_t bucketCount;
    uint32_t itemCount;
    NiTMapItem<Key, Value>** buckets;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
typedef NiTMapItem<ReferenceHandle, uint32_t> ReferenceMapItem;
typedef NiTMapBase<DFALL<ReferenceMapItem>, ReferenceHandle, uint32_t> ReferenceMap;

ReferenceMap* NiTMapBase_scalar_deleting_dtor_BSPointerHandle(ReferenceMap* map, uint32_t flags)
{
    map->ReferenceMap::~ReferenceMap();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, map, false);
    }
    return map;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_BGSDestructibleObjectForm

// @f4 0x14013e520
namespace ns_BGSDestructibleObjectForm_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char BGSDestructibleObjectForm_vftable[];
    extern char BaseFormComponent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void BGSDestructibleObjectForm_ClearDataComponent(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSDestructibleObjectForm_scalar_deleting_dtor {
    void* vptr;

    BGSDestructibleObjectForm_scalar_deleting_dtor(int flag);
};

BGSDestructibleObjectForm_scalar_deleting_dtor::BGSDestructibleObjectForm_scalar_deleting_dtor(int flag)
{
    vptr = BGSDestructibleObjectForm_vftable;
    BGSDestructibleObjectForm_ClearDataComponent(this);
    vptr = BaseFormComponent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_BGSDestructibleObjectForm_scalar_deleting_dtor

// @f4 0x14013e590
namespace ns_DestructibleObjectData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void DestructibleObjectData_dtor(void* object);

void* DestructibleObjectData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    DestructibleObjectData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_DestructibleObjectData_scalar_deleting_dtor

// @f4 0x14013e5f0
namespace ns_DestructibleObjectStage_scalar_deleting_dtor {
struct DestructibleObjectStage;
struct BGSModelMaterialSwap;

struct DestructibleObjectStage
{
    uint8_t pad0[0x20];
    BGSModelMaterialSwap* pReplacementModel; // +0x20
    unsigned char m28; // +0x28
};

struct BGSModelMaterialSwap
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* DestructibleObjectStage_scalar_deleting_dtor(DestructibleObjectStage* apArg1, int apArg2)
{
    if (apArg1->pReplacementModel != 0)
    {
        apArg1->pReplacementModel->vf0(1);
    }
    BSFixedString_dtor(&apArg1->m28);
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
}   // namespace ns_DestructibleObjectStage_scalar_deleting_dtor

// @f4 0x14013e6a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add {
struct NiNode;  // NiNode

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NiNode_BSTArrayHeapAllocator_Add(NiNode* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NiNodePtrArray::BSTArray_NiNode_BSTArrayHeapAllocator_Add(NiNode* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NiNode*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiNode**>(data)[index]) NiNode*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add

// @f4 0x14013e700  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiNode;  // NiNode

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiNode*));
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14013e740  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSExplosion {
struct BSTTupleBGSExplosionFloat;  // BSTTuple<BGSExplosion*,float>
class ScrapHeap;

// BSTArray<BSTTuple<BGSExplosion*,float>, BSScrapArrayAllocator>
struct BSTTupleBGSExplosionFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSExplosionFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSExplosion*,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSExplosion

// @f4 0x14013e780  gamebryo/corelibs/nimain/nitdefaultallocator.h:30
namespace ns_DFALL_Allocate_uint {
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t alignment, uint32_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* DFALL_Allocate(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    uint32_t r9 = 0;
    uint32_t r8 = 0;
    uint32_t size = r9 + 0x10;
    void* result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, r8, 0);

    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8) = 0;
        return result;
    }
    return nullptr;
}
}   // namespace ns_DFALL_Allocate_uint

// @f4 0x14013e7d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Clear {
struct NiNode;  // NiNode

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiNodePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Clear

// @f4 0x14013e800  gamebryo/corelibs/nimain/nitmapbase.inl:197
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint()
{
}

// @f4 0x14013e810  shared/formcomponents/BGSDestructibleObjectForm.h:338
namespace ns_BGSDestructibleObjectForm_CreateData {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class QueuedFile;
struct DestructibleObjectData
{
    DestructibleObjectData() throw() : a(0), b(0), c(0), d(0), e(0), f(0) {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    uint32_t a;         // 0x00
    uint16_t b;         // 0x04
    void* c;            // 0x08
    void* d;            // 0x10
    uint32_t e;         // 0x18
    QueuedFile* f;            // 0x20
};

class BGSDestructibleObjectForm
{
public:
    void BGSDestructibleObjectForm_CreateData();

    char pad00[8];
    DestructibleObjectData* pData;     // 0x08
};

void BGSDestructibleObjectForm::BGSDestructibleObjectForm_CreateData()
{
    if (!pData)
        pData = new DestructibleObjectData();
}
}   // namespace ns_BGSDestructibleObjectForm_CreateData

// @f4 0x14013e890  gamebryo/corelibs/nimain/nitdefaultallocator.h:34
namespace ns_DFALL_Deallocate_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void DFALL_Deallocate_uint(void*, void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_DFALL_Deallocate_uint

// @f4 0x14013e8d0  gamebryo/corelibs/nimain/nitmap.inl:33
namespace ns_NiTMap_DeleteItem_uint {
struct MemoryManager;
struct AllocationOwner;

struct AllocationBlock
{
    void* data;
    uint32_t capacity;
    uint32_t count;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void NiTMap_DeleteItem_uint(AllocationOwner*, AllocationBlock* pkItem)
{
    pkItem->count = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkItem, false);
}
}   // namespace ns_NiTMap_DeleteItem_uint

// @f4 0x14013e960  bscore/BSTArray.inl:481
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_GetAt {
// BSTArray_NiNode_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiNode_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiNode_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_GetAt

// @f4 0x14013e970  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSFixedString_NiControllerSequence {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence(void*);

void BSTHashMapBase_GetAt_BSFixedString_NiControllerSequence(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_NiControllerSequence

// @f4 0x14013e980  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm_2

// @f4 0x14013e9e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence

// @f4 0x14013eb60  gamebryo/corelibs/nimain/nitmapbase.inl:214
namespace ns_NiTMapBase_GetNext_TESObjectREFR {
// Reference: saved FNV bscriticalsection_console.inl iterator-advance body; misleading lock names not adopted. Target hash callback takes a temporary key reference.
struct Node {Node* next;unsigned key,value;unsigned GetKey()const{return key;}};
struct Map {virtual void slot0();virtual unsigned Hash(const unsigned&);unsigned bucketCount,fieldc;Node** buckets;void NiTMapBase_GetNext_TESObjectREFR(Node**,unsigned*,unsigned*);};
void Map::NiTMapBase_GetNext_TESObjectREFR(Node** pos,unsigned* key,unsigned* val){unsigned index;Node* current=*pos;*key=current->GetKey();*val=current->value;if(current->next){*pos=current->next;}else{index=Hash(current->GetKey());++index;for(;index<bucketCount;++index){current=buckets[index];if(current){*pos=current;return;}}*pos=0;}}
}   // namespace ns_NiTMapBase_GetNext_TESObjectREFR

// @f4 0x14013ec10  gamebryo/corelibs/nianimation/NiControllerManager.inl:23
namespace ns_NiControllerManager_GetSequenceByName {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x78];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& kName)
{
    void* value = 0;
    Entry* e = table->table.find(kName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_NiControllerManager_GetSequenceByName

// @f4 0x14013ed10  gamebryo/corelibs/nimain/nitmapbase.inl:181
namespace ns_NiTMapBase_IsKeysEqual_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
struct Self {
    int value;
};

// src: reasoned — compare the dwords behind the two pointer arguments
bool NiTMapBase_IsKeysEqual_TESObjectREFR(void* self, Self* key1, Self* key2)
{
    return key1->value == key2->value;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x14013ed20  gamebryo/corelibs/nimain/nitmapbase.inl:171
namespace ns_NiTMapBase_KeyToHashIndex_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
struct HashTable {
    uint64_t m_flags;
    uint32_t capacity;
};

// NiTMapBase_KeyToHashIndex_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint: maps the key behind a pointer to a bucket index.  src: reasoned name (placeholder kept)
uint32_t NiTMapBase_KeyToHashIndex_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(HashTable* table, const uint32_t* key)
{
    return (uint32_t)((uint64_t)*key % table->capacity);
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x14013ed30  bscore/bsautolock.h:44
namespace ns_BSAutoLockDefaultPolicy_BSCriticalSection_Lock {
extern void (*imp_EnterCriticalSection)(void);

void BSAutoLockDefaultPolicy_BSCriticalSection_Lock(void)
{
    imp_EnterCriticalSection();
    return;
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSCriticalSection_Lock

// @f4 0x14013ed40  bscore/win32/bscriticalsection_win32.inl:47
namespace ns_BSCriticalSection_Lock {
extern void (*imp_EnterCriticalSection)(void);

void BSCriticalSection_Lock(void)
{
    imp_EnterCriticalSection();
    return;
}
}   // namespace ns_BSCriticalSection_Lock

// @f4 0x14013ed50  gamebryo/corelibs/nimain/nitmap.inl:26
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t alignment, uint32_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* NiTMap_NewItem(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    uint32_t r9 = 0;
    uint32_t r8 = 0;
    uint32_t size = r9 + 0x10;
    void* result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, r8, 0);

    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8) = 0;
        return result;
    }
    return nullptr;
}

// @f4 0x14013ee70  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void KeyToHashIndex();
    virtual void IsKeysEqual();
    virtual void SetValue();
    virtual void ClearValue(MapEntry*);
    virtual void NewItem();
    virtual void DeleteItem(MapEntry*);

    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    int m_kAllocator_m_uiCount;

    void __thiscall RemoveAll();
};
void __thiscall PointerMap::RemoveAll()
{
    unsigned int index;

    for (index = 0; index < this->m_uiHashSize; ++index)
    {
        while (this->m_ppkHashTable[index] != 0)
        {
            MapEntry* item = this->m_ppkHashTable[index];
            this->m_ppkHashTable[index] = this->m_ppkHashTable[index]->next;
            this->ClearValue(item);
            this->DeleteItem(item);
        }
    }

    this->m_kAllocator_m_uiCount = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x14013ef20  gamebryo/corelibs/nimain/nitmapbase.inl:82
namespace ns_NiTMapBase_RemoveAt_TESObjectREFR {
struct MapKey{unsigned value;MapKey(const MapKey& k):value(k.value){}};
struct RMapItem
{
    RMapItem* m_pkNext;
    MapKey m_key;
};

class RMapBase
{
  public:
    virtual void v00();
    virtual unsigned int KeyToHashIndex(MapKey key);
    virtual bool IsKeysEqual(MapKey key1, MapKey key2);
    virtual void SetValue();
    virtual void ClearValue(RMapItem* pkItem);
    virtual void NewItem();
    virtual void DeleteItem(RMapItem* pkItem);

    unsigned int m_uiHashSize;
    RMapItem** m_ppkHashTable;
    unsigned int m_uiCount;

    bool NiTMapBase_RemoveAt_DFALL(const MapKey& key);
};

bool RMapBase::NiTMapBase_RemoveAt_DFALL(const MapKey& key)

{

    unsigned int uiIndex = KeyToHashIndex(key);

    RMapItem* pkItem = m_ppkHashTable[uiIndex];

    if (pkItem)

    {

        if (IsKeysEqual(key, pkItem->m_key))

        {

            m_ppkHashTable[uiIndex] = pkItem->m_pkNext;

            ClearValue(pkItem);

            DeleteItem(pkItem);

            m_uiCount--;

            return true;

        }

        else

        {

            RMapItem* pkPrev = pkItem;

            RMapItem* pkCurr = pkPrev->m_pkNext;

            while (pkCurr && !IsKeysEqual(key, pkCurr->m_key))

            {

                pkPrev = pkCurr;

                pkCurr = pkCurr->m_pkNext;

            }

            if (pkCurr)

            {

                pkPrev->m_pkNext = pkCurr->m_pkNext;

                ClearValue(pkCurr);

                DeleteItem(pkCurr);

                m_uiCount--;

                return true;

            }

        }

    }

    return false;

}
}   // namespace ns_NiTMapBase_RemoveAt_TESObjectREFR

// @f4 0x14013f040  shared/formcomponents/BGSDestructibleObjectForm.h:339
namespace ns_BGSDestructibleObjectForm_RemoveData {
struct MemoryManager;
struct OwnedRecord;

struct BGSDestructibleObjectForm
{
    const void* dispatch;
    OwnedRecord* pData;
    void RemoveData();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void DestructibleObjectData_dtor(OwnedRecord* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeRecordMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void BGSDestructibleObjectForm::RemoveData()
{
    OwnedRecord* record = pData;
    if (record)
    {
        DestructibleObjectData_dtor(record);
        FreeRecordMemory(record);
    }
    pData = 0;
}
}   // namespace ns_BGSDestructibleObjectForm_RemoveData

// @f4 0x14013f0e0  gamebryo/corelibs/nimain/nitmapbase.inl:53
namespace ns_NiTMapBase_SetAt_TESObjectREFR {
struct Key {
    uint32_t id;
    Key(const Key& other) : id(other.id) {}
};

struct Node {
    Node* next;
    Key key;
    uint32_t value;
};

struct HashMapBase {
    virtual void Vfunc0();
    virtual uint32_t Hash(Key key);
    virtual bool Equals(Key a, Key b);
    virtual void ConstructNode(Node* node, Key key, uint32_t value);
    virtual void ClearValue();
    virtual Node* AllocateNode();

    void Insert(const Key* key, uint32_t value);

    char pad[8];
    Node** buckets;
    uint32_t count;
};

void HashMapBase::Insert(const Key* key, uint32_t val)
{
    uint32_t hash = Hash(*key);
    Node* node = buckets[hash];
    while (node) {
        if (Equals(*key, node->key)) {
            node->value = val;
            return;
        }
        node = node->next;
    }
    Node* fresh = AllocateNode();
    ConstructNode(fresh, *key, val);
    fresh->next = buckets[hash];
    buckets[hash] = fresh;
    ++count;
}
}   // namespace ns_NiTMapBase_SetAt_TESObjectREFR

// @f4 0x14013f240  gamebryo/corelibs/nimain/nitmapbase.inl:189
namespace ns_NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
// A 32-bit id (copied by its own constructor).
struct NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Id
{
    NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Id& operator=(const NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Id& o) { value = o.value; return *this; }
    uint32_t value;
};

struct NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Pair
{
    uint64_t unk00;
    NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Id first; // 0x08
    uint32_t second; // 0x0c
};

// Reasoned: a setter that does not use its own state.
struct NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Writer
{
    void NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Pair* pair, const NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Id& first, uint32_t second);
};

void NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Writer::NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Pair* pkItem, const NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint_Id& key, uint32_t val)
{
    pkItem->first = key;
    pkItem->second = val;
}
}   // namespace ns_NiTMapBase_SetValue_DFALL_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x14013f250  game/ai/combat/Explosion.h:332
namespace ns_Explosion_SetWeaponSource {
struct Explosion;

struct Explosion
{
    uint8_t pad0[0x5b0];
    unsigned char m8; // +0x8
    void SetWeaponSource();
};

void BGSObjectInstance_operator_assign(void*);

void Explosion::SetWeaponSource()
{
    BGSObjectInstance_operator_assign(&m8);
}
}   // namespace ns_Explosion_SetWeaponSource

// @f4 0x14013f260  gamebryo/corelibs/nimain/NiMatrix3.h:119
#pragma push_macro("NDEBUG")
namespace ns_NiMatrix3_Transpose_BGSDestructibleObjectForm {
#define NDEBUG

extern const __m128 DirectX_g_XMIdentityR3; // DirectXMath identity row 3


// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
    NiPoint4 m_pEntry[3];
public:
    explicit NiMatrix3(const DirectX::XMMATRIX& input)
    {
        _mm_store_ps(m_pEntry[0].m_pt, input.r[0]);
        _mm_store_ps(m_pEntry[1].m_pt, input.r[1]);
        _mm_store_ps(m_pEntry[2].m_pt, input.r[2]);
    }
    NiMatrix3 Transpose() const;
};

// src: PC_PDB_2019 0x14013f260
NiMatrix3 NiMatrix3::Transpose() const
{
    const __m128 first = _mm_load_ps(m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(m_pEntry[1].m_pt);
    const __m128 third = _mm_load_ps(m_pEntry[2].m_pt);
    const __m128 identity = DirectX_g_XMIdentityR3;
    const __m128 lowXY = _mm_shuffle_ps(first, second, 0x44);
    const __m128 highXY = _mm_shuffle_ps(first, second, 0xee);
    const __m128 lowZW = _mm_shuffle_ps(third, identity, 0x44);
    const __m128 highZW = _mm_shuffle_ps(third, identity, 0xee);
    return NiMatrix3(DirectX::XMMATRIX(
        _mm_shuffle_ps(lowXY, lowZW, 0x88),
        _mm_shuffle_ps(lowXY, lowZW, 0xdd),
        _mm_shuffle_ps(highXY, highZW, 0x88),
        identity));
}
}   // namespace ns_NiMatrix3_Transpose_BGSDestructibleObjectForm
#pragma pop_macro("NDEBUG")

// @f4 0x14013f2c0  gamebryo/corelibs/nimain/NiMatrix3.inl:383
extern const __m128 DirectX_g_XMIdentityR3; // DirectXMath identity row 3


// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
    NiPoint4 m_pEntry[3];
public:
    NiMatrix3& Transpose(NiMatrix3& arTrans) const;
};

// src: PC_PDB_2019 0x14013f2c0
NiMatrix3& NiMatrix3::Transpose(NiMatrix3& arTrans) const
{
    const __m128 first = _mm_load_ps(m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(m_pEntry[1].m_pt);
    const __m128 third = _mm_load_ps(m_pEntry[2].m_pt);
    const __m128 identity = DirectX_g_XMIdentityR3;
    const __m128 lowXY = _mm_shuffle_ps(first, second, 0x44);
    const __m128 highXY = _mm_shuffle_ps(first, second, 0xee);
    const __m128 lowZW = _mm_shuffle_ps(third, identity, 0x44);
    const __m128 highZW = _mm_shuffle_ps(third, identity, 0xee);
    _mm_store_ps(arTrans.m_pEntry[0].m_pt, _mm_shuffle_ps(lowXY, lowZW, 0x88));
    _mm_store_ps(arTrans.m_pEntry[1].m_pt, _mm_shuffle_ps(lowXY, lowZW, 0xdd));
    _mm_store_ps(arTrans.m_pEntry[2].m_pt, _mm_shuffle_ps(highXY, highZW, 0x88));
    return arTrans;
}

// @f4 0x1429aa960  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm

// @f4 0x1429aa990  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDestructibleObjectForm {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDestructibleObjectForm(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDestructibleObjectForm

// @f4 0x1429aa9a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDestructibleObjectForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDestructibleObjectForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDestructibleObjectForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDestructibleObjectForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDestructibleObjectForm

// @f4 0x1429aa9b0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDestructibleObjectForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDestructibleObjectForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDestructibleObjectForm);
}

// @f4 0x1429aa9c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDestructibleObjectForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDestructibleObjectForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDestructibleObjectForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDestructibleObjectForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDestructibleObjectForm

// @f4 0x1429aa9d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDestructibleObjectForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDestructibleObjectForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDestructibleObjectForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDestructibleObjectForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDestructibleObjectForm

// @f4 0x1429aa9e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDestructibleObjectForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDestructibleObjectForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDestructibleObjectForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDestructibleObjectForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDestructibleObjectForm

// @f4 0x1429aa9f0  bscore/bscoremath.h:47
extern float DEG_1_BGSDestructibleObjectForm;
extern float DEG_15_BGSDestructibleObjectForm;

// Derives one global setting from another at startup.
void init_DEG_15_BGSDestructibleObjectForm()
{
    DEG_15_BGSDestructibleObjectForm = DEG_1_BGSDestructibleObjectForm * 15.0f;
}

// @f4 0x1429aaa10  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSDestructibleObjectForm {
extern float DEG_TO_RAD_BGSDestructibleObjectForm;
extern float DEG_1_BGSDestructibleObjectForm;

void init_DEG_1_BGSDestructibleObjectForm()
{
    DEG_1_BGSDestructibleObjectForm = DEG_TO_RAD_BGSDestructibleObjectForm;
}
}   // namespace ns_init_DEG_1_BGSDestructibleObjectForm

// @f4 0x1429aaa30  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDestructibleObjectForm {
extern unsigned char EmptyIdentifierSC_BGSDestructibleObjectForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDestructibleObjectForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSDestructibleObjectForm, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDestructibleObjectForm

// @f4 0x1429aaa40  shared/formcomponents/BGSDestructibleObjectForm.cpp:148
namespace ns_init_Destructible_PreloadedModelLock {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* lpCriticalSection);

void atexit_atonexit(void* destructor);

extern unsigned char Destructible_PreloadedModelLock[];
extern unsigned char atexit_Destructible_PreloadedModelLock[];

void init_Destructible_PreloadedModelLock()
{
    InitializeCriticalSection(Destructible_PreloadedModelLock);
    atexit_atonexit(atexit_Destructible_PreloadedModelLock);
}
}   // namespace ns_init_Destructible_PreloadedModelLock

// @f4 0x1429aaa70  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSDestructibleObjectForm;
extern float fBS2HkScaleSC_BGSDestructibleObjectForm;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSDestructibleObjectForm()
{
    fBS2HkScaleSC_BGSDestructibleObjectForm = 1.0f / fHk2BSScaleSC_BGSDestructibleObjectForm;
}

// @f4 0x1429aaa90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm {
extern float DEG_15_BGSDestructibleObjectForm;
extern float fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm()
{
    fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm = DEG_15_BGSDestructibleObjectForm;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm

// @f4 0x1429aaab0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSDestructibleObjectForm {
extern float DEG_1_BGSDestructibleObjectForm;
extern float fSmallAngleS_BGSDestructibleObjectForm;

void init_Movement_Constants_fSmallAngleS_BGSDestructibleObjectForm()
{
    fSmallAngleS_BGSDestructibleObjectForm = DEG_1_BGSDestructibleObjectForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSDestructibleObjectForm

// @f4 0x1429aaad0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDestructibleObjectForm {
extern float DEG_1_BGSDestructibleObjectForm;
extern float fSmallAngleSpeedS_BGSDestructibleObjectForm;

void init_Movement_Constants_fSmallAngleSpeedS_BGSDestructibleObjectForm()
{
    fSmallAngleSpeedS_BGSDestructibleObjectForm = DEG_1_BGSDestructibleObjectForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDestructibleObjectForm

// @f4 0x1429aaaf0  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_BGSDestructibleObjectForm;
extern "C" float vBS2HkScaleSC_BGSDestructibleObjectForm;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSDestructibleObjectForm;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSDestructibleObjectForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSDestructibleObjectForm()
{
    float v = fBS2HkScaleSC_BGSDestructibleObjectForm;
    vBS2HkScaleSC_BGSDestructibleObjectForm = v;
    vBS2HkScaleSC_m128_f32_1_BGSDestructibleObjectForm = v;
    vBS2HkScaleSC_m128_f32_2_BGSDestructibleObjectForm = v;
}

// @f4 0x1429aab20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDestructibleObjectForm {
extern "C" float fHk2BSScaleSC_BGSDestructibleObjectForm;
extern "C" float vHk2BSScaleSC_BGSDestructibleObjectForm;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSDestructibleObjectForm;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSDestructibleObjectForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSDestructibleObjectForm()
{
    float v = fHk2BSScaleSC_BGSDestructibleObjectForm;
    vHk2BSScaleSC_BGSDestructibleObjectForm = v;
    vHk2BSScaleSC_m128_f32_1_BGSDestructibleObjectForm = v;
    vHk2BSScaleSC_m128_f32_2_BGSDestructibleObjectForm = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDestructibleObjectForm

// @f4 0x142b571a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm

// @f4 0x142b57200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDestructibleObjectForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDestructibleObjectForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDestructibleObjectForm

// @f4 0x142b57210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDestructibleObjectForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDestructibleObjectForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDestructibleObjectForm

// @f4 0x142b57220
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDestructibleObjectForm()
{
}

// @f4 0x142b57230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDestructibleObjectForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDestructibleObjectForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDestructibleObjectForm

// @f4 0x142b57240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDestructibleObjectForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDestructibleObjectForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDestructibleObjectForm

// @f4 0x142b57250
namespace ns_atexit_Destructible_QDestructibleObjects_DestructibleObjects {
// The map class's two vtables, kept as data because the template classes are
// not re-created here.  src: RTTI (NiTMap and NiTMapBase vtables)
extern char NiTMap_vftable_uint[];
extern char NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint[];

// Walks the bucket chains of a map and releases every entry through the
// key and value cleanup slots, then clears the item count.
// src: reasoned name (NiTMapBase entry clearing)
void NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(void* map);

// Returns a block to the engine heap.  src: reasoned name
void NiFree_NiMemoryDefines(void* block);

// The storage of one global handle map: vtable, bucket count, bucket array and
// item count.  src: reasoned name (layout read from the code)
struct HandleMapStorage {
    void* vftable;          // +0x00
    uint32_t bucketCount;   // +0x08
    uint32_t unk0c;         // +0x0c
    void* buckets;          // +0x10
    uint32_t itemCount;     // +0x18
};

extern HandleMapStorage DestructibleObjects;  // src: reasoned name (global handle map)

// Tears the global handle map down: clears the entries at both class levels and
// frees the bucket array.
void atexit_Destructible_QDestructibleObjects_DestructibleObjects()
{
    DestructibleObjects.vftable = &NiTMap_vftable_uint;
    NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(&DestructibleObjects);
    DestructibleObjects.vftable = &NiTMapBase_vftable_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint;
    NiTMapBase_RemoveAll_DFALL_NiTMapItem_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(&DestructibleObjects);
    NiFree_NiMemoryDefines(DestructibleObjects.buckets);
}
}   // namespace ns_atexit_Destructible_QDestructibleObjects_DestructibleObjects

// @f4 0x142b572a0
namespace ns_atexit_Destructible_PreloadedModelLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION Destructible_PreloadedModelLock;

void atexit_Destructible_PreloadedModelLock()
{
    DeleteCriticalSection(&Destructible_PreloadedModelLock);
}
}   // namespace ns_atexit_Destructible_PreloadedModelLock
