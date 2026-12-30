// Functions of shared/distantterrain/BGSDistantTreeBlock in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <string.h>
#include <math.h>
#include "shared/BSTScatterTableHeapAllocator.h"
#include "NiExtraData.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/NiBinaryStream.h"
#include "types/BGSTerrainNode.h"
#include "types/BSMultiStreamInstanceTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiCloningProcess.h"
#include "types/NiCullingProcess.h"
#include "types/NiCollisionObject.h"
#include "types/BGSDistantObjectBlock.h"
#include "types/BGSTerrainChunk.h"
#include "types/BGSTerrainManager.h"
#include "types/ScrapHeap.h"
#include "types/BGSDistantTreeBlock.h"
#include "types/NiTimeController.h"
#include "types/NiStream.h"
#include "types/NiRTTI.h"

// @f4 0x1407af600  shared/distantterrain/BGSDistantTreeBlock.cpp:701
namespace ns_BGSBttDB_DBTraits_Create {
extern __declspec(thread) uint32_t etMemContextS;

struct ArgsType {
    void* p;
    uint32_t v;
};

void BSResourceNiBinaryStream_ctor_BSTSmartPointer(void* stream, void* a, bool b, bool c);
void BSResourceNiBinaryStream_dtor(void* stream);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool aligned);
void MemoryManager_UpdateInitState(void* heap, void* state);
void* BGSDistantTreeBlock_ctor(void* block, void* a, uint32_t b);
void BGSDistantTreeBlock_Read(void* block, void* stream);
void BGSDistantTreeBlock_OnLoadFinished(void* block);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextGuard {
    uint32_t saved;
    ContextGuard(uint32_t value) throw() : saved(etMemContextS) { etMemContextS = value; }
    ~ContextGuard() throw() { etMemContextS = saved; }
};

void BGSBttDB_DBTraits_Create(void* arspStream, void* b, ArgsType* arArgs, void** arpChunk)
{
    char nibinaryStream[48];
    ContextGuard guard(0x53);
    BSResourceNiBinaryStream_ctor_BSTSmartPointer(nibinaryStream, arspStream, (0x9c0) != 0, 0);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, 0, false);
    if (block)
        block = BGSDistantTreeBlock_ctor(block, arArgs->p, arArgs->v);
    *arpChunk = block;
    BGSDistantTreeBlock_Read(block, nibinaryStream);
    BGSDistantTreeBlock_OnLoadFinished(*arpChunk);
    BSResourceNiBinaryStream_dtor(nibinaryStream);
}
}   // namespace ns_BGSBttDB_DBTraits_Create

// @f4 0x1407afb00  shared/distantterrain/BGSDistantTreeBlock.cpp:226
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSDistantTreeBlock_AddTree {
#define BSTARRAY_SPECIAL_MEMBERS

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// The distant tree type table (meaning reasoned from the bounds test: an entry count and a data pointer).
extern unsigned int BGSDistantTreeBlock_TreeTypes_iSize;
extern void* BGSDistantTreeBlock_spAtlasTexture;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    T& operator[](unsigned int uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }

    unsigned int Add(const T& aItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != -1)
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        return uiIndex;
    }

    void SetAllocSize(unsigned int auiCount)
    {
        BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
    }
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey) const
    {
        entry_type* pFound = 0;
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
               const typename Traits::value_type& aValue, PreviousValueFunctor& arPreviousValueHandler);
    entry_type* GetFreeEntry(entry_type* apTable);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
