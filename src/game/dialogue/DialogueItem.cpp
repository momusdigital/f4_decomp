// Functions of game/dialogue/DialogueItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "TESForm.h"
#include <stdio.h>
#include <stdarg.h>
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "types/TESTopicInfo.h"
#include "types/TESTopic.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/DialogueResponse.h"
#include "enums/BSContainer.h"

// @f4 0x140ca07d0  game/dialogue/DialogueItem.cpp:41
namespace ns_DialogueItem_ctor {
// Default constructor of a query object: it initialises the two sub-objects,
// marks the index invalid and clears the four stored pointers and the trailing
// small fields.  src: reasoned name
class TESQuest;
struct DialogueItem
{
    void* lResponses_pBuffer;          // 0x00
    uint32_t lResponses_iAllocSize;       // 0x08
    unsigned char pad0c[4];
    uint32_t lResponses_iSize;        // 0x10
    unsigned char pad14[4];
    TESTopicInfo* pInfo;         // 0x18
    TESTopic* pTopic;         // 0x20
    TESQuest* pQuest;         // 0x28
    TESObjectREFR* pSpeaker;         // 0x30
    int32_t CurrentResponse;        // 0x38
    uint16_t flags;       // 0x3c
    uint8_t bSubtitle;    // 0x3e
};

extern "C" void BSTArrayHeapAllocator_ctor(DialogueItem* self);
extern "C" void BSTArrayBase_ctor(uint32_t* kind);

extern "C" void* DialogueItem_ctor(DialogueItem* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->lResponses_iSize);
    self->CurrentResponse = -1;
    self->pInfo = 0;
    self->pTopic = 0;
    self->pQuest = 0;
    self->pSpeaker = 0;
    self->flags = 0;
    self->bSubtitle = 0;
    return self;
}
}   // namespace ns_DialogueItem_ctor

// @f4 0x140ca0820  game/dialogue/DialogueItem.cpp:54
namespace ns_DialogueItem_ctor_TESQuest {
struct DialogueItem;
struct Object3;

class TESQuest;
struct DialogueItem
{
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
    uint8_t pad14[0x4];
    void* pInfo;
    void* pTopic;
    void* pQuest;
    void* pSpeaker;
    unsigned int CurrentResponse;
    unsigned char bEndResponse;
    unsigned char bCanSkip;
    unsigned char bSubtitle;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj70
{
    void* m0;
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* ResponseListWrapper_ClearResponseList(void*);
void* TESTopicInfo_CloneResponseList(void*, void*);
void* DialogueResponse_ctor_TESTopic(void*, void*, void*, void*, void*, void*);

void* DialogueItem_ctor_TESQuest(DialogueItem* apThis, TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker)
{
    StackObj70 lResponseList;
    StackObj30 functor;
    BSTArrayHeapAllocator_ctor(apThis);
    BSTArrayBase_ctor(&apThis->size);
    apThis->CurrentResponse = 0xffffffff;
    apThis->pInfo = 0;
    apThis->pTopic = 0;
    apThis->pQuest = 0;
    apThis->pSpeaker = 0;
    apThis->bEndResponse = 0;
    apThis->bCanSkip = 0;
    apThis->bSubtitle = 0;
    if (apTopic != 0 && apInfo != 0 && apQuest != 0)
    {
        apThis->pInfo = apInfo;
        apThis->pTopic = apTopic;
        apThis->pSpeaker = apSpeaker;
        apThis->pQuest = apQuest;
        lResponseList.m0 = 0;
        TESTopicInfo_CloneResponseList(apInfo, &lResponseList);
        Object3* cur = (Object3*)lResponseList.m0;
        if (lResponseList.m0 != 0)
        {
            do
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                void* result5 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0);
                void* tESTopic;
                if (result5 != 0)
                {
                    tESTopic = DialogueResponse_ctor_TESTopic(result5, apThis->pTopic, apInfo, apSpeaker, cur, apQuest);
                }
                else
                {
                    tESTopic = 0;
                }
                functor.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.m8 = apThis;
                auto t1 = apThis->capacity;
                int idx = BSTArrayBase_AddUninitialized(&apThis->size, &functor, t1, 8);
                functor.m0 = &BSTArrayBase_IAllocatorFunctor_vftable;
                if (idx != -1)
                {
                    unsigned int pos = (unsigned int)idx;
                    void** slot = &((void**)apThis->data)[pos];
                    if (slot != 0)
                    {
                        *slot = tESTopic;
                    }
                }
                cur = (Object3*)cur->m8;
            } while (cur != 0);
        }
        if (apThis->size != 0)
        {
            apThis->CurrentResponse = 0;
        }
        ResponseListWrapper_ClearResponseList(&lResponseList);
    }
    return apThis;
}
}   // namespace ns_DialogueItem_ctor_TESQuest

