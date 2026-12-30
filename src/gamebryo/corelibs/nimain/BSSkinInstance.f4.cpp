// Functions of gamebryo/corelibs/nimain/BSSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiTransform.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "NiPoint4.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiAlphaProperty.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiCullingProcess.h"
#include "types/NiGeometry.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiUpdateData.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSFlattenedBoneSmartRef.h"

// @f4 0x141bb2e20  gamebryo/corelibs/nimain/BSSkinInstance.cpp:748
namespace ns_BSSkin_Instance_CreateObject {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
    friend class BSSkin;
    friend class NiObject;
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};
class BSSkin;

class BSSkin {
public:
    class Instance : public NiObject {
    public:
        Instance() throw();
        static NiObject* CreateObject();
        static void* operator new(size_t size) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemAccess::Update();
            return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0x10, true);
        }
        char pad2[0xc0 - 16];
    };
};

// src: PC_PDB_2019 0x141bb2e20
NiObject* BSSkin::Instance::CreateObject()
{
    MemoryContextScope scope(0x3d);
    return new BSSkin::Instance();
}
}   // namespace ns_BSSkin_Instance_CreateObject

// @f4 0x141bb2eb0  gamebryo/corelibs/nimain/BSSkinInstance.cpp:315
namespace ns_BSSkin_Instance_ctor {
class NiObject {
public:
    virtual ~NiObject();
    uint64_t refCount;
protected:
    NiObject();
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(this); BSTArrayBase_ctor(&base); }
    BSTArrayBase base;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};


extern const __m128 NiTransform_IDENTITY;
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
extern const __m128 NiTransform_IDENTITY_m_Translate_x;

class NiMatrix3 {
public:
    NiMatrix3() {
        _mm_store_ps(&m_pEntry[0].m128_f32[0], _mm_load_ps(&NiTransform_IDENTITY.m128_f32[0]));
        _mm_store_ps(&m_pEntry[1].m128_f32[0], _mm_load_ps(&NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x.m128_f32[0]));
        _mm_store_ps(&m_pEntry[2].m128_f32[0], _mm_load_ps(&NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x.m128_f32[0]));
    }
    __m128 m_pEntry[3];
};
class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) { m_Translate = NiTransform_IDENTITY_m_Translate_x; }
    NiMatrix3 m_Rotate;
    union { __m128 m_Translate; struct { float x, y, z, m_fScale; }; };
};

namespace BSSkin {
class BoneData;

class Instance : public NiObject {
public:
    Instance();
    virtual ~Instance();

    BSTArray<const NiAVObject*> BoneA;
    BSTArray<const NiTransform*> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
    NiPoint3A* pScaleA;
    struct SpinLockInit : BSSpinLock {
        SpinLockInit() { owningThread = 0; lockCount = 0; }
    } ProcessingBonesLock;
    NiTransform kPivotOriginOffset;
    void* pvBoneMatrices;
    void* pvPrevBoneMatrices;
    unsigned int uiNumMatrices;
    unsigned int uiNumRegisters;
    unsigned int uiAllocatedSize;
    unsigned int uiFrameID;
};

// src: PC_PDB_2019 0x141bb2eb0
Instance::Instance()
    : pRootParent(0)
    , pScaleA(0)
    , pvBoneMatrices(0)
    , pvPrevBoneMatrices(0)
    , uiNumMatrices(0)
    , uiNumRegisters(0)
    , uiAllocatedSize(0)
    , uiFrameID(~0U)
{
}
}
}   // namespace ns_BSSkin_Instance_ctor

