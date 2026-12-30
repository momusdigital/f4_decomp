// src/f4staging/f4blk_1400a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400a1cb0
namespace f4m_1400a1cb0 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class NiNode;

class NiCollisionObject;

// Only the parts of the scene graph classes this function reads.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();                  // name is a guess

    unsigned int uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

struct NiPoint4 { float x, y, z, w; };   // field names are guesses
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint64_t uiUnknownB0;   // m_kWorldBound (NiBound), layout unknown
    uint64_t uiUnknownB8;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return usCount; }
    T& GetAt(unsigned int uiIndex) { return pItems[uiIndex]; }

    T* pItems;
    unsigned short usCapacity;
    unsigned short usCount;
    unsigned short usFilled;
    unsigned short usGrowStep;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    iterator end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t AddN(const T& arItem, uint32_t auiCount)
    {
        uint32_t uiOldSize = size;
        if (!SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, size + auiCount, sizeof(T)))
            return 0xFFFFFFFF;
        ConstructItems<const T&>(size, auiCount, arItem);
        size += auiCount;
        return uiOldSize;
    }

private:
    template <class Arg>
    void ConstructItems(uint32_t auiStart, uint32_t auiCount, Arg aArg)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            new (pItem) T(aArg);
    }
};

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;   // name is a guess
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page;

    template <class ArrayAllocator>
    bool CopyTo(BSTArray<T, ArrayAllocator>& arArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: RTTI (class ExtraFXPickNodes, 0x78 bytes from its allocation); array names are guesses
class ExtraFXPickNodes : public BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }

    ExtraFXPickNodes();

    BSTArray<NiAVObject*, BSTArrayHeapAllocator> NodesA;
    BSTArray<bool, BSTArrayHeapAllocator> FlagsA;
    BSTArray<float, BSTArrayHeapAllocator> ValuesA;
    BSTArray<float, BSTArrayHeapAllocator> OffsetsA;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;    // name is a guess
    BSExtraData** ppTail;  // name is a guess
    void* pPresence;       // name is a guess
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock
{
public:
    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char aeType);
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetFXPickNodes(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>* apNodes);

    uint32_t uiRefCount;   // BSIntrusiveRefCounted
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x1400a1cb0
void ExtraDataList::SetFXPickNodes(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>* apNodes)
{
    RemoveExtra(0xcc);
    if (apNodes) {
        ExtraFXPickNodes* pExtra = new ExtraFXPickNodes;
        AddExtra(pExtra);
        apNodes->CopyTo(pExtra->NodesA);
        pExtra->FlagsA.AddN(false, apNodes->Size);
        pExtra->ValuesA.AddN(0.0f, apNodes->Size);
        pExtra->OffsetsA.AddN(256.0f, apNodes->Size);

        uint32_t uiIndex = 0;
        BSTArray<NiAVObject*, BSTArrayHeapAllocator>& nodes = pExtra->NodesA;
        for (BSTArray<NiAVObject*, BSTArrayHeapAllocator>::iterator it = nodes.begin(), itEnd = nodes.end(); it != itEnd; ++it, ++uiIndex) {
            NiAVObject* pNode = *it;
            if (pNode->IsNode()) {
                NiNode* pAsNode = pNode->IsNode();
                if (pAsNode->m_kChildren.GetSize() > 0) {
                    NiAVObject* pChild = pAsNode->m_kChildren.GetAt(0);
                    if (pChild) {
                        float fOffset = pChild->m_kLocal.m_Translate.y - pNode->m_kLocal.m_Translate.y;
                        if (fOffset > 0.0f)
                            pExtra->OffsetsA[uiIndex] = fOffset;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1400a1cb0
