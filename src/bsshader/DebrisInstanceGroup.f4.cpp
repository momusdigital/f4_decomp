// Functions of bsshader/DebrisInstanceGroup in the original source (src: PDB 1.10.155).
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <functional>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiRTTI.h"
#include "types/BSGeometry.h"
#include "types/BSLight.h"

// @f4 0x1428350f0  bsshader/DebrisInstanceGroup.cpp:68
namespace ns_NVFlex_DebrisInstanceGroup_ctor {
class NiCloningProcess;


class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const throw();
  NiObject *Clone(NiCloningProcess &kCloning) throw();
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() throw() : m_pObject(0) {}
  NiPointer &operator=(T *pObject) throw() {
    T *previous = m_pObject;
    if (previous != pObject) {
      if (pObject)
        pObject->IncRefCount();
      m_pObject = pObject;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return m_pObject; }
  T *operator->() const throw() { return m_pObject; }
};

class BSShaderProperty : public NiObject {
public:
  char pad10[0xe2 - 0x10];
  unsigned short usInstanced;
};
extern NiRTTI BSLightingShaderProperty_ms_RTTI;

class BSGeometry : public NiObject {
public:
  char pad10[0x138 - 0x10];
  NiPointer<BSShaderProperty> spShaderProperty;
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &other) throw() {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};

extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *self) throw();
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *self) throw();
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
extern const NiPoint3 NiPoint3_UNIT_ALL;
struct CloneMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  CloneMap() throw() : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), entries(0) {}
  ~CloneMap() throw() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this); }
};
struct ProcessedMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  ProcessedMap() throw()
      : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), entries(0) {}
  ~ProcessedMap() throw() { BSTScatterTableBase_dtor_NiObject_bool_256(this); }
};
class NiCloningProcess {
public:
  void *pad;
  CloneMap cloneMap;
  void *pad2;
  ProcessedMap processMap;
  unsigned copyType;
  unsigned char appendChar;
  NiPoint3 scale;
  NiCloningProcess() throw() : copyType(NiObjectNET_ms_eCopyType), appendChar(NiObjectNET_ms_cAppendCharacter) {
    scale = NiPoint3_UNIT_ALL;
  }
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();

namespace NVFlex {
class DebrisInstanceData;
class DebrisInstanceNode;

class DebrisInstanceDataOwner {
public:
  DebrisInstanceDataOwner() throw();
  virtual ~DebrisInstanceDataOwner() throw();
  char pad8[0x138 - 8];
  NiPointer<BSShaderProperty> spShaderProperty;
  char pad140[0x158 - 0x140];
  unsigned char ucType;
  char pad159[0x180 - 0x159];
};

struct InstanceNodeArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
  InstanceNodeArray() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
  }
};

class DebrisInstanceGroup : public DebrisInstanceDataOwner {
public:
  DebrisInstanceGroup(BSGeometry *geom);
  virtual ~DebrisInstanceGroup() throw();
  NiPointer<DebrisInstanceData> m_visibleInstances;
  NiPointer<BSGeometry> m_geometry;
  InstanceNodeArray m_instanceNodes;
};

