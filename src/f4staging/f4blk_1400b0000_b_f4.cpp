// src/f4staging/f4blk_1400b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x1400bb300
namespace f4m_1400bb300 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
};

class TESFile;
class TESObjectREFR;

// src: PC_PDB_2019 (class layout)
class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int aiFormID);

    TESFile** SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList
{
public:
    void SetReflectsRef(BSPointerHandle<TESObjectREFR> ahRef, bool abReflects);
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (class layout); the base class data between 0x20 and 0x100 is not used here.
class TESObjectREFR : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t uiUnknown20;   // meaning unknown (base class data)
    uint64_t uiUnknown28;   // meaning unknown (base class data)
    uint64_t uiUnknown30;   // meaning unknown (base class data)
    uint64_t uiUnknown38;   // meaning unknown (base class data)
    uint64_t uiUnknown40;   // meaning unknown (base class data)
    uint64_t uiUnknown48;   // meaning unknown (base class data)
    uint64_t uiUnknown50;   // meaning unknown (base class data)
    uint64_t uiUnknown58;   // meaning unknown (base class data)
    uint64_t uiUnknown60;   // meaning unknown (base class data)
    uint64_t uiUnknown68;   // meaning unknown (base class data)
    uint64_t uiUnknown70;   // meaning unknown (base class data)
    uint64_t uiUnknown78;   // meaning unknown (base class data)
    uint64_t uiUnknown80;   // meaning unknown (base class data)
    uint64_t uiUnknown88;   // meaning unknown (base class data)
    uint64_t uiUnknown90;   // meaning unknown (base class data)
    uint64_t uiUnknown98;   // meaning unknown (base class data)
    uint64_t uiUnknownA0;   // meaning unknown (base class data)
    uint64_t uiUnknownA8;   // meaning unknown (base class data)
    uint64_t uiUnknownB0;   // meaning unknown (base class data)
    void* pParentCell;      // 0xB8
    uint64_t uiDataC0;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataC8;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataD0;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataD8;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataE0;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataE8;      // OBJ_REFR data, meaning unknown
    void* pLoadedData;      // 0xF0 LOADED_REF_DATA*
    void* pInventoryList;   // 0xF8 BGSInventoryList*
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};

bool FUN_1403f4da0(TESObjectREFR* apRef);  // TESObjectREFR::GetPersistFlagValue (not bound in the symbol map)

// src: PC_PDB_2019 (class layout)
class ExtraReflectorRefs : public BSExtraData
{
public:
    void InitItem(TESForm* apOwner);

    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RefList;
};

// src: PC_PDB_2019 0x1400bb300
void ExtraReflectorRefs::InitItem(TESForm* apOwner)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(94), false, 0, 0);
    for (unsigned int i = 0; i < RefList.size; ++i)
    {
        unsigned int uitempint = RefList[i].uiHandle;
        TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
        TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uitempint));
        if (pRef && FUN_1403f4da0(pRef))
        {
            pRef->spExtraList->SetReflectsRef(static_cast<TESObjectREFR*>(apOwner)->GetHandle(), true);
            RefList[i] = pRef->GetHandle();
        }
        else
        {
            RefList.Remove(i, 1);
            --i;
        }
    }
}
}   // namespace f4m_1400bb300

// @f4 0x1400bb700
namespace f4m_1400bb700 {
// src: PC_PDB_2019 0x1400bb700
// ExtraReflectorRefs::AddReference: adds the reference's handle to the reflector list unless it is already there
// (allocations made meanwhile are tagged with memory context 0x5e).

extern __declspec(thread) int DAT_146a8c9c0;  // the thread's current memory context

class BSAutoMemContext
{
public:
    explicit BSAutoMemContext(int aiContext) : iOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~BSAutoMemContext() { DAT_146a8c9c0 = iOldContext; }

    int iOldContext;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }

    U kHandle;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& arItem);

    int Find(const T& arItem, unsigned int auiStart = 0) const
    {
        int iIndex = -1;
        for (unsigned int i = auiStart; i < size && iIndex == -1; ++i)
        {
            if (((T*)this->data)[i] == arItem)
                iIndex = i;
        }
        return iIndex;
    }
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class ExtraReflectorRefs
{
public:
    void AddReference(TESObjectREFR* apRef);

    char pad00[0x18];
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> RefList;
};

void ExtraReflectorRefs::AddReference(TESObjectREFR* apRef)
{
    BSAutoMemContext kContext(0x5e);
    if (apRef)
    {
        if (RefList.Find(apRef->GetHandle()) == -1)
            RefList.Add(apRef->GetHandle());
    }
}
}   // namespace f4m_1400bb700
