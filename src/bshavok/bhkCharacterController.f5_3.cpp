// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "hknpCollisionTypes.h"
#include "stddef.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"

// @f4 0x141d96830  bshavok/bhkCharacterController.cpp:819
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// Thread-local memory context of the calling thread (.tls + 0x9c0)
extern __declspec(thread) unsigned int etMemContextS;

// Q14: restore the calling thread's memory context after the traversal results are destroyed.
struct MemoryContextScope  // Our name for the context guard.
{
    explicit MemoryContextScope(unsigned int auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiOldContext; }
    unsigned int uiOldContext;
};

class hknpShapeInstance;
class hknpCapsuleShape;

class bhkCharacterControllerShapeManager {
public:
    hknpCapsuleShape* GetCapsuleShape(const NiPoint3& arVertA, const NiPoint3& arVertB, float afRadius);
    hknpConvexShape* GetPencilShape(const NiPoint3A& arTop, const NiPoint3A& arBottom, float afRadius,
                                    float afStepHeight, bool abShrinkConvex);
};

extern "C" bhkCharacterControllerShapeManager* BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;   // the shape manager instance
extern "C" hkRefPtr<hknpShape> bhkCharacterControllerCinfo_spDefaultConvexShape;      // cached default pencil shape
extern "C" const float fHk2BSScaleSC_bhkCharacterController;              // fHk2BSScaleSC, Havok to game units
// Q14: the unit initializes its own fBS2HkScaleSC from the reciprocal of fHk2BSScaleSC.
static const float fBS2HkScaleSC_bhkCharacterController = 1.0f / fHk2BSScaleSC_bhkCharacterController;

namespace bhkUtilFunctions {
    hknpShape* ScaleShape(const hknpShape& arOldShape, const hkVector4f& aScale);
}
extern "C" hknpShape* AddBumperShape(bhkNPCollisionObject* apObject, hknpShape* apShape,
                                    const hkVector4f& arRotCenter, float afScale);    // AddBumperShape
struct FindCharacterWorldObjFunctor;
extern "C" int BSVisit_TraverseScenegraphNPCollision_FindCharacterWorldObjFunctor(NiAVObject* apObject, FindCharacterWorldObjFunctor& arFunctor);   // TraverseScenegraphNPCollision
extern "C" void* hknpCompoundShapeCinfo_ctor_hknpShapeInstance(void* apCinfo, const hknpShapeInstance* apInstances,
                               int aCount, const void* apMassConfig);   // hknpCompoundShapeCinfo ctor
extern "C" void* hknpDynamicCompoundShape_ctor_hknpCompoundShapeCinfo(void* apThis, const void* apCinfo);     // hknpDynamicCompoundShape ctor

// The inherited fields through the world bound are laid out as in NiObjectNET and NiAVObject.
class BSBound : public NiRefObject {
public:
    static BSBound* Find(const NiObjectNET* apObject);
    BSFixedString m_kName;   // 0x10
    NiPoint3 Center;         // 0x18
    NiPoint3 Extents;        // 0x24
};

class hknpCapsuleShape : public hknpConvexShape {};

class hknpShapeInstance {
public:
    hkTransformf m_transform;              // 0x00
    hkVector4f m_scale;                    // 0x40
    hkRefPtr<const hknpShape> m_shape;     // 0x50
    unsigned short m_shapeTag;             // 0x58
    unsigned short m_destructionTag;       // 0x5a
    unsigned char m_padding[30];           // 0x5c, PDB member

    hknpShapeInstance()
        : m_transform(hkTransformf::getIdentity()), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>())
    {
        // Q14: initialize both 16-bit tags together.
        m_shapeTag = m_destructionTag = 0xffff;
        m_transform.getColumn(0).setInt24W(0x3f000040);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }
    void setShape(const hknpShape* apShape);
};

