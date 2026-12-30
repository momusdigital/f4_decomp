// src/f4staging/f4blk_141da0000_6_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSReadWriteLock.h"

// @f4 0x141da6c30
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_141da6c30 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141da6c30 (function name and parameter)
class hclClothData;
class hclBSWorld;
class hclTransformSet;
struct hclTransformSetUsage;
class hclSimClothInstance;
class hclBuffer;
class hclAction;
struct hkContainerHeapAllocator;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_HAVOK_SYSTEM = 0x32
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

template <class T> class BSTArrayIterator;
template <class T> class BSTArrayConstIterator;

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, the destructor, operator!=)
template <class T>
class BSTArrayConstIterator
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArrayIterator: the base, the constructor, the destructor, operator* and operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

class hclClothInstance;

// src: PDB 1.10.155 (base, the destructor, the constructor, the size, 0xa0, gaps named by their offset)
class hclWorld : public hkReferencedObject
{
public:
    struct Options;
    hclWorld(const Options& );
    virtual ~hclWorld();

    unsigned char unknown010[0x90];
};

// src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, the size, 0xa8, gaps named by their offset)
class hclBSWorld : public hclWorld
{
public:
    hclBSWorld(const hclWorld::Options& );

    void AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA);
    void RemoveClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA);

    BSReadWriteLock WorldLock;
};

// src: PDB 1.10.155 (base, virtual slots 4 to 6, the size, 0x30, gaps named by their offset)
class hclTransformSet : public hkReferencedObject
{
public:
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage& );
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf& ) const;

    unsigned char unknown010[0x20];
};

namespace BSClothUtils
{
    // src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, the size, 0x1c0, gaps named by their offset)
    class BSTransformSet : public hclTransformSet
    {
    public:
        bool QClothSupportsLOD() const;
        void ResetPrediction();

        unsigned char unknown030[0x168];
        int AnimateStateIndex;
        unsigned char unknown19c[0x4];
        int TransitionToSimulateStage;
        unsigned char unknown1a4[0x1c];
    };
}

// src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, the size, 0x60, gaps named by their offset)
class hclClothInstance : public hkReferencedObject
{
public:
    hclClothInstance(const hclClothData*, unsigned int, const hkTransformf& );

    void setCurrentState(unsigned int state);

    unsigned char unknown010[0x30];
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    unsigned char unknown050[0x10];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the members used, at their offsets, static members, the size, 0x80, gaps named by their offset)
class BSClothExtraData : public NiExtraData
{
public:
    void SetWorld(hclBSWorld* apWorld);

    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;
    unsigned char unknown030[0x30];
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};

// src: PC_PDB_2019 0x141da6c30
void BSClothExtraData::SetWorld(hclBSWorld* apWorld)
{
    AutoMemContext memContext(MC_HAVOK_SYSTEM, false, __FILE__, __LINE__);
    if (apWorld != spClothWorld.val() && ClothInstanceA.size != 0)
    {
        if (spClothWorld.val())
            spClothWorld->RemoveClothInstances(ClothInstanceA);
        spClothWorld = apWorld;
        if (apWorld)
        {
            apWorld->AddClothInstances(ClothInstanceA);
            for (BSTArrayIterator<hkRefPtr<hclClothInstance>> iter = ClothInstanceA.begin(), iterEnd = ClothInstanceA.end(); iter != iterEnd; ++iter)
            {
                hclClothInstance* pInstance = (*iter).val();
                unsigned int uiState = 0;
                if (pInstance->m_transformSets.getSize() > 0)
                {
                    BSClothUtils::BSTransformSet* pSet = static_cast<BSClothUtils::BSTransformSet*>(pInstance->m_transformSets[0]);
                    if (pSet->QClothSupportsLOD())
                        uiState = pSet->AnimateStateIndex;
                }
                pInstance->setCurrentState(uiState);
                for (int i = 0; i < pInstance->m_transformSets.getSize(); ++i)
                {
                    BSClothUtils::BSTransformSet* pSet = static_cast<BSClothUtils::BSTransformSet*>(pInstance->m_transformSets[i]);
                    pSet->ResetPrediction();
                    pSet->TransitionToSimulateStage = -1;
                }
            }
        }
    }
}
}   // namespace f4m_141da6c30
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
