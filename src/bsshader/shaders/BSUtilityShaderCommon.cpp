// Functions of bsshader/shaders/BSUtilityShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <new>
#include <emmintrin.h>
#include <string.h>
#include <float.h>
#include <windows.h>

// @f4 0x1428ff220
namespace f4m_1428ff220 {
// Reduces two vector pairs to scalar minima and maxima, packed as {min_ab, min_cd, max_ab, max_cd}.
__m128 CalcPackedPairMinMax(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_1428ff220

// @f4 0x142902670
namespace ns_CellVisualizer_ctor {
// src: reasoned layouts. Umbra class and member names from the symbol map (KDTree::getLUTSize 0x1428e28f0,
// ImpTile::getTreeData 0x142904a40 returning DataArray, KDTreePointLocator 0x1429028d0); field roles from the verified
// traversal siblings 0x1429052e0 and 0x1429051c0 and the kept tree-traversal initialiser 0x1428e3180.
namespace Umbra
{
class Vector3
{
public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}

    float x;
    float y;
    float z;
};

class AABB
{
public:
    Vector3 m_min;
    Vector3 m_max;
};

class KDTree
{
public:
    KDTree() : m_numNodes(0), m_treeData(0) {}
    // Q14: the bit-vector dword count is used unsigned (the game zero-extends the shifted count for the pointer)
    KDTree(int numNodes, const uint32_t* treeData)
        : m_numNodes(numNodes), m_treeData(treeData), m_lut(treeData + (uint32_t)((numNodes * 2 + 31) >> 5))
    {
    }

    static int getLUTSize(int numNodes);

    int m_numNodes;
    const uint32_t* m_treeData;
    const uint32_t* m_lut;
};

class DataArray
{
public:
    DataArray() : m_base(0), m_offset(0), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, uint32_t offset, uint32_t elemSize, int count)
        : m_base(base), m_offset(offset), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* getPtr() const
    {
        const void* p = 0;
        if (m_offset)
            p = (const uint8_t*)m_base + m_offset;
        return p;
    }

    const void* m_base;
    uint32_t m_offset;
    uint32_t m_elemSize;
    int m_count;
};

class ImpTile
{
public:
    int getNumNodes() const { return m_treeHeader >> 5; }
    AABB getAABB() const { return m_aabb; }
    DataArray getTreeData() const
    {
        const int numNodes = getNumNodes();
        return DataArray(this, m_treeDataOffset, 4, ((numNodes * 2 + 31) >> 5) + (KDTree::getLUTSize(numNodes) >> 2));
    }
    DataArray getSplitValues() const { return DataArray(this, m_splitValueOffset, 4, m_numSplitValues); }

    AABB m_aabb;
    uint32_t m_treeHeader;
    uint32_t m_treeDataOffset;
    uint32_t unk20;
    int m_numSplitValues;
    uint32_t m_splitValueOffset;
};
}

// A box on the traversal stack: bounds, node index, split side and axis, and a face mask.
struct TraversalBox
{
    TraversalBox() : nodeIndex(-1) {}

    Umbra::Vector3 minimum;
    int32_t nodeIndex;
    Umbra::Vector3 maximum;
    uint8_t side;
    uint8_t axis;
    uint8_t faceMask;
    uint8_t unk1f;
};

struct TraversalEntry
{
    TraversalBox box;
    uint32_t childFlags;
    uint32_t pointMask;
};

// The tree a traversal walks: the node bits and the split-plane values.
struct TreeData
{
    Umbra::KDTree tree;
    Umbra::DataArray splits;
};

struct TraversalStack
{
    // src: the kept copy of this initialiser is 0x1428e3180 (another unit)
    void init(const TreeData& data, const Umbra::AABB& bounds)
    {
        top = -1;
        this->data = data;
        if (data.tree.m_numNodes != 0)
        {
            TraversalBox root;
            root.minimum.x = bounds.m_min.x;
            root.minimum.y = bounds.m_min.y;
            root.minimum.z = bounds.m_min.z;
            root.nodeIndex = 0;
            root.maximum.x = bounds.m_max.x;
            root.maximum.y = bounds.m_max.y;
            root.maximum.z = bounds.m_max.z;
            root.side = 0;
            root.axis = data.tree.m_treeData[0] & 3;
            root.faceMask = 0x3f;
            root.unk1f = 0;
            entries[0].box = root;
            top = 0;
        }
    }

