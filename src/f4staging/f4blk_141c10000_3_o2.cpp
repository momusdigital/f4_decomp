// src/f4staging/f4blk_141c10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c131c0
namespace f4m_141c131c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_141bb8f90(void*, int, void*);
void* FUN_141bb91c0(void*);
unsigned char FUN_141bb9540(void*, void*);
void* FUN_141c132b0(void*, int, void*);

void FUN_141c131c0(void* apArg1, int apArg2, Object* apArg3)
{
    unsigned char tmp[1792];
    Object3* tmp2;
    FUN_141bb8f90(tmp, apArg2, apArg3);
    tmp2 = 0;
    unsigned char result2 = FUN_141bb9540(tmp, apArg1);
    if (result2 == 0 && apArg3->m0 != 0)
    {
        Object2* value3 = apArg3->m0;
        apArg3->m0 = 0;
        long count0 = _InterlockedDecrement((long*)&value3->m8);
        if (count0 == 0)
        {
            value3->vf1();
        }
    }
    FUN_141c132b0(tmp, apArg2, &tmp2);
    if ((void*)apArg3->m0 != (void*)tmp2)
    {
        Object2* value7 = apArg3->m0;
        if (tmp2 != 0)
        {
            void* value6 = apArg3->m0;
            _InterlockedIncrement((long*)&tmp2->m8);
            value7 = (Object2*)value6;
        }
        apArg3->m0 = (Object2*)tmp2;
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m8) == 0)
            {
                value7->vf1();
            }
        }
    }
    if (tmp2 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp2->m8) == 0)
        {
            tmp2->vf1();
        }
    }
    FUN_141bb91c0(tmp);
}
}   // namespace f4m_141c131c0

// @f4 0x141c133b0
namespace f4m_141c133b0 {
void FUN_141bb8f90(uint64_t);
void FUN_141bb91c0(uint64_t);
uint64_t FUN_141bb9540(uint64_t, uint64_t);
uint8_t FUN_141c13420(uint64_t, uint64_t);

uint8_t FUN_141c133b0(uint64_t arg1,uint64_t arg2)
{
  char value1;
  uint8_t value2;
  uint64_t value3;
  uint8_t value4 [1792];
  
  FUN_141bb8f90((uint64_t)(value4));
  value1 = (char)(FUN_141bb9540((uint64_t)(value4), (uint64_t)(arg1)));
  if (value1 == 0) {
    value2 = 0;
  }
  else {
    value3 = FUN_141c13420((uint64_t)(value4), (uint64_t)(arg2));
    value2 = (uint8_t)value3;
  }
  FUN_141bb91c0((uint64_t)(value4));
  return value2;
}
}   // namespace f4m_141c133b0

// @f4 0x141c136f0
namespace f4m_141c136f0 {
// src: PC_PDB_2019 (class name).  Reasoned field.
class NiInterpolator {
public:
    virtual ~NiInterpolator();

    uint8_t unk08[0x18 - 0x08];
    float m_fLastTime;
};

class NiTextKeyExtraData;
class NiControllerManager;
class NiAVObject;
class NiStringPalette;
class BSAnimNote;

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
// src: PC_PDB_2019 (class layout)
class NiControllerSequence : public NiObject {
public:
    // One interpolator slot (32 bytes).  Reasoned layout.
    struct InterpArrayItem {
        void* m_pkBlendInterp;
        NiPointer<NiInterpolator> m_spInterpolator;
        uint8_t unk10[0x20 - 0x10];
    };

    // The names that bind a slot to its target (40 bytes).  Reasoned layout.
    struct IDTag {
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    enum CycleType {
    };
    enum AnimState {
    };

