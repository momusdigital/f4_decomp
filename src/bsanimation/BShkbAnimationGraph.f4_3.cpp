// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "Setting.h"
#include <new>
#include "shared/hkStringMapOperations.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/AnimationSpeedInformation.h"
#include "types/BShkbAnimationGraphSwapData.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x14161ede0  bsanimation/BShkbAnimationGraph.cpp:665
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Private stand-ins until include/ has the types. Layouts and prototypes are
// from the game's symbol and type facts for this function.

class hkbBehaviorGraph;
class BShkbGlobalTransitionData : public hkReferencedObject
{
};
class hkbCharacterSetup;
class hkbCharacterData;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
};
class hkbStateMachine;
class hkbNode;
class hkaMirroredSkeleton;
class hkLocalFrame : public hkReferencedObject
{
};
struct SubgraphIdentifier
{
    unsigned __int64 uiHolderID;
};

namespace BShkbHkxDB
{
    class ProjectDBData;
}

class hkxDBData : public hkReferencedObject
{
};

class BSAnimationDBDataPrimaryBase : public hkReferencedObject
{
public:
    uint64_t unknown010;
    uint64_t unknown018;
};

class BSAnimationDBData : public BSAnimationDBDataPrimaryBase, public hkxDBData
{
public:
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual BShkbHkxDB::ProjectDBData* QProjectData();
};

namespace BSStringPool
{
    struct Entry;
}

// src: PDB 1.10.155 (size 8, member pData and the copy constructor, destructor and QString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& aString);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (the scoped memory-context guard over the thread's
// memory context; the enumerator names are not in the facts available here)
enum MEM_CONTEXT
{
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = static_cast<uint32_t>(memContext);
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    uint32_t iOldMemContext;
};

// src: PDB 1.10.155 (the 260-byte fixed string form used by this function)
template <unsigned int Capacity>
class BSStaticStringT
{
public:
    BSStaticStringT() : pBuffer(0), sLen(0), sMaxLen(0) {}
    ~BSStaticStringT() { pBuffer = 0; }
    const char* QString() const { return pBuffer; }

    char acBuffer[Capacity];
    uint32_t unknown104;
    char* pBuffer;
    unsigned short sLen;
    unsigned short sMaxLen;
    uint32_t unknown114;
    uint64_t unknown118;
};

class FixedStringBuffer260
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
};

int FormatFixedString260(FixedStringBuffer260* apBuffer, const char* apFormat, ...);

namespace BSResource
{
    template <class DBTraits>
    class EntryDB;

    template <class EntryValueType, class EntryArgsType>
    class Entry
    {
    public:
        uint64_t unknown000;
        uint64_t unknown008;
        uint64_t unknown010;
        uint64_t unknown018;
        hkxDBData* value;
    };

    template <class DBTraits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
            char* pFilename;
            BSFixedString typeName;
        };
    };

    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(RHandleType& aOther) // ownership moves; the source is cleared before the store
        {
            EntryType* pOtherEntry = aOther.pEntry;
            aOther.pEntry = 0;
            pEntry = pOtherEntry;
        }
        RHandleType& operator=(RHandleType& aOther) // Q14: ownership moves; the source is cleared before the store
        {
            EntryType* pOtherEntry = aOther.pEntry;
            aOther.pEntry = 0;
            pEntry = pOtherEntry;
            return *this;
        }

        typedef EntryType* EntryPointer;

        EntryType* pEntry;
    };

    enum ErrorCode
    {
        kErrorNone = 0
    };

    struct EntryBase;

    template <class EntryType>
    class EntryQueue
    {
    public:
        void Push(EntryType* apEntry);

        uint64_t unknown000;
        uint64_t unknown008;
        uint64_t unknown010;
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

namespace BShkbHkxDB
{
    struct DBTraits
    {
        class ArgsType
        {
        public:
            ArgsType(bool* apLoadedToken, const BSFixedString& aTypeName) : pLoadedToken(apLoadedToken), typeName(aTypeName)
            {
                if (pLoadedToken)
                    *pLoadedToken = false;
            }

            bool* pLoadedToken;
            BSFixedString typeName;
        };
    };
}

struct BSTDefaultScatterTable
{
};

template <class MapKeyType, class MapValueType, class MapTableType>
class BSTHashMap
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

struct BSTScatterTableDefaultHashPolicy;

template <class SetKeyType, class SetPolicyType>
struct BSTSet
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

template <class PointerTargetType, class PointerTraitsType>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(PointerTargetType* apObject);

    PointerTargetType* pData;
};
struct BSTSmartPointerHavokRefCount
{
};

// The small-array allocator core: the flag word's top bit selects the inline
// buffer, otherwise the buffer is the external heap block.
struct BSTSmallArrayHeapAllocatorCore
{
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    struct
    {
        BSTSmallArrayHeapAllocatorCore Core;
    } ExtendedBuffer;
};