    TreeData data;
    int32_t top;
    TraversalEntry entries[40];
};

struct BoxTraversal
{
    void* unk00;
    TraversalStack stack;
    bool useInitialMask;
};

struct QueryContext;

// The tile node visualizer walked by 0x142903700: a box traversal of the tile's tree plus the tile, the query context
// and the node data value to look for.
struct NodeVisualizer : BoxTraversal
{
    NodeVisualizer(QueryContext* context, const Umbra::ImpTile* tile, uint32_t target);

    const Umbra::ImpTile* tile;
    QueryContext* context;
    uint32_t target;
};

// src: reasoned name (unknown; the constructor of the tile node visualizer walked by 0x142903700)
NodeVisualizer::NodeVisualizer(QueryContext* context, const Umbra::ImpTile* tile, uint32_t target)
    : tile(tile), context(context), target(target)
{
    const Umbra::DataArray splits = tile->getSplitValues();
    const Umbra::DataArray treeData = tile->getTreeData();
    TreeData data = {Umbra::KDTree(tile->getNumNodes(), (const uint32_t*)treeData.getPtr()), splits};
    stack.init(data, tile->getAABB());
    useInitialMask = true;
}
}   // namespace ns_CellVisualizer_ctor

// @f4 0x142902bf0
// Does nothing (an empty override or callback).
void CellVisualizer_dtor()
{
}

// @f4 0x1429035b0
namespace ns_CellVisualizer_containsCellRecursive {
// One node of a binary tree: each side is either a leaf value or the index of a child node.
struct TreeNode
{
    bool IsLeftLeaf() const { return ((uiFlags >> 31) & 1) != 0; }
    bool IsRightLeaf() const { return ((uiFlags >> 30) & 1) != 0; }

    uint32_t GetLeft() const { return uiChildren >> 16; }
    uint32_t GetRight() const { return uiChildren & 0xffff; }

    uint32_t uiFlags;
    uint32_t uiChildren;
};

struct TreeData
{
    uint64_t uiHeader[8];
    uint32_t uiNodeOffset;

    const TreeNode* GetNodes() const
    {
        return reinterpret_cast<const TreeNode*>(reinterpret_cast<const uint8_t*>(this) + uiNodeOffset);
    }
};

struct TreeOwner
{
    bool CellVisualizer_containsCellRecursive(int aiNode, uint32_t auiValue);

