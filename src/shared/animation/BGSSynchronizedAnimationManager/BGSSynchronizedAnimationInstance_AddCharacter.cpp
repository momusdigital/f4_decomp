#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include <new>
#include <xmmintrin.h>
#include "shared/HandleManager.h"

// src: PC_PDB_2019 0x14080c450 (function name, parameters, locals and the instance layout)

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

// Stand-in: the handle passed by value goes through a copy, as the game's copy constructor makes it do.
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
};
typedef BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// Stand-in: the subgraph identifier of a behaviour graph.
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(struct SubgraphIdentifier* apIdentifier);
struct SubgraphIdentifier
{
    // Q14: the constructor's out-of-line body is called through its address name
    SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }

    uint64_t uiIdentifier;
};

// Stand-in: the transform with the copy the game's code inlines (scale reset, then the rows moved whole).
class NiTransform
{
public:
    // Q14: the copy moves the rows as aligned 16-byte blocks; the unit scale is stored before the translation row
    NiTransform(const NiTransform& arTransform)
    {
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(arTransform.m_Rotate.m_pEntry[0].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(arTransform.m_Rotate.m_pEntry[1].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(arTransform.m_Rotate.m_pEntry[2].m_pt));
        m_fScale = 1.0f;
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&arTransform.m_Translate.x));
    }

    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3c
};
extern const NiTransform NiTransform_IDENTITY;

namespace BGSSynchronizedAnimationManager
{
    struct SceneEventData
    {
        SceneEventData() : Transform(NiTransform_IDENTITY), uiCRC(0) {}

        NiTransform Transform;  // 00
        unsigned int uiCRC;     // 40
        BSFixedString Name;     // 48
    };
}

bool GetSynchronizedEventData(const SubgraphIdentifier& arGraphIdentifier, const BSFixedString& arEventName,
                              BGSSynchronizedAnimationManager::SceneEventData& arSceneData);

template <class First, class Second>
struct BSTTuple
{
    BSTTuple(const First& arFirst, const Second& arSecond) : first(arFirst), second(arSecond) {}

    First first;
    Second second;
};

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

template <unsigned int ALIGN>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase
{
    void* AllocatePage(uint64_t auiSize) { return pScrapHeap->Allocate(auiSize, ALIGN); }
};

template <class T, class Allocator, unsigned int PAGE_COUNT>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PAGE_COUNT];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apPos, const Page* apPage) : pPos(apPos), pPage(apPage) {}
        // Q14: a user copy constructor for the iterator
        const_iterator(const const_iterator& arRhs) : pPos(arRhs.pPos), pPage(arRhs.pPage) {}

        const T* operator->() const { return pPos; }
        bool operator!=(const const_iterator& arRhs) const { return pPos != arRhs.pPos; }
        const_iterator& operator++()
        {
            ++pPos;
            if (reinterpret_cast<const char*>(pPos) >= pPage->cBuffer + sizeof(pPage->cBuffer))
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<const T*>(pPage);
            }
            return *this;
        }

    private:
        const T* pPos;
        const Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    bool empty() const { return uiSize == 0; }

    const_iterator end() const
    {
        const T* pPos = pEnd;
        if (pTail && reinterpret_cast<const char*>(pEnd) >= pTail->cBuffer + sizeof(pTail->cBuffer) && pTail->pNext)
            pPos = reinterpret_cast<const T*>(pTail->pNext);
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const { return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead); }

    void push_back(const T& arItem) { new (AllocateItem()) T(arItem); }

private:
    // Q14: the page set-up split into small inline helpers
    Page* GetFreePage()
    {
        Page* pPage = pFree;
        if (pPage)
            pFree = pPage->pNext;
        else
            pPage = static_cast<Page*>(this->AllocatePage(sizeof(Page)));
        return pPage;
    }
    void AddPage()
    {
        Page* pPage = GetFreePage();
        if (pPage)
        {
            pPage->pNext = 0;
            *ppNext = pPage;
            ppNext = &pPage->pNext;
        }
        else
        {
            pPage = 0;
        }
        pTail = pPage;
        if (!pBegin)
            pBegin = reinterpret_cast<T*>(pPage);
        pEnd = reinterpret_cast<T*>(pPage);
    }
    T* AllocateItem()
    {
        if (!pTail || reinterpret_cast<char*>(pEnd) == pTail->cBuffer + sizeof(pTail->cBuffer))
            AddPage();
        ++uiSize;
        return pEnd++;
    }

