// Functions of bsmain/BSProceduralGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <math.h>
#include <new>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "shared/NiColorA.h"
#include "types/NiStream.h"

// @f4 0x141cd8fc0  bsmain/BSProceduralGeometry.cpp:37
namespace ns_BSProceduralGeometry_Geometry_Clear {
struct Geometry
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    float m30;
    float m34;
    float m38;
    int m3c;
    unsigned char m40;
    int Clear();
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiGeometryData_DeallocateVertices(void*);
void NiGeometryData_DeallocateNormals(void*);
void NiGeometryData_DeallocateColors(void*);
void NiGeometryData_DeallocateTextures(void*);

int Geometry::Clear()
{
    if (m40 != 0)
    {
        NiGeometryData_DeallocateVertices(&m8);
        NiGeometryData_DeallocateTextures(&m10);
        void* value5 = m18;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value3 = m18;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value5 = value3;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
        NiGeometryData_DeallocateColors(&m20);
        NiGeometryData_DeallocateNormals(&m28);
    }
    m8 = 0;
    m10 = 0;
    m18 = 0;
    m20 = 0;
    m28 = 0;
    m0 = 0;
    m30 = NiPoint3_ZERO;
    m34 = NiPoint3_ZERO_y;
    (&m38)[0] = NiPoint3_ZERO_z;
    m3c = 0;
    m40 = 1;
    return 0;
}
}   // namespace ns_BSProceduralGeometry_Geometry_Clear

// @f4 0x141cda9f0  bsmain/BSProceduralGeometry.cpp:677
namespace ns_BSProceduralGeometry_Lightning_Instance_operator_assign {
// The dynamic array that is copied through the out-of-line helper.
// src: reasoned name
typedef struct
{
    char unknown[0x20];
} SubArray;

// One entry of the table: a small value block followed by the array.
// src: reasoned name
typedef struct
{
    uint16_t w0;        // 0x00
    uint16_t w2;        // 0x02
    char pad04[4];      // 0x04
    void* p8;           // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20
    void* p28;          // 0x28
    uint32_t i30;       // 0x30
    uint32_t i34;       // 0x34
    uint32_t i38;       // 0x38
    float f3c;          // 0x3c
    uint8_t b40;        // 0x40
    uint8_t b41;        // 0x41
    char pad42[0xE];    // 0x42
    SubArray sub;       // 0x50
} Entry;

void BSProceduralGeometry_Geometry_Clear(void* entry);
void BSTArray_CopyTo_BSProceduralGeometry(const void* src, void* dst);

// Replaces an entry with a copy of another one and returns the destination.
// src: reasoned name
Entry* CopyEntry(Entry* dst, const Entry* arRHS)
{
    BSProceduralGeometry_Geometry_Clear(dst);
    dst->w0 = arRHS->w0;
    dst->w2 = arRHS->w2;
    dst->p8 = arRHS->p8;
    dst->p10 = arRHS->p10;
    dst->p18 = arRHS->p18;
    dst->p20 = arRHS->p20;
    dst->p28 = arRHS->p28;
    float value = arRHS->f3c;
    dst->i30 = arRHS->i30;
    dst->i34 = arRHS->i34;
    dst->i38 = arRHS->i38;
    dst->f3c = value;
    dst->b40 = arRHS->b40;
    dst->b41 = arRHS->b41;
    BSTArray_CopyTo_BSProceduralGeometry(&arRHS->sub, &dst->sub);
    return dst;
}
}   // namespace ns_BSProceduralGeometry_Lightning_Instance_operator_assign

// @f4 0x141cdaa90  bsmain/BSProceduralGeometry.cpp:1024
namespace ns_BSProceduralGeometry_Lightning_GenerationParams_SaveBinary {
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};

uint64_t BSProceduralGeometry_Lightning_GenerationParams_SaveBinary(uint64_t self, NiStream* arStream)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult1 = reinterpret_cast<NiBinaryStream*>(value1)->DoWrite(self, 2);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_49*>(value5)->DoWrite(self + 0x2, 2);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_67*>(value9)->DoWrite(self + 0x4, 2);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace ns_BSProceduralGeometry_Lightning_GenerationParams_SaveBinary

