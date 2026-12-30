// Functions of shared/tesforms/world/ImageSpaceModifierInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "BSSimpleList.h"
#include <emmintrin.h>
#include <string.h>
#include <new>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "NiBound.h"
#include "NiObject.h"
#include "NiAVObject.h"
#include "shared/TargetStruct.h"
#include "types/ImageSpaceModData.h"
#include "NiPointer.h"
#include "types/ImageSpaceModifierInstance.h"
#include "enums/BSContainer.h"

// @f4 0x140396300  shared/tesforms/world/ImageSpaceModifierInstance.cpp:37
extern float appTimer_fDelta;
extern float appTimer_fRealTimeDelta;

uint32_t ImageSpaceModifierInstance_UpdateAge(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x24);
    if (!((static_cast<uint8_t>((value1 >> 3)) & 1) == 0)) {
        const float value2 = appTimer_fRealTimeDelta;
        const float value3 = *reinterpret_cast<const float*>(self + 0x20);
        *reinterpret_cast<float*>(self + 0x20) = (value2 + value3);
        return (value1 >> 3);
    }
    const float value2 = appTimer_fDelta;
    const float value3 = *reinterpret_cast<const float*>(self + 0x20);
    *reinterpret_cast<float*>(self + 0x20) = (value2 + value3);
    return (value1 >> 3);
}

// @f4 0x140396340  shared/tesforms/world/ImageSpaceModifierInstance.cpp:46
namespace ns_ImageSpaceModifierInstance_Stop {
extern uint64_t tes_2;

void ImageSpaceModifierInstance_Stop(uint64_t apInstance)
{
    const uint64_t value1 = tes_2;
    if ((value1 + 0xa0) == 0) {
        return;
    } else {
        uint64_t loopValue1 = (value1 + 0xa0);
        for (;;) {
            const uint64_t value161 = *reinterpret_cast<const uint64_t*>(loopValue1);
            if (!(value161 != apInstance)) {
                *reinterpret_cast<uint32_t*>(value161 + 0x24) = (*reinterpret_cast<const uint32_t*>(value161 + 0x24) | 16);
            }
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x8);
            loopValue1 = value281;
            if (loopValue1 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace ns_ImageSpaceModifierInstance_Stop

// @f4 0x140396370  shared/tesforms/world/ImageSpaceModifierInstance.cpp:72
namespace ns_ImageSpaceModifierInstanceForm_ctor {
extern "C" void NiObject_ctor(void* self);
extern "C" void* ImageSpaceModifierInstanceForm_vftable;

class TESImageSpaceModifier;
struct ImageSpaceModifierInstanceForm {
    void* vtable;
    uint64_t unk08;
    uint32_t fStrength;
    uint32_t unk14;
    NiAVObject* spTarget_m_pObject;
    void* unk20;
    TESImageSpaceModifier* pImageSpaceMod;
    TESImageSpaceModifier* pLastImageSpaceMod;
    uint32_t fLastStrength;
    uint32_t unk3c;
    NiAVObject* spLastTarget_m_pObject;
    uint32_t fTransitionTime;
    uint32_t unk4c;
};

extern "C" ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_ctor(ImageSpaceModifierInstanceForm* self)
{
    NiObject_ctor(self);
    self->fStrength = 0;
    self->spTarget_m_pObject = nullptr;
    self->vtable = &ImageSpaceModifierInstanceForm_vftable;
    self->unk20 = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->pImageSpaceMod = nullptr;
    self->pLastImageSpaceMod = nullptr;
    self->fLastStrength = 0;
    self->spLastTarget_m_pObject = nullptr;
    self->fTransitionTime = 0;
    return self;
}
}   // namespace ns_ImageSpaceModifierInstanceForm_ctor

// @f4 0x1403963c0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:81
// src: PC_PDB_2019 0x1403963c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TESImageSpaceModifier;

extern char ImageSpaceModifierInstance_vftable[];
extern char ImageSpaceModifierInstanceForm_vftable[];

void* NiObject_ctor(void* self);

class ImageSpaceModifierInstanceForm
{
public:
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier*, float, NiAVObject*);

    uint8_t base00[0x10];   // NiObject (constructor 0x141b94ee0)
    float fStrength;   // 10
    uint8_t pad14[0x4];
    void* spTarget_m_pObject;   // 18
    uint64_t unk20;   // 20
    TESImageSpaceModifier* pImageSpaceMod;   // 28
    TESImageSpaceModifier* pLastImageSpaceMod;   // 30
    float fLastStrength;   // 38
    struct { uint64_t unk00; } spLastTarget;   // 40 NiPointer<NiAVObject>
    float fTransitionTime;   // 48
};

ImageSpaceModifierInstanceForm::ImageSpaceModifierInstanceForm(TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget)
{
    NiObject_ctor(this);
    fStrength = afStrength;
    *(void**)this = ImageSpaceModifierInstance_vftable;
    (&spTarget_m_pObject)[0] = apTarget;
    if (apTarget) {
        _InterlockedIncrement((long*)((uint8_t*)apTarget + 0x8));
    }
    pImageSpaceMod = apMod;
    unk20 = 0;
    *(void**)this = ImageSpaceModifierInstanceForm_vftable;
    pLastImageSpaceMod = 0;
    fLastStrength = 0.0f;
    (&spLastTarget.unk00)[0] = 0;
    fTransitionTime = 0.0f;
}

// @f4 0x140396520  shared/tesforms/world/ImageSpaceModifierInstance.cpp:104
struct ImageSpaceModifierInstanceForm_IsExpired_Object
{
    uint8_t unk00[0x20];
    float unk20;
    void* unk28;
};

extern "C" void TESImageSpaceModifier_IsExpired(void* rcx, float xmm1);

extern "C" void ImageSpaceModifierInstanceForm_IsExpired(ImageSpaceModifierInstanceForm_IsExpired_Object* rcx)
{
    void* obj = rcx->unk28;

    if (obj != nullptr)
    {
        float val = rcx->unk20;
        TESImageSpaceModifier_IsExpired(obj, val);
    }
}

// @f4 0x140396580  shared/tesforms/world/ImageSpaceModifierInstance.cpp:417
namespace ns_ImageSpaceModifierInstanceForm_PrintInfo {
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);

class TESImageSpaceModifier;
struct ImageSpaceModifierInstanceForm {
    uint8_t unk00[0x10];
    float fStrength;
    uint8_t unk14[0x14];
    TESImageSpaceModifier* pImageSpaceMod;
    TESImageSpaceModifier* pLastImageSpaceMod;
};

extern "C" int ImageSpaceModifierInstanceForm_PrintInfo(ImageSpaceModifierInstanceForm* self, char* apBuffer)
{
    const char* rdi;
    if (self->pLastImageSpaceMod != nullptr) {
        if (self->pImageSpaceMod != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(self->pImageSpaceMod);
            rdi = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(self->pImageSpaceMod);
        } else {
            rdi = "(nullptr)";
        }
        void* p = self->pLastImageSpaceMod;
        void** vtbl2 = *reinterpret_cast<void***>(p);
        const char* r = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(p);
        return BSsprintf_char_uint64(apBuffer, 0x800, "B %s %s", rdi, r);
    }
    if (self->pImageSpaceMod != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self->pImageSpaceMod);
        rdi = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(self->pImageSpaceMod);
    } else {
        rdi = "(nullptr)";
    }
    double d = static_cast<double>(self->fStrength);
    return BSsprintf_char_uint64(apBuffer, 0x800, "%s Str: %1.3f ", rdi, d);
}
}   // namespace ns_ImageSpaceModifierInstanceForm_PrintInfo

// @f4 0x140396630  shared/tesforms/world/ImageSpaceModifierInstance.cpp:398
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    Object4* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    Object2* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    uint8_t pad3c[0x4];
    Object5* m40; // +0x40
    float m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1(Object3*);
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

unsigned char ImageSpaceModifierInstanceForm_StartTransition(Object* apArg1, Object3* apArg2, float apArg3, float apArg4, Object6* apArg5)
{
    unsigned char value9;
    void* value3;
    Object5* value4;
    void* value;
    void* value2;
    void* result;
    Object4* value7;
    void* value6;
    void* result2;
    if (apArg1->m28 == 0 || apArg1->m28->m20 == 0)
    {
        if (!(apArg2 != 0 && apArg2->m20 != 0))
        {
            goto L_41;
        }
    }
    value9 = 0;
    goto L_c3;
    L_41: ;
    apArg1->m30 = apArg1->m28;
    apArg1->m38 = apArg1->m10;
    if ((void*)apArg1->m40 != apArg1->m18)
    {
        value3 = apArg1->m18;
        value4 = apArg1->m40;
        if (apArg1->m18 != 0)
        {
            value = apArg1->m18;
            value2 = apArg1->m40;
            _InterlockedIncrement((long*)&apArg1->m18->m8);
            value3 = value;
            value4 = (Object5*)value2;
        }
        apArg1->m40 = (Object5*)value3;
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (count0 == 0)
            {
                result = value4->vf1(apArg2);
            }
        }
    }
    apArg1->m48 = apArg3;
    (*(float*)&apArg1->m10) = apArg4;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = (Object2*)apArg2;
    if ((void*)apArg1->m18 != apArg5)
    {
        value7 = apArg1->m18;
        if (apArg5 != 0)
        {
            value6 = apArg1->m18;
            _InterlockedIncrement((long*)&apArg5->m8);
            value7 = (Object4*)value6;
        }
        apArg1->m18 = (Object4*)apArg5;
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m8) == 0)
            {
                result2 = value7->vf1();
            }
        }
    }
    value9 = 1;
    L_c3: ;
    return value9;
}

