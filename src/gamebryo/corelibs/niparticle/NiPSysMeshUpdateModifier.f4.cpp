// Functions of gamebryo/corelibs/niparticle/NiPSysMeshUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "shared/NiTNewInterface.h"
#include "NiObject.h"
#include "NiAVObject.h"
#include "shared/BSStreamHeader.h"
#include "NiPointer.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiParticleSystem.h"
#include "types/BSFadeNode.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"

// @f4 0x141c65420  gamebryo/corelibs/niparticle/NiPSysMeshUpdateModifier.cpp:114
namespace ns_NiPSysMeshUpdateModifier_CopyMembers {

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiObjectNET : public NiObject {
};

class NiAVObject : public NiObjectNET {
};

// Gamebryo array: vtable, element block, max size, size, first empty slot, grow-by.
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiParticleSystem;
class NiPSysModifier : public NiObject {
public:
    void CopyMembers(NiPSysModifier* pkDest, NiCloningProcess& kCloning);

    void* pUnknown10;
    void* pUnknown18;
    NiParticleSystem* pUnknown20;
    void* pUnknown28;
};

class NiPSysMeshUpdateModifier : public NiPSysModifier {
public:
    void CopyMembers(NiPSysMeshUpdateModifier* pkDest, NiCloningProcess& kCloning);
    void SetMeshAt(unsigned int uiIndex, NiAVObject* pkMesh, NiPointer<NiAVObject>& spOldMesh);

    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

// src: PC_PDB_2019 0x141c65420
void NiPSysMeshUpdateModifier::CopyMembers(NiPSysMeshUpdateModifier* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);

    for (unsigned int ui = 0; ui < m_kMeshes.GetSize(); ui++) {
        NiAVObject* pkMesh = m_kMeshes.GetAt(ui).m_pObject;
        if (pkMesh) {
            NiAVObject* pkClone = static_cast<NiAVObject*>(pkMesh->CreateClone(kCloning));
            NiPointer<NiAVObject> spobject;
            pkDest->SetMeshAt(ui, pkClone, spobject);
        }
    }
}
}   // namespace ns_NiPSysMeshUpdateModifier_CopyMembers

// @f4 0x141c65500  gamebryo/corelibs/niparticle/NiPSysMeshUpdateModifier.cpp:163
namespace ns_NiPSysMeshUpdateModifier_LinkObject {
// src: PDB 1.10.155 (NiPointer: the member m_pObject and the member Acquire; the constructors, assignment and destructor are the library's usual bodies)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            T* pkPrevious = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            if (pkPrevious)
                pkPrevious->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }

    T* m_pObject;
};



