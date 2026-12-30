#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBounds.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/hkStringMapOperations.h"
#include "shared/BSAnimationDBData.h"
#include "hkbContext.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155 (class BSSafeSleep: member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbCharacterSetup;
class hkbRagdollDriver;
class hkbRagdollInterface;

// src: PDB 1.10.155 (class template BSTAtomicValue: member, CAS)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange(&Value, (long)aNewValue, (long)aCompareValue);
    }

    T Value;
};

template <class T> class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template BSTSmartPointer: member, the getters; the size, 0x8)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
    class Stream;

    // src: PDB 1.10.155 (enumeration, the enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, QCtrl; the size, 0x18)
    struct EntryBase
    {
        unsigned int QCtrl() const { return Ctrl.Value; }

        ID NameID;
        BSTAtomicValue<unsigned int> Ctrl;  // 0c
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> pStream;
    };

    // src: PDB 1.10.155 (class templates EntryDB and EntryDBTraits, nested struct CArgs)
    template <class Traits> class EntryDB;
    template <class Traits, class Database> struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (base, members, GetUserFlags with its parameter, CASUserFlags with its parameters; the size, 0x30)
    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    public:
        bool GetUserFlags(unsigned int& aruiFlags) const
        {
            unsigned int uiState = QCtrl() & RS_MASK;
            bool bLoaded = (uiState == RS_AVAILABLE || uiState == RS_RELEASING);
            aruiFlags = bLoaded ? UserFlags : 0;
            return bLoaded;
        }

        bool CASUserFlags(unsigned int& aruiWitness, unsigned int aCompare, unsigned int aVal)
        {
            unsigned int uiState = QCtrl() & RS_MASK;
            if (uiState == RS_AVAILABLE || uiState == RS_RELEASING)
            {
                aruiWitness = _InterlockedCompareExchange(reinterpret_cast<long*>(&UserFlags), (long)aVal, (long)aCompare);
                return true;
            }
            return false;
        }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    // src: PDB 1.10.155 (member, GetPtr; the size, 0x8)
    template <class TEntry, class TDatabase>
    class RHandleType
    {
    public:
        TEntry* GetPtr() const { return pEntry; }

        TEntry* pEntry;
    };
}

template <class T> struct BSTSmartPointerHavokRefCount;

// src: PDB 1.10.155 (struct LoadedBehavior: member; the size, 0x8)
struct LoadedBehavior
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> spLoadedBehavior;
};


// src: PDB 1.10.155 (the allocator over its core; the buffer union view is not used here)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { Initialize(); }
    void Initialize()
    {
        ExtendedBuffer.Core.uiAllocSize = 0;
        ExtendedBuffer.Core.uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (base, operator[]; the size, 0x18)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex);
};

// src: PDB 1.10.155 (base; the size, 0x18)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};


// src: PDB 1.10.155 (class template hkCachedHashMap: members, the constructor with its parameter, the destructor; the size, 0x18)
template <class TOperations, class TAllocator>
class hkCachedHashMap
{
public:
    struct Elem
    {
        uint8_t unknown000[0x18];
    };

    hkCachedHashMap(TOperations ops);
    ~hkCachedHashMap();

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    TOperations m_ops;
};

// src: PDB 1.10.155 (members; the size, 0x28)
class hkbSymbolLinker
{
public:
    hkbSymbolLinker()
        : m_nameToIdMap(hkStringMapOperations())
    {
    }

    ~hkbSymbolLinker() {}

    hkArray<hkStringPtr, hkContainerHeapAllocator> m_idToNameMap;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameToIdMap;
};


namespace BShkbHkxDB
{
    struct DBTraits;
}

// src: PDB 1.10.155 (class hkbCharacterSetup: base; the size, 0x68)
class hkbCharacterSetup : public hkReferencedObject
{
public:
    uint8_t unknown010[0x58];
};

// src: PDB 1.10.155 (class hkbCharacter: base, members, the constructor, the destructor, setSetup with its parameter, getBehavior,
// setBehavior, refreshOutput; the size, 0xd8)
class hkbCharacter : public hkReferencedObject
{
public:
    hkbCharacter();
    virtual ~hkbCharacter();