// @f4 0x140396c50  shared/tesforms/world/ImageSpaceModifierInstance.cpp:211
namespace ns_ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier {
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstance {
public:
  struct Methods {
    void *destructor;
    void (*DeleteThis)(ImageSpaceModifierInstance *);
    void *objectMethods[41];
    ImageSpaceModifierInstanceForm *(*GetInstanceForm)(
        ImageSpaceModifierInstance *);
  } *methods;
  long refCount;
  void Release() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      methods->DeleteThis(this);
  }
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
  char instanceState[24];
  TESImageSpaceModifier *pImageSpaceMod;

public:
  static void Stop(TESImageSpaceModifier *apMod);
};
template <class T> struct NiPointer {
  T *ptr;
};
typedef BSSimpleList<NiPointer<ImageSpaceModifierInstance>> InstanceList;
class TES {
public:
  char worldState[160];
  InstanceList modifiers;
};
extern TES *tes_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void *NiPointer_ImageSpaceModifierInstance_operator_assign_TES(void *, void *);
extern void BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(InstanceList *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
// src: PC_PDB_2019 0x140396c50
void ImageSpaceModifierInstanceForm::Stop(TESImageSpaceModifier *apMod) {
  if (!apMod)
    return;
  InstanceList *head = &tes_2->modifiers;
  while (head) {
    ImageSpaceModifierInstance *instance = head->m_item.ptr;
    if (instance && instance->methods->GetInstanceForm(instance) &&
        instance->methods->GetInstanceForm(instance)->pImageSpaceMod == apMod) {
      _InterlockedIncrement(&instance->refCount);
      InstanceList *next = head->m_pkNext;
      if (next || head->m_item.ptr) {
        InstanceList *node = head, *prev = head;
        while (node && node->m_item.ptr != instance) {
          prev = node;
          node = node->m_pkNext;
        }
        if (node) {
          if (node == head) {
            if (next) {
              head->m_pkNext = next->m_pkNext;
              NiPointer_ImageSpaceModifierInstance_operator_assign_TES(&head->m_item, &next->m_item);
              next->m_pkNext = 0;
              BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(next);
              if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
              MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                            next, false);
            } else if (ImageSpaceModifierInstance *old = head->m_item.ptr) {
              head->m_item.ptr = 0;
              old->Release();
            }
          } else {
            prev->m_pkNext = node->m_pkNext;
            node->m_pkNext = 0;
            BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                          node, false);
          }
        }
      }
      instance->Release();
    } else
      head = head->m_pkNext;
  }
}
}   // namespace ns_ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier

// @f4 0x140396df0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:236
namespace ns_ImageSpaceModifierInstanceForm_Stop_BSFixedString {
// addr: 0x140396df0
// src: PC_PDB_2019 0x140396df0
// src: public symbol name, PC_PDB_2019 0x140396df0

// BSFixedString
struct LocalBSFixedString
{
    const char* pData;
};

// TESImageSpaceModifier
class TESImageSpaceModifier
{
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void unused15() = 0;
    virtual void unused16() = 0;
    virtual void unused17() = 0;
    virtual void unused18() = 0;
    virtual void unused19() = 0;
    virtual void unused20() = 0;
    virtual void unused21() = 0;
    virtual void unused22() = 0;
    virtual void unused23() = 0;
    virtual void unused24() = 0;
    virtual void unused25() = 0;
    virtual void unused26() = 0;
    virtual void unused27() = 0;
    virtual void unused28() = 0;
    virtual void unused29() = 0;
    virtual void unused30() = 0;
    virtual void unused31() = 0;
    virtual void unused32() = 0;
    virtual void unused33() = 0;
    virtual void unused34() = 0;
    virtual void unused35() = 0;
    virtual void unused36() = 0;
    virtual void unused37() = 0;
    virtual void unused38() = 0;
    virtual void unused39() = 0;
    virtual void unused40() = 0;
    virtual void unused41() = 0;
    virtual void unused42() = 0;
    virtual void unused43() = 0;
    virtual void unused44() = 0;
    virtual void unused45() = 0;
    virtual void unused46() = 0;
    virtual void unused47() = 0;
    virtual void unused48() = 0;
    virtual void unused49() = 0;
    virtual void unused50() = 0;
    virtual void unused51() = 0;
    virtual void unused52() = 0;
    virtual void unused53() = 0;
    virtual void unused54() = 0;
    virtual void unused55() = 0;
    virtual void unused56() = 0;
    virtual void unused57() = 0;
    // name accessor
    virtual const char* GetName() = 0;
};

// operator==(BSFixedString const&, char const*)
bool operator_eq_BSFixedString_char(LocalBSFixedString const& arLeft, const char* apRight);

// ImageSpaceModifierInstanceForm::Stop(TESImageSpaceModifier*)
void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(TESImageSpaceModifier* apMod);

// BSTArray<TESImageSpaceModifier*>
struct ModArray
{
    TESImageSpaceModifier** pData;
    char pad[8];
    uint32_t uiCount;

    TESImageSpaceModifier** begin() const
    {
        TESImageSpaceModifier** p = nullptr;
        if (uiCount)
            p = pData;
        return p;
    }
    TESImageSpaceModifier** end() const
    {
        if (!uiCount)
            return nullptr;
        return pData + uiCount;
    }
};

// TESDataHandler
struct LocalTESDataHandler
{
    char pad0[0x920];
    ModArray mods;
};

extern LocalTESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// ImageSpaceModifierInstanceForm
class BSFixedString
{
public:
    // Stop(BSFixedString const&)
    static void ImageSpaceModifierInstanceForm_Stop_BSFixedString(LocalBSFixedString const& arIModName);
};

void BSFixedString::ImageSpaceModifierInstanceForm_Stop_BSFixedString(LocalBSFixedString const& arIModName)
{
    LocalTESDataHandler* pData = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    TESImageSpaceModifier* pFound = nullptr;
    ModArray const& mods = pData->mods;
    TESImageSpaceModifier** pFirst = mods.begin();
    TESImageSpaceModifier** pLast = mods.end();
    for (; pFirst != pLast; ++pFirst)
    {
        TESImageSpaceModifier* pMod = *pFirst;
        if (pMod != nullptr)
        {
            const char* pName = pMod->GetName();
            if (operator_eq_BSFixedString_char(arIModName, pName))
            {
                pFound = pMod;
                break;
            }
        }
    }

    ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(pFound);
}
}   // namespace ns_ImageSpaceModifierInstanceForm_Stop_BSFixedString

// @f4 0x140396ea0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:263
extern "C" {
void BSSpinLock_Lock(void* lock, int id);
extern void* ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
extern uint32_t CrossFadeLock;
extern long CrossFadeLock_uiLockCount;
}

void ImageSpaceModifierInstanceForm_SetCrossFadeFromSaveGame(void* object)
{
    BSSpinLock_Lock(&CrossFadeLock, 0);
    long count = CrossFadeLock_uiLockCount;
    ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance = object;
    long remaining = count - 1;
    if (remaining == 0)
    {
        CrossFadeLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&CrossFadeLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&CrossFadeLock_uiLockCount);
    }
}

// @f4 0x140396f00  shared/tesforms/world/ImageSpaceModifierInstance.cpp:269
extern "C" {
void BSSpinLock_Lock(void* lock, int id);
extern void* ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
extern uint32_t CrossFadeLock;
extern long CrossFadeLock_uiLockCount;
}

void ImageSpaceModifierInstanceForm_SetPreviousCrossFadeFromSaveGame(void* object)
{
    BSSpinLock_Lock(&CrossFadeLock, 0);
    long count = CrossFadeLock_uiLockCount;
    ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance = object;
    long remaining = count - 1;
    if (remaining == 0)
    {
        CrossFadeLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&CrossFadeLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&CrossFadeLock_uiLockCount);
    }
}

// @f4 0x140396f60  shared/tesforms/world/ImageSpaceModifierInstance.cpp:282
namespace ns_ImageSpaceModifierInstanceForm_TriggerCrossFade {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};

extern __int64 ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
extern __int64 ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
extern unsigned char ImageSpaceModifierInstanceForm_fCrossFadeDuration[];
extern int ImageSpaceModifierInstanceForm_fCrossFadeAge;
extern unsigned char CrossFadeLock[];
extern unsigned char CrossFadeLock_uiLockCount[];
extern __int64 tes_2;
void BSSpinLock_Lock(__int64, int);
__int64 ImageSpaceModifierInstanceForm_Trigger(__int64, float, int);
void BSSimpleList_NiPointer_ImageSpaceModifierInstance_Remove(__int64, __int64, int, int);