template <class PreviousValueFunctor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
                                          const typename Traits::value_type& aValue, PreviousValueFunctor&)
{
    if (!apTable)
        return false;
    entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
    if (!pEntry->pNext) {
        pEntry->key = aKey;
        pEntry->pNext = pTerminator;
        pEntry->value = aValue;
        --uiFree;
        return true;
    }
    entry_type* pSearch = pEntry;
    do {
        if (pSearch->key == aKey) {
            pSearch->value = aValue;
            return true;
        }
        pSearch = pSearch->pNext;
    } while (pSearch != pTerminator);
    entry_type* pFree = GetFreeEntry(apTable);
    if (!pFree)
        return false;
    entry_type* pHome = &apTable[(*this)(pEntry->key) & (uiSize - 1)];
    if (pEntry == pHome) {
        pFree->key = aKey;
        pFree->pNext = pEntry->pNext;
        pFree->value = aValue;
        pEntry->pNext = pFree;
    } else {
        entry_type* pPrevious = pHome;
        while (pPrevious->pNext != pEntry)
            pPrevious = pPrevious->pNext;
        *pFree = *pEntry;
        pPrevious->pNext = pFree;
        pEntry->key = aKey;
        pEntry->pNext = pTerminator;
        pEntry->value = aValue;
    }
    return true;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        const unsigned int uiHash = (*this)(aKey);
        typename Traits::entry_type* pEntry = this->GetAt(pTable, uiHash, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    __forceinline bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table<Key, Value> >, public Table<Key, Value>
{
public:
    bool GetAt(const Key& aKey, Value& arValue) const { return this->GetAtImpl(aKey, arValue); }
    __forceinline bool SetAt(const Key& aKey, const Value& aValue) { return this->SetAtImpl(aKey, aValue); }
};



// src: PC_PDB_2019 (class BGSDistantTreeBlock, 136 bytes)
class BGSDistantTreeBlock
{
public:
    struct InstanceData
    {
        unsigned int id;
        unsigned short x;
        unsigned short y;
        unsigned short z;
        unsigned short fRotZ;
        unsigned short fScale;
        bool bHidden;
    };

    // 40 bytes; its constructor is compiler-generated src: PC_PDB_2019
    struct TreeGroup
    {
        TreeGroup() {}

        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

        NiPointer<BSMultiStreamInstanceTriShape> spGeometry;
        BSTArray<InstanceData, BSTArrayHeapAllocator> Instances;
        unsigned int uiNum;
        bool bShaderPropertyUpToDate;
        unsigned char ucTreeType;
    };

    void AddTree(unsigned int uiType, InstanceData const& apInstanceData);

    BSTArray<TreeGroup*, BSTArrayHeapAllocator> TreeGroups;
    BSTHashMap<unsigned int, InstanceData*, BSTDefaultScatterTable> InstanceMap;
    BSTHashMap<unsigned int, TreeGroup*, BSTDefaultScatterTable> NextGroup;
    BGSTerrainNode* pNode;
    bool bDoneLoading;
    bool bAttached;
    bool bAllVisible;
};

template <>
unsigned int BSTArray<BGSDistantTreeBlock::InstanceData, BSTArrayHeapAllocator>::Add(
    const BGSDistantTreeBlock::InstanceData& aItem);

// src: PC_PDB_2019 0x1407afb00
void BGSDistantTreeBlock::AddTree(unsigned int uiType, InstanceData const& apInstanceData)
{
    if (uiType < BGSDistantTreeBlock_TreeTypes_iSize && BGSDistantTreeBlock_spAtlasTexture)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(83), false, 0, 0);
        TreeGroup* pgroup;
        if (!NextGroup.GetAt(uiType, pgroup) || !pgroup || pgroup->Instances.size == 75)
        {
            pgroup = new TreeGroup;
            pgroup->ucTreeType = static_cast<unsigned char>(uiType);
            TreeGroups.Add(pgroup);
            NextGroup.SetAt(uiType, pgroup);
            pgroup->uiNum = TreeGroups.size - 1;
            pgroup->Instances.SetAllocSize(75);
            pgroup->bShaderPropertyUpToDate = false;
        }
        pgroup->Instances.Add(apInstanceData);
        InstanceData* pinst = &pgroup->Instances[pgroup->Instances.size - 1];
        pinst->bHidden = false;
        InstanceMap.SetAt(pinst->id, pinst);
    }
}
}   // namespace ns_BGSDistantTreeBlock_AddTree
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407b00b0  shared/distantterrain/BGSDistantTreeBlock.cpp:421
namespace ns_BGSDistantTreeBlock_Attach {
class NiAVObject;
class NiNode;
class BSGeometry;
class NiShadeProperty;

// src: modding community, intrusive ownership of scene graph objects
template <class T>
class NiPointer
{
public:
    T* get() const { return object; }
    T* operator->() const { return object; }

    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement)
        {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* object;
};

// src: modding community, scene object and streaming interface
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual NiObject* AsSwitchNode();
    virtual NiObject* AsFadeNode();
    virtual NiObject* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual NiObject* AsTriBasedGeom();
    virtual NiObject* AsTriStrips();
    virtual BSTriShape* AsTriShape();
    virtual NiObject* AsSegmentedTriShape();
    virtual NiObject* AsSubIndexTriShape();
    virtual NiObject* AsDynamicTriShape();
    virtual NiObject* AsParticles();
    virtual NiObject* AsParticleSystem();
    virtual NiObject* AsLight();
    virtual NiObject* AsBhkNiCollisionObject();
    virtual NiObject* AsBhkBlendCollisionObject();
    virtual NiObject* AsBhkAttachmentCollisionObject();
    virtual NiObject* AsBhkRigidBody();
    virtual NiObject* AsBhkLimitedHingeConstraint();
    virtual NiObject* AsBhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObject* GetGroup() const;
    virtual void SetGroup(NiObject*);
    virtual bool IsControllerManager() const;
};

class NiObjectNET : public NiObject
{
protected:
    const char* name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

struct NiMatrix3
{
    NiPoint3 row0;
    NiPoint3 row1;
    NiPoint3 row2;
};

struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};


// src: reasoned from the scene update calls and their initialization
class NiUpdateData
{
public:
    void Reset()
    {
        time = 0.0f;
        firstObject = 0;
        lastObject = 0;
        flags = 0;
    }

    float time;
    NiAVObject* firstObject;
    NiAVObject* lastObject;
    unsigned int flags;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(void*);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetTreeRenderProperty(NiShadeProperty*);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateWorldBound();
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void DetachParent();
    virtual void UpdateUpwardPass();
    virtual void OnVisible(NiCullingProcess&);
    virtual void PurgeRendererData();
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);

    void Update(NiUpdateData&);

protected:
    NiNode* parent;
    unsigned int parentIndex;

public:
    NiTransform local;

protected:
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    void* userData;
    NiCollisionObject* renderData;
    void* visibilityData;
    void* worldBoundData;
};

class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject*, bool);
};

class NiShadeProperty;

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    void* skinInstance;
    NiPointer<NiShadeProperty> alphaProperty;
    NiPointer<NiShadeProperty> shaderProperty;
};

class BSMultiStreamInstanceTriShape : public BSGeometry
{
public:
    BSMultiStreamInstanceTriShape(BSTriShape* prototype, unsigned int vertexFlags) throw(); // Q14: construction has no cleanup frame

    static void* operator new(size_t, unsigned int alignment) throw()
    {
        return MemoryManager::Instance().Allocate(0x1b0, alignment, true);
    }
};

class NiShadeProperty : public NiObjectNET
{
public:
    virtual unsigned int GetPropertyType() const;
    virtual void UpdateProperty(NiUpdateData&);
    virtual bool IsShaderProperty() const;
    virtual void* GetRenderPasses(BSGeometry*);
    virtual void* GetMaterial() const;
    virtual void SetupGeometry(BSGeometry*);
};

