// Functions of shared/havok/HavokStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "Setting.h"
#include "types/BGSMaterialType.h"

// @f4 0x140633270  shared/havok/HavokStream.cpp:516
namespace ns_HavokSystem_Init {
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  uint32_t saved;
};

class HavokError : public hkReferencedObject {
public:
  HavokError();
  char fields[0x20];
};

class HavokStreambufFactory : public hkReferencedObject {
public:
  __forceinline HavokStreambufFactory() {}
  virtual ~HavokStreambufFactory();
};

class RagdollFurnitureModifier {
public:
  virtual ~RagdollFurnitureModifier();
  void *operator new(size_t, void *p) { return p; }
};


class bhkWorld {
public:
  static void GarbageCollectHavokMemory();
};

namespace bhkUtilFunctions {
void SetCallbackIsStairs(bool (*apfFunction)(unsigned int));
}

void InitializeHavokSystem();

extern hkReferencedObject *hkSingleton_hkError_s_instance;
extern hkReferencedObject *hkSingleton_hkFileSystem_s_instance;
extern RagdollFurnitureModifier BSTSingletonSDMOpStaticBuffer_RagdollFurnitureModifier_QBuffer_cBuffer;
extern RagdollFurnitureModifier *BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier;

namespace HavokSystem {
void Init();
}

// src: PC_PDB_2019 0x140633270
void HavokSystem::Init() {
  ScopedMemoryContext context(0x32);
  InitializeHavokSystem();
  HavokError *error = new HavokError;
  if (hkSingleton_hkError_s_instance)
    hkSingleton_hkError_s_instance->removeReference();
  hkSingleton_hkError_s_instance = error;
  HavokStreambufFactory *factory = new HavokStreambufFactory;
  if (hkSingleton_hkFileSystem_s_instance)
    hkSingleton_hkFileSystem_s_instance->removeReference();
  hkSingleton_hkFileSystem_s_instance = factory;
  bhkUtilFunctions::SetCallbackIsStairs(BGSMaterialType::GetIsStairs);
  if (!BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier) {
    new (&BSTSingletonSDMOpStaticBuffer_RagdollFurnitureModifier_QBuffer_cBuffer) RagdollFurnitureModifier;
    BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier = &BSTSingletonSDMOpStaticBuffer_RagdollFurnitureModifier_QBuffer_cBuffer;
  }
  bhkWorld::GarbageCollectHavokMemory();
}
}   // namespace ns_HavokSystem_Init

// @f4 0x140633bd0  shared/havok/HavokStream.cpp:109
namespace ns_HavokError_ctor {
class ErrorReference {
public:
    virtual ~ErrorReference();
    uint32_t sizeAndRefCount;
    ErrorReference() : sizeAndRefCount(0xffff0001u) {}
};

struct SourceLocation;
struct IgnoredLocationList {
    SourceLocation* entries;
    int32_t size;
    uint32_t capacityAndFlags;
    IgnoredLocationList() : entries(0), size(0), capacityAndFlags(0x80000000u) {}
};

struct DiagnosticMap {
    void* entries;
    uint32_t count;
    int32_t hashMask;
    DiagnosticMap() : entries(0), count(0), hashMask(-1) {}
};

struct MapAllocator;
extern MapAllocator hkContainerHeapAllocator_s_alloc;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
void hkMapBase_insert_uint64(DiagnosticMap*, MapAllocator*, intptr_t id, uintptr_t disabled);
class HavokError;
void HavokError_disableReport(HavokError*, const char* filename, int line);

class HavokError : public ErrorReference {
public:
    virtual ~HavokError();
    HavokError();

private:
    IgnoredLocationList ignoredLocations;
    DiagnosticMap disabledIds;
    void Disable(int32_t id)
    {
        hkMapBase_insert_uint64(&disabledIds, &hkContainerHeapAllocator_s_alloc, id, 1);
    }
};

// src: HavokError RTTI, diagnostic IDs and source locations registered by the game.
HavokError::HavokError()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton) {
        Disable(0xa781b89f);
        Disable(0x490ad614);
    }
    Disable(0xad906071);
    Disable(0x2ff8c16f);
    Disable(0x71c72fe7);
    Disable(0x34bd3b6e);
    Disable(0xd891b23b);
    Disable(0x6173b782);
    Disable(0x7c81b452);
    Disable(0x3aa3eb74);
    Disable(0xf0dccfce);
    Disable(0xa83f81d5);
    Disable(0x5f87c60d);
    Disable(0x5f87c60e);
    Disable(0x5f87c60f);
    Disable(0x78d05102);

    HavokError_disableReport(this, "hkVisualDebugger.cpp", 38);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 86);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 93);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 106);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 110);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 115);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 126);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 133);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 191);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 246);
    HavokError_disableReport(this, "hkVisualDebugger.cpp", 277);
    HavokError_disableReport(this, "hkaSkeletonMapperUtils.cpp", 561);
}
}   // namespace ns_HavokError_ctor

// @f4 0x140634720  shared/havok/HavokError.h:289
namespace ns_HavokError_dtor {

struct Allocator
{
    struct VTable
    {
        void* slots[4];
        void (*bufFree)(Allocator* self, void* p, int numBytes); // +0x20
    };
    VTable* vtbl;
};
extern Allocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

template <class T, class Alloc>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    void clearAndDeallocate(Allocator& alloc) { clearAndDeallocate((hkMemoryAllocator&)alloc); }
};



class hkError : public hkReferencedObject
{
public:
    virtual ~hkError() {}
};

class HavokError : public hkError
{
public:
    struct hkFileLine { const char* file; int line; };
    virtual ~HavokError();
protected:
    void KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& a);
public:
    hkArray<hkFileLine, hkContainerHeapAllocator> m_array;
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;
};

HavokError::~HavokError()
{
    KillArray(m_array);
    m_map.clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_HavokError_dtor

// @f4 0x1429d94e0  shared/havok/HavokStream.cpp:83
namespace ns_init_bDisableHavokAsserts {
// src: PC_PDB_2019 0x1429d94e0: bDisableHavokAsserts. One definition, two functions: its dynamic initializer 0x1429d94e0 and its atexit
// destructor 0x142b70310.
SettingT<INISettingCollection> bDisableHavokAsserts("bDisableHavokAsserts:HAVOK", false);
}   // namespace ns_init_bDisableHavokAsserts

// @f4 0x142b70310
// src: PC_PDB_2019 0x1429d94e0: bDisableHavokAsserts. One definition, two functions: its dynamic initializer 0x1429d94e0 and its atexit
// destructor 0x142b70310.
SettingT<INISettingCollection> bDisableHavokAsserts("bDisableHavokAsserts:HAVOK", false);
