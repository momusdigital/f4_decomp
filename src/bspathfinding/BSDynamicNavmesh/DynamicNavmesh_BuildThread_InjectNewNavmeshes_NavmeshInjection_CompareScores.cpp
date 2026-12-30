// BSPathfinding/BSDynamicNavmesh.cpp
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"

// One obstacle of an injected navmesh; the two compared values sit 0x10 bytes apart (bound components)
struct Obstacle
{
    unsigned char unused000[0xe8];
    float unk0E8;
    unsigned char unused0EC[0xc];
    float unk0F8;
};

template <>
class BSTArray<Obstacle*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(Obstacle* const* a_p) : m_p(a_p) {}
        Obstacle* const& operator*() const { return *m_p; }
        const_iterator& operator++() { ++m_p; return *this; }
        bool operator!=(const const_iterator& a_rhs) const { return m_p != a_rhs.m_p; }

    private:
        Obstacle* const* m_p;
    };

    bool empty() const { return size == 0; }
    const_iterator begin() const { return const_iterator(empty() ? nullptr : static_cast<Obstacle* const*>(data)); }
    const_iterator end() const { return const_iterator(empty() ? nullptr : static_cast<Obstacle* const*>(data) + size); }
};

extern "C" const float real_ff7fffff;
extern "C" const float real_3f800000;
extern "C" const float real_7f7fffff;

// The record one navmesh injection refers to; its obstacles are compared by extent
struct OperationRecord
{
    unsigned char unused000[0xa8];
    BSTArray<Obstacle*, BSTArrayHeapAllocator> obstacles;

    float QMaxF() const
    {
        float fValue = real_ff7fffff;
        for (Obstacle* pObstacle : obstacles) {
            if (pObstacle->unk0F8 > fValue)
                fValue = pObstacle->unk0F8;
        }
        return fValue;
    }

    float QMinG() const
    {
        float fValue = real_7f7fffff;
        for (Obstacle* pObstacle : obstacles) {
            if (!(pObstacle->unk0E8 >= fValue))
                fValue = pObstacle->unk0E8;
        }
        return fValue;
    }
};

// One navmesh waiting to be injected into the navigation mesh
struct NavmeshInjection
{
    const OperationRecord* record;

    static int CompareScores(const NavmeshInjection& arInjectionA, const NavmeshInjection& arInjectionB);
};

// src: PC_PDB_2019 0x1424e0690
int NavmeshInjection::CompareScores(const NavmeshInjection& arInjectionA, const NavmeshInjection& arInjectionB)
{
    const float fMaxA = arInjectionA.record->QMaxF();
    const float fMaxB = arInjectionB.record->QMaxF();
    if (fabsf(fMaxA - fMaxB) > real_3f800000)
        return fMaxA > fMaxB ? 1 : -1;
    const float fMinA = arInjectionA.record->QMinG();
    const float fMinB = arInjectionB.record->QMinG();
    return fMinA > fMinB ? 1 : -1;
}