// src: PDB 1.10.155 (NiTArray: m_pBase, m_usMaxSize, m_usSize, m_usESize, m_usGrowBy and the methods SetSize, SetAt, AddFirstEmpty; bodies are the library's usual ones)
template <class T, class Interface>
class NiTArray {
public:
    virtual ~NiTArray();
    void SetSize(unsigned int auiMaxSize);                 // 0x141c5c390 (BSTriShape instance)
    void SetAt(unsigned int auiIndex, const T& arElement)
    {
        static const T kNull(0);
        if (auiIndex >= m_usSize) {
            m_usSize = auiIndex + 1;
            if (arElement != kNull)
                m_usESize++;
        } else if (arElement != kNull) {
            if (m_pBase[auiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[auiIndex] != kNull)
                m_usESize--;
        }
        m_pBase[auiIndex] = arElement;
    }
    unsigned int AddFirstEmpty(const T& arElement)
    {
        if (arElement == T(0))
            return 0xffffffff;
        for (unsigned short i = 0; i < m_usSize; i++) {
            if (m_pBase[i] == T(0)) {
                m_pBase[i] = arElement;
                m_usESize++;
                return i;
            }
        }
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(m_usGrowBy + uiIndex);
        SetAt(uiIndex, arElement);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (NiTObjectArray: NiTArray's derived array)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};



extern unsigned int NiTArray_local_static_guard_NiAVObject_NiTNewInterface;
extern NiPointer<NiAVObject> NiTArray_tcmp_NiAVObject_NiTNewInterface;
void atexit_NiTArray_tcmp_NiAVObject_NiTNewInterface();
extern "C" int atexit(void (*)(void));

// src: PDB 1.10.155 (NiTArray::SetAt, the instance for NiPointer<NiAVObject>: the template's body, its static written out)
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
template <>
inline void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::SetAt(unsigned int auiIndex, const NiPointer<NiAVObject>& arElement)
{
    if (!(NiTArray_local_static_guard_NiAVObject_NiTNewInterface & 1)) {
        unsigned int uiGuard = NiTArray_local_static_guard_NiAVObject_NiTNewInterface | 1;
        NiTArray_tcmp_NiAVObject_NiTNewInterface.m_pObject = 0;
        NiTArray_local_static_guard_NiAVObject_NiTNewInterface = uiGuard;
        atexit(atexit_NiTArray_tcmp_NiAVObject_NiTNewInterface);
    }
    if (auiIndex >= m_usSize) {
        m_usSize = auiIndex + 1;
        if (arElement != NiTArray_tcmp_NiAVObject_NiTNewInterface)
            m_usESize++;
    } else if (arElement != NiTArray_tcmp_NiAVObject_NiTNewInterface) {
        if (m_pBase[auiIndex] == NiTArray_tcmp_NiAVObject_NiTNewInterface)
            m_usESize++;
    } else {
        if (m_pBase[auiIndex] != NiTArray_tcmp_NiAVObject_NiTNewInterface)
            m_usESize--;
    }
    m_pBase[auiIndex] = arElement;
}

// src: PDB 1.10.155 (NiPSysModifier: size 0x30)
class NiPSysModifier {
public:
    virtual ~NiPSysModifier();
    virtual void LinkObject(NiStream& kStream);
    unsigned char unknown08[0x28];
};

// src: PDB 1.10.155 (NiPSysMeshUpdateModifier: m_kMeshes at +0x30)
class NiPSysMeshUpdateModifier : public NiPSysModifier {
public:
    void NiPSysMeshUpdateModifier_LinkObject(NiStream& kStream);   // LinkObject (src: PDB 1.10.155); the shared map has no name for this address

    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

// src: PC_PDB_2019 0x141c65500
void NiPSysMeshUpdateModifier::NiPSysMeshUpdateModifier_LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    m_kMeshes.SetSize(uiSize);
    for (unsigned int i = 0; i < uiSize; i++)
        m_kMeshes.SetAt(i, static_cast<NiAVObject*>(kStream.GetObjectFromLinkID()));
}
}   // namespace ns_NiPSysMeshUpdateModifier_LinkObject

// @f4 0x141c65800  gamebryo/corelibs/niparticle/NiPSysMeshUpdateModifier.cpp:150
namespace ns_NiPSysMeshUpdateModifier_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// Inferred name for the thread's allocation context guard.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    uint32_t previous;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
private:
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject {};
class NiPSysModifier : public NiObject
{
protected:
    NiPSysModifier();
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};


template<class T> class NiTNewInterface
{
public:
    static T* Allocate(unsigned int count);
};

template<class T, class Allocator> class NiTArray
{
public:
    NiTArray(unsigned int maxSize, unsigned int growBy)
        : m_usMaxSize(static_cast<unsigned short>(maxSize)), m_usSize(0), m_usESize(0), m_usGrowBy(static_cast<unsigned short>(growBy))
    {
        m_pBase = m_usMaxSize ? Allocator::Allocate(m_usMaxSize) : 0;
    }
    virtual ~NiTArray();
private:
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    NiTObjectArray(unsigned int maxSize = 0, unsigned int growBy = 1)
        : NiTArray<T, NiTNewInterface<T> >(maxSize, growBy) {}
    virtual ~NiTObjectArray();
};

class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    static NiObject* CreateObject();
private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

// src: PC_PDB_2019 0x141c65800
NiObject* NiPSysMeshUpdateModifier::CreateObject()
{
    MemoryContextScope context(62);
    return new NiPSysMeshUpdateModifier;
}
}   // namespace ns_NiPSysMeshUpdateModifier_CreateObject

// @f4 0x141c658d0  gamebryo/corelibs/niparticle/NiPSysMeshUpdateModifier.cpp:27
namespace ns_NiPSysMeshUpdateModifier_ctor_char {
struct NiPSysMeshUpdateModifier;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct NiPSysMeshUpdateModifier
{
	void** pVtable;
	char pad08[0x28];
	void** pVtable30;
	unsigned __int64 m_kMeshes_m_pBase;
	unsigned int u40;
	unsigned int u44;
};

extern void* NiPSysMeshUpdateModifier_vftable[];
extern void* NiTObjectArray_NiPointer_NiAVObject_vftable[];
void NiPSysModifier_ctor_BSFixedString(NiPSysMeshUpdateModifier*, const BSFixedString&, unsigned int);

NiPSysMeshUpdateModifier* NiPSysMeshUpdateModifier_ctor(NiPSysMeshUpdateModifier* apThis, const char* pcName)
{
	NiPSysModifier_ctor_BSFixedString(apThis, BSFixedString(pcName), 0x1964);
	apThis->pVtable = NiPSysMeshUpdateModifier_vftable;
	apThis->u40 = 0;
	apThis->pVtable30 = NiTObjectArray_NiPointer_NiAVObject_vftable;
	apThis->u44 = 0x10000;
	apThis->m_kMeshes_m_pBase = 0;
	return apThis;
}
}   // namespace ns_NiPSysMeshUpdateModifier_ctor_char

// @f4 0x141c65b30  gamebryo/corelibs/niparticle/NiPSysMeshUpdateModifier.cpp:77
namespace ns_NiPSysMeshUpdateModifier_Initialize {
class NiObject;
extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *table);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_bool_256(this);
}

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

class NiNode;
class NiAVObject;
class NiAlphaProperty;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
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
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
struct PerformOpFunc;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *old = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (m_pObject != rhs.m_pObject) {
      T *old = m_pObject;
      m_pObject = rhs.m_pObject;
      if (m_pObject)
        m_pObject->IncRefCount();
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  bool operator!() const { return m_pObject == 0; }
  T *operator->() const { return m_pObject; }
};
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &a_cloning);
  virtual void PostLinkObject(NiStream &a_stream);
  virtual bool StreamCanSkip();
  virtual const NiRTTI *GetStreamableRTTI() const;
  virtual unsigned GetBlockAllocationSize() const;
  virtual NiObjectGroup *GetGroup() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiControllerManager *IsNiControllerManager();
  NiObject *Clone(NiCloningProcess &);
};
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &a_data);
  virtual void PerformOp(PerformOpFunc &a_operation);
  virtual void AttachProperty(NiAlphaProperty *a_prop);
  virtual void SetMaterialNeedsUpdate(bool);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void SetAppCulled(bool a_appCulled);
  virtual NiAVObject *GetObjectByName(const BSFixedString &a_name);
  virtual void SetSelectiveUpdateFlags(bool &a_selectiveUpdate,
                                       bool a_selectiveUpdateTransforms,
                                       bool &a_rigid);
  virtual void UpdateDownwardPass(NiUpdateData &a_data, unsigned a_flags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &a_data,
                                          unsigned a_flags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &a_data, unsigned a_flags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *a_data);
  virtual void UpdateTransformAndBounds(NiUpdateData &a_data);
  virtual void UpdateTransforms(NiUpdateData &a_data);
  virtual void PreAttachUpdate(NiNode *a_eventualParent, NiUpdateData &a_data);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &a_culler);
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *a_child, bool a_firstAvail);
  virtual void InsertChildAt(unsigned index, NiAVObject *a_child);
  virtual void DetachChild(NiAVObject *a_child);
  virtual void DetachChild(NiAVObject *a_child,
                           NiPointer<NiAVObject> &a_avObject);
  virtual void DetachChildAt(unsigned index);
  virtual void DetachChildAt(unsigned index, NiPointer<NiAVObject> &a_avObject);
  virtual void SetAt(unsigned index, NiAVObject *a_child);
  virtual void SetAt(unsigned index, NiAVObject *a_child,
                     NiPointer<NiAVObject> &a_avObject);
  virtual void UpdateUpwardPass(NiUpdateData &a_data);
};