// @f4 0x140ca09d0  game/dialogue/DialogueItem.cpp:109
namespace ns_DialogueItem_ctor_2 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* p);

struct Array {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct Obj {
    Array arr;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    volatile int32_t f38;
    uint8_t f3c;
    uint8_t f3d;
    uint8_t f3e;

    Obj& assign(Obj& other);
};

static inline void swap32(uint32_t& a, uint32_t& b)
{
    uint32_t t = a;
    a = b;
    b = t;
}

static inline void swapPtr(void*& a, void*& b)
{
    void* t = a;
    a = b;
    b = t;
}

Obj& Obj::assign(Obj& aRhs)
{
    BSTArrayHeapAllocator_ctor(&arr.alloc);
    BSTArrayBase_ctor(&arr.base);
    f18 = aRhs.f18;
    f20 = aRhs.f20;
    f28 = aRhs.f28;
    f30 = aRhs.f30;
    f38 = aRhs.f38;
    f3c = aRhs.f3c;
    f3d = aRhs.f3d;
    f3e = aRhs.f3e;

    swap32(arr.base.size, aRhs.arr.base.size);
    swap32(arr.alloc.capacity, aRhs.arr.alloc.capacity);
    swapPtr(arr.alloc.data, aRhs.arr.alloc.data);

    aRhs.f18 = 0;
    aRhs.f20 = 0;
    aRhs.f28 = 0;
    aRhs.f3c = 0;
    aRhs.f3d = 0;
    aRhs.f3e = 0;
    aRhs.f38 = -1;

    return *this;
}
}   // namespace ns_DialogueItem_ctor_2

// @f4 0x140ca0a90  game/dialogue/DialogueItem.cpp:135
namespace ns_DialogueItem_dtor {
extern "C" void ClearArray_DialogueResponse_BSTArrayHeapAllocator(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct DialogueItem {
    BSTArrayHeapAllocator allocator;
    uint32_t lResponses_iSize;
    uint32_t unk14;
    BSTArrayBase base;
};

extern "C" void DialogueItem_dtor(DialogueItem* self)
{
    ClearArray_DialogueResponse_BSTArrayHeapAllocator(self, 1);
    if (self->allocator.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&self->allocator);
        self->lResponses_iSize = 0;
    }
    BSTArrayBase_dtor(&self->lResponses_iSize);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_DialogueItem_dtor

// @f4 0x140ca0ae0  game/dialogue/DialogueItem.cpp:122
struct Record {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t unk3d;
    uint8_t unk3e;
};

template <class T>
static inline void Swap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

Record* DialogueItem_operator_assign(Record* self, Record* other)
{
    Swap(other->unk10, self->unk10);
    Swap(other->unk08, self->unk08);
    Swap(other->unk00, self->unk00);
    Swap(other->unk18, self->unk18);
    Swap(other->unk20, self->unk20);
    Swap(other->unk28, self->unk28);
    Swap(other->unk30, self->unk30);
    Swap(other->unk38, self->unk38);
    Swap(other->unk3c, self->unk3c);
    Swap(other->unk3d, self->unk3d);
    Swap(other->unk3e, self->unk3e);
    return self;
}

// @f4 0x140ca0ba0  game/dialogue/DialogueItem.cpp:140
struct Iter {
    void** data; char pad[8]; unsigned int count; char pad2[0x24]; unsigned int index;
    bool DialogueItem_FirstResponse();
};
bool Iter::DialogueItem_FirstResponse() {
    index = 0;
    return count != 0 && *data != 0;
}

// @f4 0x140ca0bd0  game/dialogue/DialogueItem.cpp:151
// name: cursor advance

// src: reasoned name (advances a cursor field while it is below a count field, returning whether it did)
bool TryAdvanceIndex(void* self)
{
    uint32_t index = *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x38);
    uint32_t count = *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x10);
    bool advanced = index < count;
    if (advanced) {
        uint32_t next = index + 1;
        *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x38) = next;
        advanced = next < count;
    }
    return advanced;
}