private:
    Page* pHead;    // 08
    Page** ppNext;  // 10
    Page* pTail;    // 18
    Page* pFree;    // 20
    T* pEnd;        // 28
    T* pBegin;      // 30
    unsigned int uiSize;  // 38
};

template <int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pHeap;
        char cLocal[SIZE];
    };
};

// Q14: the functor type each allocator grows its array through
template <class Allocator>
struct BSTArrayFunctorType
{
    typedef BSTArrayAllocatorFunctor<Allocator> type;
};
template <>
struct BSTArrayFunctorType<BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
{
    typedef BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor type;
};

template <class T, class Allocator> class BSTArray;
struct CharacterData;
void BSTArray_ConstructItems_CharacterData(BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>* apArray,
                   uint32_t auiStart, uint32_t auiCount, const CharacterData& arItem);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef typename BSTArrayFunctorType<Allocator>::type Functor;

    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems)
        {
            // Q14: the element count is tested, then counted down as a 64-bit value
            uint32_t uiSize = size;
            if (uiSize)
            {
                for (uint64_t uiCount = uiSize; uiCount; --uiCount, ++pItems)
                    pItems->~T();
            }
            this->Deallocate();
            size = 0;
        }
    }

    // Q14: the element read through the allocator's buffer accessor
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void push_back(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(Functor(this), this->iAllocSize, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            BSTArray_ConstructItems_CharacterData(this, uiIndex, 1, arItem);  // Q14: ConstructItems<const T&>, called through its address name
    }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;

    T* data() { return this->bLocal ? reinterpret_cast<T*>(this->cLocal) : static_cast<T*>(this->pHeap); }

    uint32_t find(const T& arItem)
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
        {
            // Q14: the buffer is picked in the loop itself
            const T* pItems = this->bLocal ? reinterpret_cast<const T*>(this->cLocal) : static_cast<const T*>(this->pHeap);
            if (pItems[i] == arItem)
                uiFound = i;
        }
        return uiFound;
    }
    void push_back(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->uiCapacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&data()[uiIndex]) T(arItem);
    }
};

// Stand-in: one behaviour graph root of a reference.
struct BehaviorRoot
{
    BSFixedString Name;            // 00
    BSFixedString Path;            // 08
    SubgraphIdentifier Identifier; // 10
    uint64_t uiUnk18;              // 18
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// Stand-in: TESObjectREFR with the members used here (its own virtual functions are not in the shared headers;
// the Unk slots only place GetBehaviorRoots at its vtable slot).
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void GetBehaviorRoots(bool abFirstPerson, BSScrapArray<BehaviorRoot>& arRoots);  // slot 0x97

    uint64_t uiUnk30, uiUnk38, uiUnk40, uiUnk48, uiUnk50, uiUnk58, uiUnk60, uiUnk68, uiUnk70, uiUnk78;
    uint64_t uiUnk80, uiUnk88, uiUnk90, uiUnk98, uiUnkA0, uiUnkA8, uiUnkB0, uiUnkB8, uiUnkC0, uiUnkC8;
    float fUnkD0;                     // d0
    float fUnkD4;                     // d4
    float fAngleZ;                    // d8
};

class Actor : public TESObjectREFR
{
public:
    bool ShouldBeRagdolled() const;
    bool IsKnockedOut() const;
    void SetRagdollInstant(bool abInstant);
};

template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                arspSmartPointerOut = 0;
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};
class VATS
{
public:
    uint64_t uiUnk00, uiUnk08, uiUnk10, uiUnk18, uiUnk20, uiUnk28, uiUnk30, uiUnk38;
    uint64_t uiUnk40, uiUnk48, uiUnk50, uiUnk58, uiUnk60, uiUnk68, uiUnk70, uiUnk78;
    uint32_t uiUnk80;
    float fTimeMult;  // 84
};
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;  // TESObjectREFR::pPlayerRefr
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;           // the VATS singleton

// Stand-in: the per-character entry of a synchronised scene (0x150 bytes).
struct CharacterData
{
    CharacterData();