// @f4 0x141cdab20  bsmain/BSProceduralGeometry.cpp:1033
namespace ns_BSProceduralGeometry_Lightning_GenerationParams_LoadBinary {
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};

uint64_t BSProceduralGeometry_Lightning_GenerationParams_LoadBinary(uint64_t self, NiStream* arStream)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult1 = reinterpret_cast<NiBinaryStream*>(value1)->DoRead(self, 2);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_49*>(value5)->DoRead(self + 0x2, 2);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_67*>(value9)->DoRead(self + 0x4, 2);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace ns_BSProceduralGeometry_Lightning_GenerationParams_LoadBinary

// @f4 0x141cdabb0  bsmain/BSProceduralGeometry.cpp:1041
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
};

unsigned char BSProceduralGeometry_Lightning_operator_eq_GenerationParams(Object* apThis, Arg1* apArg1)
{
	if (apThis->u0 == (unsigned short)apArg1->u0)
	{
	if (apThis->u2 == (unsigned short)apArg1->u2)
	{
	unsigned short v0 = apArg1->u4;
	if (apThis->u4 == (unsigned short)v0)
	{
	return 1;
	}
	}
	}
	return 0;
}

// @f4 0x141cdabe0  bsmain/BSProceduralGeometry.cpp:1051
namespace ns_BSProceduralGeometry_Lightning_ProcessParams_SaveBinary {
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_a3 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_c1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_df {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_fd {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};

uint64_t BSProceduralGeometry_Lightning_ProcessParams_SaveBinary(uint64_t self, NiStream* arStream)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult1 = reinterpret_cast<NiBinaryStream*>(value1)->DoWrite(self, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_49*>(value5)->DoWrite(self + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_67*>(value9)->DoWrite(self + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_85*>(value13)->DoWrite(self + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    const uint64_t value17 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_a3*>(value17)->DoWrite(self + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult5);
    const uint64_t value21 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_c1*>(value21)->DoWrite(self + 0x18, 1);
    *reinterpret_cast<uint64_t*>(value21 + 0x8) = (*reinterpret_cast<const uint64_t*>(value21 + 0x8) + callResult6);
    const uint64_t value25 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_df*>(value25)->DoWrite(self + 0x19, 1);
    *reinterpret_cast<uint64_t*>(value25 + 0x8) = (*reinterpret_cast<const uint64_t*>(value25 + 0x8) + callResult7);
    const uint64_t value29 = reinterpret_cast<uint64_t>(arStream->m_pkOstr);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface_fd*>(value29)->DoWrite(self + 0x1a, 1);
    *reinterpret_cast<uint64_t*>(value29 + 0x8) = (*reinterpret_cast<const uint64_t*>(value29 + 0x8) + callResult8);
    return callResult8;
}
}   // namespace ns_BSProceduralGeometry_Lightning_ProcessParams_SaveBinary

// @f4 0x141cdad00  bsmain/BSProceduralGeometry.cpp:1065
namespace ns_BSProceduralGeometry_Lightning_ProcessParams_LoadBinary {
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_a3 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_c1 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_df {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_fd {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};

uint64_t BSProceduralGeometry_Lightning_ProcessParams_LoadBinary(uint64_t self, NiStream* arStream)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult1 = reinterpret_cast<NiBinaryStream*>(value1)->DoRead(self, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_49*>(value5)->DoRead(self + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_67*>(value9)->DoRead(self + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_85*>(value13)->DoRead(self + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    const uint64_t value17 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_a3*>(value17)->DoRead(self + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult5);
    const uint64_t value21 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_c1*>(value21)->DoRead(self + 0x18, 1);
    *reinterpret_cast<uint64_t*>(value21 + 0x8) = (*reinterpret_cast<const uint64_t*>(value21 + 0x8) + callResult6);
    const uint64_t value25 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_df*>(value25)->DoRead(self + 0x19, 1);
    *reinterpret_cast<uint64_t*>(value25 + 0x8) = (*reinterpret_cast<const uint64_t*>(value25 + 0x8) + callResult7);
    const uint64_t value29 = reinterpret_cast<uint64_t>(arStream->m_pkIstr);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface_fd*>(value29)->DoRead(self + 0x1a, 1);
    *reinterpret_cast<uint64_t*>(value29 + 0x8) = (*reinterpret_cast<const uint64_t*>(value29 + 0x8) + callResult8);
    return callResult8;
}
}   // namespace ns_BSProceduralGeometry_Lightning_ProcessParams_LoadBinary

// @f4 0x141cdae80  bsmain/BSProceduralGeometry.cpp:737
namespace ns_BSProceduralGeometry_Lightning_CreateInstance {
template <class T> class TPtrAllocation {
public:
  T *data;
  TPtrAllocation() : data(0) {}
};
extern TPtrAllocation<NiPoint3> NiGeometryData_AllocateVertices_bool(unsigned, unsigned, bool);
extern TPtrAllocation<NiPoint2> NiGeometryData_AllocateTextures_bool(unsigned, unsigned, bool);
extern TPtrAllocation<NiColorA> NiGeometryData_AllocateColors_bool(unsigned, unsigned, bool);
extern void NiGeometryData_DeallocateVertices(TPtrAllocation<NiPoint3> &);
extern void NiGeometryData_DeallocateTextures(TPtrAllocation<NiPoint2> &);
extern void NiGeometryData_DeallocateColors(TPtrAllocation<NiColorA> &);
extern void MemoryManager_CompactCompactingStore(MemoryManager *);
struct TriangleIndex {
  unsigned short value;
  static __forceinline void *operator new[](size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern void BSProceduralGeometry_Lightning_CreateBranches(void *, int, unsigned short, unsigned short,
                          unsigned short, unsigned short);
namespace BSProceduralGeometry {
struct __declspec(align(16)) Geometry {
  unsigned short usNumVerts, usNumTris;
  TPtrAllocation<NiPoint3> Verts;
  TPtrAllocation<NiPoint2> TexCoords;
  unsigned short *pTriIndices;
  TPtrAllocation<NiColorA> VertColors;
  TPtrAllocation<NiPoint3> Normals;
  struct {
    NiPoint3 center;
    float radius;
  } Bound;
  bool bFreeResources, bTangentSpace;
};
namespace Lightning {
struct GenerationParams {
  unsigned short usSubdivisions, usNumBranches, usNumBranchesVar;
};
class Instance {
public:
  struct BranchInfo {
    int iParentIndex;
    unsigned short uiVertOffset, usSubdivisions, usNumBranches, usDepth;
    unsigned short triangles() const {
      return (unsigned short)(1 << usSubdivisions) * 4;
    }
    unsigned short vertices() const { return triangles() + 4; }
  };
  struct BranchArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BranchInfo *begin() const {
      return empty() ? 0 : static_cast<BranchInfo *>(data);
    }
    BranchInfo *end() const {
      return empty() ? 0 : static_cast<BranchInfo *>(data) + size;
    }
  };
  Geometry Resources;
  BranchArray Branches;
};
// src: PC_PDB_2019 0x141cdae80
bool CreateInstance(const GenerationParams &arParams, Instance &arInstance) {
  if (!arParams.usSubdivisions || arParams.usSubdivisions > 12)
    return false;
  Instance::BranchArray &branches = arInstance.Branches;
  if (branches.data) {
    branches.Deallocate();
    branches.size = 0;
  }
  BSProceduralGeometry_Lightning_CreateBranches(&branches, -1, arParams.usNumBranches,
                arParams.usNumBranchesVar, arParams.usSubdivisions, 0);
  unsigned short numVertices = 0, numTriangles = 0;
  for (const Instance::BranchInfo &branch : branches) {
    numVertices += branch.vertices();
    numTriangles += branch.triangles();
  }
  TPtrAllocation<NiPoint3> vertAlloc = NiGeometryData_AllocateVertices_bool(numVertices, 4, false);
  TPtrAllocation<NiPoint2> textAlloc = NiGeometryData_AllocateTextures_bool(numVertices, 4, false);
  TPtrAllocation<NiColorA> colorAlloc = NiGeometryData_AllocateColors_bool(numVertices, 4, false);
  if (!vertAlloc.data || !textAlloc.data || !colorAlloc.data) {
    MemoryManager_CompactCompactingStore(&MemoryManager::Instance());
    if (!vertAlloc.data)
      vertAlloc = NiGeometryData_AllocateVertices_bool(numVertices, 4, false);
    if (!textAlloc.data)
      textAlloc = NiGeometryData_AllocateTextures_bool(numVertices, 4, false);
    if (!colorAlloc.data)
      colorAlloc = NiGeometryData_AllocateColors_bool(numVertices, 4, false);
  }
  if (!vertAlloc.data || !textAlloc.data || !colorAlloc.data) {
    NiGeometryData_DeallocateVertices(vertAlloc);
    NiGeometryData_DeallocateTextures(textAlloc);
    NiGeometryData_DeallocateColors(colorAlloc);
    return false;
  }
  unsigned short *indices =
      (unsigned short *)new TriangleIndex[3 * numTriangles];
  arInstance.Resources.usNumTris = numTriangles;
  arInstance.Resources.usNumVerts = numVertices;
  arInstance.Resources.Verts = vertAlloc;
  arInstance.Resources.TexCoords = textAlloc;
  arInstance.Resources.pTriIndices = indices;
  arInstance.Resources.VertColors = colorAlloc;
  arInstance.Resources.Normals.data = 0;
  arInstance.Resources.bTangentSpace = false;
  const TPtrAllocation<NiPoint3> verts = arInstance.Resources.Verts;
  NiPoint3 *vertex = verts.data;
  unsigned short first = 0;
  for (Instance::BranchInfo &branch : branches) {
    branch.uiVertOffset = (unsigned short)(vertex - verts.data);
    unsigned short segments = 1 << branch.usSubdivisions;
    unsigned short triangles = branch.triangles(), vertices = branch.vertices();
    for (unsigned short i = 0; i < segments; ++i) {
      unsigned short v = first + 4 * i;
      indices[12 * i + 0] = v;
      indices[12 * i + 1] = v + 1;
      indices[12 * i + 2] = v + 4;
      indices[12 * i + 3] = v + 1;
      indices[12 * i + 4] = v + 5;
      indices[12 * i + 5] = v + 4;
      indices[12 * i + 6] = v + 2;
      indices[12 * i + 7] = v + 3;
      indices[12 * i + 8] = v + 6;
      indices[12 * i + 9] = v + 3;
      indices[12 * i + 10] = v + 7;
      indices[12 * i + 11] = v + 6;
    }
    vertex += vertices;
    indices += 3 * triangles;
    first += vertices;
  }
  return true;
}
} // namespace Lightning
} // namespace BSProceduralGeometry
}   // namespace ns_BSProceduralGeometry_Lightning_CreateInstance

// @f4 0x141cdbdd0  bsmain/BSProceduralGeometry.cpp:171
namespace ns_BSProceduralGeometry_BendableSpline_AddSegment {
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
extern const unsigned* NiPoint3_ms_pSqrtTable;
extern const float TWOPI_BSProceduralGeometry;

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};


template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    __forceinline void Add(const T& value) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void AddLast(const T& value) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

extern const NiMatrix3 NiMatrix3_IDENTITY;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    NiPoint3& operator+=(const NiPoint3& pt) {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& pt) {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    NiPoint3 operator*(const NiMatrix3& mat) const {
        return NiPoint3(x * mat.m_pEntry[0][0] + y * mat.m_pEntry[1][0] + z * mat.m_pEntry[2][0],
                        x * mat.m_pEntry[0][1] + y * mat.m_pEntry[1][1] + z * mat.m_pEntry[2][1],
                        x * mat.m_pEntry[0][2] + y * mat.m_pEntry[1][2] + z * mat.m_pEntry[2][2]);
    }
    float InverseLength() const {
        union { float value; unsigned bits; } length;
        length.value = x * x + y * y + z * z;
        if (length.bits == 0)
            return 0.0f;
        short exponent = static_cast<short>((length.bits >> 23) - 127);
        unsigned mantissa = length.bits & 0x7fffff;
        if (exponent & 1)
            mantissa |= 0x800000;
        unsigned index = mantissa >> 16;
        int half = exponent >> 1;
        unsigned rootExponent = static_cast<unsigned>((half + 127) << 23);
        length.bits = NiPoint3_ms_pSqrtTable[index] | rootExponent;
        return 1.0f / length.value;
    }
    void Unitize() {
        float scale = InverseLength();
        x *= scale;
        y *= scale;
        z *= scale;
    }
};

namespace BSProceduralGeometry {
namespace BendableSpline {

// src: PC_PDB_2019 0x141cdbdd0
void AddSegment(BSScrapArray<NiPoint3>& arVerts, BSScrapArray<NiPoint3>& arNorms, BSScrapArray<unsigned short>& arTriIndices,
                unsigned short ausNumSlices, float afRadius, float afHeight, const NiPoint3& arStartPos, const NiPoint3& arEndPos,
                const NiMatrix3& arOrientation)
{
    unsigned short usRing = ausNumSlices + 1;
    NiPoint3 center = (arStartPos + arEndPos) * 0.5f;
    unsigned short usStartVert = arVerts.size;
    float fStep = TWOPI_BSProceduralGeometry / ausNumSlices;
    float fHalfHeight = afHeight * 0.5f;
    unsigned short usPrevRing;
    if (arVerts.size == 0) {
        usPrevRing = 0;
        for (unsigned short i = 0; i < ausNumSlices; ++i) {
            float fAngle = i * fStep;
            float fX = sinf(fAngle) * afRadius;
            float fY = cosf(fAngle) * afRadius;
            arVerts.Add(NiPoint3(fX, fY, fHalfHeight));
        }
        arVerts.AddLast(arVerts[0]);
    } else {
        usPrevRing = usStartVert - usRing;
        usRing = usStartVert;
    }
    NiPoint3 endVert;
    for (unsigned short i = 0; i < ausNumSlices; ++i) {
        float fAngle = i * fStep;
        float fX = sinf(fAngle) * afRadius;
        float fY = cosf(fAngle) * afRadius;
        arVerts.Add(NiPoint3(fX, fY, -fHalfHeight));
        if (i == 0) {
            endVert.x = fX;
            endVert.y = fY;
            endVert.z = -fHalfHeight;
        }
    }
    arVerts.AddLast(endVert);
    for (unsigned short i = 0; i < ausNumSlices; ++i) {
        unsigned short usTop = usRing + i;
        unsigned short usBottom = usPrevRing + i;
        arTriIndices.Add(usTop);
        arTriIndices.Add(usBottom);
        arTriIndices.Add(usTop + 1);
        arTriIndices.Add(usBottom + 1);
        arTriIndices.Add(usTop + 1);
        arTriIndices.Add(usBottom);
    }
    if (&arOrientation != &NiMatrix3_IDENTITY) {
        for (unsigned short i = usStartVert; i < arVerts.size; ++i)
            arVerts[i] = arVerts[i] * arOrientation;
    }
    for (unsigned short i = usStartVert; i < arVerts.size; ++i) {
        arVerts[i] += center;
        NiPoint3 normal = arVerts[i];
        if (i > ausNumSlices)
            normal -= arEndPos;
        else
            normal -= arStartPos;
        normal.Unitize();
        arNorms.Add(normal);
    }
}

}
}
}   // namespace ns_BSProceduralGeometry_BendableSpline_AddSegment

// @f4 0x141cdc6c0  bsmain/BSProceduralGeometry.cpp:705
namespace ns_BSProceduralGeometry_Lightning_GetBranchSubdivisions {
uint32_t BSProceduralGeometry_Lightning_GetBranchSubdivisions(uint16_t ausParentSubdivisions)
{
    if (ausParentSubdivisions > 1) {
        return ausParentSubdivisions - 1;
    }
    return 0;
}
}   // namespace ns_BSProceduralGeometry_Lightning_GetBranchSubdivisions

// @f4 0x141cdc6e0  bsmain/BSProceduralGeometry.cpp:714
namespace ns_BSProceduralGeometry_Lightning_CreateBranches {
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct Entry {
    uint32_t first;
    uint16_t unk04;
    uint16_t third;
    uint16_t fourth;
    uint16_t fifth;
};

struct Array {
    Entry* data;
    uint32_t capacity;
    uint32_t unk0c;
    BSTArrayBase base;
};

struct Functor {
    void* vptr;
    BSTArrayHeapAllocator* allocator;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, void* functor, uint32_t capacity, uint32_t elementSize);
extern "C" uint32_t BSRandom_UnsignedInt_uint_2(uint32_t difference, uint32_t total);
extern "C" uint16_t BSProceduralGeometry_Lightning_GetBranchSubdivisions(uint16_t value);
extern "C" void BSProceduralGeometry_Lightning_CreateBranches(Array* array, int index, uint16_t arg3, uint16_t arg4,
                              uint16_t arg5, uint16_t arg6);

void BSProceduralGeometry_Lightning_CreateBranches(Array* arBranches, int aiParentIndex, uint16_t ausBranchAvg, uint16_t ausBranchVar,
                   uint16_t ausSubdivisions, uint16_t ausDepth)
{
    Functor functor;
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(arBranches);
    functor.vptr = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t newIndex = BSTArrayBase_AddUninitialized(&arBranches->base, &functor, arBranches->capacity, 12);

    if (newIndex != (uint32_t)-1) {
        Entry* fresh = arBranches->data + newIndex;
        if (fresh) {
            fresh->first = (uint32_t)-1;
            *(uint64_t*)&fresh->unk04 = 0;
        }
    }

    Entry* entry = arBranches->data + newIndex;
    uint32_t difference = ausBranchAvg > ausBranchVar ? (uint32_t)(ausBranchAvg - ausBranchVar) : 0;
    uint32_t high = (uint32_t)ausBranchVar + 1;
    uint32_t total = (uint32_t)ausBranchAvg + high;
    uint16_t n = (uint16_t)BSRandom_UnsignedInt_uint_2(difference, total);
    entry->fourth = n;
    entry->third = ausSubdivisions;
    entry->fifth = ausDepth;
    entry->first = aiParentIndex;
    int count = n;

    if (count > 0) {
        ++ausDepth;
        uint16_t next = BSProceduralGeometry_Lightning_GetBranchSubdivisions(ausSubdivisions);
        ausSubdivisions = next;
        ausBranchVar >>= 1;
        ausBranchAvg >>= 1;
        uint16_t i = 0;
        do {
            BSProceduralGeometry_Lightning_CreateBranches(arBranches, newIndex, ausBranchAvg, ausBranchVar, ausSubdivisions, ausDepth);
            ++i;
        } while (i < count);
    }
}
}   // namespace ns_BSProceduralGeometry_Lightning_CreateBranches

// @f4 0x141cdca70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSProceduralGeometry_lambda_05a7882d_operator_call {
struct Item;

// Manager singleton with an item registry at 0x200.
struct ItemManager
{
    uint8_t header[0x200];
    uint8_t registry[0x8];  // 0x200
};

extern ItemManager* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* registry, Item* item, uint32_t id);

// Visitor: registers each present item under the visitor's id; never stops the walk.
bool BSProceduralGeometry_lambda_05a7882d_operator_call(const uint32_t* id, Item* const* aHandle)
{
    Item* item = *aHandle;
    if (item)
        BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB->registry, item, *id);
    return false;
}
}   // namespace ns_BSProceduralGeometry_lambda_05a7882d_operator_call

// @f4 0x141cdcb00  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSProceduralGeometry_lambda_7afe24af_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x141cdcb20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSProceduralGeometry_lambda_7afe24af_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSProceduralGeometry_lambda_7afe24af_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSProceduralGeometry_lambda_7afe24af_helper_func_cdecl

// @f4 0x141cdcb90  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSProceduralGeometry {
namespace BSProceduralGeometry {
namespace Lightning {
namespace Instance {
struct BranchInfo
{
    uint32_t uiStart;
    uint32_t uiEnd;
    float fWidth;
};
}
}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x141cdcb90
template <>
template <>
bool BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::CopyTo<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>(BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSProceduralGeometry

// @f4 0x141cdcf20  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSProceduralGeometry_Lightning_Instance_BSProceduralGeometry {
// BSProceduralGeometry::Lightning::Instance::BranchInfo
struct BranchInfo {
    uint32_t iParentIndex;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BranchInfo& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSProceduralGeometry_Lightning_Instance_BranchInfoArray::Add(const BranchInfo& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BranchInfo));
    if (index != (uint32_t)-1) {
        new (&static_cast<BranchInfo*>(data)[index]) BranchInfo(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSProceduralGeometry_Lightning_Instance_BSProceduralGeometry

// @f4 0x141cdcfa0  bscore/BSTArray.inl:616
namespace ns_BSTArray_Add_BSProceduralGeometry_Lightning_Instance_BSProceduralGeometry_2 {
// BSProceduralGeometry::Lightning::Instance::BranchInfo  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BranchInfo {
    BranchInfo() : parent(-1), first(0), count(0) {}

    int32_t parent;  // src: reasoned (-1: none)
    uint32_t first;  // src: reasoned (0)
    uint32_t count;  // src: reasoned (0)
};

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BranchInfoArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BranchInfo));
    if (index != (uint32_t)-1) {
        new (&static_cast<BranchInfo*>(data)[index]) BranchInfo;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSProceduralGeometry_Lightning_Instance_BSProceduralGeometry_2

// @f4 0x141cdd000  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSProceduralGeometry {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSProceduralGeometry_Lightning_Instance_BranchInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSProceduralGeometry

// @f4 0x141cdd040  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSProceduralGeometry {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSProceduralGeometry_Lightning_Instance_BranchInfoArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSProceduralGeometry

// @f4 0x141cdd0b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSProceduralGeometry()
{
}

// @f4 0x141cdd0c0  bscore/BSTArray.inl:367
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize_BSProceduralGeometry(const UnknownRecord* record)
{
    return record->unk08;
}

// @f4 0x141cdd0d0  bsmain/BSProceduralGeometry.h:53
// lea rax, [rcx + 0x30]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QBound(void* self)
{
    return (char*)self + 0x30;
}

// @f4 0x141cdd0e0  bsmain/BSProceduralGeometry.h:163
// lea rax, [rcx + 0x50]. // src: reasoned name

void* BSProceduralGeometry_Lightning_Instance_QBranches(void* self)
{
    return (char*)self + 0x50;
}

// @f4 0x141cdd0f0  bsmain/BSProceduralGeometry.h:162
// Returns its argument unchanged.
void* BSProceduralGeometry_Lightning_Instance_QGeometry(void* object)
{
    return object;
}

// @f4 0x141cdd100  bsmain/BSProceduralGeometry.h:52
namespace ns_BSProceduralGeometry_Geometry_QNormals {
// An eight-byte value returned through memory.
struct Value
{
    Value(const Value& other) : value(other.value) {}

    uint64_t value;
};

struct Geometry
{
    Value BSProceduralGeometry_Geometry_QNormals() const;

    uint8_t unk00[0x28];
    Value Normals; // 0x28
};

// Returns a copy of the value.
Value Geometry::BSProceduralGeometry_Geometry_QNormals() const
{
    return Normals;
}
}   // namespace ns_BSProceduralGeometry_Geometry_QNormals

// @f4 0x141cdd110  bsmain/BSProceduralGeometry.h:47
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned short unk02;
};

unsigned short BSProceduralGeometry_Geometry_QNumTris(C* self)
{
    return self->unk02;
}

// @f4 0x141cdd120  bsmain/BSProceduralGeometry.h:46
unsigned short BSProceduralGeometry_Geometry_QNumVerts(const unsigned short* value)
{
    return *value;
}

// @f4 0x141cdd130  bsmain/BSProceduralGeometry.h:54
namespace ns_BSProceduralGeometry_Geometry_QTangentSpace {
struct Geometry {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    unsigned char bFreeResources;
    unsigned char bTangentSpace;
    unsigned char QTangentSpace();
};

unsigned char Geometry::QTangentSpace()
{
    return bTangentSpace;
}
}   // namespace ns_BSProceduralGeometry_Geometry_QTangentSpace

// @f4 0x141cdd140  bsmain/BSProceduralGeometry.h:49
// lea rax, [rcx + 0x10]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QTexCoords(void* self)
{
    return (char*)self + 0x10;
}

// @f4 0x141cdd150  bsmain/BSProceduralGeometry.h:50
// mov rax, qword ptr [rcx + 0x18]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QTriIndices(void* self, void* a2)
{
    return *(void**)((char*)self + 0x18);
}

// @f4 0x141cdd160  bsmain/BSProceduralGeometry.h:51
// lea rax, [rcx + 0x20]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QVertColors(void* self)
{
    return (char*)self + 0x20;
}

// @f4 0x141cdd170  bsmain/BSProceduralGeometry.h:48
// lea rax, [rcx + 8]. // src: reasoned name

void* BSProceduralGeometry_Geometry_QVerts(void* self)
{
    return (char*)self + 8;
}

// @f4 0x141cdd180  bscore/BSTArray.inl:451
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_SetAllocSize {
struct ScrapHeap;
struct ArrayOperations;

struct ScrapWordArray
{
    ScrapHeap* heap;
    uint16_t* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct ArrayAllocation
{
    const ArrayOperations* operations;
    ScrapWordArray* array;

    explicit ArrayAllocation(ScrapWordArray* array);
};

extern const ArrayOperations BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

inline ArrayAllocation::ArrayAllocation(ScrapWordArray* storage)
    : operations(&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), array(storage) {}

bool BSTArrayBase_SetAllocSize(uint32_t* count, ArrayAllocation* allocation, uint32_t capacity,
                  uint32_t requested, uint32_t elementSize);

bool BSTArray_unsigned_short_BSScrapArrayAllocator_SetAllocSize(ScrapWordArray* array, uint32_t aiAllocSize)
{
    const uint32_t capacity = array->capacity;
    ArrayAllocation allocation(array);
    return BSTArrayBase_SetAllocSize(&array->count, &allocation, capacity,
                        aiAllocSize, sizeof(*array->entries));
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_SetAllocSize

// @f4 0x141cdd1c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSProceduralGeometry {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSProceduralGeometry(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSProceduralGeometry(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_SetAllocSize_BSProceduralGeometry

// @f4 0x141cdd200  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_SetAllocSize {
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// ScrapHeap  // src: PDB 1.10.155
struct ScrapHeap;

// BSTArray<NiPoint3,BSScrapArrayAllocator> : BSScrapArrayAllocator, BSTArrayBase  // src: PDB 1.10.155
struct NiPoint3Array : BSScrapArrayAllocator, BSTArrayBase
{
    bool BSTArray_NiPoint3_BSScrapArrayAllocator_SetAllocSize(unsigned int aiAllocSize);
};

// ScrapArrayFunctor  // src: PDB 1.10.155
struct ScrapArrayFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  // src: modding community
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, ScrapArrayFunctor* functor, uint32_t uiAllocSize, uint32_t aiAllocSize, uint32_t itemSize);

// BSTArray<NiPoint3,BSScrapArrayAllocator>::SetAllocSize  // src: PDB 1.10.155
bool NiPoint3Array::BSTArray_NiPoint3_BSScrapArrayAllocator_SetAllocSize(unsigned int aiAllocSize)
{
    unsigned int uiAllocSize = this->capacity;
    ScrapArrayFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    return BSTArrayBase_SetAllocSize(this, &functor, uiAllocSize, aiAllocSize, sizeof(NiPoint3));
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_SetAllocSize

// @f4 0x141cdd270  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSProceduralGeometry {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_BSProceduralGeometry(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSProceduralGeometry_Lightning_Instance_BranchInfoArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 12  /* sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 12  /* sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_BSProceduralGeometry(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_BSProceduralGeometry(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BSProceduralGeometry

// @f4 0x142af4e10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSProceduralGeometry {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSProceduralGeometry();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSProceduralGeometry()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSProceduralGeometry);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSProceduralGeometry

// @f4 0x142bfe740
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSProceduralGeometry()
{
}

// @f4 0x142bfe750
namespace ns_atexit_fBendableSplineSagPct {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fBendableSplineSagPct;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBendableSplineSagPct:General" (the key of the setting at fBendableSplineSagPct)
void DestroyINISetting_fBendableSplineSagPct_General()
{
	fBendableSplineSagPct = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fBendableSplineSagPct));
	Setting_dtor(&fBendableSplineSagPct);
}
}   // namespace ns_atexit_fBendableSplineSagPct

// @f4 0x142bfe790


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBendableSplineSegmentLengthPct:General" (the key of the setting at BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct)
void DestroyINISetting_fBendableSplineSegmentLengthPct_General()
{
	BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct));
	Setting_dtor(&BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct);
}