__int64 ImageSpaceModifierInstanceForm_TriggerCrossFade(__int64 apMod, float afFadeDuration, __int64 unused)
{
    __int64 ptr2;
    __int64 ptr3;
    BSSpinLock_Lock((__int64)CrossFadeLock, 0);
    __int64 ptr = ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
    if (ptr != 0) {
        ptr2 = ptr;
        _InterlockedIncrement((long*)(ptr + 8));
        BSSimpleList_NiPointer_ImageSpaceModifierInstance_Remove(tes_2 + 160, (__int64)&ptr2, 0, 0);
        if (ptr2 != 0) {
            if (_InterlockedDecrement((long*)(ptr + 8)) == 0) {
                ptr3 = ptr2;
                *(__int64*)ptr3;
                ((NiRefObject*)ptr3)->DeleteThis();
            }
        }
    }
    __int64 ptr4 = ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
    if (ptr4 != 0) {
        ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance = ptr4;
        *(int*)(ptr4 + 0x24) &= -3;
        *(int*)(ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance + 0x24) |= 4;
    } else {
        ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance = 0;
    }
    __int64 ptr5 = ImageSpaceModifierInstanceForm_Trigger(apMod, (float)0, 0);
    __int64 result = ptr5;
    ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance = ptr5;
    if (ptr5 != 0) {
        *(int*)(ptr5 + 0x24) |= 2;
        result = ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
        *(float*)ImageSpaceModifierInstanceForm_fCrossFadeDuration = afFadeDuration;
    } else {
        *(int*)ImageSpaceModifierInstanceForm_fCrossFadeDuration = 0;
    }
    unsigned int value2 = *(int*)CrossFadeLock_uiLockCount;
    ImageSpaceModifierInstanceForm_fCrossFadeAge = 0;
    if (value2 + -1 == 0) {
        *(int*)CrossFadeLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)(__int64)CrossFadeLock_uiLockCount, (long)0, (long)(int)value2);
        return result;
    }
    _InterlockedDecrement((long*)(__int64)CrossFadeLock_uiLockCount);
    return result;
}
}   // namespace ns_ImageSpaceModifierInstanceForm_TriggerCrossFade

// @f4 0x1403971f0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:365
namespace ns_ImageSpaceModifierInstanceForm_StopCrossFade {
// src: PC_PDB_2019 0x1403971f0 (declaration types; members are read and written at byte offsets)

extern float ImageSpaceModifierInstanceForm_fCrossFadeDuration;
extern float ImageSpaceModifierInstanceForm_fCrossFadeAge;
extern uint64_t ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
extern uint64_t ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
extern uint64_t tes_2;
extern uint8_t CrossFadeLock[];
extern uint8_t CrossFadeLock_uiLockCount[];
void BSSpinLock_Lock(uint8_t*, uint8_t*);
void BSSimpleList_NiPointer_ImageSpaceModifierInstance_Remove(uint64_t, uint8_t*, uint32_t, uint32_t);

void ImageSpaceModifierInstanceForm_StopCrossFade(float afDuration)
{
    uint64_t h10;
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    int32_t interlockedDecrement;
    uint64_t t2;
    uint64_t t3;
    uint32_t t4;
    BSSpinLock_Lock(CrossFadeLock, 0);
    t0 = ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
    ImageSpaceModifierInstanceForm_fCrossFadeDuration = afDuration;
    ImageSpaceModifierInstanceForm_fCrossFadeAge = 0.0f;
    if ((t0 != (uint64_t)0)) {
        h10 = t0;
        _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        BSSimpleList_NiPointer_ImageSpaceModifierInstance_Remove((tes_2 + (uint64_t)0xa0), (uint8_t*)&h10, 0, 0);
        if ((h10 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)h10) + 0x8))(h10);
            }
        }
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t2 = ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
    if ((t2 != (uint64_t)0)) {
        ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance = t2;
        *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x24) = (*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x24) & 0xfffffffdu);
        t3 = ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x24) = (*(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x24) | 4);
        v1 = t3;
    } else {
        ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance = (uint64_t)0;
        v1 = (uint64_t)0;
    }
    t4 = *(uint32_t*)CrossFadeLock_uiLockCount;
    ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance = (uint64_t)0;
    if (((t4 + 0xffffffffu) == 0)) {
        *(uint32_t*)CrossFadeLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)CrossFadeLock_uiLockCount, 0, (int32_t)t4);
        return;
    } else {
        _InterlockedDecrement((long*)CrossFadeLock_uiLockCount);
        return;
    }
}
}   // namespace ns_ImageSpaceModifierInstanceForm_StopCrossFade

// @f4 0x1403972e0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:614
namespace ns_ImageSpaceModifierInstanceTemp_ctor {
class NiObject_ctor_
{
public:
    NiObject_ctor_() throw();
    virtual ~NiObject_ctor_() throw();

    volatile long refCount;
    uint32_t pad0c;
};

class ImageSpaceModifierTarget
{
public:
    virtual void Dummy0();
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* p) throw() : object(p) { if (object) _InterlockedIncrement(&object->refCount); }
    ~NiPointer() throw();
    T* object;
};

class ImageSpaceModifierInstance : public NiObject_ctor_
{
public:
    ImageSpaceModifierInstance(float s, ImageSpaceModifierTarget* t, float v) throw()
        : strength(s), target(t), fAge(0), uiFlags(0), value(v)
    {
    }
    virtual ~ImageSpaceModifierInstance() throw();

    float strength;     // 0x10
    float pad14;
    NiPointer<ImageSpaceModifierTarget> target;   // 0x18
    uint32_t fAge;   // 0x20
    uint32_t uiFlags;   // 0x24
    float value;        // 0x28
};

class ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance
{
public:
    ImageSpaceModifierInstanceTemp(float s, ImageSpaceModifierTarget* t, float v) throw();
    virtual ~ImageSpaceModifierInstanceTemp() throw();
};

ImageSpaceModifierInstanceTemp::ImageSpaceModifierInstanceTemp(float afStrength, ImageSpaceModifierTarget* apTarget, float afDuration) throw()
    : ImageSpaceModifierInstance(afStrength, apTarget, afDuration)
{
}
}   // namespace ns_ImageSpaceModifierInstanceTemp_ctor

// @f4 0x140397380  shared/tesforms/world/ImageSpaceModifierInstance.cpp:626
namespace ns_ImageSpaceModifierInstanceTemp_PrintInfo {
// Prints what this image space modifier instance is: "  Temp".
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);   // name from the shared symbol map

// src: RTTI (ImageSpaceModifierInstanceTemp)
class ImageSpaceModifierInstanceTemp
{
public:
    void PrintInfo(char* buffer);
};

void ImageSpaceModifierInstanceTemp::PrintInfo(char* apBuffer)
{
    FormatTextBuffer(apBuffer, 0x800, "  Temp");
}
}   // namespace ns_ImageSpaceModifierInstanceTemp_PrintInfo