class BSShaderProperty : public NiShadeProperty
{
public:
    void SetFlag(unsigned int flag, bool enabled);
};

class BSDistantTreeShaderProperty : public BSShaderProperty
{
public:
    BSDistantTreeShaderProperty() throw(); // Q14: construction has no cleanup frame

    static void* operator new(size_t) throw()
    {
        return MemoryManager::Instance().Allocate(0x88, 0, false);
    }
};

class BGSDistantTreeBlock;

// src: reasoned from terrain nodes' child links and tile coordinates
class BGSTerrainNode
{
    BGSTerrainNode* parent;
    BGSTerrainNode* southwest;
    BGSTerrainNode* southeast;
    BGSTerrainNode* northwest;
    BGSTerrainNode* northeast;
    BGSTerrainManager* manager;
    BGSTerrainChunk* terrainChunk;
    BGSDistantObjectBlock* objectBlock;
    BGSDistantTreeBlock* treeBlock;

public:
    int16_t cellX;
    int16_t cellY;
};

// src: PC_PDB_2019 BSTArray allocator and count layout
template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 map fields of the distant tree block
template <class Key, class Value>
struct DistantTreeMap
{
    struct Entry;
    Entry* entries;
    Entry* sentinel;
    Entry* freeEntry;
    uint64_t capacity;
    uint64_t freeCount;
    uint64_t nextFreeIndex;
};

// src: PC_PDB_2019 0x1407b00b0
class BGSDistantTreeBlock
{
public:
    void Attach();

private:
    struct InstanceData;
    struct TreeGroup
    {
        NiPointer<BSMultiStreamInstanceTriShape> shape;
        BSTArray<InstanceData> instances;
        unsigned int visibleCount;
        bool visible;
        uint8_t typeIndex;
    };

    struct TreeType
    {
        const char* modelPath;
        const char* texturePath;
        NiBound modelBound;
        BSTriShape* shape;
    };

    static TreeType* GetTreeType(unsigned int index);

    void SetupInstanceVB(TreeGroup& group);

    BSTArray<TreeGroup*> TreeGroups;
    DistantTreeMap<unsigned int, InstanceData*> InstanceMap;
    DistantTreeMap<unsigned int, TreeGroup*> NextGroup;
    BGSTerrainNode* pNode;
    bool bDoneLoading;
    bool bAttached;
    bool bAllVisible;

    static TreeType* BGSDistantTreeBlock_TreeTypes;
};

extern unsigned int BGSDistantTreeBlock_TreeTypes_iSize;
extern const float CELL_WIDTH_FLOAT;
extern NiShadeProperty* BGSDistantTreeBlock_spSharedAlpha;
extern NiNode* BGSTerrainManager_spTreeNode;
extern NiAVObject* BGSTerrainManager_spLODRoot;

inline BGSDistantTreeBlock::TreeType* BGSDistantTreeBlock::GetTreeType(unsigned int index)
{
    if (index >= BGSDistantTreeBlock_TreeTypes_iSize)
        return BGSDistantTreeBlock_TreeTypes;
    return &BGSDistantTreeBlock_TreeTypes[index];
}

// src: reasoned from the thread-local allocation context
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = previous;
    }

private:
    unsigned int previous;
};

// src: PC_PDB_2019 0x1407b00b0
void BGSDistantTreeBlock::Attach()
{
    NiUpdateData foobar, bar, foo;
    ScopedMemoryContext context(0x53);
    if (bDoneLoading && !bAttached)
    {
        for (unsigned int index = 0; index < TreeGroups.GetSize(); ++index)
        {
            TreeGroup& group = *TreeGroups[index];
            const TreeType* type = GetTreeType(group.typeIndex);
            BSMultiStreamInstanceTriShape* shape = new (16u) BSMultiStreamInstanceTriShape(type->shape, 0xe1);
            group.shape = shape;

            BGSTerrainNode* terrain = pNode;
            NiPoint3 translation;
            translation.x = static_cast<float>(terrain->cellX) * CELL_WIDTH_FLOAT;
            translation.y = static_cast<float>(terrain->cellY) * CELL_WIDTH_FLOAT;
            translation.z = 0.0f;
            shape = group.shape.get();
            shape->local.translate.x = translation.x;
            shape->local.translate.z = translation.z;
            shape->local.translate.y = translation.y;

            BSShaderProperty* shader = new BSDistantTreeShaderProperty;
            shader->SetFlag(0x24, true);
            SetupInstanceVB(group);

            shape = group.shape.get();
            if (shader)
                shader->SetupGeometry(shape);
            shape->shaderProperty = shader;
            group.shape->SetTreeRenderProperty(BGSDistantTreeBlock_spSharedAlpha);
            BGSTerrainManager_spTreeNode->AttachChild(group.shape.get(), true);

            foobar.Reset();
            group.shape->Update(foobar);
            bar.Reset();
            BGSTerrainManager_spLODRoot->Update(bar);
            foo.Reset();
            group.shape->Update(foo);
        }
        bAttached = true;
    }
}
}   // namespace ns_BGSDistantTreeBlock_Attach

