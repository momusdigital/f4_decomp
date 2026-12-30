// Functions of gamebryo/corelibs/nimain/BSSegmentedTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "types/NiCullingProcess.h"

// @f4 0x141bc4f90  gamebryo/corelibs/nimain/BSSegmentedTriShape.cpp:98
namespace ns_BSSegmentedTriShape_CreateClone {
// src: checked FO4 clone template; target RTTI identifies BSSegmentedTriShape. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct __declspec(align(16)) Ctor_NiTriShape_ctor{virtual ~Ctor_NiTriShape_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;Ctor_NiTriShape_ctor();void NiTriShape_CopyMembers(Ctor_NiTriShape_ctor*,Clone*);};struct Ctor_BSGeometrySegmentData_ctor{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;Ctor_BSGeometrySegmentData_ctor();void BSGeometrySegmentData_CopyMembers(Ctor_BSGeometrySegmentData_ctor*,Clone*);};struct BSSegmentedTriShape:Ctor_NiTriShape_ctor{Ctor_BSGeometrySegmentData_ctor member;BSSegmentedTriShape(){}virtual ~BSSegmentedTriShape();BSSegmentedTriShape* CreateClone(Clone&);};
BSSegmentedTriShape* BSSegmentedTriShape::CreateClone(Clone& kCloning){Tag tag(0x3b);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(BSSegmentedTriShape),16,true);BSSegmentedTriShape* result=memory?new(memory)BSSegmentedTriShape:0;NiTriShape_CopyMembers(result,&kCloning);result->member.BSGeometrySegmentData_CopyMembers(&result->member,&kCloning);return result;}
}   // namespace ns_BSSegmentedTriShape_CreateClone

// @f4 0x141bc5230  gamebryo/corelibs/nimain/BSSegmentedTriShape.cpp:38
namespace ns_BSSegmentedTriShape_ctor_ushort {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriShape
{
public:
    NiTriShape(unsigned short usVertices,
               NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
               NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
               NiGeometryData::TPtrAllocation<NiColorA> pkColor,
               NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
               NiGeometryData::DataFlags eNBTMethod,
               unsigned short usTriangles,
               unsigned short* pusTriList);
    virtual ~NiTriShape();

    char triShapeState[0x148];
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther)
    {
        T* pTemp = arOther.pPtr;
        pPtr = pTemp;
        if (pTemp)
            pTemp->IncRef();
    }
    ~BSTSmartPointer();

    T* pPtr;
};

class BSGeometrySegmentSharedData
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    volatile long uiRefCount;
};

class BSGeometrySegmentData
{
public:
    BSGeometrySegmentData(unsigned int auiNumSegments, unsigned int auiNumTriangles, BSTSmartPointer<BSGeometrySegmentSharedData> aspSharedData);

    char segmentState[0x40];
};

class BSSegmentedTriShape : public NiTriShape
{
public:
    BSSegmentedTriShape(unsigned short usVertices,
                        NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                        NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                        NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                        NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                        NiGeometryData::DataFlags eNBTMethod,
                        unsigned short usTriangles,
                        unsigned short* pusTriList,
                        unsigned int auiNumSegments,
                        const BSTSmartPointer<BSGeometrySegmentSharedData>& arspSharedData);
    virtual ~BSSegmentedTriShape();

    BSGeometrySegmentData SegmentData;
};

// src: PC_PDB_2019 0x141bc5230
BSSegmentedTriShape::BSSegmentedTriShape(unsigned short usVertices,
                                         NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                         NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                         NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                                         NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                         NiGeometryData::DataFlags eNBTMethod,
                                         unsigned short usTriangles,
                                         unsigned short* pusTriList,
                                         unsigned int auiNumSegments,
                                         const BSTSmartPointer<BSGeometrySegmentSharedData>& arspSharedData)
    : NiTriShape(usVertices, pkVertex, pkNormal, pkColor, pkTexture, eNBTMethod, usTriangles, pusTriList),
      SegmentData(auiNumSegments, usTriangles, arspSharedData)
{
}
}   // namespace ns_BSSegmentedTriShape_ctor_ushort

// @f4 0x141bc5320  gamebryo/corelibs/nimain/BSSegmentedTriShape.cpp:56
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


class NiAVObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess& kCuller);
    char pad8[0x178 - 8];
};

class BSSegmentedTriShape : public NiAVObject
{
public:
    virtual void OnVisible(NiCullingProcess& kCuller);

    uint32_t uiCount178;        // 0x178
    char pad17c[0x184 - 0x17c];
    uint32_t uiCount184;        // 0x184
    char pad188[0x18d - 0x188];
    bool bFlag18d;              // 0x18d
};

// src: PC_PDB_2019 0x141bc5320
void BSSegmentedTriShape::OnVisible(NiCullingProcess& kCuller)
{
    ScopedMemoryContext scope(0x3f);
    if ((bFlag18d && uiCount184 > 0) || uiCount178 > 0)
        NiAVObject::OnVisible(kCuller);
}
