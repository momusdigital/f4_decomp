// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include <float.h>
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/bhkICharOrientationController.h"

// @f4 0x141e165c0  bshavok/bhkQuadOrientationController.cpp:51
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace bhkQuadOrientationControllerUnit {

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }
};

}

template <class T> class BSTSmartPointer { public: T* pObject; };


namespace BSConnectPoint {
class Parent;
class Parents : public NiExtraData {
public:
    bhkQuadOrientationControllerUnit::BSTArray<BSTSmartPointer<Parent> > ParentA;   // 18
};
}

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const;                                             // 20
    virtual int calcSize() const;                                            // 28
    virtual void calcAabb(const hkTransform& transform, hkAabb& aabbOut) const;   // 30
};

struct hknpShapeInstance {
    hkTransform m_transform;      // 00
    hkVector4 m_scale;            // 40
    const hknpShape* m_shape;     // 50
    uint64_t m_userData;          // 58
    bool m_isEmpty;               // 60
    hkUint8 m_padding[0x1f];      // 61
};

class hknpCompoundShape : public hknpShape {
public:
    struct InstanceIterator {
        InstanceIterator(const hknpCompoundShape& arShape) : m_shape(arShape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_numInstances) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isEmpty)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        const hknpShapeInstance& getValue() const { return m_shape.m_instances[(int16_t)m_index]; }
        const hknpCompoundShape& m_shape;
        int m_index;
    };

    uint8_t m_compositeData[0x50];   // 10
    hknpShapeInstance* m_instances;  // 60
    int m_numInstances;              // 68
};

class bhkCharacterController {
public:
    hknpShape* GetShape() const;
};

namespace bhkUtilFunctions {
uint32_t GetMaterialForShape(const hknpShape* apShape, uint32_t auiKey);
}

extern BSFixedString BSConnectPoint_Parents_TagS;
extern uint32_t bhkCharacterController_uiBumperMaterialIDS;


class bhkQuadOrientationController : public bhkICharOrientationController {
public:
    bhkQuadOrientationController(const bhkCharacterController& arCC, const NiAVObject* ap3D);
    virtual ~bhkQuadOrientationController();

    void ClearSupportHeight()
    {
        hkVector4 invalid;
        invalid.setAll(FLT_MIN);
        for (uint32_t i = 0; i < 4; ++i) {
            SupportHeight[i] = invalid;
            SupportHeightCount[i] = 0;
        }
    }

    hkVector4 SupportQueryPosA_WS[4];   // 10
    hkVector4 SupportQueryPosA_BS[4];   // 50
    hkVector4 SupportHeight[4];         // 90
    uint32_t SupportHeightCount[4];     // d0
};

// The closure of the lambda the constructor passes to ParentA.ForEach; it captures this.
struct lambda_39e3075390aa3a95e547f87d3239eff7 {
    bhkQuadOrientationController* pThis;
};

// The lambda's operator(), compiled as its own function.
BSContainer::ForEachResult bhkQuadOrientationController_lambda_39e30753_operator_call(const lambda_39e3075390aa3a95e547f87d3239eff7& arClosure, const BSTSmartPointer<BSConnectPoint::Parent>& arParent);

// src: PC_PDB_2019 0x141e165c0
bhkQuadOrientationController::bhkQuadOrientationController(const bhkCharacterController& arCC, const NiAVObject* ap3D)
{
    ClearSupportHeight();
    SupportQueryPosA_BS[0].setAll(FLT_MIN);
#ifdef __clang__
    for (uint32_t i = 1; i < 4; ++i)   // the copy below overlaps: Visual C++ copies upwards, so that the first one spreads
        SupportQueryPosA_BS[i] = SupportQueryPosA_BS[0];
#else
    memcpy(&SupportQueryPosA_BS[1], &SupportQueryPosA_BS[0], 3 * sizeof(hkVector4));
#endif

    if (ap3D) {
        const BSConnectPoint::Parents* pParents = static_cast<const BSConnectPoint::Parents*>(ap3D->GetExtraData(BSConnectPoint_Parents_TagS));
        if (pParents && pParents->ParentA.size == 4) {
            // ParentA.ForEach(lambda), inlined
            const lambda_39e3075390aa3a95e547f87d3239eff7 visit = { this };
            bhkQuadOrientationControllerUnit::BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent> > current = pParents->ParentA.begin();
            bhkQuadOrientationControllerUnit::BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent> > last = pParents->ParentA.end();
            while (current != last) {
                if (bhkQuadOrientationController_lambda_39e30753_operator_call(visit, *current) != BSContainer::kContinue)
                    break;
                ++current;
            }
        }
    }

    uint32_t count = 0;
    if (FLT_MIN != SupportQueryPosA_BS[0](0))
        count = 1;
    if (FLT_MIN != SupportQueryPosA_BS[1](0))
        ++count;
    if (FLT_MIN != SupportQueryPosA_BS[2](0))
        ++count;
    if (FLT_MIN != SupportQueryPosA_BS[3](0))
        ++count;

    if (count != 4 && arCC.GetShape()) {
        const hknpShape* pShape = arCC.GetShape();
        hkAabb aabb;
        pShape->calcAabb(hkTransform::getIdentity(), aabb);
        if (pShape->getType() != 3 && pShape->getType() == 8) {
            const hknpCompoundShape* pCompound = static_cast<const hknpCompoundShape*>(pShape);
            uint32_t i = 0;
            for (hknpCompoundShape::InstanceIterator it(*pCompound); it.isValid() && i <= 3; ++i, it.next()) {
                const hknpShape* pChild = it.getValue().m_shape;
                const uint32_t uiDefault = bhkCharacterController_uiBumperMaterialIDS;
                if (bhkUtilFunctions::GetMaterialForShape(pChild, (uint32_t)-1) != uiDefault)
                    pChild->getType();
            }
        }
        hkVector4 vMax;
        vMax.setMul(aabb.m_max, hkSimdReal(0.9f));
        hkVector4 vMin;
        vMin.setMul(aabb.m_min, hkSimdReal(0.9f));
        SupportQueryPosA_BS[0].set(0.0f, vMax.getComponent<1>().getReal(), 0.0f, 0.0f);
        SupportQueryPosA_BS[1].set(0.0f, vMin.getComponent<1>().getReal(), 0.0f, 0.0f);
        SupportQueryPosA_BS[2].set(vMin.getComponent<0>().getReal(), 0.0f, 0.0f, 0.0f);
        SupportQueryPosA_BS[3].set(vMax.getComponent<0>().getReal(), 0.0f, 0.0f, 0.0f);
    }
}