// @f4 0x1403973a0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:438
namespace ns_ImageSpaceModifierInstanceDOF_ctor {
// addr: 0x1403973a0
// src: PC_PDB_2019 0x1403973a0
// src: public symbol name, PC_PDB_2019 0x1403973a0

extern char ImageSpaceModifierInstance_vftable[];
extern char ImageSpaceModifierInstanceDOF_vftable[];

extern void NiObject_ctor(void* apObject);
extern void ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(const void* apBound, float* apParams);


struct NiAVObject
{
    void* vftable;
    volatile long refCount;
    char pad00[0xa4];
    NiBound worldBound;
};


struct ImageSpaceModData
{
    char pad00[0x34];
    float strength;
    float focusDistance;
    float focusRange;
    float vignetteRadius;
    float vignetteStrength;
    float mode;
    char pad4c[4];
};

struct ImageSpaceModifierInstanceDOF
{
    void* vftable;
    volatile long refCount;
    char pad0c[4];
    float strength;
    NiAVObject* target;
    unsigned __int64 unused;
    float duration;
    char pad2c[4];
    ImageSpaceModData data;
};

ImageSpaceModifierInstanceDOF* ImageSpaceModifierInstanceDOF_ctor(ImageSpaceModifierInstanceDOF* apThis, float afStrength, int aMode,
    float afDistance, float afRange, float afVignetteRadius, float afVignetteStrength,
    NiAVObject* apTarget, float afDuration)
{
    NiObject_ctor(apThis);
    apThis->vftable = ImageSpaceModifierInstance_vftable;
    apThis->strength = afStrength;
    apThis->target = apTarget;
    if (apTarget)
        _InterlockedIncrement(&apTarget->refCount);
    memset(&apThis->unused, 0, sizeof(apThis->unused));
    apThis->duration = afDuration;
    apThis->vftable = ImageSpaceModifierInstanceDOF_vftable;
    memset(&apThis->data, 0, sizeof(apThis->data));

    NiPoint2 kparams;
    if (apTarget)
        ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(&apTarget->worldBound, &kparams.x);
    else {
        NiPoint2 params;
        params.x = afDistance;
        params.y = afRange;
        kparams = params;
    }

    apThis->data.strength = afStrength;
    apThis->data.mode = static_cast<float>(aMode);
    apThis->data.focusDistance = kparams.x;
    apThis->data.focusRange = kparams.y;
    apThis->data.vignetteRadius = afVignetteRadius;
    apThis->data.vignetteStrength = afVignetteStrength;
    return apThis;
}
}   // namespace ns_ImageSpaceModifierInstanceDOF_ctor

// @f4 0x140397540  shared/tesforms/world/ImageSpaceModifierInstance.cpp:525
namespace ns_ImageSpaceModifierInstanceDOF_PrintInfo {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

// src: RTTI (ImageSpaceModifierInstanceDOF vtable slot 42)
class ImageSpaceModifierInstanceDOF
{
public:
    void* vtable;
    uint64_t unk08;
    float strength;
    uint8_t unk14[0x54];
    float distance;
    float range;
    float vignetteRadius;
    float vignetteStrength;

    void PrintInfo(char* buffer);
};

void ImageSpaceModifierInstanceDOF::PrintInfo(char* apBuffer)
{
    FormatTextBuffer(apBuffer, 0x800, "  DOF  Distance: %f  Range: %f  Str: %f  Vignette Radius: %f  Vignette Strength %f, ",
        distance, range, strength, vignetteRadius, vignetteStrength);
}
}   // namespace ns_ImageSpaceModifierInstanceDOF_PrintInfo

// @f4 0x1403975b0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:496
namespace ns_ImageSpaceModifierInstanceDOF_Trigger {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool);

struct HeapAllocated {
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
};
struct NiObject;
void NiObject_ctor(NiObject *) throw();
struct __declspec(novtable) NiObject : HeapAllocated {
  NiObject() throw() { NiObject_ctor(this); }
  virtual ~NiObject();
  virtual void DeleteThis() throw();
  long refCount;
  void release() throw() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
struct Point2 {
  float x, y;
  void set(Point2 p) {
    y = p.y;
    x = p.x;
  }
  Point2() {}
  Point2(float a, float b) : x(a), y(b) {}
};
struct ImageSpaceModData {
  float shaderValues[13];
  float strength;
  Point2 focus;
  float nearRange, farRange, mode;
  float blend;
};
struct ObjectRef {
  void *value;
  ObjectRef() : value(0) {}
};
struct __declspec(novtable) ModifierBase : NiObject {
  float strength;
  ObjectRef target;
  unsigned __int64 timing;
  ModifierBase(float power) throw() : strength(power), target(), timing(0) {}
};
struct __declspec(novtable) TimedModifier : ModifierBase {
  float duration;
  TimedModifier(float power, float seconds) throw()
      : ModifierBase(power), duration(seconds) {}
};
class ImageSpaceModifierInstanceDOF : public TimedModifier {
public:
  virtual ~ImageSpaceModifierInstanceDOF();
  virtual void DeleteThis() throw();
  ImageSpaceModData params;
  ImageSpaceModifierInstanceDOF(float power, float seconds) throw()
      : TimedModifier(power, seconds) {
    memset(&params, 0, sizeof(params));
  }
};
struct ModifierList : HeapAllocated {
  ImageSpaceModifierInstanceDOF *item;
  ModifierList *next;
  ModifierList *last() {
    ModifierList *p = this;
    while (p->next)
      p = p->next;
    return p;
  }
  ModifierList(ImageSpaceModifierInstanceDOF *value) throw() : item(value) {
    _InterlockedIncrement(&value->refCount);
    item = value;
    next = 0;
  }
};
struct AllocationContext {
  unsigned previous;
  AllocationContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
struct ModifierRegistry {
  char state[0xa0];
  ModifierList modifiers;
};
extern ModifierRegistry *tes_2;

// src: RTTI ImageSpaceModifierInstanceDOF and its active modifier list.
ImageSpaceModifierInstanceDOF *ImageSpaceModifierInstanceDOF_Trigger(float afDistance, float afRange,
                                             float afVignetteRadius, float afVignetteStrength,
                                             int aMode, float afStrength,
                                             float afDuration) {
  AllocationContext scope(31);
  ImageSpaceModifierInstanceDOF *result =
      new ImageSpaceModifierInstanceDOF(afStrength, afDuration);
  if (result) {
    result->params.mode = float(aMode);
    result->params.strength = afStrength;
    result->params.focus.set(Point2(afDistance, afRange));
    result->params.nearRange = afVignetteRadius;
    result->params.farRange = afVignetteStrength;
    _InterlockedIncrement(&result->refCount);
    ModifierList *tail = &tes_2->modifiers;
    tail = tail->last();
    if (tail->item)
      tail->next = new ModifierList(result);
    else {
      _InterlockedIncrement(&result->refCount);
      tail->item = result;
    }
    result->release();
  }
  scope.restore();
  return result;
}
}   // namespace ns_ImageSpaceModifierInstanceDOF_Trigger

// @f4 0x1403977f0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:514
namespace ns_ImageSpaceModifierInstanceDOF_Trigger_NiAVObject {
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool) throw();
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) throw() : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() throw() { etMemContextS = previous; }
};
static inline void* Allocate(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
}

