// Functions of gamebryo/corelibs/niparticle/NiMeshPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stddef.h>
#include "NiObject.h"
#include <new>
#include "shared/NiTNewInterface.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/NiTObjectArray.h"
#include "shared/NiTMallocInterface.h"
#include "shared/NiTPrimitiveArray.h"
#include "types/NiNode.h"
#include "shared/NiColorA.h"
#include "types/NiParticleInfo.h"

// @f4 0x141c66800  gamebryo/corelibs/niparticle/NiMeshPSysData.cpp:26
namespace ns_NiMeshPSysData_ctor_ushort {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned int, bool);

inline MemoryManager *getMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  return &MemoryManager_Instance_cbuffer;
}
class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(getMemoryManager(), size, 0, false);
  }
  static void *operator new[](size_t size) throw() {
    return MemoryManager_Allocate(getMemoryManager(), size, 0, false);
  }
};
class NiPoint3 : public NiMemObject {
public:
  float x, y, z;
};
class NiNode : public NiRefObject {
public:
  NiNode(unsigned int uiNumChildren);
  char pad[0x140 - 16];
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(getMemoryManager(), size, 16, true);
  }
};
template <class T> class NiTMallocInterface {
public:
  static T *Allocate(unsigned int);
};
template <class T> class NiTNewInterface {
public:
  static T *Allocate(unsigned int);
};
template <class T, class Alloc> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usESize, m_usCount, m_usGrowBy;
  NiTArray(unsigned int usMaxSize, unsigned int usGrowBy)
      {
    m_usMaxSize = usMaxSize;
    m_usGrowBy = usGrowBy;
    m_usESize = 0;
    m_usCount = 0;
    m_pBase = usMaxSize ? Alloc::Allocate(usMaxSize) : 0;
  }
  void SetSize(unsigned int uiMaxSize);
  void SetAt(unsigned int uiIndex, T element) {
    if (uiIndex >= m_usESize) {
      m_usESize = uiIndex + 1;
      if (element != 0)
        m_usCount++;
    } else if (element != 0) {
      if (m_pBase[uiIndex] == 0)
        m_usCount++;
    } else if (m_pBase[uiIndex] != 0) {
      m_usCount--;
    }
    m_pBase[uiIndex] = element;
  }
};
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {
public:
  NiTObjectArray(unsigned int usMaxSize = 0, unsigned int usGrowBy = 1)
      : NiTArray<T, NiTNewInterface<T>>(usMaxSize, usGrowBy) {}
  virtual ~NiTObjectArray();
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(getMemoryManager(), size, 0, false);
  }
};
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T>> {
public:
  NiTPrimitiveArray(unsigned int usMaxSize = 0, unsigned int usGrowBy = 1)
      : NiTArray<T, NiTMallocInterface<T>>(usMaxSize, usGrowBy) {}
  virtual ~NiTPrimitiveArray();
};
class NiPSysData : public NiRefObject {
public:
  NiPSysData(unsigned short usMaxNumParticles, bool bHasColors,
             bool bHasRotations);
  char pad[0x60 - 16];
  NiPoint3 *m_pkRotationAxes;
  char pad2[0xb0 - 0x68];
};
class NiMeshPSysData : public NiPSysData {
public:
  NiMeshPSysData(unsigned short usMaxNumParticles, bool bHasColors,
                 bool bHasRotations, unsigned int uiPoolSize,
                 unsigned int uiNumGenerations, bool bFillPoolsOnLoad);
  NiPointer<NiNode> m_spParticleMeshes;
  bool m_bFillPoolsOnLoad;
  unsigned int m_uiDefaultPoolSize;
  NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> > *> m_kPools;
};

// src: PC_PDB_2019 0x141c66800
NiMeshPSysData::NiMeshPSysData(unsigned short usMaxNumParticles,
                               bool bHasColors, bool bHasRotations,
                               unsigned int uiPoolSize,
                               unsigned int uiNumGenerations,
                               bool bFillPoolsOnLoad)
    : NiPSysData(usMaxNumParticles, bHasColors, bHasRotations) {
  if (bHasRotations)
    m_pkRotationAxes = new NiPoint3[usMaxNumParticles];
  m_spParticleMeshes = new NiNode(usMaxNumParticles);
  m_bFillPoolsOnLoad = bFillPoolsOnLoad;
  m_uiDefaultPoolSize = uiPoolSize;
  if (m_uiDefaultPoolSize == 0xFFFFFFFF)
    m_uiDefaultPoolSize = usMaxNumParticles;
  m_kPools.SetSize(uiNumGenerations);
  for (unsigned int i = 0; i < uiNumGenerations; i++) {
    NiTObjectArray<NiPointer<NiAVObject> > *pool =
        new NiTObjectArray<NiPointer<NiAVObject> >;
    pool->SetSize(m_uiDefaultPoolSize);
    m_kPools.SetAt(i, pool);
  }
}
}   // namespace ns_NiMeshPSysData_ctor_ushort