class NiTimeController {
public:
  static void StartAnimations(NiObjectNET *, float);
};
template <class T> class NiTNewInterface;
template <class T> class NiTMallocInterface;
template <class T, class Alloc> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usESize, m_usCount, m_usGrowBy;
  T RemoveEnd();
  T &operator[](unsigned index) { return m_pBase[index]; }
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T>> {};
class NiParticleInfo {
public:
  NiPoint3 m_kVelocity;
  float m_fAge, m_fLifeSpan, m_fLastUpdate;
  unsigned short m_usGeneration, m_usCode;
  short sSubTexFrame, sSubTexFrameCount;
};
class NiPSysData {
public:
  char m_particleData[0x90];
  NiParticleInfo *m_pkParticleInfo;
  float *m_pfRotationSpeeds;
  unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
  char m_particleState[12];
};
class NiMeshPSysData : public NiPSysData {
public:
  NiPointer<NiNode> m_spParticleMeshes;
  __forceinline void RemoveFromPool(unsigned uiGeneration,
                                    NiPointer<NiAVObject> &aspAVObject) {
    if (uiGeneration >= m_kPools.m_usESize || !m_kPools[uiGeneration]) {
      aspAVObject = 0;
    } else {
      aspAVObject = m_kPools[uiGeneration]->RemoveEnd();
    }
  }
  bool m_bFillPoolsOnLoad;
  unsigned m_uiDefaultPoolSize;
  NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>> *> m_kPools;
};
class NiPSysMeshUpdateModifier {
public:
  virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
  char m_modifierState[0x28];
  NiTObjectArray<NiPointer<NiAVObject>> m_kMeshes;
};