// @f4 0x141bb3440  gamebryo/corelibs/nimain/BSSkinInstance.cpp:892
namespace ns_BSSkin_Instance_GetFlattenedBoneReference {
// src: RTTI





// src: PC_PDB_2019 BSFlattenedBoneRef (spBaseObj +0x0, iBone +0x8); constructor reasoned
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef(NiAVObject* apObj, int aiBone) : spBaseObj(apObj), iBone(aiBone) {}
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: modding community, typed view of the array allocator
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

namespace BSSkin
{
    class BoneData;
    // src: PC_PDB_2019 BSSkin::Instance (BoneA +0x10, BoneTransA +0x28, spBoneData +0x40, pRootParent +0x48)
    class Instance : public NiObject
    {
    public:
        bool GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const;
    private:
        BSTArray<const NiAVObject*> BoneA;
        BSTArray<const NiTransform*> BoneTransA;
        NiPointer<BoneData> spBoneData;
        const NiAVObject* pRootParent;
    };
}

// src: reasoned name, the closure of the visit lambda (captures pfromChild, pworldTransform, arOutBoneRef, bfound by reference)
struct lambda_19fcde819fd88690d42e58b084057a4c
{
    const NiAVObject*& pfromChild;
    const NiTransform*& pworldTransform;
    BSFlattenedBoneRef& arOutBoneRef;
    bool& bfound;
};

// BSVisit::TraverseScenegraphAVObjects<lambda_19fcde819fd88690d42e58b084057a4c>
void BSVisit_TraverseScenegraphAVObjects_lambda_19fcde81(const NiAVObject* root, lambda_19fcde819fd88690d42e58b084057a4c& f);

// src: PC_PDB_2019 0x141bb3440
bool BSSkin::Instance::GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const
{
    bool bfound = false;
    // Q14: the bone read once into a local (repeating BoneA[auiBone] reallocates the registers)
    const NiAVObject* pbone = BoneA[auiBone];
    if (pbone) {
        arOutBoneRef = BSFlattenedBoneRef(const_cast<NiAVObject*>(pbone), -1);
        return true;
    } else if (BoneTransA[auiBone]) {
        // Q14: tested first, then read into the captured local (declaring it before the test moves its store)
        const NiTransform* pworldTransform = BoneTransA[auiBone];
        const NiAVObject* pfromChild = 0;
        for (const NiAVObject* pparent = pRootParent; pparent; pparent = pparent->m_pkParent) {
            lambda_19fcde819fd88690d42e58b084057a4c visitor = {pfromChild, pworldTransform, arOutBoneRef, bfound};
            BSVisit_TraverseScenegraphAVObjects_lambda_19fcde81(pparent, visitor);
            if (bfound)
                return bfound;
            pfromChild = pparent;
        }
    }
    arOutBoneRef = BSFlattenedBoneRef(0, -1);
    return bfound;
}
}   // namespace ns_BSSkin_Instance_GetFlattenedBoneReference

// @f4 0x141bb4190  gamebryo/corelibs/nimain/BSSkinInstance.cpp:917
namespace ns_BSSkinInstance_lambda_19fcde81_operator_call {
// src: PDB 1.10.155 (the lambda's call operator and its name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; the template parameter name T is ours; bytes with no
// member names are gaps named by their offset)





class BSFlattenedBoneTree;
class NiLight;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known







// src: PDB 1.10.155 (class BSFlattenedBoneRef: its constructors with their parameters, its members at their
// offsets, the size, 0x10; the copy assignment is the compiler-generated one)
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef(const BSFlattenedBoneSmartRef& arSmartRef);
    BSFlattenedBoneRef(NiAVObject* apObj, int aiBone) : spBaseObj(apObj), iBone(aiBone) {}
    BSFlattenedBoneRef();

    void SetBaseObject(NiAVObject* apObj);
    void SetBoneIndex(int aiBone);
    bool QValid() const;
    NiAVObject* QBaseObject() const;
    int QBoneIndex() const;
    bool QIsRealObject() const;

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, parameter names, the nested struct, the members used,
// at their offsets, static members, the size, 0x180, gaps named by their offset)
class BSFlattenedBoneTree : public NiNode
{
public:
    // src: PDB 1.10.155 (struct BSFlattenedBoneTree::FlattenedBone: the destructor, its members at their offsets,
    // the size, 0xa0)
    struct FlattenedBone
    {
        ~FlattenedBone();

        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        unsigned char unknown099[0x7];
    };

    BSFlattenedBoneTree(unsigned int auiNumChildren);

    virtual ~BSFlattenedBoneTree();

    __forceinline int RecoverBoneIndex(const NiTransform* apBoneWorldTransform) const
    {
        unsigned __int64 uiIndex = -1;
        if (apBoneWorldTransform >= &pBoneA[0].Local && apBoneWorldTransform < &pBoneA[iBoneCount].Local)
        {
            uiIndex = (reinterpret_cast<unsigned __int64>(apBoneWorldTransform) -
                       reinterpret_cast<unsigned __int64>(&pBoneA[0].Local)) /
                      sizeof(FlattenedBone);
            if (apBoneWorldTransform != &pBoneA[uiIndex].World)
                uiIndex = -1;
        }
        return static_cast<int>(uiIndex);
    }