// @f4 0x141c66a60  gamebryo/corelibs/niparticle/NiMeshPSysData.cpp:69
namespace ns_NiMeshPSysData_dtor {
void NiFree(void*);
template<class T,class Alloc> class NiTArray {
public:
 virtual ~NiTArray(){NiFree(m_pBase);}
 T* m_pBase;unsigned short m_usMaxSize,m_usSize,m_usESize,m_usGrowBy;
 unsigned short GetSize()const{return m_usSize;}
 T RemoveEnd(){if(m_usSize){T value=m_pBase[--m_usSize];m_pBase[m_usSize]=T();if(value)--m_usESize;return value;}return T();}
};
template<class T> class NiTPrimitiveArray:public NiTArray<T,NiTMallocInterface<T>> {};
class NiPSysData {unsigned char storage[168];public:virtual ~NiPSysData();};
class NiMeshPSysData:public NiPSysData {
 NiPointer<NiNode> m_spParticleMeshes;
 bool m_bFillPoolsOnLoad;unsigned int m_uiDefaultPoolSize;
 NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*> m_kPools;
public:virtual ~NiMeshPSysData();
};
// src: PC_PDB_2019 0x141c66a60
NiMeshPSysData::~NiMeshPSysData(){while(m_kPools.GetSize()>0)delete m_kPools.RemoveEnd();}
}   // namespace ns_NiMeshPSysData_dtor