template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) throw() : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) throw() : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) throw() {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
class ImageSpaceModifierInstance : public NiObject {
public:
    float fStrength;
    NiPointer<NiAVObject> spTarget;
    float fAge;
    unsigned uiFlags;
protected:
    ImageSpaceModifierInstance(float strength, NiAVObject* target)
        : fStrength(strength), spTarget(target), fAge(0), uiFlags(0) {}
    virtual ~ImageSpaceModifierInstance();
};
class ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance {
public:
    float fDuration;
protected:
    ImageSpaceModifierInstanceTemp(float strength, NiAVObject* target, float duration)
        : ImageSpaceModifierInstance(strength, target), fDuration(duration) {}
};
class ImageSpaceModifierInstanceDOF : public ImageSpaceModifierInstanceTemp {
public:
    enum DepthOfFieldMode {};
    ImageSpaceModData kData;
    static void* operator new(size_t n) throw() { return Allocate(n); }
    static void operator delete(void*);
    ImageSpaceModifierInstanceDOF(float afStrength, DepthOfFieldMode aMode, float afDistance, float afRange,
        float afVignetteRadius, float afVignetteStrength, NiAVObject* apTarget, float afDuration) throw();
    virtual ~ImageSpaceModifierInstanceDOF();
    static ImageSpaceModifierInstanceDOF* Trigger(NiAVObject* apTarget, DepthOfFieldMode aMode, float afStrength,
        float afDuration);
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static void* operator new(size_t n) throw() { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) throw() : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* tes_2;

// src: PC_PDB_2019 0x1403977f0
ImageSpaceModifierInstanceDOF* ImageSpaceModifierInstanceDOF::Trigger(NiAVObject* apTarget, DepthOfFieldMode aMode,
        float afStrength, float afDuration) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceDOF* instance = new ImageSpaceModifierInstanceDOF(afStrength, aMode, 0.0f, 0.0f, 0.0f,
        0.0f, apTarget, afDuration);
    if (instance) {
        InstanceList entry = {instance, 0};
        InstanceList* tail = &tes_2->modifiers;
        while (tail->m_pkNext) tail = tail->m_pkNext;
        if (tail->m_item.ptr)
            tail->m_pkNext = new InstanceNode(entry);
        else
            tail->m_item = entry.m_item;
    }
    return instance;
}
}   // namespace ns_ImageSpaceModifierInstanceDOF_Trigger_NiAVObject

// @f4 0x140397b00  shared/tesforms/world/ImageSpaceModifierInstance.cpp:603
namespace ns_ImageSpaceModifierInstanceRB_PrintInfo {
extern "C" const char str_RB_Rampup_f_Start_f_Rampdown_f_DownStart[];
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct ImageSpaceModifierInstanceRB {
    uint8_t unk00[0x10];
    float fStrength;              // +0x10
    uint8_t unk14[0x4c - 0x14];
    float x4c;              // +0x4c
    float x50;              // +0x50
    float x54;              // +0x54
    float x58;              // +0x58
};

int ImageSpaceModifierInstanceRB_PrintInfo(ImageSpaceModifierInstanceRB* info, char* apBuffer)
{
    return FormatTextBuffer(apBuffer, 0x800, str_RB_Rampup_f_Start_f_Rampdown_f_DownStart, info->x4c, info->x50, info->x54, info->x58, info->fStrength);
}
}   // namespace ns_ImageSpaceModifierInstanceRB_PrintInfo

// @f4 0x140397d70  shared/tesforms/world/ImageSpaceModifierInstance.cpp:592
namespace ns_ImageSpaceModifierInstanceRB_Trigger_NiPoint2 {
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool) throw();
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) throw() : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() throw() { etMemContextS = previous; }
};
static inline void* Allocate(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
}

class NiObject {
protected:
    NiObject() throw();
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void Destroy() throw() { DeleteThis(); }
    void DecRefCount() throw() { unsigned count = _InterlockedDecrement(&m_uiRefCount); if (!count) Destroy(); }
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) throw() : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) throw() : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) throw() {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
class ImageSpaceModifierInstance : public NiObject {
public:
    float fStrength;
    NiPointer<NiAVObject> spTarget;
    float fAge;
    unsigned uiFlags;
protected:
    ImageSpaceModifierInstance(float strength, NiAVObject* target)
        : fStrength(strength), spTarget(target), fAge(0), uiFlags(0) {}
    virtual ~ImageSpaceModifierInstance();
};
class ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance {
public:
    float fDuration;
protected:
    ImageSpaceModifierInstanceTemp(float strength, NiAVObject* target, float duration)
        : ImageSpaceModifierInstance(strength, target), fDuration(duration) {}
};
struct ImageSpaceModData {
    float precedingParameters[6];
    float strength, rampup, start, rampdown, downStart;
    NiPoint2 center;
    float remainingParameters[7];
    ImageSpaceModData() { memset(this, 0, sizeof(*this)); }
};
class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstanceTemp {
public:
    ImageSpaceModData kData;
    static void* operator new(size_t n) throw() { return Allocate(n); }
    static void operator delete(void*);
    __forceinline ImageSpaceModifierInstanceRB(float afStrength, float afRampup, float afStart, float afRampdown,
        float afDownStart, const NiPoint2& aCenter, float afDuration) throw()
        : ImageSpaceModifierInstanceTemp(afStrength, 0, afDuration) {
        kData.strength = afStrength;
        kData.start = afStart;
        kData.rampup = afRampup;
        kData.rampdown = afRampdown;
        kData.downStart = afDownStart;
        kData.center.x = aCenter.x;
        kData.center.y = aCenter.y;
    }
    virtual ~ImageSpaceModifierInstanceRB();
    static ImageSpaceModifierInstanceRB* Trigger(float, float, float, float, float, const NiPoint2&, float);
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static void* operator new(size_t n) throw() { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) throw() : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* tes_2;

// src: PC_PDB_2019 0x140397d70
ImageSpaceModifierInstanceRB* ImageSpaceModifierInstanceRB::Trigger(float afStrength, float afRampup,
        float afStart, float afRampdown, float afDownStart, const NiPoint2& aCenter, float afDuration) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceRB* instance = new ImageSpaceModifierInstanceRB(afStrength, afRampup, afStart,
        afRampdown, afDownStart, aCenter, afDuration);
    if (instance) {
        InstanceList entry = {instance, 0};
        InstanceList* tail = &tes_2->modifiers;
        while (tail->m_pkNext) tail = tail->m_pkNext;
        if (tail->m_item.ptr)
            tail->m_pkNext = new InstanceNode(entry);
        else
            tail->m_item = entry.m_item;
    }
    return instance;
}
}   // namespace ns_ImageSpaceModifierInstanceRB_Trigger_NiPoint2

