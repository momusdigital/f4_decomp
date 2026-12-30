// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x14249c580  bspathfinding/BSPathingSolution.cpp:1225
namespace ns_BSPathingSolution_Read {
// The current allocation context of this thread.
extern __declspec(thread) uint32_t etMemContextS;

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(0), pBuffer(0), uiBufferSize(0) {}
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// The inline-or-heap block of a BSTSmallArray.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiBufferSize;
    uint32_t uiLocal;
    union {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    } Buffer;
};

// BSTArrayBase's constructor and destructor, not declared by the shared header yet.
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (Data()) {
            T* pItems = Data();
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* Data() const { return static_cast<T*>(this->pBuffer); }
    T& operator[](uint32_t auiIndex) { return Data()[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float& arValue);
    virtual void Unk02();
    virtual void Unk03();
    virtual void ReadUInt32(uint32_t& arValue);
    virtual void ReadInt32(int32_t& arValue);
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void ReadBool(bool& arValue);
};

class BSPathingNode {
public:
    ~BSPathingNode();
    void Read(BSPathingStreamRead& arStream);

    uint8_t data[0x48];
};

class BSVirtualPathingNode;

class BSPathingStream {
public:
    template <class T>
    class Trait;
};

template <class T, class Allocator>
class BSPathingStream::Trait<BSTArray<T, Allocator> > {
public:
    static bool Read(BSPathingStreamRead& arStream, BSTArray<T, Allocator>& arArray)
    {
        uint32_t uiCount;
        arStream.ReadUInt32(uiCount);
        arArray.SetSize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            arArray[i].Read(arStream);
        }
        return true;
    }
};

template <>
class BSPathingStream::Trait<BSTArray<BSPathingNode, BSTArrayHeapAllocator> > {
public:
    static bool Read(BSPathingStreamRead& arStream, BSTArray<BSPathingNode, BSTArrayHeapAllocator>& arArray);
};

template <>
class BSPathingStream::Trait<BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > > {
public:
    static bool Read(BSPathingStreamRead& arStream, BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >& arArray);
};


class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    void Read(BSPathingStreamRead& arStream);

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// Sets this thread's allocation context for its lifetime.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiSaved; }

private:
    uint32_t uiSaved;
};

// src: PC_PDB_2019 0x14249c580
void BSPathingSolution::Read(BSPathingStreamRead& arStream)
{
    ScopedMemoryContext context(0x4a);
    BSPathingStream::Trait<BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > >::Read(arStream, VirtualPathingNodes);
    arStream.ReadInt32(iFirstLoadedVirtualNodeIndex);
    arStream.ReadInt32(iLastLoadedVirtualNodeIndex);
    BSPathingStream::Trait<BSTArray<BSPathingNode, BSTArrayHeapAllocator> >::Read(arStream, CurrentPathingNodes);
    arStream.ReadFloat(fGoalRadius);
    arStream.ReadBool(bIncompletePath);
    arStream.ReadBool(bRequestGoalUnused);
    // The stream also carries a node array the solution no longer keeps; read past it.
    BSTArray<BSPathingNode, BSScrapArrayAllocator> temp;
    BSPathingStream::Trait<BSTArray<BSPathingNode, BSScrapArrayAllocator> >::Read(arStream, temp);
}
}   // namespace ns_BSPathingSolution_Read

// @f4 0x14249c8e0  bspathfinding/BSPathingSolution.cpp:85
namespace ns_BSPathingSolution_Clear {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class BSVirtualPathingNode {
public:
    ~BSVirtualPathingNode();
    char cData[0x38];
};

class BSPathingNode {
public:
    ~BSPathingNode();
    char cData[0x48];
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    uint32_t uiCapacity;
};

template <class T>
inline void DestructItems(T* p, uint32_t n)
{
    for (uint32_t i = 0; i < n; ++i)
        p[i].~T();
}

template <uint32_t BYTES>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return (uiCapacity >> 31) ? (void*)cLocal : pHeap; }
    union {
        void* pHeap;
        char cLocal[BYTES];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T* data() { return (T*)this->QBuffer(); }
    __forceinline void clear() {
        if (data()) {
            uint32_t n = size;
            DestructItems(data(), n);
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void clear() {
        if (this->data) {
            DestructItems((T*)this->data, size);
            this->Deallocate();
            size = 0;
        }
    }
};


class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    void Clear();

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 0x14249c8e0
void BSPathingSolution::Clear()
{
    MemoryContextScope kScope(0x4a);
    VirtualPathingNodes.clear();
    CurrentPathingNodes.clear();
    iFirstLoadedVirtualNodeIndex = -1;
    iLastLoadedVirtualNodeIndex = -1;
    fGoalRadius = -1.0f;
    bIncompletePath = false;
    bRequestGoalUnused = false;
}
}   // namespace ns_BSPathingSolution_Clear

// @f4 0x1424a3370  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_Add {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? localData : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<112 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSVirtualPathingNode {
public:
    // src: PC_PDB_2019
    BSVirtualPathingNode(const BSVirtualPathingNode& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t Location_pNavMesh;
    uint64_t Location_pNavMeshes;
    uint64_t Location_spCell_pPtr;
    uint64_t unk28;
    uint64_t spActionAtNode_pPtr;
};

// src: PC_PDB_2019 0x1424a3370
template <>
uint32_t BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112 >>::Add(const BSVirtualPathingNode& aValue)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSVirtualPathingNode));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSVirtualPathingNode*>(GetData()) + index) BSVirtualPathingNode(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_Add

// @f4 0x142b38ce0  bspathfinding/BSPathingSolution.cpp:39
namespace ns_init_iFindMaxSpeedMinIterationCountSC {
// src: PC_PDB_2019 0x142b38ce0: iFindMaxSpeedMinIterationCountSC. One definition, two functions: its dynamic initializer 0x142b38ce0 and its atexit
// destructor 0x142c02060.
SettingT<INISettingCollection> iFindMaxSpeedMinIterationCountSC("iFindMaxSpeedMinIterationCount:Pathfinding", 10);
}   // namespace ns_init_iFindMaxSpeedMinIterationCountSC

// @f4 0x142c02020
// src: PC_PDB_2019 0x142b38c10: fFindMaxSpeedMinParamIncrementPercentSC. One definition, two functions: its dynamic initializer 0x142b38c10 and its atexit
// destructor 0x142c02020.
SettingT<INISettingCollection> fFindMaxSpeedMinParamIncrementPercentSC("fFindMaxSpeedMinParamIncrementPercent:Pathfinding", 0.1f);

// @f4 0x142c02060
namespace ns_atexit_iFindMaxSpeedMinIterationCountSC {
// src: PC_PDB_2019 0x142b38ce0: iFindMaxSpeedMinIterationCountSC. One definition, two functions: its dynamic initializer 0x142b38ce0 and its atexit
// destructor 0x142c02060.
SettingT<INISettingCollection> iFindMaxSpeedMinIterationCountSC("iFindMaxSpeedMinIterationCount:Pathfinding", 10);
}   // namespace ns_atexit_iFindMaxSpeedMinIterationCountSC
