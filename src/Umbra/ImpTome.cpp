// Functions of Umbra/ImpTome in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <emmintrin.h>
#include <string.h>
#include <float.h>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1428a3cc0
void* Umbra_ImpTome_getBase(void* self) {
    return self;
}

// @f4 0x1428a3d60
namespace ns_Umbra_ImpTome_getCRC32 {
struct Object
{
    uint32_t unk00;
    uint32_t unk04;
};

uint32_t Umbra_ImpTome_getCRC32(Object* self)
{
    return self->unk04;
}
}   // namespace ns_Umbra_ImpTome_getCRC32

// @f4 0x1428a3d90
namespace ns_Umbra_ImpTome_getCellStarts {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x88];
	unsigned int u88;
	char pad8c[0x4];
	unsigned int u90;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

Arg1* Umbra_ImpTome_getCellStarts(Object* apThis, Arg1* apArg1)
{
	unsigned int u882 = apThis->u88;
	apArg1->p0 = apThis;
	apArg1->uc = 4;
	apArg1->u8 = u882;
	apArg1->u10 = apThis->u90 + 1;
	return apArg1;
}
}   // namespace ns_Umbra_ImpTome_getCellStarts

// @f4 0x1428a3dc0
namespace ns_Umbra_ImpTome_getClusterBounds {
namespace Umbra
{
    class Vector3
    {
    public:
        Vector3()
        {
            v[0] = v[1] = v[2] = 0.0f;
        }

        float v[3];
    };

    class AABB
    {
    public:
        AABB(const Vector3& mn, const Vector3& mx)
        {
            m_mn = mn;
            m_mx = mx;
        }

        Vector3 m_mn;
        Vector3 m_mx;
    };

    class PackedAABB
    {
    public:
        uint16_t m_min[3];
        uint16_t m_max[3];

        void unpack(const AABB& aabb, Vector3& outMin, Vector3& outMax) const;
    };

    class Cluster
    {
    public:
        uint32_t m_unk00;
        uint32_t m_unk04;
        PackedAABB m_bounds;
    };

    class ImpTome
    {
    public:
        uint32_t m_magic;
        uint32_t m_unk04;
        uint32_t m_size;
        uint32_t m_unk0c;
        uint32_t m_flags;
        Vector3 m_boundsMin;
        Vector3 m_boundsMax;
        uint32_t m_unk2c;
        uint32_t m_unk30;
        uint32_t m_unk34;
        uint32_t m_unk38;
        uint32_t m_unk3c;
        uint32_t m_objectCount;
        uint32_t m_objectBoundsOffset;
        uint32_t m_objectsOffset;
        uint32_t m_unk4c;
        uint32_t m_objectUserIDsOffset;
        uint32_t m_packedBits;
        uint32_t m_unk58;
        uint32_t m_unk5c;
        uint32_t m_unk60;
        uint32_t m_unk64;
        uint32_t m_gateCount;
        uint32_t m_gateUserIDsOffset;
        uint32_t m_unk70;
        uint32_t m_unk74;
        uint32_t m_unk78;
        uint32_t m_clusterCount;
        uint32_t m_clustersOffset;

        // src: reasoned (Umbra::ImpTome::getClusterBounds; sits in alphabetical order between TomeCollection::getBounds 0x1428a3d10 and Tome::getClusterCount 0x1428a3e80, wrapped by Tome::getClusterBounds at 0x1428a3e60)
        void getClusterBounds(Vector3& outMin, Vector3& outMax, int index) const;
    };

    void ImpTome::getClusterBounds(Vector3& outMin, Vector3& outMax, int index) const
    {
        const Cluster* clusters =
            reinterpret_cast<const Cluster*>(reinterpret_cast<const uint8_t*>(this) + m_clustersOffset);
        Cluster cluster = clusters[index];
        cluster.m_bounds.unpack(AABB(m_boundsMin, m_boundsMax), outMin, outMax);
    }
}
}   // namespace ns_Umbra_ImpTome_getClusterBounds