template <class ElementType, class StoragePolicy>
class BSTArray : protected StoragePolicy, public BSTArrayBase
{
public:
    ElementType* QBuffer() { return static_cast<ElementType*>(StoragePolicy::QBuffer()); }
    const ElementType* QBuffer() const { return StoragePolicy::QBuffer(); }
    unsigned int QAllocSize() const { return StoragePolicy::QAllocSize(); }

    void pushBack(ElementType& aValue)
    {
        BSTArrayAllocatorFunctor<StoragePolicy> allocatorFunctor(this);
        const unsigned int uiIndex = AddUninitialized(allocatorFunctor, QAllocSize(), sizeof(ElementType));
        if (uiIndex != 0xFFFFFFFF)
            new (QBuffer() + uiIndex) ElementType(aValue);
    }
};

struct LoadedBehavior
{
    hkbBehaviorGraph* pBehaviorGraph;
};

template <class ElementType, unsigned int InlineCount>
class BSTSmallArray : public BSTArray<ElementType, BSTSmallArrayHeapAllocator<sizeof(ElementType) * InlineCount> >
{
};



template <class ArenaElementType, class ArenaStoragePolicy, unsigned int ArenaCapacity>
class BSTObjectArena : public ArenaStoragePolicy
{
public:
    BSTObjectArena()
    {
        unknown020 = 0;
        unknown028 = 0;
        unknown008 = 0;
        unknown018 = 0;
        unknown030 = 0;
        unknown038 = 0;
        unknown010 = &unknown008;
    }
    ~BSTObjectArena();

    template <class ArrayAllocator>
    bool CopyTo(BSTArray<ArenaElementType, ArrayAllocator>& aArray) const;

    void* unknown008;
    void* unknown010;
    void* unknown018;
    void* unknown020;
    void* unknown028;
    void* unknown030;
    unsigned int unknown038;
    unsigned int unknown03c;
};

template <class OperationsType, class MapStoragePolicy>
class hkCachedHashMap
{
public:
    hkCachedHashMap(OperationsType aOperations);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    OperationsType m_ops;
};

template <class MapValueType, class MapStoragePolicy>
class hkStringMap
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

class hkStringPtr;
class hkbSymbolLinker
{
public:
    hkbSymbolLinker()
        : unknown000(0), unknown008(0), unknown00c(0x80000000), hashMap(hkStringMapOperations())
    {
    }
    ~hkbSymbolLinker();

    hkStringPtr* unknown000;
    unsigned int unknown008;
    unsigned int unknown00c;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> hashMap;
};

class hkbProjectData : public hkReferencedObject
{
};

// src: Havok 2014.1.0 SDK, hkaBone.h (the copy goes through the self-checking assignment)
class hkaBone
{
public:
    // src: Havok 2014.1 hkMemoryRouter.h, HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR
    __forceinline void* __cdecl operator new(hk_size_t)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkaBone));
    }
    __forceinline void __cdecl operator delete(void* p, hk_size_t)
    {
        if (p)
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkaBone));
    }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}
    __forceinline void __cdecl operator delete[](void*, void*) {}

    __forceinline hkaBone() : lockTranslation(false) {}
    __forceinline hkaBone(const hkaBone& aBone)
    {
        *this = aBone;
    }
    __forceinline hkaBone& operator=(const hkaBone& aBone)
    {
        if (this == &aBone)
        {
            return *this;
        }
        name = aBone.name;
        lockTranslation = aBone.lockTranslation;
        return *this;
    }

public:

    hkStringPtr name;
    hkBool lockTranslation;
};

// Q14: Local reconstruction of the two hkArrayBase copy paths in hkArray.inl.
// The storage is inherited unchanged. Keeping the copy logic here changes the
// inlining of the skeleton constructor and the address order in the bone copy.
template <class T>
struct RigArray : hkArray<T, hkContainerHeapAllocator>
{
    __forceinline void copyObjects(const RigArray& source)
    {
        hkMemoryAllocator& alloc = hkContainerHeapAllocator().get(this);
        const int oldSize = m_size;
        const int newSize = source.m_size;
        const int copiedSize = newSize > oldSize ? oldSize : newSize;

        _reserve(alloc, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, hkTrait::TypeIsClass());
        copy(m_data, source.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize,
            source.m_data + copiedSize, hkTrait::TypeIsClass());
        m_size = newSize;
    }

    __forceinline void copyValues(const RigArray& source)
    {
        hkMemoryAllocator& alloc = hkContainerHeapAllocator().get(this);
        if ((m_capacityAndFlags & CAPACITY_MASK) < source.m_size)
        {
            if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
                alloc._bufFree<T>(m_data, m_capacityAndFlags & CAPACITY_MASK);

            int n = source.m_size;
            m_data = alloc._bufAlloc<T>(n);
            m_capacityAndFlags = n;
        }
        m_size = source.m_size;
        copy(m_data, source.m_data, m_size);
    }
};