// @f4 0x140ca0c00  game/dialogue/DialogueItem.cpp:146
// Reasoned: whether the cursor (0x38) is before the last item (size at 0x10).
struct DialogueItem_HasNextResponse_List
{
    bool DialogueItem_HasNextResponse() const;

    uint8_t  unk00[0x10];
    uint32_t size;   // 0x10
    uint8_t  unk14[0x24];
    uint32_t cursor; // 0x38
};

bool DialogueItem_HasNextResponse_List::DialogueItem_HasNextResponse() const
{
    if (size && cursor < size - 1)
        return true;
    return false;
}

// @f4 0x140ca0c20  game/dialogue/DialogueItem.cpp:161
// Reasoned: a list with a cursor (data at 0x00, size at 0x10, cursor at 0x38).
struct DialogueItem_GetCurrentResponse_List
{
    void* DialogueItem_GetCurrentResponse() const;

    void**   data;   // 0x00
    uint64_t unk08;
    uint32_t size;   // 0x10
    uint8_t  unk14[0x24];
    uint32_t cursor; // 0x38
};

// The item at the cursor, or NULL past the end.
void* DialogueItem_GetCurrentResponse_List::DialogueItem_GetCurrentResponse() const
{
    if (cursor < size)
        return data[cursor];
    return NULL;
}

// @f4 0x140ca0c40  game/dialogue/DialogueItem.cpp:174
namespace ns_DialogueItem_RunResult {
class TESFileArray;
struct TESObjectREFR
{
    void *field00;
    TESFileArray* SourceFiles;
    void *field10;
    void *field18;
    void *field20;
    uint32_t m_uiRefCount;
};

class TESQuest;
struct DialogueItem
{
    void *lResponses_pBuffer;
    void *field08;
    void *field10;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR *pSpeaker;
    void RunResult(uint32_t action, bool enabled);
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t *id, TESObjectREFR *form);
void TESTopicInfo_RunResult(void *target, uint32_t action, uint32_t *id, bool enabled);

void DialogueItem::RunResult(uint32_t aeScript, bool abMenuWaiting)
{
    if (pInfo) {
        TESObjectREFR *form = pSpeaker;
        uint32_t id;
        if (form && !(form->m_uiRefCount & 0x3ff))
            id = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&id, form);
        TESTopicInfo_RunResult(pInfo, aeScript, &id, abMenuWaiting);
    }
}
}   // namespace ns_DialogueItem_RunResult

// @f4 0x140ca0cc0  game/dialogue/DialogueItem.cpp:180
namespace ns_DialogueItem_RunStartSceneOnEndResult {
struct TESObjectREFR
{
    uint8_t pad00[0x28];
    uint32_t refCount;      // 0x28
};

struct Target;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, TESObjectREFR* ref) throw();
void TESTopicInfo_StartSceneOnEnd(Target* target, uint32_t* handle) throw();

struct DialogueItem
{
    uint8_t pad00[0x18];
    Target* pInfo;   // 0x18
    uint8_t pad20[0x10];
    TESObjectREFR* ref;         // 0x30

    void DialogueItem_RunStartSceneOnEndResult();
};

void DialogueItem::DialogueItem_RunStartSceneOnEndResult()
{
    if (pInfo)
    {
        uint32_t handle;
        if (ref && (ref->refCount & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
        TESTopicInfo_StartSceneOnEnd(pInfo, &handle);
    }
}
}   // namespace ns_DialogueItem_RunStartSceneOnEndResult

// @f4 0x140ca0d30  game/dialogue/DialogueItem.cpp:188
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
    uint8_t unknown014[0x24];
    uint32_t found;
};