// @f4 0x1407b04b0  shared/distantterrain/BGSDistantTreeBlock.cpp:359
namespace ns_BGSDistantTreeBlock_Read {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryScope {
  unsigned saved;
  MemoryScope() : saved(etMemContextS) { etMemContextS = 83; }
  ~MemoryScope() { etMemContextS = saved; }
};
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual operator bool() const;
  virtual void Seek(ptrdiff_t);
  virtual size_t GetPosition() const;
  struct BufferInfo;
  virtual void GetBufferInfo(BufferInfo &);
  virtual size_t DoRead(void *, size_t);
  size_t m_uiAbsoluteCurrentPos;
  template <class T> void read(T &value) {
    m_uiAbsoluteCurrentPos += DoRead(&value, sizeof(value));
  }
};
struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float fX, float fY) : x(fX), y(fY) {}
  NiPoint2 &operator-=(const NiPoint2 &r) { x -= r.x; y -= r.y; return *this; }
};
class BGSTerrainNode {
public:
  char pad00[0x48];
  short sCellX;
  short sCellY;
};
extern unsigned short BSUtilities_ConvertFloatToHalf(float afValue);
class BGSDistantTreeBlock {
public:
  struct InstanceData {
    unsigned uiFormID;
    unsigned short usX, usY, usZ;
    unsigned short usRotZ;
    unsigned short usScale;
    unsigned char ucFlags;
  };
  struct StoredInstanceData {
    NiPoint2 kPos;
    float fZ;
    float fRotZ;
    float fScale;
    unsigned uiFormID;
    unsigned uiPad;
    unsigned char ucFlags;
  };
  char pad00[0x78];
  BGSTerrainNode *pNode;
  void ClearTrees();
  void AddTree(unsigned uiType, const InstanceData &arInstance);
  void Read(NiBinaryStream &arInputFile);
};

static const float fCELL_SIZE = 4096.0f;
// src: PC_PDB_2019 0x1407b04b0
void BGSDistantTreeBlock::Read(NiBinaryStream &arInputFile) {
  MemoryScope scope;
  ClearTrees();
  unsigned uinumGroups = 0;
  arInputFile.read(uinumGroups);
  for (unsigned i = 0; i < uinumGroups; ++i) {
    unsigned uitype;
    arInputFile.read(uitype);
    unsigned uisize;
    arInputFile.read(uisize);
    for (unsigned j = 0; j < uisize; ++j) {
      StoredInstanceData stored_instance;
      arInputFile.read(stored_instance);
      stored_instance.kPos -= NiPoint2(pNode->sCellX * fCELL_SIZE, pNode->sCellY * fCELL_SIZE);
      InstanceData instance;
      instance.usX = BSUtilities_ConvertFloatToHalf(stored_instance.kPos.x);
      instance.usY = BSUtilities_ConvertFloatToHalf(stored_instance.kPos.y);
      instance.usZ = BSUtilities_ConvertFloatToHalf(stored_instance.fZ);
      instance.usScale = BSUtilities_ConvertFloatToHalf(stored_instance.fScale);
      instance.usRotZ = BSUtilities_ConvertFloatToHalf(stored_instance.fRotZ);
      instance.uiFormID = stored_instance.uiFormID;
      instance.ucFlags = stored_instance.ucFlags;
      AddTree(uitype, instance);
    }
  }
}
}   // namespace ns_BGSDistantTreeBlock_Read

// @f4 0x1407b0670  shared/distantterrain/BGSDistantTreeBlock.cpp:469
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSDistantTreeBlock_ReadTypes {
// src: PC_PDB_2019 0x1407b0670
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    unsigned int previous;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& back() { return static_cast<T*>(this->data)[size - 1]; }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff) {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            new (pItem) T(arItem);
        }
        return uiIndex;
    }

    void clear()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems) {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};


class BGSDistantTreeBlock {
public:
    struct TreeType {
        unsigned int unk00;
        float unk04;
        float unk08;
        float unk0C;
        float unk10;
        float unk14;
        float unk18;
        NiPointer<NiRefObject> spUnk20;
    };

    static void ReadTypes(NiBinaryStream& arInputFile);
    static void AddType(const TreeType& arType);

private:
    static void AllocateStaticDataForTreeType(TreeType& arType);
};

extern BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> BGSDistantTreeBlock_TreeTypes;

inline void BGSDistantTreeBlock::AddType(const TreeType& arType)
{
    AutoMemContext kContext(0x53);
    BGSDistantTreeBlock_TreeTypes.Add(arType);
    AllocateStaticDataForTreeType(BGSDistantTreeBlock_TreeTypes.back());
}

void BGSDistantTreeBlock::ReadTypes(NiBinaryStream& arInputFile)
{
    AutoMemContext kContext(0x53);
    BGSDistantTreeBlock_TreeTypes.clear();

    unsigned int uinumTypes = 0;
    arInputFile.Read(&uinumTypes, sizeof(uinumTypes));
    for (unsigned int i = 0; i < uinumTypes; ++i) {
        TreeType newType;
        arInputFile.Read(&newType.unk00, sizeof(newType.unk00));
        arInputFile.Read(&newType.unk04, sizeof(float));
        arInputFile.Read(&newType.unk08, sizeof(float));
        arInputFile.Read(&newType.unk0C, sizeof(float));
        arInputFile.Read(&newType.unk10, sizeof(float));
        arInputFile.Read(&newType.unk14, sizeof(float));
        arInputFile.Read(&newType.unk18, sizeof(float));
        arInputFile.Read(&newType.spUnk20, sizeof(newType.spUnk20));
        // Q14: the pointer value stored in the file is meaningless; the bytes are zeroed, then the pointer reset
        memset(&newType.spUnk20, 0, sizeof(newType.spUnk20));
        newType.spUnk20 = 0;
        AddType(newType);
    }
}
}   // namespace ns_BGSDistantTreeBlock_ReadTypes
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407b0bb0  shared/distantterrain/BGSDistantTreeBlock.cpp:205
namespace ns_BGSDistantTreeBlock_DeallocateStaticData {

// src: modding community, the engine's resizable array.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t GetSize() const { return this->size; }

    void Clear()
    {
        T* items = static_cast<T*>(this->data);
        if (items)
        {
            if (this->size)
                DestructItems(items, this->size);

            this->Deallocate();
            this->size = 0;
        }
    }

private:
    static void DestructItems(T* items, uint32_t count)
    {
        size_t remaining = count;
        do
        {
            items->~T();
            ++items;
        } while (--remaining);
    }
};