// src: PC_PDB_2019 0x1428350f0
DebrisInstanceGroup::DebrisInstanceGroup(BSGeometry *geom) {
  ucType = 14;
  NiCloningProcess cloningProcess;
  m_geometry = static_cast<BSGeometry *>(geom->Clone(cloningProcess));
  BSShaderProperty *property = m_geometry->spShaderProperty;
  spShaderProperty = property;
  if (property && property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
    property->usInstanced = 1;
}
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_ctor

// @f4 0x142835800  bsshader/DebrisInstanceGroup.cpp:197
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_NVFlex_DebrisInstanceGroup_GetRenderPasses_function {
#define NIREFOBJECT_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned saved;
    explicit MemoryContext(unsigned id) : saved(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = saved; }
};


class BSRenderPass;
class BSShaderProperty {
public:
    class RenderPassArray {
    public:
        BSRenderPass* pPassList;
    };
};
class BSShader : public NiRefObject {
public:
    void* reloadShaderInterface;
    int iShaderType;
};
class BSInstanceGroupPass;
namespace BSGraphics {
class Renderer {
public:
    void CleanupCommandBuffer(char* apBuffer);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace NVFlex {
class DebrisInstanceData : public NiRefObject {
public:
    bool QEmpty() const;
};

// The object count rises while the NiRefObject table is active. This base supplies
// the missing constructor work without introducing another virtual table.
class __declspec(novtable) DebrisPassBase : public NiRefObject {
protected:
    DebrisPassBase() {
        m_uiRefCount = 0;
        _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects));
    }
};

class DebrisInstanceGroupPass : public DebrisPassBase {
public:
    BSRenderPass* m_renderPass;
    NiPointer<DebrisInstanceData> m_visibleInstances;
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    explicit DebrisInstanceGroupPass(BSRenderPass* pass) : m_renderPass(pass) {}
    virtual ~DebrisInstanceGroupPass();
};
}

class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    NiPointer<NVFlex::DebrisInstanceGroupPass> pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned uiPassEnum;
    unsigned char eAccumulationHint, ucExtraParam, ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;

    void SetNext(BSRenderPass* apPass);
    ~BSRenderPass();
    static void operator delete(void* apPtr, size_t);
};

