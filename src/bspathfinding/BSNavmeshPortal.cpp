// Functions of bspathfinding/BSNavmeshPortal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14250ff60  bspathfinding/BSNavmeshPortal.cpp:38
struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
    virtual void Unused7();
    virtual void WriteUInt8(uint8_t value);
    virtual void Unused9();
    virtual void Unused10();
    virtual void WriteUInt32(uint32_t value);
};

// Writes the record's 32-bit id, 16-bit index and byte (offsets 0, 4 and 6) to the stream.
void BSNavmeshTriangleEdgePortal_Write(const char* record, BSPathingStreamWrite& stream)
{
    stream.WriteUInt32(*reinterpret_cast<const uint32_t*>(record));
    stream.WriteUInt16(*reinterpret_cast<const uint16_t*>(record + 4));
    stream.WriteUInt8(*(record + 6));
}

// @f4 0x14250ffb0  bspathfinding/BSNavmeshPortal.cpp:52
class DispatchInterface_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t BSNavmeshTriangleEdgePortal_Read(uint64_t self, uint64_t arStream)
{
    reinterpret_cast<DispatchInterface_19*>(arStream)->Invoke(self);
    reinterpret_cast<DispatchInterface_26*>(arStream)->Invoke(self + 0x4);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_2f*>(arStream)->Invoke();
    if (!(static_cast<uint32_t>(callResult3) < 0x80)) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arStream);
        return reinterpret_cast<DispatchInterface_50*>(arStream)->Invoke(self + 0x6);
    }
    *reinterpret_cast<uint8_t*>(self + 0x6) = 3;
    return callResult3;
}

// @f4 0x142510020  bspathfinding/BSNavmeshPortal.cpp:73
struct Visitor {
    virtual void Unused0();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's second virtual function).
void BSNavmeshTriangleEdgePortal_FixupNumericID(void* object, Visitor* visitor)
{
    visitor->Visit(object);
}

// @f4 0x142510040  bspathfinding/BSNavmeshPortal.cpp:82
struct BSNavmeshTriangleEdgePortal
{
    uint32_t meshID;
    uint16_t triangleIndex;
    uint8_t edgeIndex;

    bool IsValid() const;
};

// src: PC_PDB_2019 0x142510040
bool BSNavmeshTriangleEdgePortal::IsValid() const
{
    bool valid = true;
    if (meshID == 0)
        valid = false;
    else if (triangleIndex == UINT16_MAX)
        valid = false;
    else if (edgeIndex >= 3)
        valid = false;
    return valid;
}

// @f4 0x142510070  bspathfinding/BSNavmeshPortal.cpp:103
struct Cls {
    void* unk00;
    uint16_t unk08;
};

struct Vtbl {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" void BSNavmeshTriangleDoorPortal_Write(Cls* self, Vtbl** obj)
{
    Vtbl* v = *obj;
    reinterpret_cast<void(*)(void*, uint16_t)>(v->unk30)(obj, self->unk08);
    void* p = self->unk00;
    if (p != nullptr) {
        void** pv = *reinterpret_cast<void***>(p);
        int r = reinterpret_cast<int(*)(void*)>(pv[1])(p);
        Vtbl* v2 = *obj;
        reinterpret_cast<void(*)(void*, int)>(v2->unk20)(obj, r);
        void* p2 = self->unk00;
        void** pv2 = *reinterpret_cast<void***>(p2);
        reinterpret_cast<void(*)(void*, void*)>(pv2[3])(p2, obj);
        return;
    }
    Vtbl* v3 = *obj;
    reinterpret_cast<void(*)(void*, int)>(v3->unk20)(obj, 0);
}

// @f4 0x1425100e0  bspathfinding/BSNavmeshPortal.cpp:115
struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Write(void* value);
};

void BSTPathingFactoryManager_Read_BSPathingDoor(BSPathingStreamRead* stream, void* object);

// Writes the object's member at +0x8 to the stream (its seventh virtual function), then the rest with BSTPathingFactoryManager_Read_BSPathingDoor.
void BSNavmeshTriangleDoorPortal_Read(char* object, BSPathingStreamRead& stream)
{
    stream.Write(object + 8);
    BSTPathingFactoryManager_Read_BSPathingDoor(&stream, object);
}

// @f4 0x142510120  bspathfinding/BSNavmeshPortal.cpp:127
namespace ns_BSNavmeshTriangleDoorPortal_FixupNumericID {
struct BSPathingDoor
{
    virtual void unk00();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void Call(); // slot 5
};

struct BSNavmeshTriangleDoorPortal
{
    void BSNavmeshTriangleDoorPortal_FixupNumericID();

    BSPathingDoor* target; // 0x00
};

// Forwards to the target.
void BSNavmeshTriangleDoorPortal::BSNavmeshTriangleDoorPortal_FixupNumericID()
{
    target->Call();
}
}   // namespace ns_BSNavmeshTriangleDoorPortal_FixupNumericID

// @f4 0x142510130  bspathfinding/BSNavmeshPortal.cpp:136
struct BSNavmeshTriangleDoorPortal
{
    uint64_t spDoor;
    uint16_t iOwningTriangleIndex;
    bool IsValid();
};

bool BSNavmeshTriangleDoorPortal::IsValid()
{
    bool result = true;
    if (spDoor == 0)
        return false;
    if (iOwningTriangleIndex == 0xffff)
        result = false;
    return result;
}