void DialogueItem_SetCurrentResponse(SearchArray* array, void* target)
{
    if (target != 0)
    {
        uint32_t count = array->count;
        int index = -1;
        uint32_t i = 0;
        for (; i < count && index == -1; ++i)
        {
            if (array->entries[i] == target)
                index = i;
        }
        if (index != -1)
            array->found = index;
    }
    else
    {
        array->found = 0xffffffff;
    }
}

// @f4 0x140ca0d90  game/dialogue/DialogueItem.cpp:212
struct DialogueItem {
    void** lResponses_pBuffer;
    void* reserved;
    unsigned lResponses_iSize;
    int GetDialogueResponseIndex(DialogueResponse* target);
};

int DialogueItem::GetDialogueResponseIndex(DialogueResponse* target) {
    int found = -1;
    for (unsigned i = 0; i < lResponses_iSize; i++) {
        if (found != -1)
            break;
        if (lResponses_pBuffer[i] == target)
            found = i;
    }
    return found == -1 ? 0 : found;
}

// @f4 0x140ca0e00  game/dialogue/DialogueItem.cpp:205
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x20];
    uint32_t unk34;
    uint32_t unk38;
};

extern "C" bool DialogueItem_QOnLastResponse(TargetStruct* self)
{
    uint32_t val = self->unk10;
    if (val != 0)
    {
        if (self->unk38 == (val - 1))
        {
            return true;
        }
    }

    return false;
}

// @f4 0x140ca0e20  game/dialogue/DialogueItem.cpp:167
// src: reasoned name — the only caller uses this object to decide whether an
// idle/teleport step may run; the layout is its own (non-shared) state block.
struct PredicateState
{
    void** m_ppOwner;          // 0x00
    uint8_t m_auGap08[8];      // 0x08
    uint32_t m_uiFlags10;      // 0x10
    uint8_t m_auGap14[0x24];   // 0x14
    uint32_t m_uiFlags38;      // 0x38
};

bool DialogueItem_QSpeakingFirstResponse(PredicateState* self)
{
    return self->m_uiFlags10 != 0
        && self->m_uiFlags38 == 0
        && *self->m_ppOwner != 0;
}

// @f4 0x140ca0e50  game/dialogue/DialogueItem.cpp:241
// Does nothing (an empty override or callback).
void DialogueItem_LogDialogueItem()
{
}

// @f4 0x140ca0e60  game/dialogue/DialogueItem.cpp:265
namespace ns_DialogueItem_SaveGame {


class TESQuest : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (DialogueResponse)
class DialogueResponse
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (DialogueItem)
class DialogueItem
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BSTArray<DialogueResponse*> lResponses;     // 00
    TESTopicInfo* pInfo;                        // 18
    TESTopic* pTopic;                           // 20
    TESQuest* pQuest;                           // 28
    TESObjectREFR* pSpeaker;                    // 30
    uint32_t CurrentResponse;                   // 38
    bool bEndResponse;                          // 3c
    bool bCanSkip;                              // 3d
    bool bSubtitle;                             // 3e
};

// src: PC_PDB_2019 0x140ca0e60
void DialogueItem::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    const BSTArray<DialogueResponse*>* responses = &lResponses;
    const uint32_t count = responses ? lResponses.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        (*responses)[i]->SaveGame(apSaveGameBuffer);
    int16_t scurrentResponse = CurrentResponse < lResponses.size ? (int16_t)CurrentResponse : -1;
    apSaveGameBuffer->Write(scurrentResponse);
    apSaveGameBuffer->SaveFormID(pInfo, 0);
    apSaveGameBuffer->SaveFormID(pTopic, 0);
    apSaveGameBuffer->SaveFormID(pQuest, 0);
    apSaveGameBuffer->SaveFormID(pSpeaker, 0);
    apSaveGameBuffer->Write(bEndResponse);
}
}   // namespace ns_DialogueItem_SaveGame