// @f4 0x1428a3fd0
namespace ns_Umbra_ImpTome_getClusterPortals {
struct Object;
uint32_t Umbra_ImpTome_getNumClusterPortals(Object* object);

// A description of the object's elements.
struct Desc
{
    Object* owner;  // 0x00
    uint32_t          count;  // 0x08
    uint32_t          stride; // 0x0c
    uint32_t          size;   // 0x10
};

struct Object
{
    Desc Umbra_ImpTome_getClusterPortals();

    uint8_t  unk00[0x84];
    uint32_t count; // 0x84
};

Desc Object::Umbra_ImpTome_getClusterPortals()
{
    uint32_t size = Umbra_ImpTome_getNumClusterPortals(this);
    Desc desc = { this, count, 0x10, size };
    return desc;
}
}   // namespace ns_Umbra_ImpTome_getClusterPortals

// @f4 0x1428a40e0
namespace ns_Umbra_ImpTome_getGateIndexMap {
struct Object {
    char pad00[0x6c];
    uint32_t offset;  // 6C
};

// Returns the address at the self-relative offset at +0x6c, or null when it is 0.
char* Umbra_ImpTome_getGateIndexMap(Object* object)
{
    uint32_t offset = object->offset;
    if (!offset) {
        return 0;
    }
    return reinterpret_cast<char*>(object) + offset;
}
}   // namespace ns_Umbra_ImpTome_getGateIndexMap

// @f4 0x1428a4200
namespace ns_Umbra_ImpTome_getMatchingData {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8c];
	unsigned int u8c;
	char pad90[0x14];
	unsigned int ua4;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

Arg1* Umbra_ImpTome_getMatchingData(Object* apThis, Arg1* apArg1)
{
	unsigned int ua42 = apThis->ua4;
	apArg1->p0 = apThis;
	apArg1->uc = 0x10;
	apArg1->u8 = ua42;
	apArg1->u10 = apThis->u8c;
	return apArg1;
}
}   // namespace ns_Umbra_ImpTome_getMatchingData

// @f4 0x1428a4220
namespace ns_Umbra_ImpTome_getMatchingTrees {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0xa8];
	unsigned int ua8;
	unsigned int uac;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

Arg1* Umbra_ImpTome_getMatchingTrees(Object* apThis, Arg1* apArg1)
{
	unsigned int ua82 = apThis->ua8;
	apArg1->p0 = apThis;
	apArg1->uc = 0x14;
	apArg1->u8 = ua82;
	apArg1->u10 = apThis->uac;
	return apArg1;
}
}   // namespace ns_Umbra_ImpTome_getMatchingTrees

// @f4 0x1428a42f0
struct OffsetTable {
    uint64_t unk00[17];
    uint32_t tableOffset;
    uint32_t unk8c;
    int32_t index;
};

struct TableOffset {
    uint32_t value;
};

int Umbra_ImpTome_getNumCells(OffsetTable* t)
{
    TableOffset offset = { t->tableOffset };
    return offset.value == 0 ? offset.value : ((int*)((char*)t + offset.value))[t->index];
}

// @f4 0x1428a4310
// Returns the end of the data described by a self-relative table block: an explicit end from the offsets list when
// present, otherwise the last 20-byte segment's start + size. Real names unknown.

struct Segment
{
    uint32_t start;   // 00
    uint32_t size;    // 04
    uint32_t Start_z;
    uint32_t End_x;
    uint32_t End_y;
};

struct Block
{
    uint32_t GetEnd() const;

    char unk00[0x7c];
    int32_t segmentCount;       // 7c
    uint32_t segmentsOffset;    // 80 (from the block start)
    char unk84[0xb0 - 0x84];
    int32_t endIndex;           // b0
    uint32_t hasEnds;           // b4
    uint32_t endsOffset;        // b8 (from the block start)
};

uint32_t Block::GetEnd() const
{
    if (hasEnds)
        return ((const uint32_t*)((const char*)this + endsOffset))[endIndex];
    const Segment* segments = (const Segment*)((const char*)this + segmentsOffset);
    Segment last = segments[segmentCount - 1];
    return last.start + last.size;
}

// @f4 0x1428a4420
// src: reasoned (a view over a block of 24-byte records)
struct RecordView
{
    RecordView(void* o, uint32_t n, uint32_t s, uint32_t f) : owner(o), count(n), stride(s), first(f) {}