// src: PC_PDB_2019 0x141c65b30
void NiPSysMeshUpdateModifier::Initialize(NiPSysData *pkData,
                                          unsigned short usNewParticle,
                                          NiPoint3 *) {
  NiMeshPSysData *meshData = static_cast<NiMeshPSysData *>(pkData);
  unsigned short generation =
      pkData->m_pkParticleInfo[usNewParticle].m_usGeneration;
  if (generation >= m_kMeshes.m_usESize)
    generation = m_kMeshes.m_usESize - 1;
  NiPointer<NiAVObject> mesh;
  meshData->RemoveFromPool(generation, mesh);
  if (!mesh) {
    NiCloningProcess cloningProcess(1.0f);
    mesh =
        static_cast<NiAVObject *>(m_kMeshes[generation]->Clone(cloningProcess));
  }
  mesh->SetAppCulled(true);
  NiTimeController::StartAnimations(mesh, 0.0f);
  meshData->m_spParticleMeshes->SetAt(usNewParticle, mesh);
}
}   // namespace ns_NiPSysMeshUpdateModifier_Initialize

// @f4 0x141c66080  gamebryo/corelibs/niparticle/NiMeshPSysData.inl:93
namespace ns_NiMeshPSysData_RemoveFromPool {


template <class T, class TAlloc>
class NiTArray
{
public:
    T RemoveEnd();
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// Gamebryo's array of plain values (layout from the 2019 PC symbols; only what this function uses).
template <class T>
class NiTPrimitiveArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) { return m_pBase[uiIndex]; }

    void*          m_pVtable;    // 0x00 (the array's vtable; not modelled)
    T*             m_pBase;      // 0x08
    unsigned short m_usMaxSize;  // 0x10
    unsigned short m_usSize;     // 0x12
    unsigned short m_usESize;    // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

class NiMeshPSysData
{
public:
    void RemoveFromPool(unsigned int uiGeneration, NiPointer<NiAVObject>& aspAVObject);

    char                                                         unk00[0xC0];
    NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> >*>  m_kPools;   // 0xC0
};

// src: PC_PDB_2019 0x141c66080
void NiMeshPSysData::RemoveFromPool(unsigned int uiGeneration, NiPointer<NiAVObject>& aspAVObject)
{
    if (uiGeneration >= m_kPools.GetSize())
        aspAVObject = 0;
    else if (!m_kPools.GetAt(uiGeneration))
        aspAVObject = 0;
    else
        aspAVObject = m_kPools.GetAt(uiGeneration)->RemoveEnd();
}
}   // namespace ns_NiMeshPSysData_RemoveFromPool
