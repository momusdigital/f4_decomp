// Functions of bsanimation/BSSpeedSampleData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "BSTArray.h"

// @f4 0x141897ad0  bsanimation/BSSpeedSampleData.cpp:14
namespace ns_BSSpeedSampleStateData_ctor {
struct BSSpeedSampleStateData;

struct BSSpeedSampleStateData
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned int iState; // +0x18
    int fDirectionMin; // +0x1c
    unsigned int fDirectionMax; // +0x20
    int fInputSpeedMin; // +0x24
    unsigned int fInputSpeedMax; // +0x28
};

void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSSpeedSampleStateData_ctor(BSSpeedSampleStateData* apArg1)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor(&apArg1->m10);
    apArg1->iState = 0xffffffff;
    apArg1->fDirectionMin = 0x7f7fffff;
    apArg1->fDirectionMax = 0xff7fffff;
    apArg1->fInputSpeedMin = 0x7f7fffff;
    apArg1->fInputSpeedMax = 0xff7fffff;
    return apArg1;
}
}   // namespace ns_BSSpeedSampleStateData_ctor

// @f4 0x141897b20  bsanimation/BSSpeedSampleData.cpp:61
namespace ns_BSSpeedSampleStateData_LoadBinary {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool Good() const;
    virtual void Seek(int);
    virtual size_t Tell() const;
    virtual void SetEndianSwap(bool);
    virtual size_t DoRead(void*, size_t);
    size_t m_uiAbsoluteCurrentPos;
    template<class T> void Read(T& value) { m_uiAbsoluteCurrentPos += DoRead(&value, sizeof(value)); }
};
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned);
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
};
struct BSSpeedSampleStateData {
    struct SpeedSample { float input, speed; };
    struct DirectionSampleData { BSTArray<SpeedSample> samples; float direction; };
    BSTArray<DirectionSampleData> DirSampleA;
    int iState;
    float fDirectionMin, fDirectionMax, fInputSpeedMin, fInputSpeedMax;
    void LoadBinary(NiBinaryStream& arStream);
};
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator*, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
template<> inline bool BSTArray<BSSpeedSampleStateData::SpeedSample>::SetSize(unsigned count) {
    if (!count) {
        if (data) size = 0;
    } else if (count != size && count > capacity) {
        bool ok;
        if (capacity == 0) ok = BSTArrayHeapAllocator_Allocate(this, count, sizeof(BSSpeedSampleStateData::SpeedSample));
        else ok = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(BSSpeedSampleStateData::SpeedSample));
        if (!ok) return false;
    }
    size = count;
    return true;
}

// src: PC_PDB_2019 0x141897b20
void BSSpeedSampleStateData::LoadBinary(NiBinaryStream& arStream) {
    unsigned uinumDirections = 0, uinumSpeedSamples = 0;
    arStream.Read(iState);
    arStream.Read(fDirectionMin);
    arStream.Read(fDirectionMax);
    arStream.Read(fInputSpeedMin);
    arStream.Read(fInputSpeedMax);
    arStream.Read(uinumDirections);
    DirSampleA.SetSize(uinumDirections);
    for (unsigned row = 0; row < uinumDirections; ++row) {
        arStream.Read(DirSampleA[row].direction);
        arStream.Read(uinumSpeedSamples);
        DirSampleA[row].samples.SetSize(uinumSpeedSamples);
        for (unsigned i = 0; i < uinumSpeedSamples; ++i) {
            SpeedSample* speeds = static_cast<SpeedSample*>(DirSampleA[row].samples.data);
            arStream.Read(speeds[i].input);
            speeds = static_cast<SpeedSample*>(DirSampleA[row].samples.data);
            arStream.Read(speeds[i].speed);
        }
    }
}
}   // namespace ns_BSSpeedSampleStateData_LoadBinary

// @f4 0x141897d10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSSpeedSampleStateData {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSSpeedSampleStateData(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSSpeedSampleStateData

// @f4 0x141897d30  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_ctor_BSSpeedSampleData {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_NiPoint2_BSTArrayHeapAllocator_ctor_BSSpeedSampleData(Object* apArg1)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_ctor_BSSpeedSampleData

// @f4 0x141897d50
namespace ns_BSSpeedSampleStateData_DirectionSampleData_ctor {
struct DirectionSampleData;

struct DirectionSampleData
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSSpeedSampleStateData_DirectionSampleData_ctor(DirectionSampleData* apArg1)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_BSSpeedSampleStateData_DirectionSampleData_ctor

// @f4 0x141897d90  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSSpeedSampleStateData {
void BSTArrayHeapAllocator_ctor(void* object);
void BSTArrayBase_ctor(void* object);

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems_BSSpeedSampleStateData(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry != 0)
        {
            BSTArrayHeapAllocator_ctor(entry);
            BSTArrayBase_ctor(&entry->unk10);
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSSpeedSampleStateData

// @f4 0x141897df0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSSpeedSampleStateData {
struct DirectionSampleData : public BSTArrayHeapAllocator, public BSTArrayBase
{
    uint64_t m18;
};

extern "C" void BSTArray_DestructItems_BSSpeedSampleStateData(void*, uint32_t, uint32_t);
extern "C" void BSTArray_ConstructDefaultItems_BSSpeedSampleStateData(void*, uint32_t, uint32_t);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" bool BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

class BSTArray_DirectionSampleData : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize_BSSpeedSampleStateData(uint32_t aiNewSize);
};

bool BSTArray_DirectionSampleData::BSTArray_SetSize_BSSpeedSampleStateData(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (data != nullptr)
        {
            if (size != 0)
            {
                DirectionSampleData* entry = (DirectionSampleData*)data;
                uint64_t count = size;
                do
                {
                    if (entry->data != nullptr)
                    {
                        entry->Deallocate();
                        entry->size = 0;
                    }
                    BSTArrayBase_dtor((BSTArrayBase*)entry);
                    BSTArrayHeapAllocator_dtor(entry);
                    entry++;
                    count--;
                } while (count != 0);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            result = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x20);
            }
            else
            {
                result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, 0x20);
            }
            if (result)
            {
                BSTArray_ConstructDefaultItems_BSSpeedSampleStateData(this, size, aiNewSize - size);
            }
        }
        else if (aiNewSize < oldSize)
        {
            BSTArray_DestructItems_BSSpeedSampleStateData(this, aiNewSize, oldSize - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_BSSpeedSampleStateData(this, oldSize, aiNewSize - oldSize);
        }
    }
    if (result)
    {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BSSpeedSampleStateData

// @f4 0x141897ef0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_SetSize {

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                               uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x141897ef0
template <>
bool BSTArray<NiPoint2, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
            success = true;
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
                success = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(NiPoint2));
            else
                success = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, sizeof(NiPoint2));
        }
    }

    return CommitSize(aiNewSize, success);
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_SetSize
