// src/f4staging/f4blk_1424a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <atomic>

// @f4 0x1424a1270
namespace f4m_1424a1270 {
class BSPathingNode {
public:
    BSPathingLocation Location;
    void* spActionAtNode;
    NiPoint3 Tangent;
};
static_assert(sizeof(BSPathingNode) == 0x48, "BSPathingNode must be 0x48");

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        const NiPoint3& rPoint;
    };

    BSPathingSpline();
    void SetKeys(
        const NiPoint3& arLocation1,
        const NiPoint3& arTangent1,
        const NiPoint3& arLocation2,
        const NiPoint3& arTangent2,
        bool ab3DSpace);

    template <class Functor>
    bool FindPointOnSpline(
        Functor& arFunctor,
        float afStartParameter,
        float afDistance,
        bool abForward,
        float& arfReturnParameter,
        NiPoint3& arReturnPoint,
        float afEpsilon);

    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* Data() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }
};

class BSPathingSolution {
public:
    uint8_t unk00[0x90];
    BSTArray<BSPathingNode> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    const BSPathingNode* GetLastNode() const;
    const BSPathingNode* GetFirstNode() const;

    const BSPathingNode* GetLastNodeInline() const
    {
        if (CurrentPathingNodes.size == 0) {
            return nullptr;
        }
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return &CurrentPathingNodes[CurrentPathingNodes.size - 1];
    }

    const BSPathingNode* GetFirstNodeInline() const
    {
        return (CurrentPathingNodes.size != 0) ? CurrentPathingNodes.Data() : nullptr;
    }

    template <class Functor>
    bool FindPointOnPathImpl(
        Functor& arFunctor,
        float afCurrentParameter,
        float afDist,
        bool abForward,
        float& arfNewParameter,
        NiPoint3& arNewPoint,
        float afTolerance) const;
};

// src: PC_PDB_2019 0x1424a1270
template <>
bool BSPathingSolution::FindPointOnPathImpl<BSPathingSpline::SqrLengthFromPointFunctor>(
    BSPathingSpline::SqrLengthFromPointFunctor& arFunctor,
    float afCurrentParameter,
    float afDist,
    bool abForward,
    float& arfNewParameter,
    NiPoint3& arNewPoint,
    float afTolerance) const
{
    uint32_t numNodes = CurrentPathingNodes.size;
    bool bValid = (numNodes != 0);
    if (bValid) {
        if (abForward) {
            int32_t lastIdx = static_cast<int32_t>(numNodes - 1);
            float maxParam = static_cast<float>(lastIdx);
            bValid = (maxParam > afCurrentParameter);
            if (!bValid) {
                arfNewParameter = maxParam;
                const BSPathingNode* lastNode = GetLastNodeInline();
                arNewPoint = lastNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    abForward,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    ++idx;
                    bValid = (idx < lastIdx);
                    if (!bValid) {
                        arfNewParameter = maxParam;
                        const BSPathingNode* lastNode = GetLastNode();
                        arNewPoint = lastNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            0.0f,
                            afDist,
                            abForward,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        } else {
            bValid = (afCurrentParameter > 0.0f);
            if (!bValid) {
                arfNewParameter = 0.0f;
                const BSPathingNode* firstNode = GetFirstNodeInline();
                arNewPoint = firstNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                if (idx < 0) {
                    idx = 0;
                }
                if (idx >= static_cast<int32_t>(numNodes - 1)) {
                    --idx;
                }
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    false,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    --idx;
                    bValid = (idx >= 0);
                    if (!bValid) {
                        arfNewParameter = 0.0f;
                        const BSPathingNode* firstNode = GetFirstNode();
                        arNewPoint = firstNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            1.0f,
                            afDist,
                            false,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        }
    }
    return bValid;
}
}   // namespace f4m_1424a1270

// @f4 0x1424a16b0
namespace f4m_1424a16b0 {
class BSPathingNode {
public:
    BSPathingLocation Location;
    void* spActionAtNode;
    NiPoint3 Tangent;
};
static_assert(sizeof(BSPathingNode) == 0x48, "BSPathingNode must be 0x48");

class SqrLengthFromVerticalSegmentFunctor {
public:
    NiPoint3 Point;
    float fHeight;
};

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        const NiPoint3& rPoint;
    };

    BSPathingSpline();
    void SetKeys(
        const NiPoint3& arLocation1,
        const NiPoint3& arTangent1,
        const NiPoint3& arLocation2,
        const NiPoint3& arTangent2,
        bool ab3DSpace);

    template <class Functor>
    bool FindPointOnSpline(
        Functor& arFunctor,
        float afStartParameter,
        float afDistance,
        bool abForward,
        float& arfReturnParameter,
        NiPoint3& arReturnPoint,
        float afEpsilon);

    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* Data() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }
};

class BSPathingSolution {
public:
    uint8_t unk00[0x90];
    BSTArray<BSPathingNode> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    const BSPathingNode* GetLastNode() const;
    const BSPathingNode* GetFirstNode() const;

    const BSPathingNode* GetLastNodeInline() const
    {
        if (CurrentPathingNodes.size == 0) {
            return nullptr;
        }
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return &CurrentPathingNodes[CurrentPathingNodes.size - 1];
    }

    const BSPathingNode* GetFirstNodeInline() const
    {
        return (CurrentPathingNodes.size != 0) ? CurrentPathingNodes.Data() : nullptr;
    }

    template <class Functor>
    bool FindPointOnPathImpl(
        Functor& arFunctor,
        float afCurrentParameter,
        float afDist,
        bool abForward,
        float& arfNewParameter,
        NiPoint3& arNewPoint,
        float afTolerance) const;
};

// src: PC_PDB_2019 0x1424a16b0
template <>
bool BSPathingSolution::FindPointOnPathImpl<SqrLengthFromVerticalSegmentFunctor>(
    SqrLengthFromVerticalSegmentFunctor& arFunctor,
    float afCurrentParameter,
    float afDist,
    bool abForward,
    float& arfNewParameter,
    NiPoint3& arNewPoint,
    float afTolerance) const
{
    uint32_t numNodes = CurrentPathingNodes.size;
    bool bValid = (numNodes != 0);
    if (bValid) {
        if (abForward) {
            int32_t lastIdx = static_cast<int32_t>(numNodes - 1);
            float maxParam = static_cast<float>(lastIdx);
            bValid = (maxParam > afCurrentParameter);
            if (!bValid) {
                arfNewParameter = maxParam;
                const BSPathingNode* lastNode = GetLastNodeInline();
                arNewPoint = lastNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    abForward,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    ++idx;
                    bValid = (idx < lastIdx);
                    if (!bValid) {
                        arfNewParameter = maxParam;
                        const BSPathingNode* lastNode = GetLastNode();
                        arNewPoint = lastNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            0.0f,
                            afDist,
                            abForward,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        } else {
            bValid = (afCurrentParameter > 0.0f);
            if (!bValid) {
                arfNewParameter = 0.0f;
                const BSPathingNode* firstNode = GetFirstNodeInline();
                arNewPoint = firstNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                if (idx < 0) {
                    idx = 0;
                }
                if (idx >= static_cast<int32_t>(numNodes - 1)) {
                    --idx;
                }
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    false,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    --idx;
                    bValid = (idx >= 0);
                    if (!bValid) {
                        arfNewParameter = 0.0f;
                        const BSPathingNode* firstNode = GetFirstNode();
                        arNewPoint = firstNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            1.0f,
                            afDist,
                            false,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        }
    }
    return bValid;
}
}   // namespace f4m_1424a16b0