    uint64_t uiOwnerData[0xd1];
    TreeData* pTree;
};

// Returns whether the value is a leaf somewhere below the node.
bool TreeOwner::CellVisualizer_containsCellRecursive(int aiNode, uint32_t auiValue)
{
    TreeNode kNode = pTree->GetNodes()[aiNode];
    bool bFound = false;
    if (kNode.IsLeftLeaf())
    {
        if (kNode.GetLeft() == auiValue)
            bFound = true;
    }
    else if (CellVisualizer_containsCellRecursive(kNode.GetLeft(), auiValue))
    {
        bFound = true;
    }

    if (!bFound)
    {
        if (kNode.IsRightLeaf())
        {
            if (kNode.GetRight() == auiValue)
                bFound = true;
        }
        else if (CellVisualizer_containsCellRecursive(kNode.GetRight(), auiValue))
        {
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_CellVisualizer_containsCellRecursive

// @f4 0x1429038b0
namespace ns_MultiPointTraverse_filterPoints {
struct Point
{
    float x;
    float y;
    float z;
};

struct Container
{
    Point* points;
};

struct BoundsRecord
{
    float minX;
    float minY;
    float minZ;
    uint8_t pad0c[4];
    float maxX;
    float maxY;
    float maxZ;
    uint8_t pad1c[8];
    uint32_t mask;
};

struct Data
{
    uint8_t pad00[0x30];
    int32_t currentIndex;
    BoundsRecord records[1];
};

struct Holder
{
    Data* data;
};

bool MultiPointTraverse_filterPoints(Container* container, Holder* holder, uint32_t mask)
{
    Data* data = holder->data;
    uint32_t result = 0;

    int32_t recordIndex = data->currentIndex;
    int64_t recordOffset = (int64_t)recordIndex + (int64_t)recordIndex * 4;
    float minX = *(float*)((uint8_t*)data + recordOffset * 8 + 0x34);
    float minY = *(float*)((uint8_t*)data + recordOffset * 8 + 0x38);
    float minZ = *(float*)((uint8_t*)data + recordOffset * 8 + 0x3c);
    float maxX = *(float*)((uint8_t*)data + recordOffset * 8 + 0x44);
    float maxY = *(float*)((uint8_t*)data + recordOffset * 8 + 0x48);
    float maxZ = *(float*)((uint8_t*)data + recordOffset * 8 + 0x4c);

    int32_t index = 0;
    while (mask != 0)
    {
        if (index >= 32)
            break;

        unsigned long bit;
        _BitScanForward(&bit, mask);
        index += (int32_t)bit;

        int64_t pointIndex = (int64_t)index;
        int64_t pointOffset = pointIndex + pointIndex * 2;
        Point* point = (Point*)((uint8_t*)container->points + pointOffset * 4);

        if (point->x >= minX && maxX >= point->x &&
            point->y >= minY && maxY >= point->y &&
            point->z >= minZ && maxZ >= point->z)
        {
            result |= 1u << index;
        }

        ++index;
        mask >>= bit + 1;
    }

    if (result == 0)
        return false;

    int32_t writeIndex = data->currentIndex;
    int64_t writeOffset = (int64_t)writeIndex + (int64_t)writeIndex * 4;
    *(uint32_t*)((uint8_t*)data + writeOffset * 8 + 0x58) = result;
    return true;
}
}   // namespace ns_MultiPointTraverse_filterPoints

// @f4 0x142904c40
namespace ns_MultiPointTraverse_initialNode {
// An object with a 32-bit value at +0xC.
struct Holder
{
	void* unk00;
	int unk08;
	int m_value;  // 0C

	void MultiPointTraverse_initialNode(void* a_argument);
};

void MultiPointTraverse_filterPoints(Holder* a_holder, void* a_argument, int a_value);

// Forwarder: the object, the argument and the value at +0xC to MultiPointTraverse_filterPoints.
void Holder::MultiPointTraverse_initialNode(void* a_argument)
{
	MultiPointTraverse_filterPoints(this, a_argument, m_value);
}
}   // namespace ns_MultiPointTraverse_initialNode

// @f4 0x142905810
// True when bit index is set in the bit array.
bool TestBit(const uint32_t* bits, int32_t index)
{
    return (bits[index >> 5] & (1 << (index & 0x1F))) != 0;
}

// @f4 0x142906d60
namespace f4m_142906d60 {
// Reduces two vector pairs to scalar minima and maxima, packed as {min_ab, min_cd, max_ab, max_cd}.
__m128 ReducePackedPairExtrema(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_142906d60

// @f4 0x142907020
struct Entry
{
    uint64_t field0;
    uint32_t field8;
    volatile uint32_t offset;
};

struct IndexedTable
{
    uint64_t field0;
    Entry* entries;
    uint64_t field10;
    uint8_t* volatile data;
};

struct Flags
{
    uint32_t value;
    uint16_t field4;
    uint16_t field6;
};

struct DataTable
{
    uint64_t field0;
    uint8_t* values;
    uint64_t field10;
    int32_t field18;
    int32_t field1c;
    int32_t field20;
    int32_t field24;
    int32_t stride;
};

unsigned char Umbra_QueryContext_isGateOpen(void*, void*, void*);

bool Umbra_QueryContext_isGateOpen_caller(void* a, IndexedTable* b, uint32_t* c, Flags* d, bool e, DataTable* f, const uint32_t* g, bool h)
{
    uint32_t flags = d->value;
    uint32_t index = flags & 0x3ffffff;

    if (!e)
    {
        Entry* entry = b->entries;
        if (entry != 0)
        {
            uint8_t* base = b->data;
            uint32_t offset = entry->offset;
            int64_t signedIndex = (int32_t)index;
            base += offset;
            index = *(uint32_t*)(base + signedIndex * 4);
        }
    }

    if ((((uint8_t)(flags >> 27) & 1)) != 0)
    {
        if (Umbra_QueryContext_isGateOpen(a, b, d) == 0)
            return false;
    }

    *c = index;
    uint32_t second = d->field6;
    c[1] = second;
    int64_t scaled = (int64_t)f->stride * (int64_t)(int32_t)index;
    int32_t total = *(int32_t*)(f->values + scaled) + (int32_t)second;
    c[2] = (uint32_t)total;

    if (h)
    {
        int64_t wordIndex = (int64_t)total >> 5;
        uint32_t bitIndex = (uint32_t)total & 0x1f;
        uint32_t word = g[wordIndex];
        return (word & (1u << bitIndex)) == 0;
    }

    return true;
}

// @f4 0x14290a030
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t ReadBitsPortalRay(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}

// @f4 0x14290bc10
extern float real_3f800000;

struct State90bc10
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t unk29;
    uint8_t unk2a;
    uint8_t unk2b;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t mode;
};

struct FlagData90bc10
{
    uint32_t flags;
};

float Umbra_QueryContext_getGateCost();

bool Umbra_QueryContext_getGateCost_caller(State90bc10* actor, const FlagData90bc10* data, float* accumulator, float* multiplier)
{
    if ((uint8_t)(data->flags >> 0x1b) & 1) {
        void* root = actor->unk00;
        if (*(void**)((uint8_t*)root + 0x20) != 0) {
            float value = Umbra_QueryContext_getGateCost();
            void* rootAgain = actor->unk00;
            if (*(uint8_t*)((uint8_t*)rootAgain + 0x28) == 0) {
                float one = real_3f800000;
                if (one > value) {
                    actor->mode = 3;
                    return false;
                }
                *multiplier *= value;
                value *= *accumulator;
            } else {
                float zero = 0.0f;
                if (zero > value) {
                    actor->mode = 3;
                    return false;
                }
                value += *accumulator;
            }
            *accumulator = value;
        }
    }
    return true;
}

// @f4 0x14290f550
// Sets bit index in the bit array.
void SetBit(uint32_t* bits, int32_t index)
{
    bits[index >> 5] |= 1 << (index & 0x1F);
}

// @f4 0x14290f570
struct TrianglePoint
{
    float x, y, z;

    TrianglePoint(float px, float py, float pz) : x(px), y(py), z(pz) {}

    TrianglePoint operator-(const TrianglePoint& rhs) const
    {
        return TrianglePoint(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float dot(const TrianglePoint& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

float Umbra_DepthFirstRegionFinder_execute_helper_2(const TrianglePoint& point, const TrianglePoint& origin,
                    const TrianglePoint& vertex1, const TrianglePoint& vertex2)
{
    const TrianglePoint offset = origin - point;
    const TrianglePoint edge0 = vertex1 - origin;
    const TrianglePoint edge1 = vertex2 - origin;
    const float edge0Sq = edge0.dot(edge0);
    const float edgeDot = edge0.dot(edge1);
    const float edge1Sq = edge1.dot(edge1);
    const float offset0 = edge0.dot(offset);
    const float offset1 = edge1.dot(offset);
    const float offsetSq = offset.dot(offset);
    const float det = fabsf(edge0Sq * edge1Sq - edgeDot * edgeDot);
    float s = edgeDot * offset1 - edge1Sq * offset0;
    float t = edgeDot * offset0 - edge0Sq * offset1;
    // A nearly degenerate triangle has no usable barycentric basis.
    if (det < 0.0001f)
        return FLT_MAX;

    float distanceSq;
    if (s + t <= det) {
        if (s < 0.0f) {
            if (t < 0.0f) {
                if (offset0 < 0.0f) {
                    if (-offset0 >= edge0Sq)
                        distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
                    else {
                        s = -offset0 / edge0Sq;
                        distanceSq = offset0 * s + offsetSq;
                    }
                } else if (offset1 >= 0.0f) {
                    distanceSq = offsetSq;
                } else if (-offset1 >= edge1Sq) {
                    distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
                } else {
                    t = -offset1 / edge1Sq;
                    distanceSq = offset1 * t + offsetSq;
                }
            } else if (offset1 >= 0.0f) {
                distanceSq = offsetSq;
            } else if (-offset1 >= edge1Sq) {
                distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
            } else {
                t = -offset1 / edge1Sq;
                distanceSq = offset1 * t + offsetSq;
            }
        } else if (t < 0.0f) {
            if (offset0 >= 0.0f)
                distanceSq = offsetSq;
            else if (-offset0 >= edge0Sq)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = -offset0 / edge0Sq;
                distanceSq = offset0 * s + offsetSq;
            }
        } else {
            const float invDet = 1.0f / det;
            s *= invDet;
            t *= invDet;
            distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                       + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
        }
    } else if (s < 0.0f) {
        const float start = edgeDot + offset0;
        const float end = edge1Sq + offset1;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = num / denom;
                t = 1.0f - s;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        } else if (end <= 0.0f) {
            distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
        } else if (offset1 >= 0.0f) {
            distanceSq = offsetSq;
        } else {
            t = -offset1 / edge1Sq;
            distanceSq = offset1 * t + offsetSq;
        }
    } else if (t < 0.0f) {
        const float start = edgeDot + offset1;
        const float end = edge0Sq + offset0;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
            else {
                t = num / denom;
                s = 1.0f - t;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        } else if (end <= 0.0f) {
            distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
        } else if (offset0 >= 0.0f) {
            distanceSq = offsetSq;
        } else {
            s = -offset0 / edge0Sq;
            distanceSq = offset0 * s + offsetSq;
        }
    } else {
        const float num = edge1Sq + offset1 - edgeDot - offset0;
        if (num <= 0.0f)
            distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
        else {
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = num / denom;
                t = 1.0f - s;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        }
    }
    return fabsf(distanceSq);
}

// @f4 0x14290fb80
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t ReadBitsPathFinder(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}

// @f4 0x142911ca0
void ClearBit(uint32_t* bits, int index)
{
    bits[index >> 5] &= ~(1u << (index & 31));
}

// @f4 0x142911cc0
// The maximum of the x and y components of two vectors, in the low lane.
__m128 MaxLanesOfTwoDepth(const __m128* a, const __m128* b)
{
    __m128 v = _mm_max_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_max_ps(v, _mm_movehl_ps(v, v));
}

// @f4 0x142911d60
// The minimum of the x and y components of two vectors, in the low lane.
__m128 MinLanesOfTwoDepth(const __m128* a, const __m128* b)
{
    __m128 v = _mm_min_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_min_ps(v, _mm_movehl_ps(v, v));
}

// @f4 0x142911d80
namespace f4m_142911d80 {
// Reduces four 16-byte vectors to one value per input pair: the smallest and the
// largest lane of (a, b) and of (c, d). The result is packed as
// (min a,b - min c,d - max a,b - max c,d).
__m128 CalcPairMinMax(const __m128* a, const __m128* b, const __m128* c, const __m128* d)  // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_142911d80

// @f4 0x1429187e0
// Reads count bits starting at bit position pos from a little-endian array of 32-bit words.
uint32_t ReadBitsLittleEndian(const uint32_t* words, int pos, uint32_t count)
{
    uint32_t index = pos >> 5;
    uint32_t shift = pos & 31;
    uint32_t low = words[index] >> shift;
    uint32_t high = words[index + 1] << (32 - shift);
    uint32_t highMask = ~((1u << (31 - shift)) - 1);
    return ((high & highMask) | low) & ((1u << count) - 1);
}

// @f4 0x14291b390  bsshader/shaders/BSUtilityShaderCommon.cpp:63
// Maps a small code (0 to 13) to a count: 4 for code 0, 2 for code 13, 1 for codes 2 and 5 to 9, 11 and 12, 0 for the rest.
uint32_t BSUtilityShaderVertexConstants_GetSize(uint32_t a_code)
{
	switch (a_code)
	{
	case 0: return 4;
	case 1: return 0;
	case 2: return 1;
	case 3: return 0;
	case 4: return 0;
	case 5: return 1;
	case 6: return 1;
	case 7: return 1;
	case 8: return 1;
	case 9: return 1;
	case 10: return 0;
	case 11: return 1;
	case 12: return 1;
	case 13: return 2;
	}
	return 0;
}

// @f4 0x14291b400  bsshader/shaders/BSUtilityShaderCommon.cpp:93
extern const char str_Add_your_constant_to_BSUtilityShaderPixe[];

const char* BSUtilityShaderPixelConstants_GetString(uint32_t index)
{
    switch (index)
    {
    case 0: return "AlphaTestRef";
    case 1: return "RefractionPower";
    case 2: return "DebugColor";
    case 8: return "SplitDistances";
    case 3: return "ShadowMapProj";
    case 4: return "ShadowSampleParam";
    case 5: return "ShadowLightParam";
    case 6: return "ShadowFadeParam";
    case 7: return "VPOSOffset";
    }
    return str_Add_your_constant_to_BSUtilityShaderPixe;
}

// @f4 0x14291b4a0  bsshader/shaders/BSUtilityShaderCommon.cpp:112
// Maps a node kind to its code.
// src: reasoned name
int MapKind(unsigned int kind)
{
    switch (kind) {
    case 0:
        return 1;
    case 2:
        return 1;
    case 3:
        return 4;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    case 8:
        return 0;
    default:
        return 0;
    }
}

// @f4 0x14291b500  bsshader/shaders/BSUtilityShaderCommon.cpp:132
extern "C" const char str_Add_your_constant_to_BSUtilityShaderSamp[];

extern "C" const char* BSUtilityShaderSamplers_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "BaseSampler";
    case 1:
        return "NormalSampler";
    case 2:
        return "DepthSampler";
    case 3:
        return "ShadowMapSampler";
    case 4:
        return "AdditionalAlphaMaskSampler";
    default:
        return str_Add_your_constant_to_BSUtilityShaderSamp;
    }
}

// @f4 0x14291b550  bsshader/shaders/BSUtilityShaderCommon.cpp:153
namespace ns_BSUtilityShaderMacros_Get {
struct ShaderMacro
{
    const char* Name;
    const char* Definition;
};

extern const char* maxInstances_BSUtilityShaderCommon;
extern unsigned S4_BSUtilityShaderCommon;
extern char buffer_BSUtilityShaderCommon[20];
extern "C" int snprintf_s_20(char* buffer, unsigned __int64 count, const char* format, ...);

ShaderMacro* BSUtilityShaderMacros_Get(unsigned auiTechniqueID, ShaderMacro* apMacros)
{
    unsigned count = 0;
    if (auiTechniqueID & (1u << 0)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "VC";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 1)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "TEXTURE";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 2)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "SKINNED";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 3)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "NORMALS";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 4)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "BINORMAL_TANGENT";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 6)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "EYE";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 7)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "ALPHA_TEST";
        define.Definition = "";
    }
    if ((auiTechniqueID & (1u << 9)) && !(auiTechniqueID & (1u << 12))) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "RENDER_NORMAL";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 10)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "RENDER_NORMAL_FALLOFF";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 11)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "RENDER_NORMAL_CLAMP";
        define.Definition = "";
    }
    if ((auiTechniqueID & (1u << 12)) && !(auiTechniqueID & (1u << 9))) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "RENDER_NORMAL_CLEAR";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 13)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "RENDER_DEPTH";
        define.Definition = "";
    }
    if (auiTechniqueID & 0x1C000u) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "RENDER_SHADOWMAP";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 15)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "RENDER_SHADOWMAP_CLAMPED";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 16)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "RENDER_SHADOWMAP_PB";
        define.Definition = "";
    }
    if ((auiTechniqueID & (1u << 17)) || (auiTechniqueID & (1u << 19)) || (auiTechniqueID & (1u << 22))) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "DEBUG_COLOR";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 18)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "DEBUG_SHADOWSPLIT";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 20)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "GRAYSCALE_MASK";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 25)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "RENDER_BASE_TEXTURE";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 26)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "TREE_ANIM";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 27)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "LOD_OBJECT";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 24)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "VATS_MASK";
        define.Definition = "";
    }
    if ((auiTechniqueID & (1u << 9)) && (auiTechniqueID & (1u << 12))) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "STENCIL_ABOVE_WATER";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 30)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "SPLINE";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 23)) {
        ShaderMacro& instance = apMacros[count++];
        instance.Definition = "";
        if (auiTechniqueID & (1u << 21)) {
            instance.Name = "MERGE_INSTANCED";
        } else {
            instance.Name = "INSTANCED";
            const char* batchLimit;
            if ((S4_BSUtilityShaderCommon & 1) == 0) {
                S4_BSUtilityShaderCommon |= 1;
                snprintf_s_20(buffer_BSUtilityShaderCommon, sizeof(buffer_BSUtilityShaderCommon), "%u", 455u);
                batchLimit = buffer_BSUtilityShaderCommon;
                maxInstances_BSUtilityShaderCommon = batchLimit;
            } else {
                batchLimit = maxInstances_BSUtilityShaderCommon;
            }
            ShaderMacro& batch = apMacros[count++];
            batch.Name = "WIN32_MAX_BATCH_INSTANCES";
            batch.Definition = batchLimit;
        }
    } else if (auiTechniqueID & (1u << 21)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "COMBINED";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 28)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "ADDITIONAL_ALPHA_MASK";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 29)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "VATS_DEBUG_COLOR";
        define.Definition = "";
    }
    if (auiTechniqueID & (1u << 8)) {
        ShaderMacro& define = apMacros[count++];
        define.Name = "CLIP_VOLUME";
        define.Definition = "";
    }
    ShaderMacro& end = apMacros[count++];
    end.Name = 0;
    end.Definition = 0;
    return apMacros;
}
}   // namespace ns_BSUtilityShaderMacros_Get