    void*    owner;  // 0x00
    uint32_t count;  // 0x08
    uint32_t stride; // 0x0C
    uint32_t first;  // 0x10
};

// src: reasoned
struct RecordBlock
{
    RecordView Umbra_ImpTome_getObjectBounds();

    uint8_t  unk00[0x40];
    uint32_t first; // 0x40
    uint32_t count; // 0x44
};

// A view of the block's records.
RecordView RecordBlock::Umbra_ImpTome_getObjectBounds()
{
    return RecordView(this, count, 0x18, first);
}

// @f4 0x1428a4550
// Object that caches the two endpoints of a range.  src: reasoned from field usage.
struct RangeSource {
    char reserved0[0x40];       // +0x00 .. +0x3f
    uint32_t end;               // +0x40
    uint32_t reserved1;         // +0x44
    uint32_t start;             // +0x48
};

// Descriptor filled in for the range.  src: reasoned from field usage.
struct RangeView {
    RangeSource* owner;         // +0x00
    uint32_t start;             // +0x08
    uint32_t stride;            // +0x0c
    uint32_t end;               // +0x10
};

// Builds a range descriptor for the given source object.
RangeView* Umbra_ImpTome_getObjectDistances(RangeSource* source, RangeView* out)
{
    uint32_t start = source->start;
    out->owner = source;
    out->stride = 0x20;
    out->start = start;
    out->end = source->end;
    return out;
}

// @f4 0x1428a4570
// An object with packed flags at +0x54.  src: reasoned name
struct Flags {
    char unknown000[0x54];
    uint32_t bits;

    uint32_t Umbra_ImpTome_getObjectListCountWidth() const;
};

// The 5-bit field at bit 5.
uint32_t Flags::Umbra_ImpTome_getObjectListCountWidth() const
{
    return (bits >> 5) & 31;
}

// @f4 0x1428a4580
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt54By1F(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[21]) & 0x1f;
}

// @f4 0x1428a4590
namespace ns_Umbra_ImpTome_getObjectListTotalWidth {
struct Object {
    char pad00[0x54];
    uint32_t packed;  // 54
};

// Sum of the two 5-bit fields at the bottom of the value at +0x54.
uint32_t Umbra_ImpTome_getObjectListTotalWidth(Object* object)
{
    uint32_t packed = object->packed;
    return ((packed >> 5) & 0x1F) + (packed & 0x1F);
}
}   // namespace ns_Umbra_ImpTome_getObjectListTotalWidth

// @f4 0x1428a45b0
namespace ns_Umbra_ImpTome_getObjectLists {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x54];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

Arg1* Umbra_ImpTome_getObjectLists(Object* apThis, Arg1* apArg1)
{
	unsigned int u582 = apThis->u58;
	apArg1->p0 = apThis;
	apArg1->uc = 4;
	apArg1->u8 = u582;
	apArg1->u10 = (int)(((((apThis->u54 >> 5) & 0x1f) + (apThis->u54 & 0x1f)) * apThis->u5c) + 0x1f) >> 5;
	return apArg1;
}
}   // namespace ns_Umbra_ImpTome_getObjectLists

// @f4 0x1428a4cc0
struct ObjectWithTable
{
    char pad[0xa0];
    uint32_t tableOffset;
};

void* Umbra_ImpTome_getTile(void* self, int32_t index, bool wide)
{
    int64_t idx = (wide & 1) ? static_cast<int64_t>(index) : static_cast<int64_t>(index);
    if (wide)
    {
        uint64_t* table = reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(self) + reinterpret_cast<ObjectWithTable*>(self)->tableOffset);
        return reinterpret_cast<void*>(table[idx]);
    }
    uint32_t* table = reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(self) + reinterpret_cast<ObjectWithTable*>(self)->tableOffset);
    uint32_t value = table[idx];
    if (!value)
        return nullptr;
    return (reinterpret_cast<char*>(self) + value);
}

// @f4 0x1428a4d00
struct Source {
    char pad0[0x90];
    unsigned int valueB;
    char pad1[0xc];
    unsigned int valueA;
};