    void SetPhase(float afPhase, bool abUpdateControllers);

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// Whether a controller type name is "NiTransformController" (checked by two of its letters).
inline bool IsTransformController(const char* apcType)
{
    return apcType && apcType[2] == 'T' && apcType[7] == 'f';
}

// src: PC_PDB_2019 0x141c136f0
void NiControllerSequence::SetPhase(float afPhase, bool abUpdateControllers)
{
    const float fOffset = afPhase + m_fBeginKeyTime;
    if (abUpdateControllers) {
        for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
            IDTag& kTag = m_pkIDTagArray[ui];
            if (m_pkInterpArray[ui].m_spInterpolator && kTag.m_kCtlrType.QString() &&
                !IsTransformController(kTag.m_kCtlrType.QString())) {
                m_pkInterpArray[ui].m_spInterpolator->m_fLastTime = afPhase;
            }
        }
    }
    m_fOffset = fOffset;
}
}   // namespace f4m_141c136f0

// @f4 0x141c138f0
namespace f4m_141c138f0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RefCounted_141c138f0 {
    void** vtbl;
    long refCount;      // 0x08
};

struct Slot_141c138f0 {
    RefCounted_141c138f0* ptr;
    char pad08[0x18];
};

struct Slot2_141c138f0 {
    char pad[0x28];
};

void FUN_141c19f70(Slot_141c138f0* slot);
void FUN_141c19eb0(Slot2_141c138f0* slot);

struct Owner_141c138f0 {
    char pad00[0x20];
    Slot_141c138f0* slots;      // 0x20
    Slot2_141c138f0* slots2;    // 0x28

    void FUN_141c138f0(uint32_t index);
};

static inline void Release_141c138f0(RefCounted_141c138f0* p)
{
    if (p) {
        if (AtomicDecrement(&p->refCount) == 0) {
            typedef void (__fastcall *Fn)(void*);
            (*(Fn**)p)[1](p);
        }
    }
}

void Owner_141c138f0::FUN_141c138f0(uint32_t index)
{
    RefCounted_141c138f0* old = slots[index].ptr;
    if (old)
        _InterlockedIncrement(&old->refCount);
    FUN_141c19f70(&slots[index]);
    FUN_141c19eb0(&slots2[index]);
    RefCounted_141c138f0* copy = old;
    if (copy)
        _InterlockedIncrement(&copy->refCount);
    Release_141c138f0(copy);
    Release_141c138f0(old);
}
}   // namespace f4m_141c138f0

// @f4 0x141c13980
namespace f4m_141c13980 {
// src: PC_PDB_2019 0x141c13980 (declaration types; members are read and written at byte offsets)

void FUN_141c19eb0(uint8_t*);
void FUN_141c19f70(uint8_t*);

void FUN_141c13980(uint8_t* self, uint32_t a1, uint8_t* a2)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    int32_t r3;
    int32_t r4;
    t0 = *(uint64_t*)(self + 0x20);
    t1 = *(uint64_t*)(((uint8_t*)(uint8_t*)((uint64_t)a1 << (uint8_t)0x5) + t0));
    if ((t1 != (uint64_t)0)) {
        _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
        v0 = t1;
    } else {
        v0 = (uint64_t)0;
    }
    FUN_141c19f70((uint8_t*)(*(uint64_t*)(self + 0x20) + ((uint64_t)a1 << (uint8_t)0x5)));
    FUN_141c19eb0((uint8_t*)(*(uint64_t*)(self + 0x28) + (((uint64_t)a1 + ((uint64_t)a1 * (uint64_t)4)) * (uint64_t)8)));
    t2 = *(uint64_t*)(a2);
    if ((t2 != v0)) {
        if ((v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)v0 + 0x8));
            v1 = v0;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(a2) = v1;
        if ((t2 != (uint64_t)0)) {
            r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
        v2 = v1;
    } else {
        v2 = v0;
    }
    if ((v2 != (uint64_t)0)) {
        r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)v2 + 0x8));
        if ((r4 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v2) + 0x8))(v2);
        }
        v3 = v2;
    } else {
        v3 = (uint64_t)0;
    }
}
}   // namespace f4m_141c13980