    static const NiRTTI ms_RTTI;

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    unsigned char unknown150[0x30];
};

// BSFlattenedBoneTree::ms_RTTI (src: PDB 1.10.155), read through its address placeholder
extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;

// src: PDB 1.10.155 (enumeration BSVisit::BSVisitControl, the enumerators)
namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// The function is BSSkin::Instance::GetFlattenedBoneReference.
// src: PDB 1.10.155 (class BSSkin::Instance::GetFlattenedBoneReference::__l26::<lambda_19fcde819fd88690d42e58b084057a4c>:
// its captures in their order)
class lambda_19fcde819fd88690d42e58b084057a4c
{
public:
    NiAVObject*& pfromChild;
    const NiTransform*& pworldTransform;
    BSFlattenedBoneRef& arOutBoneRef;
    bool& bfound;

    lambda_19fcde819fd88690d42e58b084057a4c(NiAVObject*& apfromChild, const NiTransform*& apworldTransform,
                                             BSFlattenedBoneRef& arOutBoneRef, bool& bfound)
        : pfromChild(apfromChild), pworldTransform(apworldTransform), arOutBoneRef(arOutBoneRef), bfound(bfound)
    {
    }

    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;
};

// src: PDB 1.10.155 (the call operator of this closure)
BSVisit::BSVisitControl lambda_19fcde819fd88690d42e58b084057a4c::operator()(NiAVObject* apObject) const
{
    BSVisit::BSVisitControl eResult = BSVisit::Continue;

    if (apObject == pfromChild)
        eResult = BSVisit::SkipChildren;
    else if (pworldTransform == &apObject->m_kWorld)
    {
        arOutBoneRef = BSFlattenedBoneRef(apObject, -1);
        bfound = true;
        eResult = BSVisit::Stop;
    }
    else if (apObject)
    {
        if (apObject->GetRTTI() == &BSFlattenedBoneTree_ms_RTTI)
        {
            int iBone = static_cast<BSFlattenedBoneTree*>(apObject)->RecoverBoneIndex(pworldTransform);
            if (iBone >= 0)
            {
                arOutBoneRef = BSFlattenedBoneRef(apObject, iBone);
                bfound = true;
                eResult = BSVisit::Stop;
            }
        }
    }

    return eResult;
}
}   // namespace ns_BSSkinInstance_lambda_19fcde81_operator_call

// @f4 0x141bb4980  gamebryo/corelibs/nimain/BSSkinInstance.h:78
namespace ns_BSSkin_BoneData_ctor_BSSkinInstance {
class NiObject : public NiRefObject {
protected:
    NiObject();
    ~NiObject() override;
};

class BSTAlignedHeapArrayAllocatorBase {
public:
    BSTAlignedHeapArrayAllocatorBase();

protected:
    ~BSTAlignedHeapArrayAllocatorBase();

private:
    void* data;
    uint32_t capacity;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class AlignedStorage : public BSTAlignedHeapArrayAllocatorBase {};
};

extern "C" BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray {
    Allocator allocator;

public:
    BSTArrayBase storage;

    BSTArray()
    {
        BSTArrayBase_ctor(&storage);
    }

    ~BSTArray();
};

class BSSkin {
public:
    struct BoundTransform;

    class BoneData : public NiObject {
    public:
        BoneData();
        ~BoneData() override;

    private:
        BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::AlignedStorage> transforms;
    };
};

static_assert(sizeof(BSSkin::BoneData) == 0x28, "Bone data layout");

// src: PC_PDB_2019 0x141bb4980
BSSkin::BoneData::BoneData() {}
}   // namespace ns_BSSkin_BoneData_ctor_BSSkinInstance

// @f4 0x141bb4b20
namespace ns_BSSkin_BoneData_dtor {
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" void BSTArrayBase_dtor(BSTArrayBase* p);

class BSTAlignedHeapArrayAllocatorBase {
public:
    void* pData;
    uint32_t uiAllocSize;
    uint32_t pad0C;

    void Deallocate();
protected:
    ~BSTAlignedHeapArrayAllocatorBase();
};

class NiRefObject {
public:
    uint32_t uiRefCount;
    uint32_t pad0C;

    virtual ~NiRefObject() {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
};

struct BoneDataArray : public BSTAlignedHeapArrayAllocatorBase, public BSTArrayBase {
    ~BoneDataArray() {
        if (pData) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSSkin {

class __declspec(novtable) BoneData : public NiRefObject {
public:
    BoneDataArray kBones;

    virtual ~BoneData();
};

BoneData::~BoneData() {
}

}
}   // namespace ns_BSSkin_BoneData_dtor