class hknpCompoundShapeCinfo {
public:
    const hknpShapeInstance* m_instances;   // 0x00
    int m_numInstances;                    // 0x08
    int m_capacity;                        // 0x0c
    bool m_isMutable;                      // 0x10
    const void* m_massConfig;              // 0x18
    void* m_instanceIdsOut;                // 0x20
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    // Q14: hkLocalArray.h declares all three members HK_FORCE_INLINE.
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
            this->clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    __forceinline bool wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};

template <>
class BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray();
    void reserve(unsigned int newCapacity)
    {
        // Q14: pass the allocator functor as a temporary.
        SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity,
                     newCapacity, sizeof(NiPointer<bhkNPCollisionObject>));
    }
    NiPointer<bhkNPCollisionObject>& operator[](unsigned int uiIndex)
    {
        return static_cast<NiPointer<bhkNPCollisionObject>*>(data)[uiIndex];
    }
};
// Our field names for the collision search results.
struct FindCharacterWorldObjFunctor {
    BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator> collisionObjs;
    NiPointer<bhkNPCollisionObject> pBumperObj;     // 0x20
    bool bFoundFirst;                               // 0x28
    bool bFoundSecond;                              // 0x29

    FindCharacterWorldObjFunctor()
        : pBumperObj(0), bFoundFirst(false), bFoundSecond(false)
    {
        collisionObjs.reserve(15);
    }
};

// Our names for the virtual slots and flag accessors.
// Keep the vfptr in its own base so RotCenter's alignment does not
// shift pObject onto the collision filter at 0x10 under Clang.
class ControllerInfoBase {
public:
    virtual void vfunc0();
    virtual void SetPositionImpl();
    virtual void SetOrientationImpl();
    virtual float GetKeepDistanceImpl();   // 0x18
    virtual void GetContactAngleSensitivityImpl();
    virtual void SetContactAngleSensitivityImpl();
    virtual float GetHeightImpl();         // 0x30
};

class bhkWorld;
class hknpCharacterStateManager;
class bhkCharacterControllerCinfo : public ControllerInfoBase {
public:
    NiAVObject* pObject;              // 0x08
    unsigned int iColFilter;          // 0x10
    bhkWorld* pWorld;                     // 0x18
    float fAcrobatics;                // 0x20
    float fGravity;                   // 0x24
    int eStartState;                  // 0x28
    NiPointer<NiAVObject> spNiShape;  // 0x30
    hknpCharacterStateManager* spManager;                  // 0x38
    float fStepHeight;                // 0x40
    float fScale;                     // 0x44
    int eShapeType;                   // 0x48
    unsigned int iPriority;           // 0x4c
    float fCenter;                    // 0x50
    float fHeight;                    // 0x54
    float fRadius;                    // 0x58
    float fDestRadius;                // 0x5c
    float fActorHeight;               // 0x60
    unsigned int uiFlags;             // 0x64
    void SetFlag(unsigned int auiMask, bool abSet) { if (abSet) uiFlags |= auiMask; else uiFlags &= ~auiMask; }
    bool GetFlag(unsigned int auiMask) const { return (uiFlags & auiMask) != 0; }
    hkVector4f RotCenter;             // 0x70
    hkRefPtr<hknpShape> spShapes[2];  // 0x80
    bool bInit;                       // 0x90
    bool bCollisionBox;               // 0x91
    bool bUseDefaultShape;            // 0x92
    bool bHasBumper;                  // 0x93
    bool bKeepScaledCharacterStep;    // 0x94
    bool bAllowCustomControllerShapes;  // 0x95
    bool bShrinkConvex;               // 0x96
    bool bCalculateRotationCenter;    // 0x97
    bool bImmobile;                   // 0x98
    bool ScaleCustomShape;            // 0x99

    // Q14: our two inline getters keep the argument evaluation order.
    float GetStepHeight() const { return fStepHeight; }
    bool GetShrinkConvex() const { return bShrinkConvex; }
    void Init();
};
static_assert(offsetof(bhkCharacterControllerCinfo, pObject) == 8, "Scene object");
static_assert(offsetof(bhkCharacterControllerCinfo, uiFlags) == 0x64, "Controller flags");
static_assert(offsetof(bhkCharacterControllerCinfo, RotCenter) == 0x70, "Rotation center");