// src: PC_PDB_2019 0x1407b0bb0
class BGSDistantTreeBlock
{
public:
    struct TreeType;
    static void DeallocateStaticData();
};

// src: PC_PDB_2019, the element type used by AddType.
struct BGSDistantTreeBlock::TreeType
{
    const char* modelPath;
    float width;
    float height;
    float centerX;
    float centerY;
    float textureWidth;
    float textureHeight;
    NiPointer<NiRefObject> renderResource;
};

class TESWorldSpace;

extern BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> BGSDistantTreeBlock_TreeTypes;
extern NiPointer<NiRefObject> BGSDistantTreeBlock_spSharedAlpha;
extern NiPointer<NiRefObject> BGSDistantTreeBlock_spAtlasTexture;
extern TESWorldSpace* BSDistantTreeShader_spTextureAtlas;
extern bool BGSDistantTreeBlock_bStaticDataLoaded;

// src: reasoned name, restores the thread's allocation context on scope exit.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = previousContext;
    }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x1407b0bb0
void BGSDistantTreeBlock::DeallocateStaticData()
{
    {
        const uint32_t distantTreeContext = 0x53;
        ScopedMemoryContext context(distantTreeContext);

        for (uint32_t index = 0; index < BGSDistantTreeBlock_TreeTypes.GetSize(); ++index)
            BGSDistantTreeBlock_TreeTypes[index].renderResource = nullptr;

        BGSDistantTreeBlock_TreeTypes.Clear();
        BGSDistantTreeBlock_spSharedAlpha = nullptr;
        BGSDistantTreeBlock_spAtlasTexture = nullptr;
    }

    BSDistantTreeShader_spTextureAtlas = nullptr;
    BGSDistantTreeBlock_bStaticDataLoaded = false;
}
}   // namespace ns_BGSDistantTreeBlock_DeallocateStaticData

// @f4 0x1407b0cf0  shared/distantterrain/BGSDistantTreeBlock.cpp:59
namespace ns_BGSDistantTreeBlock_AllocateStaticData {
extern __declspec(thread) int etMemContextS;        // thread-local load marker

extern "C" unsigned char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern "C" unsigned MemoryManager_Instance_uiinitFence;                 // MemoryManager uiinitFence
extern "C" unsigned char BGSDistantTreeBlock_bStaticDataLoaded;            // BGSDistantTreeBlock::bStaticDataLoaded

// NiTFlags<unsigned short>  // src: PDB 1.10.155
struct NiTFlagsU16
{
    NiTFlagsU16() {}
    NiTFlagsU16(unsigned short a) : Flags(a) {}
    unsigned short Flags;
};

class NiTexture : public NiRefObject
{
};

extern "C" NiTexture* BSDistantTreeShader_spTextureAtlas;               // BSDistantTreeShader::spTextureAtlas

// NiObjectNET  // src: PDB 1.10.155
class NiObjectNET : public NiRefObject
{
protected:
    NiObjectNET();
    char pad10[0x18];
};

class NiProperty : public NiObjectNET
{
};

// NiAlphaProperty  // src: PDB 1.10.155
class NiAlphaProperty : public NiProperty
{
public:
    __forceinline NiAlphaProperty() : m_uFlags(0xec), m_ucAlphaTestRef(0) {}

    NiTFlagsU16 m_uFlags;               // +0x28
     unsigned char  m_ucAlphaTestRef;     // +0x2a
};

// NiPointer<T>  // src: PDB 1.10.155
template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pNew = rhs.m_pObject;
        if (m_pObject != pNew)
        {
            T* pOld = m_pObject;
            if (pNew != nullptr)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld != nullptr)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject != nullptr)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld != nullptr)
                pOld->DecRefCount();
        }
        return *this;
    }
};

extern "C" NiPointer<NiTexture> BGSDistantTreeBlock_spAtlasTexture;        // BGSDistantTreeBlock::spAtlasTexture
extern "C" NiPointer<NiAlphaProperty> BGSDistantTreeBlock_spSharedAlpha;   // BGSDistantTreeBlock::spSharedAlpha

// BSResource::Stream  // src: PDB 1.10.155
namespace BSResource
{
struct Stream;

// Slot 0 of the stream's vtable is its ref-count release.
struct StreamVTable
{
    void (__fastcall *release)(Stream* self, __int64 flags);
};

struct Stream
{
    StreamVTable* vtable;   // 0x00
    char pad0008[4];        // 0x08
    unsigned int uiFlags;   // 0x0C
};
}

// BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointerStream
{
    BSResource::Stream* pPtr;

    BSTSmartPointerStream() : pPtr(nullptr) {}
};

struct BSResourceNiBinaryStream
{
    char data[0x30];
};