// @f4 0x140397f80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ImageSpaceModifierInstance_lambda_0daa8d07_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ImageSpaceModifierInstance_lambda_0daa8d07_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ImageSpaceModifierInstance_lambda_0daa8d07_operator_call

// @f4 0x140398010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ImageSpaceModifierInstance_lambda_5c477bcd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ImageSpaceModifierInstance_lambda_5c477bcd_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ImageSpaceModifierInstance_lambda_5c477bcd_operator_call

// @f4 0x140398030  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool ImageSpaceModifierInstance_lambda_5c477bcd_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140398150  shared/tesforms/world/ImageSpaceModifierInstance.h:48
namespace ns_ImageSpaceModifierInstance_ctor {
// src: PC_PDB_2019 0x140398150

class NiObject {
public:
    virtual ~NiObject();                       // src: reasoned
    volatile long m_uiRefCount;                // src: reasoned
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }  // src: reasoned
protected:
    NiObject();
};


// src: PC_PDB_2019 0x140398150
class ImageSpaceModifierInstance : public NiObject {
public:
    float fStrength;          // src: PC_PDB_2019 0x140398150
    NiPointer<NiAVObject> spTarget;     // src: PC_PDB_2019 0x140398150
    float fAge;               // src: PC_PDB_2019 0x140398150
    uint32_t uiFlags;         // src: PC_PDB_2019 0x140398150
    ImageSpaceModifierInstance(float afStrength, NiAVObject* apTarget);
};

// src: PC_PDB_2019 0x140398150
ImageSpaceModifierInstance::ImageSpaceModifierInstance(float afStrength, NiAVObject* apTarget)
    : fStrength(afStrength), spTarget(apTarget), fAge(0.0f), uiFlags(0) {
}
}   // namespace ns_ImageSpaceModifierInstance_ctor

// @f4 0x1403981b0  shared/tesforms/world/ImageSpaceModifierInstance.h:53
namespace ns_ImageSpaceModifierInstance_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char ImageSpaceModifierInstance_vftable[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t ImageSpaceModifierInstance_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ImageSpaceModifierInstance_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<NiRefObject*>(value231)->DeleteThis();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface_46*>(value521)->DeleteThis();
        }
    }
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}
}   // namespace ns_ImageSpaceModifierInstance_dtor

