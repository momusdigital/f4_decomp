// Functions of Havok/physics/physics/classes/reflections/hknpConstraintCinfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a670  Havok/physics/physics/classes/reflections/hknpConstraintCinfoReflection.cpp:73
void finishLoadedObjecthknpConstraintCinfo()
{
}

// @f4 0x141a6a680  Havok/physics/physics/classes/reflections/hknpConstraintCinfoReflection.cpp:79
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}

// @f4 0x142ae8480  Havok/physics/physics/classes/reflections/hknpConstraintCinfoReflection.cpp:63
extern unsigned char hknpConstraintCinfoClass_Members[];
extern unsigned char hknpConstraintCinfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpConstraintCinfoClass()
{
    hkClass_ctor(hknpConstraintCinfoClass, "hknpConstraintCinfo", 0, 24, 0, 0, 0, 0, hknpConstraintCinfoClass_Members, 4, 0, 0, 0, 2);
}

// @f4 0x142ae84f0  Havok/physics/physics/classes/reflections/hknpConstraintCinfoReflection.cpp:46
extern uint64_t hknpConstraintFlagsEnumEnum;
extern uint64_t hknpConstraintCinfoClass_Members_3_m_enum;

void init_hknpConstraintCinfoClass_Members()
{
    hknpConstraintCinfoClass_Members_3_m_enum = hknpConstraintFlagsEnumEnum;
}