class hkaSkeleton : public hkReferencedObject
{
public:
    // Q14: forced inline as the library declares this copy constructor (HK_FORCE_INLINE, hkaSkeleton.inl); no kit declaration
    __forceinline hkaSkeleton(const hkaSkeleton& aSource) // src: Havok 2014.1.0 SDK, hkaSkeleton.inl
        : hkReferencedObject(aSource)
    {
        m_name = aSource.m_name;
        m_parentIndices.copyValues(aSource.m_parentIndices);
        m_bones.copyObjects(aSource.m_bones);
        m_referencePose.copyValues(aSource.m_referencePose);
        m_referenceFloats.copyValues(aSource.m_referenceFloats);
        m_floatSlots.copyObjects(aSource.m_floatSlots);
        m_localFrames.copyObjects(aSource.m_localFrames);
        m_partitions.copyObjects(aSource.m_partitions);
    }

    // src: Havok 2014.1.0 SDK, hkaSkeleton.h (implicit copy and destruction through the reference pointer)
    struct LocalFrameOnBone
    {
        // src: Havok 2014.1 hkMemoryRouter.h, HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR
        __forceinline void* __cdecl operator new(hk_size_t)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(LocalFrameOnBone));
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t)
        {
            if (p)
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(LocalFrameOnBone));
        }
        __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
        __forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
        __forceinline void __cdecl operator delete(void*, void*) {}
        __forceinline void __cdecl operator delete[](void*, void*) {}

        LocalFrameOnBone& operator=(const LocalFrameOnBone& aFrame);

        hkRefPtr<hkLocalFrame> localFrame;
        short boneIndex;
    };

    struct Partition
    {
        // src: Havok 2014.1 hkMemoryRouter.h, HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR
        __forceinline void* __cdecl operator new(hk_size_t)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Partition));
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t)
        {
            if (p)
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Partition));
        }
        __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
        __forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
        __forceinline void __cdecl operator delete(void*, void*) {}
        __forceinline void __cdecl operator delete[](void*, void*) {}

        Partition(const Partition& aPartition) : name(aPartition.name), startBoneIndex(aPartition.startBoneIndex), numBones(aPartition.numBones) {}

        hkStringPtr name;
        short startBoneIndex;
        short numBones;
    };

    hkStringPtr m_name;
    RigArray<short> m_parentIndices;
    RigArray<hkaBone> m_bones;
    RigArray<hkQsTransformf> m_referencePose;
    RigArray<float> m_referenceFloats;
    RigArray<hkStringPtr> m_floatSlots;
    RigArray<LocalFrameOnBone> m_localFrames;
    RigArray<Partition> m_partitions;
};

class hkaSkeletonMapperData
{
public:
    struct PartitionMappingRange
    {
        int startMappingIndex;
        int numMappings;
    };

    hkRefPtr<hkaSkeleton const> skeletonA;
    hkRefPtr<hkaSkeleton const> skeletonB;
    hkArray<short, hkContainerHeapAllocator> partitionMap;
    hkArray<PartitionMappingRange, hkContainerHeapAllocator> simpleMappingPartitionRanges;
    hkArray<PartitionMappingRange, hkContainerHeapAllocator> chainMappingPartitionRanges;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    hkArray<short, hkContainerHeapAllocator> unmappedBones;
    hkQsTransformf extractedMotionMapping;
    bool keepUnmappedLocal;
    unsigned int unknown0a4;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapper(const hkaSkeletonMapperData& aData);

    hkaSkeletonMapperData mapping;
};

class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    hkArray<void*, hkContainerHeapAllocator> unknown010;
    hkArray<void*, hkContainerHeapAllocator> unknown020;
};

class hkbCharacterData
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    struct
    {
        uint64_t unknown000;
        uint64_t unknown008;
        uint64_t unknown010;
        uint64_t unknown018;
        uint64_t unknown020;
        uint64_t unknown028;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        uint64_t unknown050;
        uint64_t unknown058;
        uint64_t unknown060;
        uint64_t unknown068;
        uint64_t unknown070;
        uint64_t unknown078;
        hkArray<hkStringPtr, hkContainerHeapAllocator> eventNames;
        hkArray<hkStringPtr, hkContainerHeapAllocator> attributeNames;
    }* pEventData;
};

class hkCriticalSection;
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkbCharacterSetup();
    const hkbSymbolIdMap* getCharacterPropertyIdMap() const;
    void setCharacterPropertyIdMap(hkbSymbolIdMap* apMap);
    void setData(hkbCharacterData* apData);

    hkArray<hkRefPtr<hkaSkeleton const>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<hkaSkeleton const> m_animationSkeleton;
    hkRefPtr<hkaSkeletonMapper const> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<hkaSkeletonMapper const> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<hkaSkeleton const> m_unscaledAnimationSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbCharacter : public hkReferencedObject
{
public:
    void setAnimationBindingSet(hkbAnimationBindingSet* apBindingSet);
    void setBehavior(hkbBehaviorGraph* apBehavior);

    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
};

