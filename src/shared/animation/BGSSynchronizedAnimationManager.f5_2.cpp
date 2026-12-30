// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "shared/BSTArrayIterator.h"
#include "types/TESObjectCELL.h"

// @f4 0x1408100b0  shared/animation/BGSSynchronizedAnimationManager.cpp:907
namespace ns_BGSSynchronizedAnimationInstance_getCharactersAtMarksImpl {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    // src: PC_PDB_2019 (NiPoint3::operator==)
    bool operator==(const NiPoint3& arPt) const { return x == arPt.x && y == arPt.y && z == arPt.z; }
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator begin()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (CharacterData; 0x150 bytes, the element of CurSceneCharactersA)
// src: reasoned names (the mark the character is placed at, its handle and whether it has reached the mark)
struct CharacterData
{
    uint64_t unk00;                                 // 00
    uint64_t unk08;                                 // 08
    uint64_t unk10;                                 // 10
    uint64_t unk18;                                 // 18
    uint64_t unk20;                                 // 20
    uint64_t unk28;                                 // 28
    NiPoint3 MarkPosition;                          // 30
    float InitialMarkMS_m_fScale;                                    // 3c
    uint64_t unk40;                                 // 40
    uint64_t unk48;                                 // 48
    uint64_t unk50;                                 // 50
    uint64_t unk58;                                 // 58
    uint64_t unk60;                                 // 60
    uint64_t unk68;                                 // 68
    uint64_t unk70;                                 // 70
    uint64_t unk78;                                 // 78
    uint64_t unk80;                                 // 80
    uint64_t unk88;                                 // 88
    uint64_t unk90;                                 // 90
    uint64_t unk98;                                 // 98
    uint64_t unka0;                                 // a0
    uint64_t unka8;                                 // a8
    uint64_t unkb0;                                 // b0
    uint64_t unkb8;                                 // b8
    uint64_t unkc0;                                 // c0
    uint64_t unkc8;                                 // c8
    uint64_t unkd0;                                 // d0
    uint64_t unkd8;                                 // d8
    uint64_t unke0;                                 // e0
    uint64_t unke8;                                 // e8
    uint64_t unkf0;                                 // f0
    uint64_t unkf8;                                 // f8
    uint64_t sEventName_pData;                                // 100
    BSPointerHandle<TESObjectREFR> hCharacter;      // 108
    uint32_t unk10c;                                // 10c
    uint64_t DeltaTransformSourceA_pBuffer;                                // 110
    uint64_t unk118;                                // 118
    uint64_t unk120;                                // 120
    uint64_t AnimationName_pData;                                // 128
    uint64_t unk130;                                // 130
    uint64_t unk138;                                // 138
    bool bAtMark;                                   // 140
    uint8_t bLead;                                 // 141
    uint16_t unk142;                                // 142
    uint32_t unk144;                                // 144
    uint64_t unk148;                                // 148
};

// src: PC_PDB_2019 (BGSSynchronizedAnimationInstance; 0xc0 bytes, only the members up to the one used here)
class BGSSynchronizedAnimationInstance
{
public:
    void* transformDeltaEventSink;                  // 00  BSTEventSink<BSTransformDeltaEvent>
    uint32_t uiRefCount;                            // 08  BSIntrusiveRefCounted
    uint32_t unk0c;                                 // 0c
    BSTArray<CharacterData> CurSceneCharactersA;    // 10

private:
    bool getCharactersAtMarksImpl();
};

// src: PC_PDB_2019 0x1408100b0
// Tells whether the scene has no characters or one of them stands exactly on its mark.
bool BGSSynchronizedAnimationInstance::getCharactersAtMarksImpl()
{
    bool bResult = true;
    auto it = CurSceneCharactersA.begin();
    auto itEnd = CurSceneCharactersA.end();
    for (; it != itEnd; ++it)
    {
        CharacterData& rData = *it;
        // Look the character up by its handle; the reference is dropped at the end of the step.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(rData.hCharacter));
        // The character counts when it exists, has reached its mark and stands exactly on it.
        bResult = spref && rData.bAtMark && rData.MarkPosition == spref->location;
        if (bResult)
            break;
    }
    return bResult;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_getCharactersAtMarksImpl