// @f4 0x140ca0f70  game/dialogue/DialogueItem.cpp:283
namespace ns_DialogueItem_LoadGame {

extern MemoryManager MemoryManager_Instance_cbuffer;     // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;          // its initialization fence (2 = ready)

// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};



// src: PC_PDB_2019
class TESQuest : public TESForm
{
};


// src: PC_PDB_2019
class DialogueResponse
{
public:
    DialogueResponse* DialogueResponse_ctor();      // DialogueResponse::DialogueResponse (out of line)
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x40];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

// src: PC_PDB_2019
class DialogueItem
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSTArray<DialogueResponse*, BSTArrayHeapAllocator> lResponses;  // 00
    TESTopicInfo* pInfo;                // 18
    TESTopic* pTopic;                   // 20
    TESQuest* pQuest;                   // 28
    TESObjectREFR* pSpeaker;            // 30
    uint32_t CurrentResponse;           // 38
    bool bEndResponse;                  // 3c
    bool bCanSkip;                      // 3d
    bool bSubtitle;                     // 3e
};

// src: PC_PDB_2019 0x140ca0f70
void DialogueItem::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    lResponses.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        DialogueResponse*& rpResponse = lResponses[i];
        void* pMemory = MemoryManagerAccess::Get().Allocate(sizeof(DialogueResponse), 0, false);
        DialogueResponse* pResponse = pMemory ? static_cast<DialogueResponse*>(pMemory)->DialogueResponse_ctor() : 0;
        rpResponse = pResponse;
        pResponse->LoadGame(apLoadGameBuffer);
    }
    int16_t scurrentResponse = -1;
    apLoadGameBuffer->LoadDataEndian(&scurrentResponse, sizeof(scurrentResponse), sizeof(scurrentResponse));
    CurrentResponse = (scurrentResponse != -1 && scurrentResponse < (int16_t)lResponses.size) ? scurrentResponse : (uint32_t)-1;
    uint32_t uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pInfo = dynamic_cast<TESTopicInfo*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pTopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pSpeaker = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bEndResponse, sizeof(bool), sizeof(bool));
}
}   // namespace ns_DialogueItem_LoadGame

// @f4 0x140ca1170  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// DialogueItem_lambda_1bceda6b_operator_call: notify the optional object, then report success.
int DialogueItem_lambda_1bceda6b_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140ca11a0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int DialogueItem_lambda_1bceda6b_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140ca11e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueItem_lambda_fef9c23c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DialogueItem_lambda_fef9c23c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DialogueItem_lambda_fef9c23c_operator_call

// @f4 0x140ca1260  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool DialogueItem_lambda_73dfd410_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x140ca12f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueItem_lambda_792f130f_operator_call {
// The global registering table used by the update path.  src: modding community
extern "C" void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// Registers an object with a table.  src: reasoned name
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* table, void* object);

struct FlagsObject {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;
};

struct ObjectHolder {
    FlagsObject* object;
};

// Registers the object with the global table when its category bits are one of
// the two handled values, then reports the shared flags word was consulted.
bool DialogueItem_lambda_792f130f_operator_call(void* self, ObjectHolder* aHandle)
{
    FlagsObject* object = aHandle->object;
    void* table = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    unsigned int flags = object->flags;
    unsigned int category = flags & 0x70000000u;
    if (category == 0x10000000u || category == 0x20000000u) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB((char*)table + 0x100, object);
        return object->flags || true;
    }
    return true;
}
}   // namespace ns_DialogueItem_lambda_792f130f_operator_call

// @f4 0x140ca1340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueItem_lambda_792f130f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialogueItem_lambda_792f130f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DialogueItem_lambda_792f130f_helper_func_cdecl

// @f4 0x140ca13c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueItem_lambda_9d48eea3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DialogueItem_lambda_9d48eea3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DialogueItem_lambda_9d48eea3_operator_call

// @f4 0x140ca13e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueItem_lambda_9d48eea3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DialogueItem_lambda_9d48eea3_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_DialogueItem_lambda_9d48eea3_helper_func_cdecl

