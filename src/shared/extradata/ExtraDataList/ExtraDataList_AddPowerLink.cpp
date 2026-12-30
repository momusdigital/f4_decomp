// src: PC_PDB_2019 0x14008e4e0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts, virtual slots)
#include "f4_common.h"
// The shared header's own switch: it declares the array bases' constructors, which the game's code calls out of line.
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>

// Private stand-ins until include/ has the types.

// The heap allocator's two accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.
inline void* BSTArrayHeapAllocator::QBuffer()
{
    return data;
}

inline uint32_t BSTArrayHeapAllocator::QAllocSize() const
{
    return capacity;
}

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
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
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_POWER_LINKS = 0xd0
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Add, AddUninitialized and
// ConstructItems with their parameters; Add and ConstructItems as member templates over the two constructor
// arguments); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<P0, P1>(index, 1, aP0, aP1);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0, class P1>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0, aP1);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (members, the constructor from a type, the virtual destructor; the size, 0x18)
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (the element type of the power links array, its members and constructor; the size, 0x30)
class ExtraPowerLinks : public BSExtraData
{
public:
    struct Element
    {
        Element(unsigned int aFormID, unsigned int aLinkType) : FormID(aFormID), LinkType(aLinkType) {}

        unsigned int FormID;
        unsigned int LinkType;
    };

    ExtraPowerLinks() : BSExtraData(EXTRA_POWER_LINKS) {}

    BSTArray<Element, BSTArrayHeapAllocator> PowerLinksA;
};

// src: PDB 1.10.155 (a reference's base form, for its form ID)
class TESObjectREFR : public TESForm
{
};

// src: PDB 1.10.155 (methods)
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddPowerLink(TESObjectREFR& arChild, unsigned int aLinkType);
};

// Links a reference into the list's power links (in the game's extra data memory context): the child's form ID and the
// link type are added to the power link data, made and added first if the list has none. The memory context's other
// arguments do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::AddPowerLink(TESObjectREFR& arChild, unsigned int aLinkType)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    ExtraPowerLinks* pLinkData = static_cast<ExtraPowerLinks*>(GetExtraData(EXTRA_POWER_LINKS));
    if (!pLinkData)
    {
        pLinkData = new ExtraPowerLinks();
        AddExtra(pLinkData);
    }
    pLinkData->PowerLinksA.Add(arChild.iFormID, aLinkType);
}