// TESWorldSpace vtable order through slot 58  // src: PDB 1.10.155
class TESWorldSpace
{
public:
    virtual void v00() = 0; // +0x000
    virtual void GetFormComponentType() = 0; // +0x008
    virtual void InitializeDataComponent() = 0; // +0x010
    virtual void ClearDataComponent() = 0; // +0x018
    virtual void InitComponent() = 0; // +0x020
    virtual void v05() = 0; // +0x028
    virtual void v06() = 0; // +0x030
    virtual void InitializeData() = 0; // +0x038
    virtual void ClearData() = 0; // +0x040
    virtual void Load() = 0; // +0x048
    virtual void LoadPartial() = 0; // +0x050
    virtual void LoadEdit() = 0; // +0x058
    virtual void CreateDuplicateForm() = 0; // +0x060
    virtual void AddChange() = 0; // +0x068
    virtual void RemoveChange() = 0; // +0x070
    virtual void FindInFileFast() = 0; // +0x078
    virtual void CheckSaveGame() = 0; // +0x080
    virtual void SaveGame() = 0; // +0x088
    virtual void LoadGame() = 0; // +0x090
    virtual void InitLoadGame() = 0; // +0x098
    virtual void FinishLoadGame() = 0; // +0x0a0
    virtual void Revert() = 0; // +0x0a8
    virtual void InitItemImpl() = 0; // +0x0b0
    virtual void GetRevertFile() = 0; // +0x0b8
    virtual void GetDescriptionOwnerFile() = 0; // +0x0c0
    virtual void GetSavedFormType() = 0; // +0x0c8
    virtual void GetFormDetailedString() = 0; // +0x0d0
    virtual void GetKnown() = 0; // +0x0d8
    virtual void GetRandomAnim() = 0; // +0x0e0
    virtual void GetPlayable() = 0; // +0x0e8
    virtual void IsHeadingMarker() = 0; // +0x0f0
    virtual void IsHeadtrackMarker() = 0; // +0x0f8
    virtual void GetDangerous() = 0; // +0x100
    virtual void QHasCurrents() = 0; // +0x108
    virtual void GetObstacle() = 0; // +0x110
    virtual void QIsLODLandObject() = 0; // +0x118
    virtual void GetOnLocalMap() = 0; // +0x120
    virtual void GetMustUpdate() = 0; // +0x128
    virtual void SetOnLocalMap() = 0; // +0x130
    virtual void GetIgnoredBySandbox() = 0; // +0x138
    virtual void SetDelete() = 0; // +0x140
    virtual void SetAltered() = 0; // +0x148
    virtual void SaveObjectBound() = 0; // +0x150
    virtual void LoadObjectBound() = 0; // +0x158
    virtual void SavePreviewTransform() = 0; // +0x160
    virtual void LoadPreviewTransform() = 0; // +0x168
    virtual void IsBoundObject() = 0; // +0x170
    virtual void IsObject() = 0; // +0x178
    virtual void IsMagicItem() = 0; // +0x180
    virtual void IsWater() = 0; // +0x188
    virtual void v50() = 0; // +0x190
    virtual void v51() = 0; // +0x198
    virtual void GetRefCount() = 0; // +0x1a0
    virtual void GetTextForParsedSubTag() = 0; // +0x1a8
    virtual void Copy() = 0; // +0x1b0
    virtual void BelongsInGroup() = 0; // +0x1b8
    virtual void CreateGroupData() = 0; // +0x1c0
    virtual unsigned int GetFormEditorIDLength() = 0; // +0x1d0 - 8 = slot 57
    virtual const char* GetFormEditorID() = 0;         // +0x1d0 slot 58
};

// BGSDistantTreeBlock  // src: PDB 1.10.155
class BGSDistantTreeBlock
{
public:
    static void AllocateStaticData(TESWorldSpace* apWorld);  // src: PC_PDB_2019 0x1407b0cf0
};

void BGSTerrainUtils_BuildTreeTypeListFileName(char* apFileName, unsigned aSize, const char* apEditorID);  // BGSTerrainUtils::BuildTreeTypeListFileName
void BGSTerrainUtils_BuildTreeTextureFileName(char* apFileName, unsigned aSize, const char* apEditorID);  // BGSTerrainUtils::BuildTreeTextureFileName
int BSResource_GetOrCreateStream(const char* apName, BSTSmartPointerStream* arStream, bool abFlag, void* apExtra);  // BSResource::GetOrCreateStream
void BSTextureDB_Demand(const char* apName, NiPointer<NiTexture>* arTexture, bool abA, bool abB, int aiReadLevel, bool abC, bool abD, bool abE);  // BSTextureDB::Demand
void BSResourceNiBinaryStream_ctor_BSTSmartPointer(BSResourceNiBinaryStream* self, BSTSmartPointerStream* stream, bool abA, bool abB);  // BSResourceNiBinaryStream::BSResourceNiBinaryStream
void BGSDistantTreeBlock_ReadTypes(BSResourceNiBinaryStream* stream);  // BGSDistantTreeBlock::ReadTypes
void MemoryManager_UpdateInitState(void* buffer, void* fence);  // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* pool, unsigned size, int align, bool clear);  // MemoryManager::Allocate
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream* stream);  // BSResourceNiBinaryStream::~BSResourceNiBinaryStream

// Saves the thread-local allocation tag on construction.
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
};