// @f4 0x140398250  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_ImageSpaceModifierInstance_operator_assign(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x1403982d0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:146
namespace ns_ImageSpaceModifierFinder_operator_call {
extern "C" bool operator_eq_BSFixedString_char(void* a, void* b);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" int ImageSpaceModifierFinder_operator_call(Cls* self, void* apModifierToCompare)
{
    if (apModifierToCompare != nullptr) {
        void** vtable = *reinterpret_cast<void***>(apModifierToCompare);
        void* result = reinterpret_cast<void* (__fastcall*)(void*)>(vtable[0x1d0 / 8])(apModifierToCompare);
        if (operator_eq_BSFixedString_char(self->unk08, result)) {
            self->unk00 = apModifierToCompare;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ImageSpaceModifierFinder_operator_call

// @f4 0x140398330
namespace ns_ImageSpaceModifierInstance_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ImageSpaceModifierInstance_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ImageSpaceModifierInstance_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ImageSpaceModifierInstance_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ImageSpaceModifierInstance_scalar_deleting_dtor

// @f4 0x140398390
namespace ns_ImageSpaceModifierInstanceDOF_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ImageSpaceModifierInstance_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ImageSpaceModifierInstanceDOF_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ImageSpaceModifierInstance_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ImageSpaceModifierInstanceDOF_scalar_deleting_dtor

// @f4 0x1403983f0
namespace ns_ImageSpaceModifierInstanceForm_scalar_deleting_dtor {
// ImageSpaceModifierInstanceForm_scalar_deleting_dtor: ImageSpaceModifierInstanceForm, virtual function slot 0 (the deleting
// destructor). Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class ImageSpaceModifierInstanceForm
{
public:
    virtual ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_scalar_deleting_dtor(unsigned int a_flags);

    void ImageSpaceModifierInstanceForm_dtor();
};

ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::ImageSpaceModifierInstanceForm_scalar_deleting_dtor(unsigned int a_flags)
{
    ImageSpaceModifierInstanceForm_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_ImageSpaceModifierInstanceForm_scalar_deleting_dtor

// @f4 0x140398450
namespace ns_ImageSpaceModifierInstanceRB_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ImageSpaceModifierInstance_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ImageSpaceModifierInstanceRB_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ImageSpaceModifierInstance_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ImageSpaceModifierInstanceRB_scalar_deleting_dtor

// @f4 0x1403984b0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ImageSpaceModifierInstance_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ImageSpaceModifierInstanceTemp_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ImageSpaceModifierInstance_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140398510  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_AddTail {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ImageSpaceModifierInstance
{
    void* vtable;
    long m_uiRefCount;

    void AddRef() { _InterlockedIncrement(&m_uiRefCount); }
};

struct ObjectPointer
{
    ImageSpaceModifierInstance* object;

    explicit ObjectPointer(ImageSpaceModifierInstance& source) : object(&source)
    {
        source.AddRef();
        object = &source;
    }

    explicit ObjectPointer(const ObjectPointer& source) : object(source.object)
    {
        ImageSpaceModifierInstance* incoming = source.object;
        if (incoming)
            incoming->AddRef();
        object = incoming;
    }
};

struct ObjectNode
{
    ObjectPointer value;
    ObjectNode* next;

    explicit ObjectNode(const ObjectPointer& source) : value(source), next(0) {}
};

typedef ObjectNode* (*NodeFactory)(ObjectPointer* value, void* context);

void BSSimpleList_NiPointer_ImageSpaceModifierInstance_AddTail(ObjectNode* head, const ObjectPointer& value, NodeFactory apAllocateFn, void* apArg)
{
    ImageSpaceModifierInstance* object = value.object;
    if (object)
    {
        ObjectNode* tail = head;
        while (tail->next)
            tail = tail->next;

        if (tail->value.object)
        {
            if (apAllocateFn)
            {
                ObjectPointer retained(*object);
                tail->next = apAllocateFn(&retained, apArg);
            }
            else
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ObjectNode), 0, false);
                tail->next = storage ? new (storage) ObjectNode(value) : 0;
            }
        }
        else
        {
            object->AddRef();
            tail->value.object = object;
        }
    }
}
}   // namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_AddTail

// @f4 0x140398650  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_GetRTTI {
class NiRTTI;
class ImageSpaceModifierInstance;
extern const NiRTTI NiObject_ms_RTTI;

// src: RTTI identifies the receiver of NiObject_GetRTTI. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* ImageSpaceModifierInstance_GetRTTI(const ImageSpaceModifierInstance*)
{
    return &NiObject_ms_RTTI;
}
}   // namespace ns_NiObject_GetRTTI

// @f4 0x140398660  bscore/BSSimpleList.inl:46

extern "C" bool BSSimpleList_NiPointer_ImageSpaceModifierInstance_IsEmpty(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}

// @f4 0x140398680  shared/tesforms/world/ImageSpaceModifierInstance.h:57


bool ImageSpaceModifierInstance::IsExpired()
{
    return false;
}


// @f4 0x140398690  shared/tesforms/world/ImageSpaceModifierInstance.h:60
class ImageSpaceModifierInstance;

int ImageSpaceModifierInstance_IsForm(const ImageSpaceModifierInstance*)
{
    return 0;
}

// @f4 0x1403986a0  shared/tesforms/world/ImageSpaceModifierInstance.h:133
namespace ns_ImageSpaceModifierInstanceForm_IsForm {
class ImageSpaceModifierInstanceForm;

ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_IsForm(ImageSpaceModifierInstanceForm* self)
{
    return self;
}
}   // namespace ns_ImageSpaceModifierInstanceForm_IsForm

// @f4 0x1403986b0  shared/tesforms/world/ImageSpaceModifierInstance.h:102
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
};
bool ImageSpaceModifierInstance_QFlagSet(const Record* record, unsigned int mask)
{
    return (record->unk24 & mask) != 0;
}

// @f4 0x1403986c0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_Remove {
// BSSimpleList<NiPointer<ImageSpaceModifierInstance> >::Remove
// src: PC_PDB_2019 0x1403986c0
// src: New Vegas twin BSSimpleList<T>::Remove (fnv_decomp staging/blk_00c80000_o2.cpp), CC0

// MemoryManager's singleton storage and its init fence.
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class ImageSpaceModifierInstance : public NiRefObject
{
public:
	void DecRefCount()
	{
		unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
		if (!uiCount)
			DeleteThis();
	}
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(const NiPointer& arPtr);   // out of line in the game
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
	bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

	T* m_pObject;
};

// BSSimpleList<T> (layout as include/BSSimpleList.h: m_item +0, m_pkNext +8). Written here because the shared header
// does not declare the destructor (0x140106170 for this T), the heap operator delete or Remove yet; the delete-expression
// (out-of-line destructor + MemoryManager free) is what the game's code needs.
template <class T>
class BSSimpleList
{
public:
	~BSSimpleList();
	void Remove(const T& item, void (*apDeallocateFn)(BSSimpleList<T>*, void*), void* apArg);
	void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

	T m_item;
	BSSimpleList<T>* m_pkNext;
};

// src: PC_PDB_2019 0x1403986c0
template <class T>
void BSSimpleList<T>::Remove(const T& item, void (*apDeallocateFn)(BSSimpleList<T>*, void*), void* apArg)
{
	if (!item)
		return;
	if (!this->m_pkNext && !this->m_item)
		return;

	BSSimpleList<T>* pPrev = this;
	BSSimpleList<T>* pNode = this;
	for (; pNode; pPrev = pNode, pNode = pNode->m_pkNext)
	{
		if (pNode->m_item == item)
			break;
	}
	if (!pNode)
		return;

	if (pNode == this)
	{
		BSSimpleList<T>* pNext = this->m_pkNext;
		if (pNext)
		{
			this->m_pkNext = pNext->m_pkNext;
			this->m_item = pNext->m_item;
			pNext->m_pkNext = 0;
			if (apDeallocateFn)
				apDeallocateFn(pNext, apArg);
			else
				delete pNext;
		}
		else
		{
			this->m_item = 0;
		}
	}
	else
	{
		pPrev->m_pkNext = pNode->m_pkNext;
		pNode->m_pkNext = 0;
		if (apDeallocateFn)
			apDeallocateFn(pNode, apArg);
		else
			delete pNode;
	}
}

template void BSSimpleList<NiPointer<ImageSpaceModifierInstance> >::Remove(const NiPointer<ImageSpaceModifierInstance>&, void (*)(BSSimpleList<NiPointer<ImageSpaceModifierInstance> >*, void*), void*);
}   // namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_Remove

// @f4 0x1429cb2a0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:30
namespace ns_init_CrossFadeLock {
extern int CrossFadeLock_uiLockCount;

void init_CrossFadeLock()
{
    CrossFadeLock_uiLockCount = 0;
}
}   // namespace ns_init_CrossFadeLock
