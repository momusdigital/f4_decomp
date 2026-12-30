// Functions of Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e070a0  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:100
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBufferLayoutBufferElement() {
}

// @f4 0x141e070b0  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:106
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferLayoutBufferElement() {
}

// @f4 0x141e070c0  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:152
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBufferLayoutSlot() {
}

// @f4 0x141e070d0  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:158
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferLayoutSlot() {
}

// @f4 0x141e070e0  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:207
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclBufferLayout() {
}

// @f4 0x141e070f0  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:213
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferLayout() {
}

// @f4 0x141e07100  Havok/cloth/cloth/buffer/hclBufferLayout.h:65
struct Obj
{
    void* hclBufferLayout_BufferElement_ctor();
};

void* Obj::hclBufferLayout_BufferElement_ctor()
{
    return this;
}

// @f4 0x141e07110  Havok/cloth/cloth/buffer/hclBufferLayout.h:81
namespace ns_hclBufferLayout_Slot_ctor {
namespace hclBufferLayout {
class Slot {
public:
    Slot(class hkFinishLoadedObjectFlag);
};
}

hclBufferLayout::Slot::Slot(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hclBufferLayout_Slot_ctor

// @f4 0x141e07120  Havok/cloth/cloth/buffer/hclBufferLayout.h:49
namespace ns_hclBufferLayout_BufferElement_operator_new {
// src: PC_PDB_2019 0x141e07120
class hclBufferLayout {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclBufferLayout::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hclBufferLayout_BufferElement_operator_new

// @f4 0x141e07130  Havok/cloth/cloth/buffer/hclBufferLayout.h:71
namespace ns_hclBufferLayout_Slot_operator_new {
// src: PC_PDB_2019 0x141e07130
namespace hclBufferLayout {
class Slot {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hclBufferLayout::Slot::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hclBufferLayout_Slot_operator_new

// @f4 0x141e07140  Havok/cloth/cloth/buffer/hclBufferLayout.h:18
void* hclBufferLayout_operator_new(__int64, void* p)
{
    return p;
}

// @f4 0x142b11990  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:90
extern unsigned char hclBufferLayout_BufferElementClass_Members[];
extern unsigned char hclBufferLayoutBufferElementClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferLayoutBufferElementClass()
{
    hkClass_ctor(hclBufferLayoutBufferElementClass, "hclBufferLayoutBufferElement", 0, 4, 0, 0, 0, 0, hclBufferLayout_BufferElementClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b119f0  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:197
extern unsigned char hclBufferLayoutEnums[];
extern unsigned char hclBufferLayoutClass_Members[];
extern unsigned char hclBufferLayoutClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferLayoutClass()
{
    hkClass_ctor(hclBufferLayoutClass, "hclBufferLayout", 0, 26, 0, 0, hclBufferLayoutEnums, 2, hclBufferLayoutClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b11a60  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:180
extern uint64_t hclBufferLayoutTriangleFormatEnum;
extern uint64_t hclBufferLayoutClass_Members_3_m_enum;

void init_hclBufferLayoutClass_Members()
{
    hclBufferLayoutClass_Members_3_m_enum = hclBufferLayoutTriangleFormatEnum;
}

// @f4 0x142b11a70  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:142
extern unsigned char hclBufferLayout_SlotClass_Members[];
extern unsigned char hclBufferLayoutSlotClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferLayoutSlotClass()
{
    hkClass_ctor(hclBufferLayoutSlotClass, "hclBufferLayoutSlot", 0, 2, 0, 0, 0, 0, hclBufferLayout_SlotClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b11ad0  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:71
extern uint64_t hclRuntimeConversionInfoVectorConversionEnum;
extern uint64_t hclBufferLayout_BufferElementClass_Members_0_m_enum;

void init_hclBufferLayout_BufferElementClass_Members()
{
    hclBufferLayout_BufferElementClass_Members_0_m_enum = hclRuntimeConversionInfoVectorConversionEnum;
}

// @f4 0x142b11ae0  Havok/cloth/cloth/classes/reflections/hclBufferLayoutReflection.cpp:125
extern uint64_t hclBufferLayoutSlotFlagsEnum;
extern uint64_t hclBufferLayout_SlotClass_Members_0_m_enum;

void init_hclBufferLayout_SlotClass_Members()
{
    hclBufferLayout_SlotClass_Members_0_m_enum = hclBufferLayoutSlotFlagsEnum;
}