    NiTransform Transform;                              // 000
    uint64_t uiUnk040, uiUnk048, uiUnk050, uiUnk058, uiUnk060, uiUnk068, uiUnk070, uiUnk078;
    uint64_t uiUnk080, uiUnk088, uiUnk090, uiUnk098, uiUnk0A0, uiUnk0A8, uiUnk0B0, uiUnk0B8;
    uint64_t uiUnk0C0, uiUnk0C8, uiUnk0D0, uiUnk0D8, uiUnk0E0, uiUnk0E8, uiUnk0F0, uiUnk0F8;
    BSFixedString EventName;                            // 100
    ObjectRefHandle hRefr;                              // 108
    BSTArray<uint32_t, BSTArrayHeapAllocator> UnkA;     // 110
    BSFixedString Unk128;                               // 128
    float fAngleZ;                                      // 130
    uint32_t uiUnk134;
    uint64_t uiUnk138, uiUnk140, uiUnk148;
};

// Q14: the write lock held for a scope
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

private:
    BSReadWriteLock* pLock;
};

typedef BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData> IdentifierAndScene;

class BGSSynchronizedAnimationInstance
{
public:
    bool AddCharacter(ObjectRefHandle ahRefr, const BSFixedString& arEventName);

    uint64_t uiUnk00;                                                                     // 00
    uint32_t uiRefCount;                                                                  // 08
    BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> CurSceneCharactersA;  // 10
    BSTSmallArray<ObjectRefHandle, 2> AllSceneCharactersA;                                // 28
    BSReadWriteLock CharacterALock;                                                       // 40
    CharacterData* pLeadCharacter;                                                        // 48
    NiTransform LeadOffsetMS;                                                             // 50
    float fSceneLocalTimeOffset;                                                          // 90
    float fTotalSyncTime;                                                                 // 94
    uint32_t uiFramesSinceProcessed;                                                      // 98
    uint32_t uiNumCharactersInScene;                                                      // 9c
};

// src: PC_PDB_2019 0x14080c450
bool BGSSynchronizedAnimationInstance::AddCharacter(ObjectRefHandle ahRefr, const BSFixedString& arEventName)
{
    NiPointer<TESObjectREFR> spcharRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRefr, spcharRef);
    // Q14: one result variable, set before the reference test, for the shared exit
    bool bResult = true;
    if (spcharRef)
    {
        Actor* pActor = spcharRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spcharRef)) : 0;
        if (pActor)
        {
            if (!pActor->ShouldBeRagdolled() && !pActor->IsKnockedOut())
            {
                bResult = true;
                if (pActor == TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_VATS->fTimeMult != 0.0f)
                    bResult = false;
            }
            else
            {
                bResult = false;
            }
            pActor->SetRagdollInstant(true);
            if (bResult)
            {
                BSScrapArray<BehaviorRoot> behaviorRootA(5);
                if (pActor == TESObjectREFR_pPlayerRefr)
                    spcharRef->GetBehaviorRoots(true, behaviorRootA);
                spcharRef->GetBehaviorRoots(false, behaviorRootA);

                BGSSynchronizedAnimationManager::SceneEventData sceneData;
                BSTObjectArena<IdentifierAndScene, BSTObjectArenaScrapAlignAlloc<16>, 32> identifierAndSceneA;
                for (uint32_t i = 0; i < behaviorRootA.size; ++i)
                {
                    if (GetSynchronizedEventData(behaviorRootA[i].Identifier, arEventName, sceneData))
                    {
                        identifierAndSceneA.push_back(IdentifierAndScene(behaviorRootA[i].Identifier, sceneData));
                        break;
                    }
                }

                CharacterData charData;
                charData.EventName = arEventName;
                charData.hRefr.iBits = ahRefr.iBits;
                charData.fAngleZ = spcharRef->fAngleZ;
                SubgraphIdentifier foundGraphIdentifier;
                bResult = !identifierAndSceneA.empty();
                for (BSTObjectArena<IdentifierAndScene, BSTObjectArenaScrapAlignAlloc<16>, 32>::const_iterator it =
                         identifierAndSceneA.begin();
                     it != identifierAndSceneA.end(); ++it)
                {
                    BSAutoWriteLock kLock(CharacterALock);
                    charData.Transform = it->second.Transform;
                    foundGraphIdentifier = it->first;
                    if (it != identifierAndSceneA.begin())
                        ++uiNumCharactersInScene;
                }
                CurSceneCharactersA.push_back(charData);
                if (AllSceneCharactersA.find(ahRefr) == 0xFFFFFFFF)
                    AllSceneCharactersA.push_back(ahRefr);
            }
        }
        else
        {
            bResult = false;
        }
    }
    return bResult;
}