struct Output {
    void* object;
    unsigned int valueA;
    unsigned int elemSize;
    unsigned int valueB;
};

Output* Umbra_ImpTome_getTileOffsets(Source* source, Output* out, bool flag) {
    out->valueA = source->valueA;
    out->object = source;
    out->elemSize = flag ? 8u : 4u;
    out->valueB = source->valueB;
    return out;
}

// @f4 0x1428a4d90
struct Obj {
    char m_pad_0x0[0xb0];
    int m_value;
};

int Umbra_ImpTome_getTomeCount(Obj* self) { return self->m_value; }

// @f4 0x1428a4da0
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* Umbra_ImpTome_getTreeMax(UnkObject* self) {
    return &self->unk20;
}

// @f4 0x1428a4db0
// Umbra_ImpTome_getTreeMin: returns the address of the sub-object at offset 0x14.
// src: reasoned name from the field-address-return shape.
struct Self {
    void* f00; void* f08;
    int   f10;
    char  value14;
};

void* Umbra_ImpTome_getTreeMin(Self* self) {
    return &self->value14;
}

// @f4 0x1428a4dc0
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightDwordAt2CBy5(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[11]) >> 0x5;
}

// @f4 0x1428a4dd0
namespace ns_Umbra_ImpTome_getUserIDCount {
// src: PDB 1.10.155  ?getUserIDCount@ImpTome@Umbra@@QEBAHH@Z

namespace Umbra {

struct ImpTome {
    int getUserIDCount(int index) const;
};

int ImpTome::getUserIDCount(int index) const
{
    uint32_t off1 = *(const uint32_t*)(this + 0x4c);
    uint32_t off2 = *(const uint32_t*)(this + 0x4c);
    const int* first = 0;
    const int* second = 0;
    if (off1 != 0) {
        second = reinterpret_cast<const int*>((const char*)this + off1);
        first = reinterpret_cast<const int*>((const char*)this + off2);
    }
    return second[index + 1] - first[index];
}

} // namespace Umbra
}   // namespace ns_Umbra_ImpTome_getUserIDCount

// @f4 0x1428a4e00
namespace ns_Umbra_ImpTome_getUserIDStarts {
struct Object {
    char pad00[0x4c];
    uint32_t offset;  // 4C
};

// Returns the address at the self-relative offset at +0x4c, or null when it is 0.
char* Umbra_ImpTome_getUserIDStarts(Object* object)
{
    uint32_t offset = object->offset;
    if (!offset) {
        return 0;
    }
    return reinterpret_cast<char*>(object) + offset;
}
}   // namespace ns_Umbra_ImpTome_getUserIDStarts

// @f4 0x1428a4e10
namespace ns_Umbra_ImpTome_getUserIDs_int {
struct Object {
    char pad00[0x4c];
    uint32_t indexOffset;  // 4C
    uint32_t dataOffset;   // 50
};

// The element of the data block (+0x50 offset) at the position stored in slot index of the index block (+0x4c offset).
int32_t* Umbra_ImpTome_getUserIDs_int(Object* object, int index)
{
    int32_t* indices = 0;
    int32_t* data = 0;
    if (object->dataOffset) {
        data = reinterpret_cast<int32_t*>(reinterpret_cast<char*>(object) + object->dataOffset);
    }
    if (object->indexOffset) {
        indices = reinterpret_cast<int32_t*>(reinterpret_cast<char*>(object) + object->indexOffset);
    }
    return data + indices[index];
}
}   // namespace ns_Umbra_ImpTome_getUserIDs_int

// @f4 0x1428a4e40
namespace ns_Umbra_ImpTome_getUserIDs {
struct Object {
    char pad00[0x50];
    uint32_t offset;  // 50
};

// Returns the address at the self-relative offset at +0x50, or null when it is 0.
char* Umbra_ImpTome_getUserIDs(Object* object)
{
    uint32_t offset = object->offset;
    if (!offset) {
        return 0;
    }
    return reinterpret_cast<char*>(object) + offset;
}
}   // namespace ns_Umbra_ImpTome_getUserIDs