// Q14: our Instance getter keeps the argument evaluation order.
inline bhkCharacterControllerShapeManager* Instance() { return BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager; }

// Q14: our aligned subclass gives the endpoints and extents the original 16-byte stack alignment.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) : NiPoint3A(pt) {}
    using NiPoint3A::operator=;
    // Q14: index the point by its long or short axis.
    float& operator[](int i) { return (&x)[i]; }
};

// src: PC_PDB_2019 0x141d96830
void bhkCharacterControllerCinfo::Init()
{
    // Our local names include the context guard, shape pointers, axes and scalar dimensions.
    MemoryContextScope memoryContext(0x38);

    fStepHeight = bKeepScaledCharacterStep ? fStepHeight : fScale * fStepHeight;

    FindCharacterWorldObjFunctor findCharacterCollisionIn3DFunc;
    if (pObject)
        BSVisit_TraverseScenegraphNPCollision_FindCharacterWorldObjFunctor(pObject, findCharacterCollisionIn3DFunc);

    if (findCharacterCollisionIn3DFunc.collisionObjs.size != 0 && bAllowCustomControllerShapes)
    {
        hkRefPtr<hknpShape> spShape(
            const_cast<hknpShape*>(findCharacterCollisionIn3DFunc.collisionObjs[0]->GetShape()));
        if (ScaleCustomShape && fScale != 1.0f)
        {
            hkVector4f scale;
            scale.setAll(fScale);
            spShape.setAndDontIncrementRefCount(bhkUtilFunctions::ScaleShape(*spShape.val(), scale));
        }

        hkAabb aabb;
        spShape->calcAabb(hkTransformf::getIdentity(), aabb);

        hkVector4f halfExt;
        aabb.getHalfExtents(halfExt);
        hkVector4f center;
        if (bCalculateRotationCenter)
        {
            aabb.getCenter(center);
        }
        else
        {
            center.setZero();
        }
        RotCenter = center;
        fCenter = GetKeepDistanceImpl();
        RotCenter(2) = fCenter;

        float extX = halfExt(0);
        float extY = halfExt(1);
        float extZ = halfExt(2);

        if (!GetFlag(1))
            SetFlag(1, extX > extZ || extY > extZ);
        if (!GetFlag(1))
        {
            fHeight = extZ * 2.0f;
            fRadius = extX > extY ? extX : extY;
            fStepHeight = fHeight * 0.25f;
            hkVector4f xyMask;
            xyMask.set(1.0f, 1.0f, 0.0f, 0.0f);
            SetFlag(0x40000000, xyMask.dot<3>(center).getReal() > 0.0f);
        }
        else
        {
            fHeight = (extX > extY ? extX : extY) * 2.0f;
            float fMin = extX < extY ? extX : extY;
            fRadius = fMin < extZ ? fMin : extZ;
        }

        if (findCharacterCollisionIn3DFunc.pBumperObj)
        {
            spShape.setAndDontIncrementRefCount(
                AddBumperShape(findCharacterCollisionIn3DFunc.pBumperObj, spShape.val(), RotCenter, fScale));
            uiFlags |= 0x40000000;
            bHasBumper = true;
        }

        spShapes[eShapeType] = spShape;
        fDestRadius = fRadius;
        fActorHeight = fHeight;
    }
    else
    {
        // Q14: the three initial stores to bottom at +0x455 precede the bounds lookup.
        AlignedPoint3A bottom = NiPoint3::ZERO;
        AlignedPoint3A ext;
        AlignedPoint3A top;
        AlignedPoint3A center;
        bhkNPCollisionObject* pBumper = findCharacterCollisionIn3DFunc.pBumperObj;

        ext.x = fScale * 25.0f;
        ext.y = ext.x;
        ext.z = ext.x;

        // Q14: each bounds path initializes top separately.
        if (pObject && !bUseDefaultShape)
        {
            BSBound* pBound = BSBound::Find(pObject);
            if (pBound)
            {
                ext.x = fScale * pBound->Extents.x;
                ext.y = fScale * pBound->Extents.y;
                ext.z = fScale * pBound->Extents.z;
                if (bKeepScaledCharacterStep)
                {
                    ext.x = pBound->Extents.x;
                    ext.y = pBound->Extents.y;
                }
                center = fScale * pBound->Center;
                top = NiPoint3::ZERO;
            }
            else
            {
                if (GetFlag(1))
                    ext.y = pObject->m_kWorldBound.m_fRadius;
                else
                    ext.z = pObject->m_kWorldBound.m_fRadius;
                top = NiPoint3::ZERO;
                center = NiPoint3::ZERO;
            }
        }
        else
        {
            float fDefaultScale = bUseDefaultShape ? 1.0f : fScale;
            ext.x = fDefaultScale * 23.0f;
            ext.y = fDefaultScale * 17.5f;
            ext.z = fDefaultScale * 64.0f;
            center = NiPoint3::ZERO;
            top = NiPoint3::ZERO;
        }

        SetFlag(1, ext.x > ext.z || ext.y > ext.z);

        float fRadiusParam = 0.0f;
        float fHeightParam = 0.0f;
        if (GetFlag(1))
        {
            top = center;
            top.z = 0.0f;
            int iLong = 1;
            int iShort = 0;
            if (ext.x > ext.y)
            {
                iLong = 0;
                iShort = 1;
            }
            float fLong = ext[iLong];
            float fShort = ext[iShort];
            fHeightParam = fLong * 2.0f;
            fRadiusParam = fShort < ext.z ? fShort : ext.z;
            float fMax = fShort > ext.z ? fShort : ext.z;
            top[iLong] += fLong - fRadiusParam;
            bottom = top;
            bottom[iLong] *= -1.0f;

            if (fRadiusParam < fMax * 0.75)
            {
                fMax -= fRadiusParam;
                top.z += fMax * 2.0f + fRadiusParam;
                bottom.z = top.z;

                fCenter = GetKeepDistanceImpl();
                RotCenter(2) += fCenter;

                hknpShape* pCapsule1 = BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager->GetCapsuleShape(top, bottom, fBS2HkScaleSC_bhkCharacterController * fRadiusParam);

                top.z = fMax;
                top.y -= 8.0f;
                AlignedPoint3A top2 = top;
                top.z = fMax + 1.0f;
                top2.z -= 1.0f;
                hknpShape* pCapsule2 = BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager->GetCapsuleShape(top, top2, fMax * fBS2HkScaleSC_bhkCharacterController);

                bottom.z = fMax;
                bottom.y += 8.0f;
                AlignedPoint3A bottom2 = bottom;
                bottom.z = fMax + 1.0f;
                bottom2.z -= 1.0f;
                hknpShape* pCapsule3 = BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager->GetCapsuleShape(bottom, bottom2, fMax * fBS2HkScaleSC_bhkCharacterController);

                hkLocalArray<hknpShapeInstance> instanceA(3);
                instanceA.setSize(3);
                instanceA[0].setShape(pCapsule1);
                instanceA[1].setShape(pCapsule2);
                instanceA[2].setShape(pCapsule3);

                hknpCompoundShapeCinfo csInfo;
                eShapeType = 0;
                hknpCompoundShapeCinfo_ctor_hknpShapeInstance(&csInfo, instanceA.begin(), instanceA.getSize(), 0);

                void* pMem = hkMemoryRouter::getInstance().heap().blockAlloc(0xd0);
                hknpShape* pCompound = 0;
                if (pMem)
                    pCompound = static_cast<hknpShape*>(hknpDynamicCompoundShape_ctor_hknpCompoundShapeCinfo(pMem, &csInfo));
                spShapes[eShapeType].setAndDontIncrementRefCount(pCompound);

                pCapsule1->removeReference();
                pCapsule2->removeReference();
                pCapsule3->removeReference();

                hkRefPtr<hknpShape>& spCompound = spShapes[eShapeType];
                spCompound.setAndDontIncrementRefCount(AddBumperShape(pBumper, spCompound.val(), RotCenter, fScale));
                uiFlags |= 0x80000;
            }
        }
        else
        {
            fHeightParam = ext.z * 2.0f;
            fRadiusParam = (ext.x + ext.y) * 0.5f;
            // Q14: load the vertical coordinate as a scalar from the aligned point before adding the offset.
            top.z = _mm_cvtss_f32(_mm_load_ss(&top.z)) + (ext.z - fRadiusParam);
            bottom = top;
            bottom.z *= -1.0f;
            float fStep = fRadiusParam * 0.75f * fBS2HkScaleSC_bhkCharacterController;
            if (fStep > fStepHeight)
                fStepHeight = fStep;
        }

        if (!bCalculateRotationCenter)
            center = NiPoint3::ZERO;
        RotCenter(0) = center.x * fBS2HkScaleSC_bhkCharacterController;
        RotCenter(1) = center.y * fBS2HkScaleSC_bhkCharacterController;

        if (!spShapes[0])
        {
            float fTopHeight = (top.z + fRadiusParam) * fBS2HkScaleSC_bhkCharacterController;
            fCenter = GetKeepDistanceImpl() * 2.0f + fTopHeight;
            RotCenter(2) += fCenter;

            if (GetFlag(1))
            {
                eShapeType = 0;
                spShapes[0].setAndDontIncrementRefCount(
                    BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager->GetCapsuleShape(top, bottom, fBS2HkScaleSC_bhkCharacterController * fRadiusParam));
                int iIdx = eShapeType;
                spShapes[iIdx].setAndDontIncrementRefCount(AddBumperShape(pBumper, spShapes[iIdx].val(), RotCenter, fScale));
            }
            else
            {
                spShapes[0].setAndDontIncrementRefCount(
                    BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager->GetCapsuleShape(top, bottom, fBS2HkScaleSC_bhkCharacterController * fRadiusParam));
                spShapes[0].setAndDontIncrementRefCount(
                    AddBumperShape(pBumper, spShapes[0].val(), RotCenter, fScale));

                if (bUseDefaultShape)
                {
                    if (!bhkCharacterControllerCinfo_spDefaultConvexShape)
                    {
                        bhkCharacterControllerCinfo_spDefaultConvexShape.setAndDontIncrementRefCount(
                            Instance()->GetPencilShape(top, bottom, fRadiusParam, GetStepHeight() * GetHeightImpl(), GetShrinkConvex()));
                    }
                    spShapes[1].setAndDontIncrementRefCount(
                        AddBumperShape(pBumper, bhkCharacterControllerCinfo_spDefaultConvexShape.val(), RotCenter, fScale));
                }
                else
                {
                    spShapes[1].setAndDontIncrementRefCount(
                        Instance()->GetPencilShape(top, bottom, fRadiusParam, GetStepHeight() * GetHeightImpl(), GetShrinkConvex()));
                    spShapes[1].setAndDontIncrementRefCount(
                        AddBumperShape(pBumper, spShapes[1].val(), RotCenter, fScale));
                }
            }
        }

        if (pBumper)
        {
            uiFlags |= 0x40000000;
            bHasBumper = true;
        }
        fRadius = fBS2HkScaleSC_bhkCharacterController * fRadiusParam;
        fDestRadius = fRadius;
        fHeight = fBS2HkScaleSC_bhkCharacterController * fHeightParam;
        fActorHeight = ext.z * 2.0f * fBS2HkScaleSC_bhkCharacterController;
    }

    bInit = true;
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