    void setSetup(hkbCharacterSetup* setup)
    {
        m_setup = setup;
        refreshOutput();
    }
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph.val(); }
    void setBehavior(hkbBehaviorGraph* apBehavior);

private:
    void refreshOutput();

public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    uint8_t unknown02c[0x4];
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<void*> m_characterControllerDriver;
    hkRefPtr<void*> m_footIkDriver;
    hkRefPtr<void*> m_handIkDriver;
    hkRefPtr<void*> m_dockingDriver;
    hkRefPtr<void*> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    uint8_t unknown088[0x50];
};

// src: PDB 1.10.155 (class hkbBehaviorGraphData: base, the variable bounds member; the size, 0x70)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    uint8_t unknown010[0x40];
    hkArray<hkbVariableBounds, hkContainerHeapAllocator> m_variableBounds;
    uint8_t unknown060[0x10];
};

// src: PDB 1.10.155 (class hkbBehaviorGraph: base, getData, the data member; the size, 0x1b0)
class hkbBehaviorGraph : public hkReferencedObject
{
public:
    hkbBehaviorGraphData* getData() const { return m_data.val(); }

    uint8_t unknown010[0xb8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    uint8_t unknown0d0[0xe0];
};

namespace BSiStateTaggingUtils
{
    // src: PC_PDB_2019 0x1418b1000
    bool TagStateMachinesForiState(hkbCharacter& arCharacter);
}

namespace BSBehaviorGraphSwapUtils
{
    // src: PC_PDB_2019 0x1416fcc00
    void OncePerLoadSetUpBehaviorGraphSwap(hkbCharacter& arCharacter);
}

class hkbGenerator;
class hkbModifier;
class hkbClipGenerator;
class hkbStateMachine;
class hkbBlenderGenerator;
template <class T> class BSScrapArray;

namespace BShkbUtils
{
    struct RecursionParameters;
    struct StateRecursionData;

    // src: PDB 1.10.155 (struct, members, the constructor with its parameters; the size, 0x10)
    struct GraphInspectionConfiguration
    {
        GraphInspectionConfiguration(bool abCheckClips, bool abCheckStateMachines, bool abUpdateBehavior, float afOffsetTime)
            : fOffsetTime(afOffsetTime), bCheckClips(abCheckClips), bCheckStateMachines(abCheckStateMachines),
              bUpdateBehavior(abUpdateBehavior), bRecurseAllBlenderChildren(false), bCheckModifiers(false),
              bInitiallyInactive(false), bCheckAllMSGChildren(false), bActivateWhileRecursing(false), bRestoring(false)
        {
        }

        float fOffsetTime;
        bool bCheckClips;
        bool bCheckStateMachines;
        bool bUpdateBehavior;
        bool bRecurseAllBlenderChildren;
        bool bCheckModifiers;
        bool bInitiallyInactive;
        bool bCheckAllMSGChildren;
        bool bActivateWhileRecursing;
        bool bRestoring;
    };

    // src: PDB 1.10.155 (class, virtual destructor, the call operators in descending slot order; the size, 0x8)
    class GraphInspectionFunctor
    {
    public:
        virtual ~GraphInspectionFunctor() {}
        virtual bool operator()(const hkbContext&, hkbStateMachine&, RecursionParameters&, BSScrapArray<StateRecursionData>&);
        virtual bool operator()(const hkbContext&, float, hkbClipGenerator&, RecursionParameters&);
        virtual bool operator()(const hkbContext&, hkbModifier&, RecursionParameters&);
        virtual void operator()(const hkbContext&, hkbGenerator&, RecursionParameters&);
        virtual void ActivateBlenderGeneratorChild(const hkbContext&, hkbBlenderGenerator&, const RecursionParameters&, int,
                                                    RecursionParameters&);
    };