// @f4 0x140ca1460  bscore/bstarrayalg.h:137
namespace ns_ClearArray_DialogueResponse_BSTArrayHeapAllocator {
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct QueuedEntry {
    void BSFixedStringCS_dtor();

    uint8_t unk00[0x18];
    BSFixedString name;
};

struct QueuedEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline QueuedEntry** begin() {
        return size == 0 ? 0 : static_cast<QueuedEntry**>(data);
    }
    __forceinline QueuedEntry** end() {
        return size == 0 ? 0 : static_cast<QueuedEntry**>(data) + size;
    }

    void ClearArray_DialogueResponse_BSTArrayHeapAllocator(bool freeMemory);
};

// Deletes every entry and empties the array.
void QueuedEntryArray::ClearArray_DialogueResponse_BSTArrayHeapAllocator(bool abFreeMemory) {
    QueuedEntry** it = begin();
    QueuedEntry** last = end();
    for (; it != last; ++it) {
        QueuedEntry* entry = *it;
        if (entry) {
            entry->name.~BSFixedString();
            entry->BSFixedStringCS_dtor();
            GetMemoryManager()->Deallocate(entry, false);
        }
    }
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_ClearArray_DialogueResponse_BSTArrayHeapAllocator

// @f4 0x140ca1530  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_DialogueResponse(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140ca1580  bscore/bstarrayalg.h:220
namespace ns_Find_DialogueResponse_BSTArrayHeapAllocator_DialogueResponse {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_DialogueResponse_BSTArrayHeapAllocator_DialogueResponse(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DialogueResponse_BSTArrayHeapAllocator_DialogueResponse

// @f4 0x140ca16a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_DialogueResponse_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_ctor

// @f4 0x140ca16e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_dtor {
struct DialogueResponse;  // DialogueResponse
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DialogueResponse*, BSTArrayHeapAllocator>
struct DialogueResponsePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DialogueResponse_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DialogueResponsePtrArray::BSTArray_DialogueResponse_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_dtor

// @f4 0x140ca1740
extern "C" {
    void BSFixedString_dtor(void* param);
    void BSFixedStringCS_dtor(void* param);
}

void DialogueResponse_dtor(void* param) {
    BSFixedString_dtor((uint8_t*)param + 0x18);
    BSFixedStringCS_dtor(param);
}

// @f4 0x140ca17b0  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_DialogueResponse_operator_call {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSFixedString_dtor(char*);
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSContainer_ArrayElementDeleter_DialogueResponse_operator_call(char* self, char* apThing)
{
    if (apThing != 0) {
        BSFixedString_dtor((apThing + 0x18));
        BSFixedStringCS_dtor(apThing);
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apThing, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_DialogueResponse_operator_call

// @f4 0x140ca1820
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSFixedStringCS_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* DialogueResponse_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 24);
    BSFixedStringCS_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140ca1890  bscore/BSTArray.inl:584
namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_DialogueResponse_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_Add

// @f4 0x140ca18f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_AddUninitialized {
struct DialogueResponse;  // DialogueResponse

// BSTArray<DialogueResponse*, BSTArrayHeapAllocator>
struct DialogueResponsePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DialogueResponsePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(DialogueResponse*));
}
}   // namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140ca1930  bscore/BSTArray.inl:1188
namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_Clear {
struct DialogueResponse;  // DialogueResponse

// BSTArray<DialogueResponse*, BSTArrayHeapAllocator>
struct DialogueResponsePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DialogueResponsePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_Clear

// @f4 0x140ca1980  bscore/BSTArray.inl:380
namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_DialogueResponse_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_SetSize

// @f4 0x142a9a820  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueItem {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueItem();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueItem() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueItem);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueItem

// @f4 0x142a9a850  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DialogueItem()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9a860  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueItem

// @f4 0x142a9a870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueItem

// @f4 0x142a9a880  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DialogueItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DialogueItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DialogueItem, 0);
}

// @f4 0x142bd7190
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

// @f4 0x142bd71f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueItem

// @f4 0x142bd7200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueItem
