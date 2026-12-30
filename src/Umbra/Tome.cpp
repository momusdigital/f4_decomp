// Functions of Umbra/Tome in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a3980
// Offset from the start of the owning block to an array; zero means no array.
template <class T>
struct BlockOffset
{
    uint32_t offset;

    const T* Get(const void* block) const
    {
        return offset == 0 ? 0 : reinterpret_cast<const T*>(static_cast<const uint8_t*>(block) + offset);
    }
};

// Finds which group holds a value. Groups and values are stored as offsets from the start of
// the block; without a group table every value is its own group.
struct GroupedValueBlock
{
    uint8_t unk00[0x40];
    int32_t count;
    uint8_t unk44[0x8];
    BlockOffset<int32_t> groupStarts;
    BlockOffset<int32_t> values;

    int FindValue(int value) const
    {
        int valueCount = count;
        const int32_t* value0 = values.Get(this);
        for (int i = 0; i < valueCount; ++i)
        {
            if (*value0 == value)
                return i;
            ++value0;
        }
        return -1;
    }

    int Umbra_Tome_findObjectIndex(int value) const;
};

int GroupedValueBlock::Umbra_Tome_findObjectIndex(int value) const
{
    if (groupStarts.Get(this))
    {
        int groupCount = count;
        for (int group = 0; group < groupCount; ++group)
        {
            const int32_t* groupValues = values.Get(this) + groupStarts.Get(this)[group];
            int groupSize = groupStarts.Get(this)[group + 1] - groupStarts.Get(this)[group];
            for (int i = 0; i < groupSize; ++i)
            {
                if (groupValues[i] == value)
                    return group;
            }
        }
        return -1;
    }
    return FindValue(value);
}

// @f4 0x1428a3ce0
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

void Umbra_Tome_getBounds(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->u14;
	apArg1->u4 = apThis->u18;
	apArg1->u8 = apThis->u1c;
	apArg2->u0 = apThis->u20;
	apArg2->u4 = apThis->u24;
	unsigned int u282 = apThis->u28;
	apArg2->u8 = u282;
}

// @f4 0x1428a3d70
struct OffsetTable {
    uint64_t unk00[17];
    uint32_t tableOffset;
    uint32_t unk8c;
    int32_t index;
};

struct TableOffset {
    uint32_t value;
};

int Umbra_Tome_getCellCount(OffsetTable* t)
{
    TableOffset offset = { t->tableOffset };
    return offset.value == 0 ? offset.value : ((int*)((char*)t + offset.value))[t->index];
}

// @f4 0x1428a40a0
namespace ns_Umbra_Tome_getGateCount {
namespace Umbra {

// Tome: one block of precomputed visibility data (only the fields this function reads).
class Tome {
public:
    int getGateCount() const;  // src: modding community (Buffout 4 PDB)

private:
    uint8_t header[0x68];
    int gateCount;  // 0x68
};

// The number of gates (doors and other openings whose state can change) in this tome.
int Tome::getGateCount() const
{
    return gateCount;
}

}  // namespace Umbra
}   // namespace ns_Umbra_Tome_getGateCount

// @f4 0x1428a40f0
struct PackedBitField
{
    int32_t bitCount;
    uint32_t wordsOffset;
};

struct PackedBitFieldOwner
{
    size_t Umbra_Tome_getGateStateSize() const;
};

size_t PackedBitFieldOwner::Umbra_Tome_getGateStateSize() const
{
    const size_t bitFieldOffset = 0x68;
    const uint8_t* header = reinterpret_cast<const uint8_t*>(this);
    const PackedBitField& field = *reinterpret_cast<const PackedBitField*>(header + bitFieldOffset);
    const int32_t wordCount = (field.bitCount + 31) >> 5;
    return static_cast<size_t>(wordCount) * sizeof(uint32_t);
}

// @f4 0x1428a4130
// Reasoned: a table stored at a self-relative offset (0x6c; 0 = none); entry i.
struct Umbra_Tome_getGateUserID_Object
{
    int32_t Umbra_Tome_getGateUserID(int32_t index) const;

    uint8_t  unk00[0x6c];
    uint32_t tableOffset; // 0x6c
};

int32_t Umbra_Tome_getGateUserID_Object::Umbra_Tome_getGateUserID(int32_t index) const
{
    const int32_t* table = tableOffset == 0 ? NULL : (const int32_t*)((const char*)this + tableOffset);
    return table[index];
}

// @f4 0x1428a4440
namespace ns_Umbra_Tome_getObjectBounds {
namespace Umbra
{
class Vector3
{
 public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float x;
    float y;
    float z;
};

class AABB
{
 public:
    Vector3 getMin() const
    {
        return Vector3(m_min[0], m_min[1], m_min[2]);
    }

    Vector3 getMax() const
    {
        return Vector3(m_max[0], m_max[1], m_max[2]);
    }

 private:
    float m_min[3];
    float m_max[3];
};

class DataPtr
{
 public:
    template <class T> const T* getAddr(const void* base) const
    {
        return (const T*)((const char*)base + m_offset);
    }

    unsigned int m_offset;
};

class ImpTome
{
 public:
    AABB getObjectBounds(int index) const
    {
        const AABB* bounds = m_objectBounds.getAddr<AABB>(this);
        return bounds[index];
    }

 private:
    unsigned char m_header[0x44];
    DataPtr m_objectBounds;
};

class Tome
{
 public:
    void getObjectBounds(int index, Vector3& mn, Vector3& mx) const;
};

// src: PDB 1.10.155 0x1428a4440 (Umbra::Tome::getObjectBounds)
void Tome::getObjectBounds(int index, Vector3& mn, Vector3& mx) const
{
    AABB bounds = ((const ImpTome*)this)->getObjectBounds(index);
    mn = bounds.getMin();
    mx = bounds.getMax();
}
}
}   // namespace ns_Umbra_Tome_getObjectBounds

// @f4 0x1428a4510
namespace ns_Umbra_Tome_getObjectCount {
namespace Umbra {

// Tome: one block of precomputed visibility data (only the fields this function reads).
class Tome {
public:
    int getObjectCount() const;  // src: modding community (Buffout 4 PDB)

private:
    uint8_t header[0x40];
    int objectCount;  // 0x40
};

// The number of objects (meshes the culling can hide) in this tome.
int Tome::getObjectCount() const
{
    return objectCount;
}

}  // namespace Umbra
}   // namespace ns_Umbra_Tome_getObjectCount

// @f4 0x1428a45f0
namespace ns_Umbra_Tome_getObjectUserID {
namespace Umbra
{
class ImpTome
{
 public:
    template <class T> const T* at(unsigned int offset) const
    {
        return !offset ? 0 : (const T*)((const char*)this + offset);
    }

    unsigned char m_header[0x4c];
    unsigned int m_objectRemap;
    unsigned int m_objectUserIDs;
};

class Tome
{
 public:
    unsigned int getObjectUserID(int index) const;
};

// src: PDB 1.10.155 0x1428a45f0 (Umbra::Tome::getObjectUserID); layout from the CK twin 0x142bbb700
unsigned int Tome::getObjectUserID(int index) const
{
    const ImpTome* imp = (const ImpTome*)this;
    if (imp->at<unsigned int>(imp->m_objectRemap))
        return (unsigned int)-1;
    return imp->at<unsigned int>(imp->m_objectUserIDs)[index];
}
}
}   // namespace ns_Umbra_Tome_getObjectUserID

// @f4 0x1428a4670
struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int32_t count;
    int32_t unk44;
    int32_t unk48;
    uint32_t offset4c;
    uint32_t offset50;
};

extern int32_t* Umbra_ImpTome_getUserIDs_int(Container* container, int index);

static inline const int32_t& LocalMin(const int32_t& first, const int32_t& second)
{
    return first <= second ? first : second;
}

int32_t Umbra_Tome_getObjectUserIDs(Container* container, int index, int32_t* out, int maxCount)
{
    uint32_t offset = container->offset4c;
    if (offset && (char*)container + offset) {
        int32_t* ranges = (int32_t*)((char*)container + offset);
        int32_t length = ranges[index + 1] - ranges[index];
        if (out) {
            int64_t count = LocalMin(length, maxCount);
            for (int64_t i = 0; i < count; ++i)
                out[i] = Umbra_ImpTome_getUserIDs_int(container, index)[i];
        }
        return length;
    }
    if (index < 0 || index >= container->count)
        return 0;
    int32_t value;
    if (offset && (char*)container + offset) {
        value = -1;
    } else {
        uint32_t off2 = container->offset50;
        int32_t* arr = off2 == 0 ? 0 : (int32_t*)((char*)container + off2);
        value = arr[index];
    }
    if (out && maxCount >= 1)
        *out = value;
    return 1;
}

// @f4 0x1428a47f0
namespace ns_Umbra_Tome_getSize {
namespace Umbra {

// Tome: one block of precomputed visibility data (only the fields this function reads).
class Tome {
public:
    uint32_t getSize() const;  // src: modding community (Buffout 4 PDB)

private:
    uint32_t magic;  // 0xBAADC0DE once the tome is no longer valid
    uint32_t unknown04;
    uint32_t size;   // in bytes
};

// The size of the tome in bytes, or 0 for a tome marked as invalid.
uint32_t Tome::getSize() const
{
    if (magic == 0xBAADC0DE) {
        return 0;
    }
    return size;
}

}  // namespace Umbra
}   // namespace ns_Umbra_Tome_getSize

// @f4 0x1428a4870
namespace ns_Umbra_Tome_getStatistic {
// Stand-in types reconstructed from the Umbra 3 SDK sources for the layouts
// and inline helpers this function uses. Member offsets follow the game's
// Tome/Tile data layout (ImpTome 0xac, ImpTile 0x34).
typedef unsigned int UINT32;
typedef unsigned char UINT8;

namespace Umbra
{
    class ImpTile;
    class ImpTome;
}

int Umbra_ImpTome_getNumClusterPortals(const Umbra::ImpTome* imp); // src: PDB 1.10.155 ?getNumClusterPortals@ImpTome@Umbra@@QEBAHXZ
unsigned int Umbra_ImpTile_getAccurateFindDataSize(const Umbra::ImpTile* tile); // src: PDB 1.10.155 ?getAccurateFindDataSize@ImpTile@Umbra@@SAIPEBV12@@Z

namespace Umbra
{
    enum PrivateStatistic
    {
        PRIVSTAT_PORTAL_GEOMETRY_DATA_SIZE,
        PRIVSTAT_BSP_NODE_DATA_SIZE,
        PRIVSTAT_BSP_PLANE_DATA_SIZE,
        PRIVSTAT_BASE_TILE_COUNT,
        PRIVSTAT_HIERARCHY_TILE_COUNT,
        PRIVSTAT_REGULAR_PORTAL_COUNT,
        PRIVSTAT_GATE_PORTAL_COUNT,
        PRIVSTAT_HIERARCHY_PORTAL_COUNT
    };

    struct Vector3
    {
        float x;
        float y;
        float z;
    };

    struct PackedAABB
    {
        int minX;
        int minY;
        int minZ;
    };

    class Portal
    {
    public:
        UINT32 link;
        UINT32 idx_z;
        UINT32 xmn_xmx;
        UINT32 ymn_ymx;
    };

    class ClusterNode
    {
    public:
        UINT32 portalIdx;
        UINT32 portalCount;
        PackedAABB bounds;
    };

    struct ObjectBounds
    {
        Vector3 mn;
        Vector3 mx;
    };

    struct ObjectDistance
    {
        Vector3 boundMin;
        float nearLimit;
        Vector3 boundMax;
        float farLimit;
    };

    class DataPtr
    {
    public:
        DataPtr(void) : m_offset(0) {}
        DataPtr(UINT32 ofs) : m_offset(ofs) {}
        DataPtr(void* base, void* alloc)
        {
            m_offset = alloc ? (UINT32)((size_t)alloc - (size_t)base) : 0;
        }

        bool operator!(void) const { return m_offset == 0; }
        UINT32 getOffset(void) const { return m_offset; }
        void* getAddr(void* base) const { return !m_offset ? 0 : (UINT8*)base + m_offset; }
        const void* getAddr(const void* base) const { return !m_offset ? 0 : (const UINT8*)base + m_offset; }
        const void* getAddrNoCheck(const void* base) const { return (const UINT8*)base + m_offset; }
    private:
        UINT32 m_offset;
    };

    class MemoryAccess
    {
    public:
        template <typename T> static void readElem(T& dst, const T* src)
        {
            dst = *src;
        }
    };

    class DataArray
    {
    public:
        DataArray(void) : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
        DataArray(const void* base, DataPtr ofs, int elemSize, int count)
            : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}

        bool operator!(void) const { return !m_ofs; }

        template <class T> void getElem(T& elem, int idx) const
        {
            const void* addr = m_ofs.getAddrNoCheck(m_base);
            MemoryAccess::readElem(elem, (const T*)addr + idx);
        }

        int getSizeInBytes() const
        {
            return (!!*this) ? m_count * m_elemSize : 0;
        }

        int getCount(void) const { return m_count; }

        const void* m_base;
        DataPtr m_ofs;
        int m_elemSize;
        int m_count;
    };

    struct SerializedTreeData
    {
        UINT32 m_nodeCount_mapWidth;
        DataPtr m_treeData;
        DataPtr m_map;
        UINT32 m_numSplitValues;
        DataPtr m_splitValues;

        int getNodeCount(void) const { return m_nodeCount_mapWidth >> 5; }
        int getMapWidth(void) const { return m_nodeCount_mapWidth & 0x1F; }
    };

    struct LeafTileMatchData
    {
        int m_matchTreeOfsAndCount;
        DataPtr m_cellLodMapping;
        int m_cellLodBitWidth;
        int m_cellLodElemWidth;

        int getMatchTreeOfs(void) const { return m_matchTreeOfsAndCount >> 3; }
        int getMatchTreeCount(void) const { return m_matchTreeOfsAndCount & 0x7; }
    };

    inline int bitVectorDwords(int x) { return (x + 31) >> 5; }
    inline int bitVectorSize(int x) { return bitVectorDwords(x) * (int)sizeof(UINT32); }

    class KDTree
    {
    public:
        static int getLUTSize(int numNodes);

        static UINT32 getNodeArraySize(int numNodes)
        {
            return (UINT32)bitVectorDwords(numNodes * 2);
        }

        static int getDataDwords(int numNodes)
        {
            return (int)getNodeArraySize(numNodes) + (getLUTSize(numNodes) >> 2);
        }
    };

    class Tome
    {
    public:
        enum Statistic
        {
            STAT_TOTAL_DATA_SIZE,
            STAT_PORTAL_DATA_SIZE,
            STAT_VIEWTREE_SIZE,
            STAT_ACCURATE_LOCATION_SIZE,
            STAT_PORTAL_GEOMETRY_SIZE,
            STAT_OBJECT_DATA_SIZE,
            STAT_TILE_COMMON_DATA_SIZE,
            STAT_CLUSTER_GRAPH_DATA_SIZE,
            STAT_MATCHING_DATA_SIZE
        };

        int getStatistic(Statistic statistic) const;
    };

    class ImpTome
    {
    public:
        UINT32 getSize(void) const { return m_size; }
        const SerializedTreeData& getTileTree(void) const { return m_tileTree; }
        int getTreeNodeCount(void) const { return m_tileTree.getNodeCount(); }
        int getNumObjects(void) const { return m_numObjects; }
        DataArray getObjectBounds(void) const { return DataArray(getBase(), m_objBounds, sizeof(ObjectBounds), m_numObjects); }
        DataArray getObjectDistances(void) const { return DataArray(getBase(), m_objDistances, sizeof(ObjectDistance), m_numObjects); }
        int getNumClusters(void) const { return m_numClusters; }
        int getNumClusterPortals(void) const;
        DataArray getClusterNodes(void) const { return DataArray(getBase(), m_clusters, sizeof(ClusterNode), getNumClusters()); }
        DataArray getClusterPortals(void) const { return DataArray(getBase(), m_clusterPortals, sizeof(Portal), getNumClusterPortals()); }
        int getObjectListElemWidth(void) const { return (int)(m_listWidths & ((1 << 5) - 1)); }
        int getObjectListCountWidth(void) const { return (int)((m_listWidths >> 5) & ((1 << 5) - 1)); }
        int getObjectListTotalWidth(void) const { return getObjectListElemWidth() + getObjectListCountWidth(); }
        int getClusterListElemWidth(void) const { return (int)((m_listWidths >> 10) & ((1 << 5) - 1)); }
        int getClusterListCountWidth(void) const { return (int)((m_listWidths >> 15) & ((1 << 5) - 1)); }
        int getClusterListTotalWidth(void) const { return getClusterListElemWidth() + getClusterListCountWidth(); }
        DataArray getObjectLists(void) const { return DataArray(getBase(), m_objectLists, sizeof(UINT32), bitVectorDwords(m_objectListSize * getObjectListTotalWidth())); }
        DataArray getClusterLists(void) const { return DataArray(getBase(), m_clusterLists, sizeof(UINT32), bitVectorDwords(m_clusterListSize * getClusterListTotalWidth())); }
        int getNumLeafTiles(void) const { return m_numLeafTiles; }
        int getNumMatchingTrees(void) const { return m_numMatchingTrees; }
        DataArray getTileOffsets(bool tilesArePointers) const { return DataArray(getBase(), m_tiles, tilesArePointers ? (int)sizeof(void*) : (int)sizeof(DataPtr), m_numTiles); }
        void* getTileBase(void) const { return getBase(); }
        const ImpTile* getTile(int idx, bool tilesArePointers) const
        {
            DataPtr ptr;
            getTileOffsets(tilesArePointers).getElem(ptr, idx);
            return (const ImpTile*)ptr.getAddr(getTileBase());
        }
        DataArray getMatchingData(void) const { return DataArray(getBase(), m_tileMatchingData, sizeof(LeafTileMatchData), getNumLeafTiles()); }
        DataArray getMatchingTrees(void) const { return DataArray(getBase(), m_matchingTrees, sizeof(SerializedTreeData), getNumMatchingTrees()); }

        static UINT32 getPrivateStatistic(const ImpTome* t, PrivateStatistic s);

        void* getBase(void) const { return (void*)this; }

        UINT32 m_versionMagic;
        UINT32 m_crc32;
        UINT32 m_size;
        float m_lodBaseDistance;
        UINT32 m_flags;
        Vector3 m_treeMin;
        Vector3 m_treeMax;
        SerializedTreeData m_tileTree;
        int m_numObjects;
        DataPtr m_objBounds;
        DataPtr m_objDistances;
        DataPtr m_userIDStarts;
        DataPtr m_userIDs;
        UINT32 m_listWidths;
        DataPtr m_objectLists;
        int m_objectListSize;
        DataPtr m_clusterLists;
        int m_clusterListSize;
        int m_numGates;
        DataPtr m_gateIndexMap;
        DataPtr m_gateVertices;
        int m_numGateVertices;
        DataPtr m_gateIndices;
        int m_numClusters;
        DataPtr m_clusters;
        DataPtr m_clusterPortals;
        DataPtr m_cellStarts;
        int m_numLeafTiles;
        int m_numTiles;
        int m_bitsPerSlotPath;
        DataPtr m_slotPaths;
        DataPtr m_tileLodLevels;
        DataPtr m_tiles;
        DataPtr m_tileMatchingData;
        DataPtr m_matchingTrees;
        int m_numMatchingTrees;
    };

    int ImpTome::getNumClusterPortals(void) const
    {
        return Umbra_ImpTome_getNumClusterPortals(this);
    }

    class ImpTile
    {
    public:
        enum Flags
        {
            TILEFLAG_ISLEAF = (1 << 0),
            TILEFLAG_ISEMPTY = (1 << 1)
        };

        UINT32 getSize(void) const { return ((UINT32)m_sizeAndFlags) >> 8; }
        UINT32 getFlags(void) const { return ((UINT32)m_sizeAndFlags) & 0xFF; }
        bool isLeaf(void) const { return (getFlags() & TILEFLAG_ISLEAF) != 0; }
        int getTreeNodeCount(void) const { return m_viewTree.getNodeCount(); }
        int getNumCells(void) const { return ((UINT32)m_numCellsAndClusters) & 0xFFFF; }

        static UINT32 getViewTreeDataSize(const ImpTile* t);
        static UINT32 getAccurateFindDataSize(const ImpTile* t) { return Umbra_ImpTile_getAccurateFindDataSize(t); }
        static UINT32 getPortalDataSize(const ImpTile* t);

        Vector3 m_treeMin;
        Vector3 m_treeMax;
        SerializedTreeData m_viewTree;
        int m_sizeAndFlags;
        float m_portalExpand;
        int m_numCellsAndClusters;
        DataPtr m_cells;
        DataPtr m_portals;
        DataPtr m_bsp;
        int m_numBspNodes;
        DataPtr m_planes;
        int m_numPlanes;
    };
}

int Umbra::Tome::getStatistic(Statistic type) const
{
    switch (type)
    {
    case STAT_TOTAL_DATA_SIZE:
        return ((const ImpTome*)this)->getSize();
    case STAT_PORTAL_DATA_SIZE:
    case STAT_TILE_COMMON_DATA_SIZE:
    case STAT_VIEWTREE_SIZE:
    case STAT_ACCURATE_LOCATION_SIZE:
        {
            int s = 0;
            int numTiles = ((const ImpTome*)this)->getTreeNodeCount();
            for (int i = 0; i < numTiles; i++)
            {
                const ImpTile* t = ((const ImpTome*)this)->getTile(i, false);
                if (!t)
                    continue;
                if (type == STAT_PORTAL_DATA_SIZE)
                    s += ImpTile::getPortalDataSize(t);
                else if (type == STAT_VIEWTREE_SIZE)
                    s += ImpTile::getViewTreeDataSize(t);
                else if (type == STAT_ACCURATE_LOCATION_SIZE)
                    s += ImpTile::getAccurateFindDataSize(t);
                else
                {
                    s += t->getSize();
                    s -= ImpTile::getPortalDataSize(t);
                    s -= ImpTile::getViewTreeDataSize(t);
                    s -= ImpTile::getAccurateFindDataSize(t);
                }
            }
            if (type == STAT_PORTAL_DATA_SIZE)
            {
                s += ((const ImpTome*)this)->getObjectLists().getSizeInBytes();
                s += ((const ImpTome*)this)->getClusterLists().getSizeInBytes();
            }
            return s;
        }

    case STAT_CLUSTER_GRAPH_DATA_SIZE:
        return ((const ImpTome*)this)->getClusterNodes().getSizeInBytes() +
               ((const ImpTome*)this)->getClusterPortals().getSizeInBytes();

    case STAT_OBJECT_DATA_SIZE:
        return ((const ImpTome*)this)->getObjectBounds().getSizeInBytes() +
               ((const ImpTome*)this)->getObjectDistances().getSizeInBytes() +
               ((const ImpTome*)this)->getNumObjects() * sizeof(UINT32);

    case STAT_PORTAL_GEOMETRY_SIZE:
        return ImpTome::getPrivateStatistic((const ImpTome*)this, PRIVSTAT_PORTAL_GEOMETRY_DATA_SIZE);

    case STAT_MATCHING_DATA_SIZE:
        {
            DataArray matchData = ((const ImpTome*)this)->getMatchingData();
            DataArray matchTrees = ((const ImpTome*)this)->getMatchingTrees();
            if (!matchData)
                return 0;
            int s = matchData.getSizeInBytes() + matchTrees.getSizeInBytes();
            int numTiles = ((const ImpTome*)this)->getTreeNodeCount();
            int leafIdx = 0;
            for (int i = 0; i < numTiles; i++)
            {
                const ImpTile* t = ((const ImpTome*)this)->getTile(i, false);
                if (!t || !t->isLeaf())
                    continue;

                LeafTileMatchData data;
                matchData.getElem(data, leafIdx++);

                s += bitVectorSize(data.m_cellLodBitWidth * data.m_cellLodElemWidth * t->getNumCells());

                for (int j = 0; j < data.getMatchTreeCount(); j++)
                {
                    SerializedTreeData tree;
                    matchTrees.getElem(tree, data.getMatchTreeOfs() + j);
                    s += KDTree::getDataDwords(tree.getNodeCount()) * (int)sizeof(UINT32) +
                        bitVectorSize(((tree.getNodeCount() + 1) / 2) * tree.getMapWidth());
                }
            }
            return s;
        }

    default:
        return 0;
    }
}
}   // namespace ns_Umbra_Tome_getStatistic

// @f4 0x1428a4c60
namespace ns_Umbra_Tome_getStatus {
// Umbra occlusion types.  // src: PDB 1.10.155
namespace Umbra {

// Umbra::Tome::Status  // src: PDB 1.10.155
enum Status {
    STATUS_OK = 0x0,
    STATUS_UNINITIALIZED = 0x1,
    STATUS_CORRUPT = 0x2,
    STATUS_OLDER_VERSION = 0x3,
    STATUS_NEWER_VERSION = 0x4,
    STATUS_BAD_ENDIAN = 0x5,
    STATUS_BAD_ALIGN = 0x6,
    STATUS_OUT_OF_MEMORY = 0x7,
};

struct Tome {
    unsigned int m_header;

    // Umbra::Tome::getStatus  // src: PDB 1.10.155
    Status getStatus();
};

Status Tome::getStatus()
{
    if (this == nullptr)
        return STATUS_UNINITIALIZED;

    unsigned int header = m_header;
    if ((header & 0xFFFF0000u) != 0xD6000000u)
        return ((((header >> 8) & 0xFFu) | ((header & 0xFFu) << 8)) == 0xD600u) ? STATUS_BAD_ENDIAN : STATUS_CORRUPT;

    unsigned int version = header & 0xFFFFu;
    if (version > 0x12u)
        return STATUS_NEWER_VERSION;
    if (version < 0x12u)
        return STATUS_OLDER_VERSION;
    return ((unsigned char)(size_t)this & 0xFu) != 0 ? STATUS_BAD_ALIGN : STATUS_OK;
}

} // namespace Umbra
}   // namespace ns_Umbra_Tome_getStatus

// @f4 0x1428a4cf0
struct Obj {
    char m_pad_0x0[0x90];
    int m_value;
};

int Umbra_Tome_getTileCount(Obj* self) { return self->m_value; }

// @f4 0x1428a4e60
// 1 for the 0xbaadc0de marker, otherwise the low 16 bits.
uint32_t Umbra_Tome_getVersion(const uint32_t* value)
{
    uint32_t v = *value;
    if (v == 0xBAADC0DE) {
        return 1;
    }
    return static_cast<uint16_t>(v);
}

// @f4 0x1428a4ea0
namespace ns_Umbra_Tome_init {
namespace {
    // Size of the data the header describes (third word); none for the placeholder magic.
    unsigned int GetRecordedSize(const unsigned int* pHeader)
    {
        return pHeader[0] == 0xBAADC0DE ? 0 : pHeader[2];
    }

    enum HeaderError { kOK, kNull, kBadMagic, kOldVersion, kNewVersion, kSwapped, kMisaligned, kTooSmall };

    // Error code for the header alone: magic, version and alignment.
    HeaderError CheckHeader(const unsigned int* pHeader)
    {
        HeaderError eError;
        if (!pHeader) {
            eError = kNull;
        } else {
            unsigned int uiMagic = pHeader[0];
            if ((uiMagic & 0xFFFF0000) != 0xD6000000) {
                eError = ((((uiMagic >> 8) & 0xFF) | ((uiMagic & 0xFF) << 8)) == 0xD600) ? kSwapped : kBadMagic;
            } else {
                unsigned int uiVersion = uiMagic & 0xFFFF;
                if (uiVersion > 0x12)
                    eError = kNewVersion;
                else if (uiVersion < 0x12)
                    eError = kOldVersion;
                else
                    eError = ((unsigned char)(unsigned __int64)pHeader & 0xF) ? kMisaligned : kOK;
            }
        }
        return eError;
    }
}

// Checks a data header in place. Returns 0 and stores the header pointer when it is usable; otherwise
// an error code: 1 null, 2 unknown magic, 3 older version, 4 newer version, 5 byte-swapped (other
// endianness), 6 not 16-byte aligned, 7 buffer smaller than the size the header records.
int Umbra_Tome_init(const unsigned int** ppHeader, const unsigned int* pHeader, unsigned __int64 uiBufferSize)
{
    HeaderError eError = CheckHeader(pHeader);
    if (eError == kOK) {
        if (uiBufferSize < GetRecordedSize(pHeader))
            eError = kTooSmall;
        else if (ppHeader)
            *ppHeader = pHeader;
    }
    return eError;
}
}   // namespace ns_Umbra_Tome_init

// @f4 0x1428a53f0
// Variable-width slot table: each slot holds a run of 32-bit values (reasoned name).
struct SlotTable
{
    int32_t pad0;
    uint32_t stamp;       // 0x4
    char pad8[0x38];
    int32_t slotCount;    // 0x40
    char pad44[8];
    uint32_t offsetsRel;  // 0x4c
    uint32_t dataRel;     // 0x50

    uint32_t* At(uint32_t rel)
    {
        uint32_t* p = 0;
        if (rel)
            p = (uint32_t*)((char*)this + rel);
        return p;
    }
    uint32_t* AtWide(uint64_t rel) { return rel ? (uint32_t*)((char*)this + rel) : 0; }
};

// SlotTable::SetSlot  // src: reasoned name
bool Umbra_Tome_setObjectUserIDs(SlotTable* table, int slot, const uint32_t* values, int count)
{
    if (slot < 0 || slot >= table->slotCount || !values)
        return false;

    uint32_t rel = table->offsetsRel;
    uint32_t* first = (rel ? table->AtWide(rel) : 0);
    int width = first ? first[slot + 1] - first[slot] : 1;
    if (width != count)
        return false;

    uint32_t* offsets = (rel ? table->AtWide(rel) : 0);
    if (offsets) {
        uint32_t* data = table->At(table->dataRel);
        uint32_t dst = 0;
        for (int64_t i = 0; i < count; i++)
            data[offsets[slot] + dst++] = values[i];
    } else {
        (!table->dataRel ? 0 : (uint32_t*)((char*)table + table->dataRel))[slot] = values[0];
    }
    table->stamp = 0xd15ab1ed;
    return true;
}