    // src: PC_PDB_2019 0x14172aff0
    bool GraphInspection(const GraphInspectionConfiguration& arConfig, hkbCharacter& arCharacter, GraphInspectionFunctor& arInspect);
}

namespace
{
    // src: PDB 1.10.155 (class, base; the size, 0x8)
    class CompileExpressionFunctor : public BShkbUtils::GraphInspectionFunctor
    {
    public:
        virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, BShkbUtils::RecursionParameters& arRecursion,
                                BSScrapArray<BShkbUtils::StateRecursionData>& arStateRecursionData);
        virtual bool operator()(const hkbContext& arContext, float afTime, hkbClipGenerator& arClipGenerator,
                                BShkbUtils::RecursionParameters& arRecursion);
        virtual bool operator()(const hkbContext& arContext, hkbModifier& arModifier, BShkbUtils::RecursionParameters& arRecursion);
        virtual void operator()(const hkbContext& arContext, hkbGenerator& arGenerator, BShkbUtils::RecursionParameters& arRecursion);
        virtual void ActivateBlenderGeneratorChild(const hkbContext& arContext, hkbBlenderGenerator& arBlenderGenerator,
                                                    const BShkbUtils::RecursionParameters& arRecursionParameters, int aiChildIndex,
                                                    BShkbUtils::RecursionParameters& arChildRecursionParameters);
    };

    // src: PC_PDB_2019 0x141709d20
    template <class TArray>
    void LinkBehavior(TArray& arUniqueGraphA, hkbSymbolLinker& arhkbAttributeSymbolLinker, hkbSymbolLinker& arhkbVariableSymbolLinker,
                      hkbSymbolLinker& arhkbEventSymbolLinker, hkbSymbolLinker& arhkbCharacterPropertySymbolLinker);
}


// src: PC_PDB_2019 0x141706d40 (function name, parameters and locals)
namespace
{
    bool LinkOrBlockUntilLinked(
        BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,
                                                  BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,
                                BSResource::EntryDB<BShkbHkxDB::DBTraits> >& arHandle,
        BSTSmallArray<LoadedBehavior, 1>& arUniqueGraphA, hkbCharacterSetup& arCharacterSetup, hkbSymbolLinker& arEventLinker,
        hkbSymbolLinker& arVariableLinker, hkbSymbolLinker& arCharacterPropertyLinker)
    {
        bool bAlreadyLinked = true;
        unsigned int uiLinkState;
        if (arHandle.GetPtr()->GetUserFlags(uiLinkState))
        {
            BSSafeSleep sleeper;
            bool bDone = false;
            while (!bDone)
            {
                switch (uiLinkState)
                {
                case 0:
                    arHandle.GetPtr()->CASUserFlags(uiLinkState, 0, 1);
                    if (uiLinkState == 0)
                    {
                        hkbCharacter tempCharacter;
                        tempCharacter.setSetup(&arCharacterSetup);
                        hkbBehaviorGraph* pBehaviorGraph = arUniqueGraphA.QSize() ? arUniqueGraphA[0].spLoadedBehavior.GetPtr() : 0;
                        tempCharacter.setBehavior(pBehaviorGraph);
                        if (pBehaviorGraph)
                        {
                            hkbSymbolLinker hkbattributeSymbolLinker;
                            LinkBehavior(arUniqueGraphA, hkbattributeSymbolLinker, arVariableLinker, arEventLinker, arCharacterPropertyLinker);
                            BSiStateTaggingUtils::TagStateMachinesForiState(tempCharacter);
                            BSBehaviorGraphSwapUtils::OncePerLoadSetUpBehaviorGraphSwap(tempCharacter);
                            if (tempCharacter.getBehavior())
                            {
                                BShkbUtils::GraphInspectionConfiguration config(false, true, true, 0.0f);
                                config.bRecurseAllBlenderChildren = true;
                                config.bInitiallyInactive = true;
                                config.bCheckAllMSGChildren = true;
                                config.bCheckModifiers = true;
                                CompileExpressionFunctor functor;
                                BShkbUtils::GraphInspection(config, tempCharacter, functor);
                            }
                            if (pBehaviorGraph->getData()) pBehaviorGraph->getData()->m_variableBounds.clear();
                        }
                        _mm_mfence();
                        unsigned int uiOld;
                        arHandle.GetPtr()->CASUserFlags(uiOld, 1, 2);
                        bAlreadyLinked = false;
                        bDone = true;
                    }
                    break;
                case 1:
                    sleeper.Sleep();
                    if (!arHandle.GetPtr()->GetUserFlags(uiLinkState))
                        uiLinkState = 0;
                    break;
                case 2:
                    bDone = true;
                    break;
                }
            }
        }
        return bAlreadyLinked;
    }
}