// src: Havok 2014.1.0 SDK (hkLocalArray form): the local buffer comes from
// the router's temp stack, and is released back to it on destruction.
template <class ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity) // src: Havok 2014.1.0 SDK, hkLocalArray.h
    {
        m_data = capacity ? static_cast<ElementType*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((capacity * sizeof(ElementType) + 127) & ~127)) : 0;
        m_capacityAndFlags = capacity | hkArray<ElementType, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }
    bool wasReallocated() const { return m_localMemory != m_data; } // src: Havok 2014.1.0 SDK, hkLocalArray.h
    // Q14: forced inline as the library declares this destructor (HK_FORCE_INLINE, hkLocalArray.h); no kit declaration
    __forceinline ~hkLocalArray() // src: Havok 2014.1.0 SDK, hkLocalArray.h
    {
        if (!wasReallocated())
            hkArray<ElementType, hkContainerHeapAllocator>::clear();
        hkDeallocateStack<ElementType>(m_localMemory, m_initialCapacity);
    }

    ElementType* m_localMemory;
    int m_initialCapacity;
};

class hkbNode : public hkReferencedObject
{
};

class hkbGenerator : public hkbNode
{
public:
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    void* unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    typedef BShkbGlobalTransitionData GlobalTransitionData;

    void initializeMirroredEventMapping(
        const hkStringMap<int, hkContainerHeapAllocator>& aEventMap,
        const hkArray<hkStringPtr, hkContainerHeapAllocator>& aEventNames,
        const hkArray<hkStringPtr, hkContainerHeapAllocator>& aAttributeNames);

    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    hkRefPtr<BShkbGlobalTransitionData> m_globalTransitionData;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
};

namespace BSAnimGraphVisit
{
    class BShkbVisitor
    {
    public:
        BShkbVisitor() : pCharacter(0), ChildFlags(0) {}
        virtual ~BShkbVisitor();
        virtual int TraverseAnimationGraphNodes(hkbNode* apNode);
        virtual int Visit(hkbNode* apNode) = 0;
        void SetCharacter(hkbCharacter* apCharacter);

        hkbCharacter* pCharacter;
        int ChildFlags;
    };
}

namespace
{
    class SynchronizedClipNameVisitor : public BSAnimGraphVisit::BShkbVisitor
    {
    public:
        int Visit(hkbNode* apNode);

        BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>* pStateMachineTemplateMap;
    };
}

namespace BShkbHkxDB
{
    class ProjectDBData : public hkReferencedObject
    {
    public:
        struct InitData
        {
            BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>* pStateMachineTemplateMap;
            BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >, BSTArrayHeapAllocator>* pHandleA;
            BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>* pMNameToVariableID;
            BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>* pMNameToEventID;
            BSTArray<BSFixedString, BSTArrayHeapAllocator>* pEventNamesA;
            BSTArray<BSFixedString, BSTArrayHeapAllocator>* pPossibleStatesA;
            BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>* pSyncStateMachineTemplateMap;
            SubgraphIdentifier* pIdentifier;
            hkRefPtr<hkbAnimationBindingSet>* pSpAnimationBindingSet;
            hkRefPtr<hkbSymbolIdMap>* pSpCharacterPropertyIdMap;
            hkRefPtr<hkbCharacterSetup const>* pSpLockedSetup;
            hkRefPtr<hkbCharacterSetup const>* pSpUnlockedSetup;
            BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount>* pSpGlobalTransitionData;
            BSTSmallArray<LoadedBehavior, 1>* pUniqueBehaviorA;
            bool* pBHasUserControlledClipGenerators;
        };

        bool BeginInit(InitData& aInitData);
        void EndInit();

        uint64_t unknown010;
        uint64_t unknown018;
        uint64_t unknown020;
        uint64_t unknown028;
        BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable> StateMachineTemplateMap;
        BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >, BSTArrayHeapAllocator> HandleA;
        BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToVariableID;
        BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToEventID;
        BSTArray<BSFixedString, BSTArrayHeapAllocator> EventNamesA;
        BSTArray<BSFixedString, BSTArrayHeapAllocator> PossibleStatesA;
        BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> SyncAnimEvents;
        SubgraphIdentifier Identifier;
        hkRefPtr<hkbAnimationBindingSet> spAnimationBindingSet;
        hkRefPtr<hkbSymbolIdMap> spCharacterPropertyIdMap;
        hkbProjectData* phkbProjectData;
        unsigned int uiLoadedState;
        hkRefPtr<hkbCharacterSetup const> spLockedSetup;
        hkRefPtr<hkbCharacterSetup const> spUnlockedSetup;
        BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> spGlobalTransitionData;
        BSTSmallArray<LoadedBehavior, 1> UniqueBehaviorA;
        bool bHasUserControlledClipGenerators;
    };

    typedef BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > AnimationHandle;
    BSResource::ErrorCode Demand(const char* apFilename, AnimationHandle& aHandle, bool abReload, const DBTraits::ArgsType& aArgs);
}

namespace FilePathUtilities
{
    bool SplitPath(const char* apPath, BSStaticStringT<260>& aRootPath, BSStaticStringT<260>& aProjectFileName);
    bool Join(const char* apPath, const char* apName, BSStaticStringT<260>& aJoinedPath);
}