void BGSDistantTreeBlock::AllocateStaticData(TESWorldSpace* apWorld)  // src: PC_PDB_2019 0x1407b0cf0
{
    AllocationTagScope scope(0x53);

    char ptypesFile[272];
    BGSTerrainUtils_BuildTreeTypeListFileName(ptypesFile, 0x104, apWorld->GetFormEditorID());

    BSTSmartPointerStream spstream;
    if (BSResource_GetOrCreateStream(ptypesFile + 5, &spstream, false, nullptr) == 0)
    {
        char ptextureAtlas[272];
        BGSTerrainUtils_BuildTreeTextureFileName(ptextureAtlas, 0x104, apWorld->GetFormEditorID());

        NiPointer<NiTexture> sptex;
        BSTextureDB_Demand(ptextureAtlas, &sptex, true, false, 3, false, true, true);

        BGSDistantTreeBlock_spAtlasTexture = sptex;
        BSDistantTreeShader_spTextureAtlas = BGSDistantTreeBlock_spAtlasTexture.m_pObject;
        if (BGSDistantTreeBlock_spAtlasTexture.m_pObject != nullptr)
        {
            BSResourceNiBinaryStream nibinaryStream;
            BSResourceNiBinaryStream_ctor_BSTSmartPointer(&nibinaryStream, &spstream, true, false);
            BGSDistantTreeBlock_ReadTypes(&nibinaryStream);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            void* pMem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
            NiAlphaProperty* pAlpha;
            if (pMem != nullptr)
                pAlpha = new (pMem) NiAlphaProperty;
            else
                pAlpha = nullptr;

            BGSDistantTreeBlock_spSharedAlpha = pAlpha;
            BGSDistantTreeBlock_spSharedAlpha.m_pObject->m_uFlags.Flags |= 0x200;
            BGSDistantTreeBlock_spSharedAlpha.m_pObject->m_uFlags.Flags &= ~1u;
            BGSDistantTreeBlock_spSharedAlpha.m_pObject->m_ucAlphaTestRef = 0x80;
            NiAlphaProperty* pSharedAlpha = BGSDistantTreeBlock_spSharedAlpha.m_pObject;
            pSharedAlpha->m_uFlags.Flags &= 0xf3ff;
            pSharedAlpha->m_uFlags.Flags |= 0x1000;

            BSResourceNiBinaryStream_dtor(&nibinaryStream);
        }

        NiTexture* pRelease = sptex.m_pObject;
        if (pRelease != nullptr)
            pRelease->DecRefCount();
    }

    BSResource::Stream* pStream = spstream.pPtr;
    BGSDistantTreeBlock_bStaticDataLoaded = 1;
    if (pStream != nullptr)
    {
        unsigned int flags = pStream->uiFlags;
        unsigned int expected;
        unsigned int desired;
        do
        {
            expected = flags;
            desired = flags - 0x1000u;
            flags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pStream->uiFlags, (long)desired, (long)expected);
        } while (flags != expected);

        if ((desired & 0xFFFFF000u) == 0)
            pStream->vtable->release(pStream, 1);
    }

    etMemContextS = scope.saved;
}
}   // namespace ns_BGSDistantTreeBlock_AllocateStaticData

// @f4 0x1407b1290  shared/distantterrain/BGSDistantTreeBlock.cpp:526
namespace ns_BGSDistantTreeBlock_SetupInstanceVB {
// src: PC_PDB_2019 0x1407b1290


extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(thread) unsigned int etMemContextS;
class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int next) : previous(etMemContextS) { etMemContextS = next; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

namespace BSUtilities
{
    float BSUtilities_ConvertHalfToFloat(unsigned short);
    unsigned short BSUtilities_ConvertFloatToHalf(float);
    inline float ConvertHalfToFloat(unsigned short value) { return BSUtilities_ConvertHalfToFloat(value); }
    inline unsigned short ConvertFloatToHalf(float value) { return BSUtilities_ConvertFloatToHalf(value); }
}

class BSMultiStreamInstanceTriShape
{
    struct VirtualTable
    {
        void* inherited[70];
        unsigned int (*addGroup)(BSMultiStreamInstanceTriShape*, unsigned int, unsigned short*, unsigned int, float);
    };
    const VirtualTable* table;

public:
    unsigned int AddGroup(unsigned int count, unsigned short* data, unsigned int stride, float bound)
    {
        return table->addGroup(this, count, data, stride, bound);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};


struct TreeTypeData
{
    unsigned int id;
    float width, height;
    unsigned char other[28];
};
extern "C" TreeTypeData* BGSDistantTreeBlock_TreeTypes;
extern "C" unsigned int BGSDistantTreeBlock_TreeTypes_iSize;

class BGSDistantTreeBlock
{
public:
    struct InstanceData
    {
        unsigned int id;
        unsigned short x, y, z, rotation, scale;
        bool hidden;
        unsigned char padding;
    };
    struct TreeGroup
    {
        NiPointer<BSMultiStreamInstanceTriShape> spGeometry;
        BSTArray<InstanceData, BSTArrayHeapAllocator> Instances;
        unsigned int uiNum;
        bool bShaderPropertyUpToDate;
        unsigned char ucTreeType;
    };
private:
    void SetupInstanceVB(TreeGroup& aGroup);
    unsigned char blockData[0x82];
    bool bAllVisible;
    unsigned char tail[5];
};

static_assert(sizeof(BGSDistantTreeBlock::InstanceData) == 16, "packed instance");
static_assert(sizeof(BGSDistantTreeBlock::TreeGroup) == 40, "group layout");
static_assert(sizeof(BGSDistantTreeBlock) == 136, "block layout");

void BGSDistantTreeBlock::SetupInstanceVB(TreeGroup& aGroup)
{
    ScopedMemoryContext context(83);
    const unsigned int count = aGroup.Instances.size < 75 ? aGroup.Instances.size : 75;
    ScrapHeap* heap = MemoryManager::GetSingleton()->GetThreadScrapHeap();
    unsigned short* data = static_cast<unsigned short*>(heap->Allocate(size_t(count) * 32, 8));
    float largestScale = 0.1f;
    for (unsigned int i = 0; i < count; ++i)
    {
        const InstanceData& instance = aGroup.Instances[i];
        unsigned short* target = data + i * 16;
        bool hidden = bAllVisible ? false : instance.hidden;
        target[0] = instance.x;
        target[1] = instance.y;
        target[2] = instance.z;
        target[3] = static_cast<unsigned short>(hidden ? 0u : instance.scale);
        target[4] = BSUtilities::ConvertFloatToHalf(cosf(BSUtilities::ConvertHalfToFloat(instance.rotation)));
        target[5] = BSUtilities::ConvertFloatToHalf(sinf(BSUtilities::ConvertHalfToFloat(instance.rotation)));
        target[6] = target[7] = 0;
        memset(target + 7, 0, 8 * sizeof(unsigned short));
        const float scale = BSUtilities::ConvertHalfToFloat(instance.scale);
        largestScale = largestScale > scale ? largestScale : scale;
    }
    const TreeTypeData& tree = aGroup.ucTreeType >= BGSDistantTreeBlock_TreeTypes_iSize ? BGSDistantTreeBlock_TreeTypes[0] : BGSDistantTreeBlock_TreeTypes[aGroup.ucTreeType];
    float width = tree.width;
    float height = tree.height;
    float extent = height > width ? height : width;
    aGroup.spGeometry->AddGroup(count, data, 16, extent * largestScale);
    heap->Deallocate(data);
    aGroup.bShaderPropertyUpToDate = true;
}
}   // namespace ns_BGSDistantTreeBlock_SetupInstanceVB

// @f4 0x1407b5210  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock(void* queue);
extern void BSResource_Streamer_ScheduleRequest_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x800];
    uint8_t padTable[0x10000];
    uint8_t kQueue[0xe400];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1407b5210
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantTreeBlock(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_BGSDistantTreeBlock(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x7ff);
                uint32_t slot = 0x800;
                uint32_t probes = 0x800;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7ff;
                    --probes;
                } while (slot == 0x800);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock

// @f4 0x1407b5560  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSBttDB {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

namespace BGSBttDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t a;
        uint32_t b;
        uint32_t pad0c;
        BSFixedString name;
        __forceinline CArgs() : a(0), b(0) {}
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BGSDistantTreeBlock*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BGSBttDB::DBTraits>>, 1024> streamer;
    uint8_t unk101[140800 - 0x101];
    EntryBucketQueue<EntryT, 128> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits>>::CArgs ArgsT;
    ArgsT cargs;
    while (EntryT* entry = streamer.PopBestRequest(cargs)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSBttDB

// @f4 0x1407b5d90  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSBttDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource


namespace BGSBttDB {
struct DBTraits {
    typedef BGSDistantTreeBlock* DataType;
    class ArgsType {
    public:
        BGSTerrainNode* pNode;
        uint32_t uiLevel;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BGSBttDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[17568];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1407b5d90
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BGSBttDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSBttDB

// @f4 0x1407b60e0  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_BGSDistantTreeBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x4000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs aArgs[1024];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407b60e0
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock(this, &pdead);
            if (pReq) {
                pResult = pReq->pEntry;
                *arArgsResult = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BGSDistantTreeBlock

// @f4 0x1407b6390  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantTreeBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t f0;
    uint32_t f8;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x4000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs aArgs[1024];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407b6390
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSDistantTreeBlock(this, &pdead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= aPriority) {
                pResult = pReq->pEntry;
                *arArgsResult = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSDistantTreeBlock(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSDistantTreeBlock(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantTreeBlock

// @f4 0x1407b6e60  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBttDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSDistantTreeBlock*, EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBttDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBttDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x4200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSBttDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBttDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BGSBttDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs[2];
        BSFixedString NameText;
    };
    uint8_t unk00[0x4000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x4200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1407b6e60
template <>
void BSResource::Streamer<BSResource::TargetHandle, 1024>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 1024>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_BGSDistantTreeBlock

// @f4 0x1407b75f0  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_BGSDistantTreeBlock {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};


namespace BGSBttDB {
    struct DBTraits {
        // Field names are guesses; the layout comes from the copy in the request function.
        struct ArgsType {
            ArgsType(const ArgsType& arOther) : uiUnknown00(arOther.uiUnknown00), uiUnknown08(arOther.uiUnknown08) {}

            unsigned long long uiUnknown00;   // meaning unknown
            unsigned int uiUnknown08;         // meaning unknown
        };
    };
}

class StreamBase {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs() {}
            CArgs(const CArgs& arOther) : Args(arOther.Args), Name(arOther.Name) {}

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BGSBttDB::DBTraits, EntryDB<BGSBttDB::DBTraits> > BttTraits;

    template<class Value>
    class Entry<Value, BttTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        StreamBase* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BGSDistantTreeBlock*, BttTraits::CArgs>, EntryDB<BGSBttDB::DBTraits> > TreeHandle;

    template<>
    class __declspec(align(128)) Streamer<TreeHandle, 1024> {
    public:
        typedef StreamerTraits<TreeHandle, 1024>::StreamRequest StreamRequest;
        typedef BttTraits::CArgs CArgs;

        bool Request(Entry<BGSDistantTreeBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[2048];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
        CArgs CArgsA[1024];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1407b75f0
bool BSResource::Streamer<BSResource::TreeHandle, 1024>::Request(Entry<BGSDistantTreeBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_Streamer_Request_BGSDistantTreeBlock

// @f4 0x142a67220  shared/distantterrain/BGSDistantTreeBlock.cpp:43
namespace ns_init_uDistantTreeBlockCacheSizePerCell {
// src: PC_PDB_2019 0x142a67220: uDistantTreeBlockCacheSizePerCell. One definition, two functions: its dynamic initializer 0x142a67220 and its atexit
// destructor 0x142bbe9c0.
SettingT<INISettingCollection> uDistantTreeBlockCacheSizePerCell("uDistantTreeBlockCacheSizePerCell:TerrainManager", 1u);
}   // namespace ns_init_uDistantTreeBlockCacheSizePerCell

// @f4 0x142bbe9c0
// src: PC_PDB_2019 0x142a67220: uDistantTreeBlockCacheSizePerCell. One definition, two functions: its dynamic initializer 0x142a67220 and its atexit
// destructor 0x142bbe9c0.
SettingT<INISettingCollection> uDistantTreeBlockCacheSizePerCell("uDistantTreeBlockCacheSizePerCell:TerrainManager", 1u);
