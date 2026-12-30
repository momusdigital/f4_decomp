#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <new>
#include <string.h>

// The game is a release build: its units were compiled with NDEBUG, so DirectXMath's inline asserts are not in its code.
#ifndef NDEBUG
#define NDEBUG
#endif

#include <DirectXMath.h>
#include "shared/NiColorA.h"
#include "shared/NiFrustum.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include "NiAVObject.h"
#include "NiObjectNET.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "shared/NiRect.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141cc4870, 0x141cc34a0 (function names and parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes with no
// member names are gaps named by their offset)
class BSIStream;
class BSMultiBound;
class NiFrustumPlanes;
class NiPlane;
class NiCollisionObject;
class NiCamera;
template <class T, class TAllocator> class BSTArray;

// src: PDB 1.10.155 (class ScrapHeap: Deallocate)
class ScrapHeap
{
public:
    void Deallocate(void* apMemory);
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the destructor, begin, end, operator[],
// QAllocSize, AddUninitialized, Add, SetAllocSize and Clear with its parameter; the Add forms are the game's)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    unsigned int QAllocSize() const { return TAllocator::QAllocSize(); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    bool SetAllocSize(unsigned int auiNewAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), auiNewAllocSize, sizeof(T));
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = this->QBuffer();
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes with no
// member names are gaps named by their offset)
class BSCombinedTriShape;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSGeometrySegmentData;
class BSInstanceTriShape;
class BSLines;
class BSMergeInstancedTriShape;
class BSMultiBoundNode;
class BSMultiIndexTriShape;
class BSMultiStreamInstanceTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known
namespace BSGraphics
{
    class IndexBuffer;
}













// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slots 58 to 65 (overload groups in descending slot order), parameter names, static members, the size, 0x160, gaps named by their offset)
class BSGeometry : public NiAVObject
{
protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);
public:
    BSGeometry();

    virtual ~BSGeometry();
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    virtual BSGeometrySegmentData* GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData*);
    virtual BSGraphics::IndexBuffer* GetCustomIndexBuffer() const;
    virtual BSCombinedTriShape* IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape* IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);

    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x40];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, parameter names, static members, the size, 0x170, gaps named by their offset)
class BSTriShape : public BSGeometry
{
public:
    BSTriShape();
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);

    virtual ~BSTriShape();

    static const NiRTTI ms_RTTI;

    unsigned char unknown160[0x10];
};

// src: PDB 1.10.155 (base, the constructors, virtual slots 66 to 71 (overload groups in descending slot order), parameter names, static members, the size, 0x170)
class BSInstanceTriShape : public BSTriShape
{
public:
    BSInstanceTriShape();
    BSInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);

    virtual void BeginAddingInstances(unsigned int) = 0;
    virtual void AddInstances(unsigned int, unsigned short*) = 0;
    virtual void DoneAddingInstances(BSTArray<unsigned int, BSTArrayHeapAllocator>&) = 0;
    virtual bool GetIsAddingInstances() const = 0;
    virtual unsigned int AddGroup(unsigned int, unsigned short*, unsigned int, float) = 0;
    virtual void RemoveGroup(unsigned int) = 0;

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, the overrides declared, parameter names, members at their offsets, static members, the size, 0x1b0)
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape
{
public:
    struct GroupAttachTask;
    struct InstanceGroup;

    BSMultiStreamInstanceTriShape(const BSMultiStreamInstanceTriShape&);
    BSMultiStreamInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, const unsigned int auiMaxInstances);
    BSMultiStreamInstanceTriShape(BSTriShape* apTriShape, const unsigned int auiMaxInstances);
    BSMultiStreamInstanceTriShape();
    const BSMultiStreamInstanceTriShape& operator=(const BSMultiStreamInstanceTriShape&);

    virtual ~BSMultiStreamInstanceTriShape();
    virtual void BeginAddingInstances(unsigned int auiFloatsPerInstance);
    virtual void AddInstances(unsigned int auiInstanceCount, unsigned short* apfInstanceData);
    virtual void DoneAddingInstances(BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles);
    virtual bool GetIsAddingInstances() const;
    virtual unsigned int AddGroup(unsigned int auiInstanceCount, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance, float afBoundRadius);
    virtual void RemoveGroup(unsigned int auiIndex);

    bool CullGroups(const DirectX::XMFLOAT4* apPlanes, const NiCamera* apCamera) const;
    void AddGroupQueued(unsigned int auiInstanceCount, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance,
                         BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles, float afBoundRadius);

    static const NiRTTI ms_RTTI;
    static bool bQueuedGroupAttach;
    static BSNonReentrantSpinLock AddGroupLock;
    static BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> GroupAttachQueue;

    BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance;
    unsigned int uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount;
    unsigned int uiCurrentGroupFloatsPerInstance;
    unsigned int uiActiveGroupCount;
};