const char* AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath(); // AnimationSpeedInformationSingleton::GetAnimationSpeedInformationDataRelativePath (src: PDB 1.10.155)
const BSFixedString& AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType(); // AnimationSpeedInformationSingleton::AnimationSpeedInformationDBDataType (src: PDB 1.10.155)
const BSFixedString& AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName(); // AnimationClipDataSingletonUtils::GetSubgraphClipDataDBDataName (src: PDB 1.10.155)
const char* GetMeshesAnimTextDataAnimationOffsetsPath();

void SetRagdollInterfaceOnCharacter(hkbCharacter& aCharacter, hkbRagdollInterface* apRagdollInterface); // SetRagdollInterfaceOnCharacter (src: PDB 1.10.155)
bool FindRootRagdollBoneChain(const hkaSkeletonMapper& aMapper, hkArray<short, hkContainerHeapAllocator>& aBoneChain); // FindRootRagdollBoneChain (src: PDB 1.10.155)

namespace BShkbUtils
{
    bool LoadBehaviorProject(const char* apRootPath, const char* apProjectFileName, hkbCharacter& aCharacter, BShkbHkxDB::AnimationHandle& aProjectHandle, BSFixedString& aProjectName, BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>& aUniqueGraph);
    void LinkBehaviorReferences(hkbBehaviorGraph& aBehaviorGraph, const BSTSmallArray<LoadedBehavior, 1>& aUniqueBehaviors);
    hkbSymbolIdMap* PerformOncePerLoadBehaviorOperations(BSTSmallArray<LoadedBehavior, 1>& aUniqueBehaviors, const char* apRootPath, hkbCharacterSetup& aSetup, hkbSymbolLinker& aEventLinker, hkbSymbolLinker& aVariableLinker);
    void SetupGlobalTransitionData(hkbBehaviorGraph& aBehaviorGraph);
    void RetrieveEventNamesAndIDsFromSymbolLinker(const hkbSymbolLinker& aEventLinker, BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& aNameToEventID, BSTArray<BSFixedString, BSTArrayHeapAllocator>& aEventNames, const char* apProjectName);
    void RetrieveVariableNamesAndIDsFromSymbolLinker(const hkbSymbolLinker& aVariableLinker, BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& aNameToVariableID, const BSFixedString& aProjectName);
    hkbBehaviorGraph* CloneRootGraph(hkbCharacter& aCharacter, hkbBehaviorGraph& aBehaviorGraph);
    unsigned int LinkClipsAndSetupAnimationBindings(const char* apRootPath, hkbCharacter& aCharacter, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& aNameToEventID, BSTArray<BShkbHkxDB::AnimationHandle, BSTArrayHeapAllocator>& aHandleA, bool& abLoadedToken);
    void CreateStateArrayFromVariables(hkbBehaviorGraph& aBehaviorGraph, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& aNameToVariableID, BSTArray<BSFixedString, BSTArrayHeapAllocator>& aNames);
    void SetupStateMachineTemplateMap(hkbNode& aNode, BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>& aTemplateMap);
}

namespace UniqueBehaviorServer
{
    void GetUniqueBehaviors(BSTSmallArray<LoadedBehavior, 1>& aUniqueBehaviors);
}

bool BSBehaviorGraphSwapUtils_InitializeBehaviorSwapForInstance(hkbCharacter& aCharacter, BSSpinLock& aLock); // BSBehaviorGraphSwapUtils::InitializeBehaviorSwapForInstance

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apFilename, SubgraphIdentifier& aIdentifier);
}

namespace AnimationSpeedInformationSingleton
{
    const AnimationSpeedInformation* GetSpeedInformationForSubgraph(const SubgraphIdentifier& aIdentifier);
}

namespace AnimationSpeedInformationUtils
{
    void SetupGraphForSpeedInformation(hkbBehaviorGraph& aBehaviorGraph, const AnimationSpeedInformation& aSpeedInformation);
}

namespace BSResource
{
    // src: PC_PDB_2019 BSResource::EntryBucketQueue<Entry<BSAnimationDBData*,...>,32> (size 776)
    struct AnimationEntryBucketQueue
    {
        EntryQueue<Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> > Buckets[32];
        volatile unsigned int uiStep;
    };
}

// src: PC_PDB_2019 BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS (the database's ReleaseQueue sits 0x22700 bytes in)
extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern bool bDriveRagdollWithGraphS_uValue_str;