// @f4 0x14291b990  bsshader/shaders/BSUtilityShaderCommon.cpp:261
uint32_t BSUtilityShaderMacros_GetVertexShaderID(uint32_t value)
{
    return value & 0xf7a5ffdf;
}

// @f4 0x14291b9a0  bsshader/shaders/BSUtilityShaderCommon.cpp:315
uint32_t BSUtilityShaderMacros_GetPixelShaderID(uint32_t flags)
{
    flags &= 0xfffffffb;
    if ((flags & 0x20000000) != 0)
        flags &= 0xfffffff7;
    flags &= 0xfffffb8f;
    if ((flags & 0x800000) != 0 && (flags & 0x200000) != 0)
    {
        flags &= 0xff5fffff;
        return flags;
    }
    flags &= 0xff7fffff;
    return flags;
}

// @f4 0x14291b9e0  bsshader/shaders/BSUtilityShaderCommon.cpp:348
// src: reasoned - constant getter
int BSUtilityShaderMacros_GetShaderVersion()
{
    return 0x25;
}

// @f4 0x14291b9f0  bsshader/shaders/BSUtilityShaderCommon.cpp:230
extern unsigned char buffer_BSUtilityShaderCommon[];
void snprintf_s_20(void*, int, const char*, int);

void* BSUtilityShaderCommon_lambda_e5e578d4_operator_call()
{
    snprintf_s_20(buffer_BSUtilityShaderCommon, 0x14, "%u", 0x1c7);
    return buffer_BSUtilityShaderCommon;
}

// @f4 0x14291ba30  bsshader/shaders/BSUtilityShaderCommon.cpp:234
extern unsigned char buffer_BSUtilityShaderCommon[];
void snprintf_s_20(void*, int, const char*, int);

void* BSUtilityShaderCommon_lambda_e5e578d4_helper_func_cdecl()
{
    snprintf_s_20(buffer_BSUtilityShaderCommon, 0x14, "%u", 0x1c7);
    return buffer_BSUtilityShaderCommon;
}