// @f4 0x1428a4e80
int Umbra_ImpTome_getVersionMagic(int* self)
{
    return *self;
}

// @f4 0x1428a4e90
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt10By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[4]) & 0x1;
}

// @f4 0x1428e3bd0
// The part at 0x08: a block whose first word is its size including an 8-byte header.
struct Umbra_ImpTome_computeCRC32_Block
{
    void Umbra_crc32Hash_uint(uint64_t payloadSize);
    uint32_t size; // 0x00
};

// Reasoned: hands the block its payload size.
struct Umbra_ImpTome_computeCRC32_Owner
{
    void Umbra_ImpTome_computeCRC32();

    uint64_t            unk00;
    Umbra_ImpTome_computeCRC32_Block block; // 0x08
};

void Umbra_ImpTome_computeCRC32_Owner::Umbra_ImpTome_computeCRC32()
{
    block.Umbra_crc32Hash_uint((uint64_t)block.size - 8);
}

// @f4 0x1428e4080
namespace ns_Umbra_ImpTome_getPrivateStatistic {
namespace Umbra
{
    enum PrivateStatistic
    {
        PrivateStatistic0 = 0,
        PrivateStatistic1 = 1,
        PrivateStatistic2 = 2,
        PrivateStatistic3 = 3,
        PrivateStatistic4 = 4,
        PrivateStatistic5 = 5,
        PrivateStatistic6 = 6,
        PrivateStatistic7 = 7
    };
    struct RelativeOffset
    {
        uint32_t m_offset;
        bool isNull() const { return m_offset == 0; }
        RelativeOffset operator+(uint32_t bytes) const { RelativeOffset result = { m_offset + bytes }; return result; }
    };
    struct Range
    {
        uint32_t start;
        uint32_t count;
    };
    struct ImpTile
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
        uint32_t unk18;
        uint32_t unk1C;
        uint32_t unk20;
        uint32_t unk24;
        uint32_t unk28;
        uint8_t flags2C;
        uint8_t unk2D;
        uint8_t unk2E;
        uint8_t unk2F;
        uint32_t unk30;
        uint16_t portalCount;
        uint16_t unk36;
        uint32_t portalDataOffset;
        RelativeOffset vertexDataOffset;
        uint32_t unk40;
        uint32_t unk44;
        uint32_t unk48;
        uint32_t unk4C;
    };
    struct PortalData
    {
        Range vertices;
        Range getVertices() const { return vertices; }
        uint32_t unk08;
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
        uint32_t unk18;
        uint32_t unk1C;
        uint32_t unk20;
    };
    struct PortalVertex
    {
        uint32_t flags;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0C;
    };
    struct DataArray
    {
        const void* m_ptr;
        uint32_t m_ofs;
        size_t m_elemSize;
        int32_t m_count;
        template <typename T> T read(int64_t index) const
        {
            T result;
            memcpy(&result, static_cast<const uint8_t*>(m_ptr) + m_ofs + index * m_elemSize, sizeof(T));
            return result;
        }
    };
    class ImpTome
    {
    public:
        static unsigned int getPrivateStatistic(const ImpTome* tome, PrivateStatistic statistic);
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
        uint32_t unk18;
        uint32_t unk1C;
        uint32_t unk20;
        uint32_t unk24;
        uint32_t unk28;
        uint32_t unk2C;
        uint32_t unk30;
        uint32_t unk34;
        uint32_t unk38;
        uint32_t unk3C;
        uint32_t unk40;
        uint32_t unk44;
        uint32_t unk48;
        uint32_t unk4C;
        uint32_t unk50;
        uint32_t unk54;
        uint32_t unk58;
        uint32_t unk5C;
        uint32_t unk60;
        uint32_t unk64;
        uint32_t unk68;
        uint32_t unk6C;
        uint32_t unk70;
        uint32_t unk74;
        uint32_t unk78;
        uint32_t unk7C;
        uint32_t unk80;
        uint32_t unk84;
        uint32_t unk88;
        uint32_t unk8C;
        int32_t tileCount;
        uint32_t unk94;
        uint32_t unk98;
        uint32_t unk9C;
        uint32_t tilesOffset;
    };
}
static_assert(sizeof(Umbra::PortalData) == 36 && sizeof(Umbra::PortalVertex) == 16, "portal and vertex stride");
static_assert(offsetof(Umbra::ImpTile, flags2C) == 0x02C, "flags2C");
static_assert(offsetof(Umbra::ImpTile, portalCount) == 0x034, "portalCount");
static_assert(offsetof(Umbra::ImpTile, portalDataOffset) == 0x038, "portalDataOffset");
static_assert(offsetof(Umbra::ImpTile, vertexDataOffset) == 0x03C, "vertexDataOffset");
static_assert(offsetof(Umbra::ImpTile, unk44) == 0x044, "unk44");
static_assert(offsetof(Umbra::ImpTile, unk4C) == 0x04C, "unk4C");
static_assert(offsetof(Umbra::ImpTome, unk74) == 0x74, "unk74");
static_assert(offsetof(Umbra::ImpTome, tileCount) == 0x90, "tileCount");
static_assert(offsetof(Umbra::ImpTome, tilesOffset) == 0xA0, "tilesOffset");
// src: PDB 1.10.155
unsigned int Umbra::ImpTome::getPrivateStatistic(const ImpTome* tome, PrivateStatistic statistic)
{
    switch (statistic)
    {
    case Umbra::PrivateStatistic0:
        return tome->unk74 * 12ULL;
    case Umbra::PrivateStatistic1:
    case Umbra::PrivateStatistic2:
    case Umbra::PrivateStatistic3:
    case Umbra::PrivateStatistic4:
    {
        unsigned int result = 0;
        for (int64_t i = 0; i < tome->tileCount; ++i)
        {
            DataArray indexTable = { tome, tome->tilesOffset, sizeof(uint32_t), tome->tileCount };
            RelativeOffset ofs = indexTable.read<RelativeOffset>(i);
            if (!ofs.isNull())
            {
                const Umbra::ImpTile* tile = reinterpret_cast<const Umbra::ImpTile*>(reinterpret_cast<const uint8_t*>(tome) + ofs.m_offset);
                if (tile != 0)
                {
                    if (statistic == Umbra::PrivateStatistic1)
                        result += tile->unk44 * 8;
                    else if (statistic == Umbra::PrivateStatistic2)
                        result += tile->unk4C << 4;
                    else if (statistic == Umbra::PrivateStatistic3)
                        result += tile->flags2C & 1;
                    else if (statistic == Umbra::PrivateStatistic4)
                        result += static_cast<uint8_t>(~tile->flags2C) & 1;
                }
            }
        }
        return result;
    }
    case Umbra::PrivateStatistic5:
    case Umbra::PrivateStatistic6:
    case Umbra::PrivateStatistic7:
    {
        unsigned int result = 0;
        for (int64_t i = 0; i < tome->tileCount; ++i)
        {
            DataArray indexTable = { tome, tome->tilesOffset, sizeof(uint32_t), tome->tileCount };
            RelativeOffset ofs = indexTable.read<RelativeOffset>(i);
            if (!ofs.isNull())
            {
                const Umbra::ImpTile* tile = reinterpret_cast<const Umbra::ImpTile*>(reinterpret_cast<const uint8_t*>(tome) + ofs.m_offset);
                if (tile != 0)
                {
                    for (int32_t portalIndex = 0; portalIndex < tile->portalCount; ++portalIndex)
                    {
                        const Umbra::PortalData* portals = reinterpret_cast<const Umbra::PortalData*>(reinterpret_cast<const uint8_t*>(tile) + tile->portalDataOffset);
                        Umbra::PortalData portal = portals[portalIndex];
                        Umbra::Range r = portal.getVertices();
                        Umbra::RelativeOffset start = tile->vertexDataOffset + r.start * sizeof(Umbra::PortalVertex);
                        uint32_t count = r.count;
                        for (int32_t vertexIndex = 0; vertexIndex < static_cast<int32_t>(count); ++vertexIndex)
                        {
                            const Umbra::PortalVertex* vertices = reinterpret_cast<const Umbra::PortalVertex*>(reinterpret_cast<const uint8_t*>(tile) + start.m_offset);
                            Umbra::PortalVertex vertex = vertices[vertexIndex];
                            if (statistic == Umbra::PrivateStatistic5)
                            {
                                bool bit27 = ((vertex.flags >> 27) & 1) != 0;
                                bool bit26 = ((vertex.flags >> 26) & 1) != 0;
                                result += !bit27 && !bit26;
                            }
                            else if (statistic == Umbra::PrivateStatistic6)
                                result += (vertex.flags >> 27) & 1;
                            else if (statistic == Umbra::PrivateStatistic7)
                                result += (vertex.flags >> 26) & 1;
                        }
                    }
                }
            }
        }
        return result;
    }
    default:
        return 0;
    }
}
}   // namespace ns_Umbra_ImpTome_getPrivateStatistic

// @f4 0x1428ed750
namespace ns_Umbra_ImpTome_getTreeData {
int Umbra_KDTree_getLUTSize(int count);

struct Desc {
    Desc(struct Unk* owner_, uint32_t value_, uint32_t kind_, int32_t size_) : owner(owner_), value(value_), kind(kind_), size(size_) {}
    struct Unk* owner;
    uint32_t value;
    uint32_t kind;
    int32_t size;
};

struct Unk {
    Desc Umbra_ImpTome_getTreeData();
    char pad0[0x2c];
    uint32_t bitCount;
    uint32_t value;
};

Desc Unk::Umbra_ImpTome_getTreeData() {
    int count = bitCount >> 5;
    return Desc(this, value, 4, ((count * 2 + 31) >> 5) + (Umbra_KDTree_getLUTSize(count) >> 2));
}
}   // namespace ns_Umbra_ImpTome_getTreeData

// @f4 0x1429049f0
// Returns the pointer it is given (identity).
void* Umbra_ImpTome_getTileBase(void* object)
{
    return object;
}

// @f4 0x142904a00
namespace ns_Umbra_ImpTome_getTilePaths {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x90];
	unsigned int u90;
	unsigned int u94;
	unsigned int u98;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

Arg1* Umbra_ImpTome_getTilePaths(Object* apThis, Arg1* apArg1)
{
	unsigned int u982 = apThis->u98;
	apArg1->p0 = apThis;
	apArg1->uc = 4;
	apArg1->u8 = u982;
	apArg1->u10 = (int)((apThis->u94 * apThis->u90) + 0x1f) >> 5;
	return apArg1;
}
}   // namespace ns_Umbra_ImpTome_getTilePaths