class BShkbAnimationGraph
{
private:
    bool InitImpl(const char* apHavokProjectDataFilename);
    void SetupGeneratorOutputs();

    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    hkbCharacter CharacterInstance;
    uint64_t unknown2a0;
    uint64_t unknown2a8;
    uint64_t unknown2b0;
    uint64_t unknown2b8;
    uint64_t unknown2c0;
    uint64_t unknown2c8;
    uint64_t unknown2d0;
    uint64_t unknown2d8;
    uint64_t unknown2e0;
    uint64_t unknown2e8;
    uint64_t unknown2f0;
    uint64_t unknown2f8;
    uint64_t unknown300;
    uint64_t unknown308;
    uint64_t unknown310;
    uint64_t unknown318;
    uint64_t unknown320;
    uint64_t unknown328;
    uint64_t unknown330;
    uint64_t unknown338;
    uint64_t unknown340;
    uint64_t unknown348;
    uint64_t unknown350;
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    BShkbHkxDB::AnimationHandle ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
    uint64_t unknown380;
    uint64_t unknown388;
    uint64_t unknown390;
    uint64_t unknown398;
    BShkbAnimationGraphSwapData* pSwapData;
    uint64_t unknown3a8;
    uint64_t unknown3b0;
    uint64_t unknown3b8;
    uint64_t unknown3c0;
    uint64_t unknown3c8;
};