// @f4 0x141c66b30  gamebryo/corelibs/niparticle/NiMeshPSysData.cpp:78
namespace ns_NiMeshPSysData_RemoveParticle {
// src: PC_PDB_2019 0x141c66b30

template<class T> class NiPointer
{
public:
    NiPointer(T* pObject = (T*)0)
    {
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    NiPointer(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    template<class U> NiPointer(const NiPointer<U>& ptr)
    {
        T* pObject = ptr.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(const NiPointer& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (ptr.m_pObject)
                ptr.m_pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = ptr.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class NiNode : public NiAVObject
{
public:
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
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
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void Slot60();
    virtual void Slot61();
    virtual void DetachChildAt(unsigned int uiIndex, NiPointer<NiAVObject>& spChild);   // slot 62 (+0x1f0)
    virtual void Slot63();
    virtual void Slot64();
    virtual void SetAt(unsigned int uiIndex, NiAVObject* pChild);   // slot 65 (+0x208)
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& spObject);
};


template<class T, class A> class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiNewSize);
    void SetAt(unsigned int uiIndex, const T& element);
    unsigned int Add(const T& element);
    T* m_pBase;                    // 0x8
    unsigned short m_usMaxSize;    // 0x10
    unsigned short m_usSize;       // 0x12
    unsigned short m_usFilledSize; // 0x14
    unsigned short m_usGrowBy;     // 0x16
};

template<class T, class A>
void NiTArray<T, A>::SetAt(unsigned int uiIndex, const T& element)
{
    static const T empty = T(0);
    if (uiIndex >= m_usSize)
    {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element.m_pObject != empty.m_pObject)
            m_usFilledSize++;
    }
    else
    {
        if (element.m_pObject != empty.m_pObject)
        {
            if (m_pBase[uiIndex].m_pObject == empty.m_pObject)
                m_usFilledSize++;
        }
        else
        {
            if (m_pBase[uiIndex].m_pObject != empty.m_pObject)
                m_usFilledSize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template<class T, class A>
unsigned int NiTArray<T, A>::Add(const T& element)
{
    unsigned int uiIndex = m_usSize;
    if (uiIndex >= m_usMaxSize)
        SetSize(uiIndex + m_usGrowBy);
    SetAt(uiIndex, element);
    return uiIndex;
}



class NiQuaternion;
class NiPoint3;
class NiPSysData
{
public:
    virtual void RemoveParticle(unsigned short usParticle);
    unsigned int m_uiRefCount;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned short m_usActiveVertices; // 0x14
    unsigned short unk16;
    void* unk18;
    void* unk20;
    void* unk28;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    void* m_pfRadii;
    void* m_pfSizes;
    void* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    void* m_pucTextureIndices;
    void* unk78;
    void* unk80;
    void* unk88;
    NiParticleInfo* m_pkParticleInfo; // 0x90
    void* m_pfRotationSpeeds;
    void* unka0;
    void* unka8;
};

class NiMeshPSysData : public NiPSysData
{
public:
    virtual void RemoveParticle(unsigned short usParticle);
    inline void AddToPool(unsigned int uiIndex, NiPointer<NiAVObject> spMesh)
    {
        if (uiIndex >= m_kPools.m_usSize)
            return;
        NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >* pkPool = m_kPools.m_pBase[uiIndex];
        if (!pkPool)
            return;
        if (pkPool->m_usSize < pkPool->m_usMaxSize)
            pkPool->Add(spMesh);
    }
    NiPointer<NiNode> m_spParticleMeshes;   // 0xb0
    bool m_bFillPoolsOnLoad;                // 0xb8
    unsigned int m_uiDefaultPoolSize;       // 0xbc
    NiTPrimitiveArray<NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >*> m_kPools; // 0xc0
};

// src: PC_PDB_2019 0x141c66b30
void NiMeshPSysData::RemoveParticle(unsigned short usParticle)
{
    unsigned short usLast = m_usActiveVertices - 1;
    unsigned short usGen = m_pkParticleInfo[usParticle].m_usGeneration;
    NiPSysData::RemoveParticle(usParticle);

    NiPointer<NiAVObject> spRemovedParticle;
    if (usParticle == usLast)
    {
        m_spParticleMeshes->DetachChildAt(usLast, spRemovedParticle);
    }
    else
    {
        NiPointer<NiAVObject> spLastMesh;
        m_spParticleMeshes->DetachChildAt(usLast, spLastMesh);
        m_spParticleMeshes->DetachChildAt(usParticle, spRemovedParticle);
        m_spParticleMeshes->SetAt(usParticle, spLastMesh);
        spLastMesh = 0;
    }

    NiObjectGarbage::Add(spRemovedParticle);
    AddToPool(usGen, spRemovedParticle);
}
}   // namespace ns_NiMeshPSysData_RemoveParticle

// @f4 0x141c66d80  gamebryo/corelibs/niparticle/NiMeshPSysData.cpp:124
namespace ns_NiMeshPSysData_SetActiveVertexCount {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(T* pObject) throw() : m_pObject(pObject)
    {
        if (m_pObject) _InterlockedIncrement((long*)&m_pObject->m_uiRefCount);
    }
    template <class U>
    NiPointer(const NiPointer<U>& spOther) throw() : m_pObject(spOther.m_pObject)
    {
        if (m_pObject) _InterlockedIncrement((long*)&m_pObject->m_uiRefCount);
    }
    ~NiPointer() throw()
    {
        T* pObject = m_pObject;
        if (pObject && AtomicDecrement(&pObject->m_uiRefCount) == 0) pObject->DeleteThis();
    }
    T* m_pObject;
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& spObject);
};

class NiNode : public NiAVObject
{
public:
    virtual void GetRTTI(); virtual void Dummy04(); virtual void Dummy05(); virtual void IsSwitchNode(); virtual void IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone();
    virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp();
    virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound();
    virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate();
    virtual void OnVisible(); virtual void AttachChild(); virtual void InsertChildAt(); virtual void Dummy61(); virtual void Dummy62();
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject>& spChild);   // slot 63
};

class NiPSysData
{
public:
    virtual ~NiPSysData();
    virtual void D1(); virtual void D2(); virtual void D3(); virtual void D4(); virtual void D5();
    virtual void D6(); virtual void D7(); virtual void D8(); virtual void D9(); virtual void D10();
    virtual void D11(); virtual void D12(); virtual void D13(); virtual void D14(); virtual void D15();
    virtual void D16(); virtual void D17(); virtual void D18(); virtual void D19(); virtual void D20();
    virtual void D21(); virtual void D22(); virtual void D23(); virtual void D24(); virtual void D25();
    virtual void D26(); virtual void D27(); virtual void D28(); virtual void D29(); virtual void D30();
    virtual void D31(); virtual void D32(); virtual void D33(); virtual void D34(); virtual void D35();
    virtual void D36(); virtual void D37(); virtual void D38(); virtual void D39();
    char pad08[0x0a];
    unsigned short m_usVertices;        // 12
    unsigned short m_usActiveVertices;  // 14 (named by use)
    char pad16[0xb0 - 0x16];
};

// src: PC_PDB_2019 0x141c66d80
class NiMeshPSysData : public NiPSysData
{
public:
    virtual void SetActiveVertexCount(unsigned short usActive);   // slot 40
    NiPointer<NiNode> m_spParticleMeshes;   // 0xb0
};

void NiMeshPSysData::SetActiveVertexCount(unsigned short usActive)
{
    NiPointer<NiAVObject> spremoved;
    for (unsigned short i = usActive; i < m_usActiveVertices; i++)
    {
        m_spParticleMeshes.m_pObject->DetachChildAt(i, spremoved);
        NiObjectGarbage::Add(spremoved);
    }
    m_usActiveVertices = usActive <= m_usVertices ? usActive : m_usVertices;
}
}   // namespace ns_NiMeshPSysData_SetActiveVertexCount

// @f4 0x141c672f0  gamebryo/corelibs/niparticle/NiMeshPSysData.inl:113
namespace ns_NiMeshPSysData_AddToPool {



template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    unsigned int Add(const T& element) throw();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiAVObjectArray : public NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >
{
};


class NiMeshPSysData
{
public:
    void AddToPool(unsigned int uiGeneration, NiPointer<NiAVObject> spObject);

    virtual void vf000();
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    NiTPrimitiveArray<NiAVObjectArray*> m_kPools;
};

// src: PC_PDB_2019 0x141c672f0
void NiMeshPSysData::AddToPool(unsigned int uiGeneration, NiPointer<NiAVObject> spObject)
{
    NiTPrimitiveArray<NiAVObjectArray*>& pools = m_kPools;
    if (uiGeneration >= pools.m_usSize)
        return;
    NiAVObjectArray* pool = pools.m_pBase[uiGeneration];
    if (pool && pool->m_usSize < pool->m_usMaxSize)
        pool->Add(spObject);
}
}   // namespace ns_NiMeshPSysData_AddToPool