// @f4 0x14290dc50
struct QuadPoint {
    float coord[3];

    QuadPoint(float x, float y, float z) {
        coord[0] = x;
        coord[1] = y;
        coord[2] = z;
    }
    QuadPoint operator+(const QuadPoint &b) const {
        return QuadPoint(coord[0] + b.coord[0], coord[1] + b.coord[1], coord[2] + b.coord[2]);
    }
    QuadPoint operator*(float f) const {
        return QuadPoint(coord[0] * f, coord[1] * f, coord[2] * f);
    }
    QuadPoint() {
        coord[0] = 0;
        coord[1] = 0;
        coord[2] = 0;
    }

    QuadPoint &operator=(const QuadPoint &other) {
        coord[0] = other.coord[0];
        coord[1] = other.coord[1];
        coord[2] = other.coord[2];
        return *this;
    }
};

struct QuadWeights {
    __m128 values;

    QuadWeights() { _mm_store_ps(values.m128_f32, _mm_setzero_ps()); }
};

struct PackedQuad {
    unsigned data;
    unsigned short plane;
    unsigned short reserved;
    unsigned minWeights;
    unsigned maxWeights;
};

extern __m128 Umbra_g_intScale;

static float interpolate(float low, float high, float weight) {
    return (1.0f - weight) * low + weight * high;
}

struct PortalTile {
    unsigned header[5];
    QuadPoint low, high;
    unsigned tableOffsets[17];
    unsigned pointOffset;