// src: PC_PDB_2019 0x14161ede0
bool BShkbAnimationGraph::InitImpl(const char* apHavokProjectDataFilename)
{
    // Q14: Read the fixed string buffers directly on the first path and file lookups.
    bool bResult = false; // Q14: the single result, written once on success
    AutoMemContext autoMemContext(static_cast<MEM_CONTEXT>(115), false, "", 0); // Q14: the previous memory context, kept for the bytes (the PDB lists no such local)
    BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32> uniqueGraphA;
    BSStaticStringT<260> srootPath;
    BSStaticStringT<260> sprojectFileName;
    BShkbHkxDB::ProjectDBData::InitData initData;
    FilePathUtilities::SplitPath(apHavokProjectDataFilename, srootPath, sprojectFileName);
    if (BShkbUtils::LoadBehaviorProject(
            srootPath.pBuffer ? srootPath.pBuffer : "",
            sprojectFileName.pBuffer ? sprojectFileName.pBuffer : "",
            CharacterInstance,
            ProjectHandle,
            ProjectName,
            uniqueGraphA))
    {
    pProjectDBData = static_cast<BSAnimationDBData*>(ProjectHandle.pEntry->value)->QProjectData();

    bool bUseProjectData = true; // Q14: set before BeginInit, cleared once the cloned graph is linked
    if (pProjectDBData->BeginInit(initData))
    {
        uniqueGraphA.CopyTo<BSTSmallArrayHeapAllocator<8> >(*initData.pUniqueBehaviorA);
        UniqueBehaviorServer::GetUniqueBehaviors(*initData.pUniqueBehaviorA);
        if (initData.pUniqueBehaviorA->size != 0)
        {
            hkbBehaviorGraph* pBehaviorGraph = initData.pUniqueBehaviorA->QBuffer()[0].pBehaviorGraph;
            if (pBehaviorGraph)
            {
                BShkbUtils::LinkBehaviorReferences(*pBehaviorGraph, *initData.pUniqueBehaviorA);

                hkbSymbolLinker hkbvariableSymbolLinker;
                hkbSymbolLinker hkbeventSymbolLinker;
                hkbSymbolIdMap* pSymbolIdMap = BShkbUtils::PerformOncePerLoadBehaviorOperations(
                    *initData.pUniqueBehaviorA,
                    srootPath.QString() ? srootPath.QString() : "",
                    *CharacterInstance.m_setup.val(),
                    hkbeventSymbolLinker,
                    hkbvariableSymbolLinker);
                initData.pSpCharacterPropertyIdMap->setAndDontIncrementRefCount(pSymbolIdMap);
                BShkbUtils::SetupGlobalTransitionData(*pBehaviorGraph);
                BShkbUtils::RetrieveEventNamesAndIDsFromSymbolLinker(
                    hkbeventSymbolLinker,
                    *initData.pMNameToEventID,
                    *initData.pEventNamesA,
                    ProjectName.QString());
                BShkbUtils::RetrieveVariableNamesAndIDsFromSymbolLinker(
                    hkbvariableSymbolLinker,
                    *initData.pMNameToVariableID,
                    ProjectName);
                pBehaviorGraph->initializeMirroredEventMapping(
                    *reinterpret_cast<const hkStringMap<int, hkContainerHeapAllocator>*>(&hkbeventSymbolLinker.hashMap),
                    CharacterInstance.m_setup.val()->m_data.val()->pEventData->eventNames,
                    CharacterInstance.m_setup.val()->m_data.val()->pEventData->attributeNames);

                hkbAnimationBindingSet* pBindingSet = new hkbAnimationBindingSet();
                initData.pSpAnimationBindingSet->setAndDontIncrementRefCount(pBindingSet);
                CharacterInstance.setAnimationBindingSet(initData.pSpAnimationBindingSet->val());
                sphkbBehaviorGraph.setAndDontIncrementRefCount(BShkbUtils::CloneRootGraph(CharacterInstance, *pBehaviorGraph));

                bUseProjectData = false;
                BShkbUtils::LinkClipsAndSetupAnimationBindings(
                    srootPath.QString() ? srootPath.QString() : "",
                    CharacterInstance,
                    pProjectDBData->mNameToEventID,
                    *initData.pHandleA,
                    *initData.pBHasUserControlledClipGenerators);
                sphkbBehaviorGraph.val()->unknown030 = this;
                BSBehaviorGraphSwapUtils_InitializeBehaviorSwapForInstance(CharacterInstance, SwapDataLock);

                SynchronizedClipNameVisitor fillSyncNameVisit;
                fillSyncNameVisit.pStateMachineTemplateMap = initData.pSyncStateMachineTemplateMap;
                fillSyncNameVisit.SetCharacter(&CharacterInstance);
                static_cast<BSAnimGraphVisit::BShkbVisitor&>(fillSyncNameVisit).TraverseAnimationGraphNodes(sphkbBehaviorGraph.val()); // Q14: called through the base class, as a virtual call
                BShkbUtils::CreateStateArrayFromVariables(
                    *sphkbBehaviorGraph.val(),
                    *initData.pMNameToVariableID,
                    *initData.pPossibleStatesA);
                BSSubBehaviorUtils::CreateID(apHavokProjectDataFilename, *initData.pIdentifier);
                const AnimationSpeedInformation* pSpeedInformation = AnimationSpeedInformationSingleton::GetSpeedInformationForSubgraph(*initData.pIdentifier);
                if (pSpeedInformation)
                    AnimationSpeedInformationUtils::SetupGraphForSpeedInformation(*pBehaviorGraph, *pSpeedInformation);
                if (pSwapData)
                {
                    BShkbUtils::SetupStateMachineTemplateMap(*sphkbBehaviorGraph.val(), *initData.pStateMachineTemplateMap);
                    initData.pSpGlobalTransitionData->operator=(sphkbBehaviorGraph.val()->m_globalTransitionData.val());
                }

                // Q14: the pointer locals below are register values (the debug info lists only the stack locals)
                const hkaSkeleton* pRagdollSkeleton = CharacterInstance.m_ragdollInterface.val() ? CharacterInstance.m_ragdollInterface.val()->getSkeleton() : 0;
                hkbCharacterSetup* pSetup = CharacterInstance.m_setup.val();
                hkaSkeleton* pAnimationSkeleton = 0;
                hkaSkeleton* pNewRagdollSkeleton = 0;
                hkbCharacterSetup* pNewSetup = 0;
                if (pSetup && pRagdollSkeleton)
                {
                    bool bCloneSkeletons = false;
                    for (int iBone = 1; iBone < pRagdollSkeleton->m_bones.getSize() && !bCloneSkeletons; ++iBone)
                        bCloneSkeletons = !pRagdollSkeleton->m_bones[iBone].lockTranslation;
                    if (bCloneSkeletons)
                    {
                        pNewSetup = new hkbCharacterSetup();
                        pNewSetup->setCharacterPropertyIdMap(const_cast<hkbSymbolIdMap*>(pSetup->getCharacterPropertyIdMap()));
                        pNewSetup->setData(pSetup->m_data.val());
                        pAnimationSkeleton = new hkaSkeleton(*pRagdollSkeleton);
                        const int iAnimationBoneCount = pAnimationSkeleton->m_bones.getSize(); // Q14: the bone count read once for the loop
                        for (int iBone = 0; iBone < iAnimationBoneCount; ++iBone)
                        {
                            if (pAnimationSkeleton->m_parentIndices[iBone] >= 0)
                                pAnimationSkeleton->m_bones[iBone].lockTranslation = true;
                        }
                        const hkaSkeleton* pSetupAnimationSkeleton = pSetup->m_animationSkeleton.val(); // Q14: read before the allocation
                        pNewRagdollSkeleton = new hkaSkeleton(*pSetupAnimationSkeleton);
                        const int iRagdollBoneCount = pNewRagdollSkeleton->m_bones.getSize(); // Q14: the bone count read once for the loop
                        for (int iBone = 0; iBone < iRagdollBoneCount; ++iBone)
                        {
                            if (pNewRagdollSkeleton->m_parentIndices[iBone] >= 0)
                                pNewRagdollSkeleton->m_bones[iBone].lockTranslation = true;
                        }
                        if (pSetup->m_ragdollToAnimationSkeletonMapper.val())
                        {
                            hkLocalArray<short> boneChainA(8);
                            FindRootRagdollBoneChain(*pSetup->m_ragdollToAnimationSkeletonMapper.val(), boneChainA);
                            for (int iBone = 0; iBone < boneChainA.getSize(); ++iBone)
                                pNewRagdollSkeleton->m_bones[boneChainA[iBone]].lockTranslation = false;
                        }
                        pNewSetup->m_animationSkeleton.setAndDontIncrementRefCount(pNewRagdollSkeleton);
                        if (pSetup->m_ragdollToAnimationSkeletonMapper.val())
                        {
                            hkaSkeletonMapper* pMapper = new hkaSkeletonMapper(pSetup->m_ragdollToAnimationSkeletonMapper.val()->mapping);
                            pMapper->mapping.skeletonA = pAnimationSkeleton;
                            pMapper->mapping.skeletonB = pNewRagdollSkeleton;
                            pNewSetup->m_ragdollToAnimationSkeletonMapper.setAndDontIncrementRefCount(pMapper);
                        }
                        if (pSetup->m_animationToRagdollSkeletonMapper.val())
                        {
                            hkaSkeletonMapper* pMapper = new hkaSkeletonMapper(pSetup->m_animationToRagdollSkeletonMapper.val()->mapping);
                            pMapper->mapping.skeletonA = pNewRagdollSkeleton;
                            pMapper->mapping.skeletonB = pAnimationSkeleton;
                            pNewSetup->m_animationToRagdollSkeletonMapper.setAndDontIncrementRefCount(pMapper);
                        }
                        initData.pSpLockedSetup->setAndDontIncrementRefCount(pNewSetup);
                        initData.pSpUnlockedSetup->setAndDontIncrementRefCount(pSetup);
                        pSetup->addReference();
                        pAnimationSkeleton->removeReference();
                    }
                }

                BSStaticStringT<260> filePath;
                BSStaticStringT<260> identifierFilename;
                FormatFixedString260(
                    reinterpret_cast<FixedStringBuffer260*>(&identifierFilename),
                    "%llu.txt",
                    initData.pIdentifier->uiHolderID);
                bool bloadedToken = false;
                BShkbHkxDB::AnimationHandle handle;
                FilePathUtilities::Join(
                    AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath(),
                    identifierFilename.pBuffer ? identifierFilename.pBuffer : "",
                    filePath);
                bool bDemandLoaded; // Q14: the demand result, read after the demand arguments go out of scope
                {
                    BShkbHkxDB::DBTraits::ArgsType args(&bloadedToken, AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType());
                    bDemandLoaded = BShkbHkxDB::Demand(
                            filePath.pBuffer ? filePath.pBuffer : "",
                            handle,
                            false,
                            args) == BSResource::kErrorNone;
                }
                if (bDemandLoaded)
                    initData.pHandleA->pushBack(handle);
                FilePathUtilities::Join(
                    GetMeshesAnimTextDataAnimationOffsetsPath(),
                    identifierFilename.QString() ? identifierFilename.QString() : "",
                    filePath);
                {
                    BShkbHkxDB::DBTraits::ArgsType args(&bloadedToken, AnimationClipDataSingletonUtils_GetSubgraphClipDataDBDataName());
                    bDemandLoaded = BShkbHkxDB::Demand(
                            filePath.QString() ? filePath.QString() : "",
                            handle,
                            false,
                            args) == BSResource::kErrorNone;
                }
                if (bDemandLoaded)
                    initData.pHandleA->pushBack(handle);
                BShkbHkxDB::AnimationHandle::EntryPointer pHandleEntry = handle.pEntry; // Q14: the handle's entry read once for the release
                if (pHandleEntry)
                {
                    BSResource::AnimationEntryBucketQueue* pReleaseQueue = reinterpret_cast<BSResource::AnimationEntryBucketQueue*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x22700); // Q4: ReleaseQueue member of the database
                    if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(pHandleEntry)))
                        {
                            unsigned int uiBucket = pReleaseQueue->uiStep + 31u;
                            pReleaseQueue->Buckets[uiBucket & 31u].Push(pHandleEntry);
                        }
                }
            }
        }
    }

    pProjectDBData->EndInit();
    CharacterInstance.m_setup.val()->setCharacterPropertyIdMap(pProjectDBData->spCharacterPropertyIdMap.val());
    if (bUseProjectData)
    {
        CharacterInstance.setAnimationBindingSet(pProjectDBData->spAnimationBindingSet.val());
        if (pProjectDBData->UniqueBehaviorA.size != 0 && pProjectDBData->UniqueBehaviorA.QBuffer()[0].pBehaviorGraph)
            sphkbBehaviorGraph.setAndDontIncrementRefCount(BShkbUtils::CloneRootGraph(CharacterInstance, *pProjectDBData->UniqueBehaviorA.QBuffer()[0].pBehaviorGraph));
        sphkbBehaviorGraph.val()->unknown030 = this;
        BSBehaviorGraphSwapUtils_InitializeBehaviorSwapForInstance(CharacterInstance, SwapDataLock);
    }
    if (!bDriveRagdollWithGraphS_uValue_str)
        SetRagdollInterfaceOnCharacter(CharacterInstance, 0);
    SetupGeneratorOutputs();
    bResult = true;
    }
    else
    {
        if (CharacterInstance.m_projectData.val())
            CharacterInstance.m_projectData->removeReference();
        CharacterInstance.m_projectData.unsetAndDontDecrementRefCount();
        CharacterInstance.setBehavior(0);
        SetRagdollInterfaceOnCharacter(CharacterInstance, 0);
        if (sphkbBehaviorGraph.val())
            sphkbBehaviorGraph->removeReference();
        sphkbBehaviorGraph.unsetAndDontDecrementRefCount();
    }
    return bResult;
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