namespace NVFlex {
class DebrisInstanceDataOwner {
protected:
    // The geometry base gives the owner its 16-byte alignment and 384-byte size.
    __declspec(align(16)) unsigned char geometry[0x160];
    struct InstanceDataPool : BSTArrayHeapAllocator, BSTArrayBase {} m_instanceDataPool;
};
class DebrisInstanceGroup : public DebrisInstanceDataOwner {
    NiPointer<DebrisInstanceData> m_visibleInstances;
    __forceinline void UpdatePasses(BSShaderProperty::RenderPassArray* passes, const NiPointer<DebrisInstanceData>& visible) {
        for (BSRenderPass* pass = passes->pPassList; pass; pass = pass->pNext) {
            unsigned flags = 0;
            if (pass->pShader) {
                switch (pass->pShader->iShaderType) {
                case 1: flags = 0x800000; break;
                case 4: flags = 0x8000000; break;
                }
            }
            pass->uiPassEnum |= flags;
            if (!pass->pDebrisInstanceGroupPass)
                pass->pDebrisInstanceGroupPass = new DebrisInstanceGroupPass(pass);
            pass->pDebrisInstanceGroupPass->m_visibleInstances = visible;

            if (pass->pCommandBuffer) {
                BSGraphics_gRenderer.CleanupCommandBuffer(pass->pCommandBuffer);
                char* buffer = pass->pCommandBuffer;
                MemoryManager::Instance().Deallocate(buffer, false);
                pass->pCommandBuffer = 0;
            }
            BSRenderPass* next = pass->pNext;
            while (next && next->eAccumulationHint == 25) {
                pass->SetNext(next->pNext);
                delete next;
                next = pass->pNext;
            }
        }
    }
    BSShaderProperty::RenderPassArray* GetRenderPasses(std::function<BSShaderProperty::RenderPassArray*()> getPasses);
};

// src: PC_PDB_2019 0x142835800
BSShaderProperty::RenderPassArray* DebrisInstanceGroup::GetRenderPasses(
    std::function<BSShaderProperty::RenderPassArray*()> getPasses)
{
    MemoryContext context(30);
    NiPointer<DebrisInstanceData> visible;
    visible = m_visibleInstances;
    if (visible && !visible->QEmpty()) {
        BSShaderProperty::RenderPassArray* passes = getPasses();
        if (passes) {
            UpdatePasses(passes, visible);
            return passes;
        }
    }
    return 0;
}
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_GetRenderPasses_function
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x142835e10  bsshader/DebrisInstanceGroup.cpp:178
namespace ns_DebrisInstanceGroup_lambda_2f6d6b02_operator_call {
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];




class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiProperty;


// The children of a node.  src: PC_PDB_2019 (NiTObjectArray layout)
class Unknown_ChildArray {
public:
    virtual ~Unknown_ChildArray();

    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// A piece of debris to draw.  src: PC_PDB_2019 (NVFlex::DebrisData layout)
struct Unknown_Debris {
    NiMatrix3 transform;
    NiMatrix3 previousTransform;
    float uvOffset[2];
    float uvScale[2];
    float specular[4];
    float emissive[4];
};

// A node of one piece of debris.  src: PC_PDB_2019 (NVFlex::DebrisInstanceNode layout)
class Unknown_Node : public NiAVObject {
public:
    Unknown_ChildArray m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
    uint64_t m_key;
    NiAVObject* m_geom;
    Unknown_Debris m_data;
    bool m_initialUpdate;
};

// Holds a reference to a node.
class Unknown_Ptr {
public:
    Unknown_Ptr(Unknown_Node* object) : object(object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~Unknown_Ptr()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    Unknown_Node* object;
};

// A position in a BSTArray of node references, kept in memory.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Node** item) : item(item) {}
    Unknown_Node*& operator*() const { return *item; }
    Unknown_Node**& Get() { return item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Node** item;
};

// A BSTArray of node references on the heap allocator.
class Unknown_NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Node** first = nullptr;
        if (size) {
            first = static_cast<Unknown_Node**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Node** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Node**>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// The heap block of an aligned BSTArray.  src: RTTI (BSTAlignedHeapArrayAllocator<16>::Allocator)
class Unknown_Allocator {
public:
    void* data;
    uint32_t capacity;
};

// A BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

class Unknown_DebrisArray;

// BSTArray<NVFlex::DebrisData, ...>::ConstructItems  src: f4decomp_symbols.json
void BSTArray_ConstructItems_DebrisData(Unknown_DebrisArray* array, uint32_t index, uint32_t count, const Unknown_Debris& item);

// A BSTArray<NVFlex::DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator>.
class Unknown_DebrisArray : public Unknown_Allocator, public BSTArrayBase {
public:
    void Add(const Unknown_Debris& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Debris));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSTArray_ConstructItems_DebrisData(this, index, 1, item);
        }
    }
};

// A geometry that owns a pool of debris instance data.
// src: PC_PDB_2019 (BSGeometry, NVFlex::DebrisInstanceDataOwner layouts: 384 bytes)
class Unknown_DataOwner : public NiAVObject {
public:
    NiBound kModelBound;
    NiProperty* spProperties[2];
    void* spSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    bool Registered;
    Unknown_NodeArray m_instanceDataPool;
};

// A group of debris pieces drawn together.  src: PC_PDB_2019 (NVFlex::DebrisInstanceGroup layout)
class Unknown_Group : public Unknown_DataOwner {
public:
    // The owner part is 16-byte aligned (384 bytes), so this starts at 0x180.
    __declspec(align(16)) NiAVObject* m_visibleInstances;
    NiAVObject* m_geometry;
    Unknown_NodeArray m_instanceNodes;
};

// A lambda of the group: collects the debris data of every node the filter accepts.
struct Unknown_Lambda {
    Unknown_Group* group;
    const std::function<bool(Unknown_Node&)>* filter;

    void DebrisInstanceGroup_lambda_2f6d6b02_operator_call(Unknown_DebrisArray& instances) const;
};

void Unknown_Lambda::DebrisInstanceGroup_lambda_2f6d6b02_operator_call(Unknown_DebrisArray& instances) const
{
    for (auto& node : group->m_instanceNodes) {
        Unknown_Ptr held(node);
        if (held.object) {
            if ((*filter)(*held.object)) {
                instances.Add(held.object->m_data);
            }
        }
    }
}
}   // namespace ns_DebrisInstanceGroup_lambda_2f6d6b02_operator_call
