// src/f4staging/f4blk_1400c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"

// @f4 0x1400c24e0
namespace f4m_1400c24e0 {
// src: RTTI
class NiAVObject;
// src: RTTI
class bhkNPCollisionObject;
// src: RTTI
class BGSProjectile;

// src: symbol map
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class NiAVObject
{
public:
    char Pad00[0x28];
    NiAVObject* m_pkParent;
};

namespace bhkUtilFunctions
{
    // src: PC_PDB_2019 0x141d8ce70
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

// src: PC_PDB_2019 0x1401cee10
int GetCollisionObjectIndexInSceneGraph(NiAVObject* apRoot, bhkNPCollisionObject* apObject, bool abA, bool abB, bool abC);

// src: RTTI
class ExtraAttachedArrows3D
{
public:
    class DataItem_1400c24e0
    {
    public:
        bool GetTreeIndex(NiAVObject* ap3DRoot, unsigned short& arusIndex) const;

        NiPointer<NiAVObject> spArrow3D;
        unsigned __int64 uiTimeStamp;
        BGSProjectile* pSource;
    };
};

// src: PC_PDB_2019 0x1400c24e0
bool ExtraAttachedArrows3D::DataItem_1400c24e0::GetTreeIndex(NiAVObject* ap3DRoot, unsigned short& arusIndex) const
{
    bool bResult = false;
    if (spArrow3D && ap3DRoot)
    {
        bhkNPCollisionObject* pCollision = bhkUtilFunctions::FindFirstCollisionObject(spArrow3D->m_pkParent);
        int iIndex = GetCollisionObjectIndexInSceneGraph(ap3DRoot, pCollision, true, true, true);
        bResult = iIndex >= 0;
        arusIndex = (unsigned short)iIndex;
    }
    return bResult;
}
}   // namespace f4m_1400c24e0

// @f4 0x1400c2550
namespace f4m_1400c2550 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return ((const T*)Allocator::data)[index]; }
};

class ExtraAttachedArrows3D : public BSExtraData {
public:
    // One stored arrow: 24 bytes, the first two 8-byte values take part in the comparison.
    struct DataItem {
        uint64_t uiKey;
        uint64_t uiValue;
        uint64_t uiReserved;
    };

    BSTArray<DataItem, BSTArrayHeapAllocator> DataArray;
    uint16_t usNextStorage;
    uint16_t usOldestStorage;

private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
};

// Reports whether the arrow list of arCompare holds anything this list does not hold.
// src: PC_PDB_2019 0x1400c2550
bool ExtraAttachedArrows3D::CompareImpl(const BSExtraData& arCompare) const
{
    const BSTArray<DataItem, BSTArrayHeapAllocator>& arCompareArray = ((const ExtraAttachedArrows3D&)arCompare).DataArray;
    const BSTArray<DataItem, BSTArrayHeapAllocator>& arThisArray = DataArray;
    uint32_t count = arThisArray.size;
    bool same = false;
    if (arCompareArray.size == count) {
        same = true;
        for (uint32_t i = 0; i < count && same; i++) {
            same = arThisArray[i].uiKey == arCompareArray[i].uiKey &&
                   arThisArray[i].uiValue == arCompareArray[i].uiValue;
        }
    }
    return !same;
}
}   // namespace f4m_1400c2550

// @f4 0x1400c25d0
namespace f4m_1400c25d0 {
struct S_25d0 {
    char pad[0x18];
    uint8_t b18;
    uint8_t b19;
};

bool FUN_1400c25d0(S_25d0* a, S_25d0* b)
{
    return b->b18 != a->b18 || b->b19 != a->b19;
}
}   // namespace f4m_1400c25d0

// @f4 0x1400c25f0
namespace f4m_1400c25f0 {
bool FUN_1400c25f0(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400c25f0

// @f4 0x1400c2600
namespace f4m_1400c2600 {
bool FUN_1400c2600(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400c2600

// @f4 0x1400c2610
namespace f4m_1400c2610 {
bool FUN_1400c2610(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400c2610

// @f4 0x1400c2620
namespace f4m_1400c2620 {
struct S_2620 {
    char pad[0x18];
    uint16_t w18;
    uint32_t d1c;
};

bool FUN_1400c2620(S_2620* a, S_2620* b)
{
    bool ret = false;
    if (b->w18 != a->w18)
        return true;
    if (b->d1c != a->d1c)
        ret = true;
    return ret;
}
}   // namespace f4m_1400c2620

// @f4 0x1400c2650
namespace f4m_1400c2650 {
extern "C" void FUN_140d06e20(void* a, void* b, uint32_t c, uint32_t d);

struct S { char pad[0x18]; uint32_t flags; };

void FUN_1400c2650(S* self, void* arg)
{
    FUN_140d06e20(arg, (char*)self + 0x18, 4, 4);
    self->flags &= 0xfffffffd;
}
}   // namespace f4m_1400c2650

// @f4 0x1400c2680
namespace f4m_1400c2680 {
struct SaveBuffer;
void FUN_140d0a110(SaveBuffer* buffer, uint32_t requiredCapacity);

struct SaveBuffer
{
    void* dispatchTable;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t position;

    void WriteFlags(uint32_t flags)
    {
        uint32_t nextPosition = position + sizeof(flags);
        if (nextPosition > capacity)
            FUN_140d0a110(this, nextPosition);
        memcpy(bytes + position, &flags, sizeof(flags));
        position = nextPosition;
    }
};

struct ExtraFlagsRecord
{
    void* dispatchTable;
    ExtraFlagsRecord* next;
    uint8_t type;
    uint32_t recordFlags;
    uint32_t flags;

    void FUN_1400c2680(SaveBuffer& buffer);
};

void ExtraFlagsRecord::FUN_1400c2680(SaveBuffer& buffer)
{
    const uint32_t transientFlag = 1u << 1;
    flags &= ~transientFlag;
    buffer.WriteFlags(flags);
}
}   // namespace f4m_1400c2680

// @f4 0x1400c26e0
namespace f4m_1400c26e0 {
class ExtraRefrPath {
public:
    virtual ~ExtraRefrPath();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t field68;
};

ExtraRefrPath* FUN_1400c26e0(ExtraRefrPath* self)
{
    self->unk08 = nullptr;
    self->type12 = 0xa1;
    self->ExtraRefrPath::ExtraRefrPath();
    self->unk10 = 0;
    self->field68 = 0;
    return self;
}
}   // namespace f4m_1400c26e0
