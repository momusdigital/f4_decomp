// src/f4staging/f4blk_1400b0000_e_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "Actor.h"
#include "BSTArray_inst.h"

// @f4 0x1400be1b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1400be1b0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The guards watching a reference (layout from the 2019 PC symbols; GuardInfo's field names are reasoned from
// AddGuard's parameter names).
class ExtraGuardedRefData : public BSExtraData
{
public:
    // One guard (0x18 bytes).
    struct GuardInfo
    {
        unsigned int     uiGuardFormID;           // 0x00
        unsigned __int64 iGuardActiveTimeStamp;   // 0x08
        bool             bOldStyleGuardPackage;   // 0x10
    };

    void AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage);

protected:
    // FindGuardByFormIDFunc (see its definition below).
    static bool FUN_1400be580(const GuardInfo& arGuard, const unsigned int& auiFormID);

public:
    BSTArray<GuardInfo, BSTArrayHeapAllocator> Guards;   // 0x18
};

// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline unsigned int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, const K&), const K& arKey)
{
    bool (*pFunc)(const T&, const K&) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.QBuffer())[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

// Adds one uninitialised item at the end and gives its index (the array's inline helper).
template <class T, class A>
inline unsigned int AddOneUninitialized(BSTArray<T, A>& arArray)
{
    BSTArrayAllocatorFunctor<A> allocator(&arArray);
    return arArray.AddUninitialized(allocator, arArray.QAllocSize(), sizeof(T));
}

// ExtraGuardedRefData::FindGuardByFormIDFunc: tells whether this guard is the actor with the given form ID.
// AddGuard's code shows that its body is known where AddGuard is compiled (the form ID stays in a register across
// the calls), so its body is carried here under its address (the shared file placement is reasoned).
bool ExtraGuardedRefData::FUN_1400be580(const GuardInfo& arGuard, const unsigned int& auiFormID)
{
    return arGuard.uiGuardFormID == auiFormID;
}

// src: PC_PDB_2019 0x1400be1b0
void ExtraGuardedRefData::AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage)
{
    MemoryContextScope memoryContext(0x5E);
    unsigned int inumID = apActor->iFormID;
    unsigned int uiIndex = FindIndexInArray(Guards, &FUN_1400be580, inumID);
    if (uiIndex == 0xFFFFFFFF)
        uiIndex = AddOneUninitialized(Guards);
    GuardInfo& rGuard = static_cast<GuardInfo*>(Guards.QBuffer())[uiIndex];
    rGuard.uiGuardFormID = inumID;
    rGuard.iGuardActiveTimeStamp = aiTimestamp;
    rGuard.bOldStyleGuardPackage = abOldStyleGuardPackage;
}
}   // namespace f4m_1400be1b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1400be2b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1400be2b0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The guards watching a reference (layout from the 2019 PC symbols).
class ExtraGuardedRefData : public BSExtraData
{
public:
    // One guard (0x18 bytes); only the form ID is modelled here.
    struct GuardInfo
    {
        unsigned int uiFormID;   // 0x00: the guard actor's form ID
        unsigned int unk04;
        void*        unk08;
        void*        unk10;
    };

    void RemoveGuard(Actor* apActor);

protected:
    // FindGuardByFormIDFunc (see its definition below).
    static bool FUN_1400be580(const GuardInfo& arGuard, const unsigned int& auiFormID);

public:
    BSTArray<GuardInfo, BSTArrayHeapAllocator> Guards;   // 0x18
};


// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, const K&), const K& arKey)
{
    bool (*pFunc)(const T&, const K&) = apFunc;
    int iIndex = -1;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && iIndex == -1; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.QBuffer())[i], arKey))
            iIndex = i;
    }
    return iIndex;
}

// Removes auiCount items at auiIndex by moving the last items into the gap (the array's inline fast removal).
template <class T, class A>
inline void RemoveFastFromArray(BSTArray<T, A>& arArray, unsigned int auiIndex, unsigned int auiCount)
{
    const unsigned int uiTail = arArray.size - auiIndex - auiCount;
    const unsigned int uiMove = uiTail < auiCount ? uiTail : auiCount;
    arArray.MoveItems(arArray.QBuffer(), auiIndex, arArray.size - uiMove, uiMove, sizeof(T));
    arArray.size -= auiCount;
}

// ExtraGuardedRefData::FindGuardByFormIDFunc: tells whether this guard is the actor with the given form ID.
// RemoveGuard's code shows that its body is known where RemoveGuard is compiled (the array's size stays in a register
// across the calls), so its body is carried here under its address (the shared file placement is reasoned).
bool ExtraGuardedRefData::FUN_1400be580(const GuardInfo& arGuard, const unsigned int& auiFormID)
{
    return arGuard.uiFormID == auiFormID;
}

// src: PC_PDB_2019 0x1400be2b0
void ExtraGuardedRefData::RemoveGuard(Actor* apActor)
{
    MemoryContextScope memoryContext(0x5E);
    if (apActor)
    {
        const unsigned int inumID = apActor->iFormID;
        const int iIndex = FindIndexInArray(Guards, &FUN_1400be580, inumID);
        if (iIndex != -1)
            RemoveFastFromArray(Guards, iIndex, 1);
    }
}
}   // namespace f4m_1400be2b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