    QuadPoint Umbra_ImpTome_getClusterPortalCenter(const PackedQuad &packed) const;
    QuadPoint storedCenter(const PackedQuad &packed) const;
};
QuadPoint PortalTile::storedCenter(const PackedQuad &packed) const {
    QuadPoint result;
    const int index = int(packed.maxWeights >> 12);
    const QuadPoint *base =
        reinterpret_cast<const QuadPoint *>(reinterpret_cast<const char *>(this) + pointOffset);
    memcpy(result.coord, base[index].coord, sizeof(result.coord));
    return result;
}
QuadPoint PortalTile::Umbra_ImpTome_getClusterPortalCenter(const PackedQuad &packed) const {
    if (!(static_cast<unsigned char>(packed.data >> 27) & 1)) {
        QuadPoint first, third;
        const QuadPoint &low = this->low;
        const QuadPoint &high = this->high;
        // The midpoint uses the two opposing corners with no expansion.
        const float margin = 0.0f;
        QuadWeights weights;
        float t;
        int axis = (int(packed.data >> 29) & 6) / 2;
        const __m128 plane =
            _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(packed.plane)), Umbra_g_intScale);
        _mm_store_ss(&t, plane);
        const unsigned upper = packed.maxWeights;
        const unsigned lower = packed.minWeights;
        const __m128i quantized =
            _mm_set_epi32(upper & 0xffff, upper >> 16, lower & 0xffff, lower >> 16);
        weights.values = _mm_mul_ps(_mm_cvtepi32_ps(quantized), Umbra_g_intScale);
        first.coord[axis] = third.coord[axis] = interpolate(low.coord[axis], high.coord[axis], t);
        axis = (axis + 1) % 3;
        first.coord[axis] =
            interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[0]) - margin;
        third.coord[axis] =
            interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[1]) + margin;
        axis = (axis + 1) % 3;
        first.coord[axis] =
            interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[2]) - margin;
        third.coord[axis] =
            interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[3]) + margin;
        return (first + third) * 0.5f;
    }
    return storedCenter(packed);
}

// @f4 0x14290df60
namespace ns_Umbra_ImpTome_getGateBounds {
namespace Umbra {

struct Vector3 {
    float v[3];

    Vector3() {}
    Vector3(float x, float y, float z) {
        v[0] = x;
        v[1] = y;
        v[2] = z;
    }

    Vector3 operator-(const Vector3& b) const {
        return Vector3(v[0] - b.v[0], v[1] - b.v[1], v[2] - b.v[2]);
    }

    Vector3 operator+(const Vector3& b) const {
        return Vector3(v[0] + b.v[0], v[1] + b.v[1], v[2] + b.v[2]);
    }
};

struct Portal {
    char pad_C[0xC];
    unsigned int m_gateField;
};

struct ImpTome {
    char pad_70[0x70];
    int m_portalInfoOffset;
};

} // namespace Umbra

// src: PDB 1.10.155
// Umbra::ImpTome::getGateBounds(Umbra::Portal const &,Umbra::Vector3 const &,Umbra::Vector3 &,Umbra::Vector3 &)
void Umbra_ImpTome_getGateBounds(Umbra::ImpTome const* pImpTome, Umbra::Portal const& pPortal, Umbra::Vector3 const& pCenter, Umbra::Vector3& pBoundsMin, Umbra::Vector3& pBoundsMax)
{
    unsigned int n = pPortal.m_gateField >> 12;
    __int64 scaled = (__int64)n + (__int64)n + (__int64)n;
    pImpTome = (Umbra::ImpTome const*)((char const*)pImpTome + (unsigned int)pImpTome->m_portalInfoOffset);

    __int64 boundsData[3];
    boundsData[0] = *(__int64 const*)((char const*)pImpTome + scaled * 4);
    boundsData[1] = *(__int64 const*)((char const*)pImpTome + scaled * 4 + 8);
    boundsData[2] = *(__int64 const*)((char const*)pImpTome + scaled * 4 + 0x10);

    Umbra::Vector3 const* pBounds = (Umbra::Vector3 const*)boundsData;
    pBoundsMin = pBounds[0] - pCenter;
    pBoundsMax = pBounds[1] + pCenter;
}
}   // namespace ns_Umbra_ImpTome_getGateBounds