// src: PDB 1.10.155 (base, the constructor, virtual slots 40 to 49 (overload groups in descending slot order), static members, the size, 0x18, gaps named by their offset)
class BSMultiBoundShape : public NiObject
{
public:
    enum BSMBIntersectResult;
    enum BSMBShapeType;

    BSMultiBoundShape();

    virtual BSMultiBoundShape::BSMBShapeType QType() const = 0;
    virtual float QMultiBoundRadius() const = 0;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound&) const = 0;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound&) const = 0;
    virtual bool WithinFrustum(const NiFrustumPlanes&) const = 0;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes&) const = 0;
    virtual void GetNiBound(NiBound&) const = 0;
    virtual bool GetPointWithin(const NiPoint3&) const;
    virtual void SetCenter(const NiPoint3&);
    virtual bool MoveToWorld(const NiTransform& akWorld);

    static const NiRTTI ms_RTTI;
    static NiColorA DebugVisColors[4];

    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (base, the constructors, virtual slot 50, the overrides declared, the members used, at their offsets, static members, the size, 0x40, gaps named by their offset)
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    BSMultiBoundAABB(const NiPoint3& arCenter, const NiPoint3& arHalfExtents);
    BSMultiBoundAABB();

    virtual bool IntersectPlane(const NiPlane& aPlane) const;

    bool WithinPlanes(const DirectX::XMFLOAT4A* apPlanes) const;
    virtual BSMultiBoundShape::BSMBShapeType QType() const;
    virtual float QMultiBoundRadius() const;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound& aTargetBound) const;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound& aTargetBound) const;
    virtual bool WithinFrustum(const NiFrustumPlanes& aPlanes) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& aPlanes) const;
    virtual void GetNiBound(NiBound& aBound) const;

    static const NiRTTI ms_RTTI;

    unsigned char unknown018[0x8];
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

// src: PDB 1.10.155 (struct, members at their offsets, the constructors, the destructor, the size, 0x60)
struct BSMultiStreamInstanceTriShape::InstanceGroup
{
    InstanceGroup(const BSMultiStreamInstanceTriShape::InstanceGroup&);
    InstanceGroup();
    InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible, unsigned int auiNumTriangles, unsigned int auiInstanceCount, BSIStream* apIStream, unsigned int auiFloatsPerInstance);
    InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible, unsigned int auiNumTriangles, unsigned int auiInstanceCount, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance);
    ~InstanceGroup();
    const BSMultiStreamInstanceTriShape::InstanceGroup& operator=(const BSMultiStreamInstanceTriShape::InstanceGroup&);

    BSMultiBoundAABB Bound;
    void* pVertexStream;
    unsigned int uiNumTriangles;
    unsigned int uiInstanceCount;
    bool bVisible;
    bool bHidden;
    unsigned char unknown052[0xe];
};



// src: PDB 1.10.155 (base, the destructor, the constructor, the members used, at their offsets, static members, the size, 0x1a0, gaps named by their offset)
class NiCamera : public NiAVObject
{
public:
    NiCamera();

    virtual ~NiCamera();

    static const NiRTTI ms_RTTI;

    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRect<float> m_kPort;
    float m_fLODAdjust;
    unsigned char unknown198[0x8];
};


// BSMultiStreamInstanceTriShape::bQueuedGroupAttach (src: PDB 1.10.155), read through its placeholder
extern bool BSMultiStreamInstanceTriShape_bQueuedGroupAttach;


// src: PC_PDB_2019 0x141cc34a0 (function name and parameter)
void BSMultiStreamInstanceTriShape::DoneAddingInstances(BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles)
{
    if (arHandles.size + uiCurrentGroupInstanceCount / uiMaxInstancesPerGroup > arHandles.QAllocSize())
        arHandles.SetAllocSize(arHandles.size + uiCurrentGroupInstanceCount / uiMaxInstancesPerGroup);

    for (unsigned int uiInstance = 0; uiInstance < uiCurrentGroupInstanceCount; uiInstance += uiMaxInstancesPerGroup)
    {
        unsigned int uiInstanceCount = uiCurrentGroupInstanceCount - uiInstance < uiMaxInstancesPerGroup
                                   ? uiCurrentGroupInstanceCount - uiInstance
                                   : uiMaxInstancesPerGroup;
        if (!BSMultiStreamInstanceTriShape_bQueuedGroupAttach)
        {
            unsigned int uiGroup = AddGroup(uiInstanceCount, pfInstanceDataBuffer + uiInstance * uiCurrentGroupFloatsPerInstance, uiCurrentGroupFloatsPerInstance, 30.0f);
            arHandles.Add(uiGroup);
        }
        else
        {
            AddGroupQueued(uiInstanceCount, pfInstanceDataBuffer + uiInstance * uiCurrentGroupFloatsPerInstance, uiCurrentGroupFloatsPerInstance, arHandles, 30.0f);
        }
    }

    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pfInstanceDataBuffer);
    pfInstanceDataBuffer = 0;
}
