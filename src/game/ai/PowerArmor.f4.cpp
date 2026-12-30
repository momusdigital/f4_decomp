// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "AITimer.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "NiRefObject.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSTIteratorBase.h"
#include "shared/NiTFlags.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSTArrayIterator.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BGSEquipIndex.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "AIProcess.h"
#include "TESObjectREFR.h"
#include "types/TBO_InstanceData.h"
#include "types/BaseExtraList.h"
#include "types/BGSBipedObjectForm.h"
#include "types/NiNode.h"
#include "types/TaskQueueInterface.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSEquipSlot.h"
#include "types/TESContainer.h"
#include "types/INSTANCE_FILTER.h"
#include "types/BGSKeyword.h"
#include "types/TESConditionItem.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"
#include "types/CastPowerItem.h"
#include "types/BGSListForm.h"
#include "types/CombatController.h"
#include "types/ContainerItemExtra.h"
#include "types/TESRace.h"
#include "types/ActorPackageData.h"
#include "types/BGSAttackData.h"
#include "types/TESObjectCELL.h"
#include "enums/RESET_3D_FLAGS.h"

// @f4 0x1409cb1f0  game/ai/PowerArmor.cpp:1132
namespace ns_PowerArmor_OccupiedFurnitureIsPowerArmor {
// src: PC_PDB_2019 0x1409cb1f0
extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct Handle {
    unsigned id;
    Handle() : id(BSUntypedPointerHandle_21_5_hNull) {}
    Handle(const Handle& other) : id(other.id) {}
};
struct Process { Handle AIProcess_GetOccupiedFurniture(); };
class Actor { public: char actorState[0x300]; Process* process; };
struct Form { virtual ~Form(); char formState[24]; };
struct NiRefObject {
    virtual ~NiRefObject(); virtual void DeleteThis();
    volatile long count;
    void Release() { if ((_InterlockedDecrement(&count)&1023)==0) DeleteThis(); }
};
struct TESObjectREFR { virtual ~TESObjectREFR(); virtual bool HasKeyword(void*, unsigned); };
struct Furniture : Form, NiRefObject { char referenceState[32]; TESObjectREFR keywords; };
struct FurniturePtr {
    Furniture* value;
    ~FurniturePtr() { if (value) value->Release(); }
};
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle*,Furniture**);
void* PowerArmor_GetFurnitureKeyword();
namespace PowerArmor {
bool OccupiedFurnitureIsPowerArmor(Actor& arActor) {
    Handle curFur(arActor.process ? Handle(arActor.process->AIProcess_GetOccupiedFurniture()) : Handle());
    Furniture* spfurptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&curFur,&spfurptr);
    FurniturePtr furniture = {spfurptr};
    if (furniture.value) {
        void* keyword = PowerArmor_GetFurnitureKeyword();
        if (furniture.value->keywords.HasKeyword(keyword,0)) return true;
    }
    return false;
}
}
}   // namespace ns_PowerArmor_OccupiedFurnitureIsPowerArmor

// @f4 0x1409cb3f0  game/ai/PowerArmor.cpp:531
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerArmor_GetPowerArmorArmorObject {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


class BGSKeyword;
class TBO_InstanceData;
class TESObjectARMO;
class TESNPC;
class BGSOutfit;

BGSKeyword* PowerArmor_GetFrameKeyword();

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    void push_back(const T& arItem)
    {
        uint32_t uiIndex = this->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// Range-for over a pointer array.  src: PC_PDB_2019 (BSTArray iterator)
template <class T> struct ArrayIterator
{
    ArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    ArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const ArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T> inline ArrayIterator<T> begin(BSScrapArray<T>& arArray)
{
    return ArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}
template <class T> inline ArrayIterator<T> end(BSScrapArray<T>& arArray)
{
    return ArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// The form list of one form type.  src: PC_PDB_2019 (BSTArray<TESForm*>)
struct FormArray
{
    TESForm** data;
    uint32_t capacity;
    uint32_t uiPad0C;
    uint32_t size;
};

inline ArrayIterator<TESForm*> begin(FormArray& arArray) { return ArrayIterator<TESForm*>(arArray.size == 0 ? 0 : arArray.data); }
inline ArrayIterator<TESForm*> end(FormArray& arArray) { return ArrayIterator<TESForm*>(arArray.size == 0 ? 0 : arArray.data + arArray.size); }

// src: PC_PDB_2019 (TESDataHandler::formArrays)
class TESDataHandler
{
public:
    void* unk00[0x64];
    FormArray kArmorForms;
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 (IKeywordFormBase, slot 1)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// The keyword part of an armor.  src: PC_PDB_2019 (TESObjectARMO, BGSKeywordForm at 0x208)
struct ArmorKeywordView : public TESForm
{
    void* unk20[0x3d];
    void* pKeywordForm;   // BGSKeywordForm
    BGSKeywordForm kKeywords;
};

// The reference's virtual slots past TESForm's.  src: PC_PDB_2019 (TESObjectREFR vtable)
class ReferenceVirtuals : public Actor
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
};

// src: PC_PDB_2019 (TESNPC)
struct TESNPC
{
    void* unk00[0x56];
    BGSOutfit* pDefOutfit;
};

inline BGSOutfit* GetDefaultOutfit(TESNPC* apNPC)
{
    if (apNPC)
        return apNPC->pDefOutfit;
    return 0;
}

uint32_t TESObjectREFR_GetKeywordItemCount(const TESObjectREFR* apRef, BGSKeyword* apKeyword, ENUM_FORM_ID aeFormType, bool abUseMerged, BSScrapArray<TESForm*>* apForms);
TESNPC* Actor_GetNPC(const Actor* apActor);

// The functor that looks for the frame the actor stands in.  src: PC_PDB_2019 (lambda of GetPowerArmorArmorObject)
struct ArmorFindFunctor
{
    ArmorFindFunctor(Actor& arActor, TESObjectARMO*& arpReturnArmor, bool& arbFoundFrame) : rActor(arActor), rpReturnArmor(arpReturnArmor), rbFoundFrame(arbFoundFrame) {}

    Actor& rActor;
    TESObjectARMO*& rpReturnArmor;
    bool& rbFoundFrame;
};

// The functor that looks for the outfit's frame keyword.  src: PC_PDB_2019 (lambda of GetPowerArmorArmorObject)
struct OutfitKeywordFunctor
{
    BGSOutfit*& rpOutfit;
    bool& rbFoundFrame;
    TESObjectARMO*& rpReturnArmor;
    TESObjectARMO*& rpArmor;
};

BSContainer::ForEachResult BSTArray_TESObjectARMO_BSScrapArrayAllocator_ForEach_lambda_0b2b5b05(const BSScrapArray<TESObjectARMO*>* apArray, const ArmorFindFunctor& arFunctor);
void BGSKeywordForm_ForEachKeyword_lambda_0eff4c80(const void* apKeywordForm, const OutfitKeywordFunctor& arFunctor);

namespace PowerArmor
{
TESObjectARMO* GetDefaultFrame();
bool QActorInPowerArmor(const Actor& arActor);

// src: PC_PDB_2019 0x1409cb3f0
TESObjectARMO* GetPowerArmorArmorObject(Actor& arForActor, bool abIgnoreInArmor)
{
    TESObjectARMO* preturnArmor = GetDefaultFrame();
    if (!abIgnoreInArmor && QActorInPowerArmor(arForActor))
    {
        BSScrapArray<TESForm*> framesA(1);
        TESObjectREFR_GetKeywordItemCount(&arForActor, PowerArmor_GetFrameKeyword(), ARMO_ID, false, &framesA);
        if (framesA.size > 0)
        {
            TESForm* pframe = framesA[0];
            preturnArmor = pframe && pframe->cFormType == 0x1d ? reinterpret_cast<TESObjectARMO*>(pframe) : 0;
        }
    }
    else
    {
        BSScrapArray<TESObjectARMO*> framesA(5);
        for (TESForm* pform : static_cast<TESDataHandler*>(BSTSingletonSDMBase_pinstanceS_TESDataHandler)->kArmorForms)
        {
            ArmorKeywordView* parmor = static_cast<ArmorKeywordView*>(pform);
            if (parmor && parmor->kKeywords.HasKeyword(PowerArmor_GetFrameKeyword(), 0))
                framesA.push_back(reinterpret_cast<TESObjectARMO*>(parmor));
        }

        bool bfoundFrame = false;
        BSTArray_TESObjectARMO_BSScrapArrayAllocator_ForEach_lambda_0b2b5b05(&framesA, ArmorFindFunctor(arForActor, preturnArmor, bfoundFrame));
        if (!bfoundFrame && !static_cast<ReferenceVirtuals&>(arForActor).Get3D())
        {
            BGSOutfit* poutfit = GetDefaultOutfit(Actor_GetNPC(&arForActor));
            if (poutfit)
            {
                for (TESObjectARMO* parmor : framesA)
                {
                    OutfitKeywordFunctor kOutfit = { poutfit, bfoundFrame, preturnArmor, parmor };
                    BGSKeywordForm_ForEachKeyword_lambda_0eff4c80(&reinterpret_cast<ArmorKeywordView*>(parmor)->pKeywordForm, kOutfit);
                    if (bfoundFrame)
                        break;
                }
            }
        }
    }
    return preturnArmor;
}
}
}   // namespace ns_PowerArmor_GetPowerArmorArmorObject
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409cb8b0  game/ai/PowerArmor.cpp:1467
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerArmor_ReEquipArmor {
#define BSTARRAY_SPECIAL_MEMBERS

class Actor;
class BGSInventoryList;
class TBO_InstanceData;
class TESBoundObject;
class TESObjectARMO;
class TESObjectREFR;

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
    POTYPE_NONE = 0
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}


// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Holds a lock for writing for its scope.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pPtr = apObject;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


class ExtraDataList
{
public:
    ~ExtraDataList();
    void SetUniqueID(unsigned short ausID, unsigned int auiOwner);

    // src: reasoned name (removes one kind of extra data under the list's write lock)
    void RemoveExtra(unsigned char aeType)
    {
        BSAutoWriteLock lock(&extraRWLock);
        extraData.RemoveExtra(aeType);
    }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    volatile long uiRefCount;      // 0x00
    BaseExtraList extraData;       // 0x08
    BSReadWriteLock extraRWLock;   // 0x20
};

// src: PC_PDB_2019 (TBO_InstanceData: virtual destructor, then the intrusive count)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;   // 0x08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                   // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// The inline part of a small array's allocator: capacity, a flag for the local buffer, and the buffer or heap pointer.
class BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocatorCore() : uiCapacity(0), bLocal(1) {}
    void Deallocate();

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;        // 0x00, top bit
    union
    {
        void* pHeap;                // 0x08
        unsigned int uiLocal[4];
    };
};

template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? uiLocal : pHeap; }
    bool HasBuffer() const { return bLocal || pHeap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    ~BSTArray()
    {
        if (this->HasBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem)
    {
        Functor functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->uiCapacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            ::new (&static_cast<T*>(this->QBuffer())[uiIndex]) T(arItem);
        return uiIndex;
    }
};

// A reference handle: returned through memory, so it has its own copy.
class ObjectRefHandle
{
public:
    ObjectRefHandle() : uiHandle(0) {}
    ObjectRefHandle(const ObjectRefHandle& arOther) : uiHandle(arOther.uiHandle) {}

    unsigned int uiHandle;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SHOULD_EQUIP = 0x4
        };
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
    };

    class FindEquippedStackFunctor : public StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const Stack& arStack);
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;

        bool bShouldSplitStacks;              // 0x08
        bool bTransferEquippedToSplitStack;   // 0x09
    };

    class SetFlagFunctor : public StackDataWriteFunctor
    {
    public:
        SetFlagFunctor(Stack::Flag aeFlag, bool abSetting) : eFlag(aeFlag), bSetting(abSetting) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);

        Stack::Flag eFlag;   // 0x10
        bool bSetting;       // 0x14
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x00
    Stack* spStackData;        // 0x08
};

class BGSInventoryList
{
public:
    unsigned char unk00[0x58];
    BGSInventoryItem* pData;     // 0x58, the item array's buffer
    unsigned int uiCapacity;     // 0x60
    unsigned int uiPad64;        // 0x64
    unsigned int uiSize;         // 0x68
    unsigned int uiPad6c;        // 0x6c
    float fCachedWeight;         // 0x70
    unsigned int hOwner;         // 0x74
    BSReadWriteLock RWLock;      // 0x78
};

// src: PC_PDB_2019 (BSTArray iterator)
struct InventoryItemIterator
{
    InventoryItemIterator(BGSInventoryItem* apItem) : pItem(apItem) {}
    InventoryItemIterator(const InventoryItemIterator& arOther) : pItem(arOther.pItem) {}
    BGSInventoryItem& operator*() const { return *pItem; }
    InventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const InventoryItemIterator& arOther) const { return pItem != arOther.pItem; }

    BGSInventoryItem* pItem;
};

class TESObjectREFR
{
public:
    // src: PC_PDB_2019 (TESObjectREFR::RemoveItemData, 0x48 bytes)
    struct RemoveItemData
    {
        RemoveItemData(TESBoundObject* apObject, int aiNumber) :
            pObject(apObject), iNumber(aiNumber), eReason(0), pOtherContainer(0), pDropLoc(0), pRotate(0)
        {
        }

        BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16> > StackIDsA;   // 0x00
        TESBoundObject* pObject;                                            // 0x20
        int iNumber;                                                        // 0x28
        int eReason;                                                        // 0x2c
        TESObjectREFR* pOtherContainer;                                     // 0x30
        const void* pDropLoc;                                               // 0x38
        const void* pRotate;                                                // 0x40
    };

    // The list walk's adapter for a plain container: the scratch item and the caller's functor.
    template <class F>
    struct ContainerItemFunctor
    {
        ContainerItemFunctor(BGSInventoryItem& aItem, F& aFunctor) : arItem(aItem), arFunctor(aFunctor) {}

        BGSInventoryItem& arItem;
        F& arFunctor;
    };

    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLocked);   // slot 114 (+0x390)

    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apOther);
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare,
                                               BGSInventoryItem::StackDataWriteFunctor& arWrite,
                                               bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*), bool abAlwaysContinue);
    TESContainer* HasContainer();   // the base object's container, if it has one

    // Calls the functor on each inventory item: the list under its read lock, or else the base container's objects.
    template <class F>
    __forceinline void ForEachInventoryItem(F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock lock(&pList->RWLock);
            InventoryItemIterator kIter(pList->uiSize == 0 ? 0 : pList->pData);
            InventoryItemIterator kEnd(pList->uiSize == 0 ? 0 : pList->pData + pList->uiSize);
            for (; kIter != kEnd; ++kIter)
            {
                if (arFunctor(*kIter) != BSContainer::CONTINUE)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = HasContainer();
            if (pContainer)
            {
                TESContainer_ForEachContainerObject_lambda_50683bdc(pContainer, ContainerItemFunctor<F>(BGSInventoryItem::GetScratchItem(), arFunctor));
            }
        }
    }

    unsigned char unk008[0xf0];
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;   // 0x100
};

class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags,
                    PACKAGE_OBJECT_TYPE& aeOut) const;
};

class ActorEquipManager
{
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
                     const BGSEquipSlot* apSlot, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow,
                     bool abLocked);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;   // the equip manager singleton

// The inventory walk's closure: the wearer.
struct ReEquipArmorItemFunctor
{
    ReEquipArmorItemFunctor(Actor& aWearer) : arWearer(aWearer) {}
    BSContainer::ForEachResult PowerArmor_lambda_6471e187_operator_call(const BGSInventoryItem& arItem) const;   // the original lambda's body
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return PowerArmor_lambda_6471e187_operator_call(arItem); }

    Actor& arWearer;
};

void TESContainer_ForEachContainerObject_lambda_50683bdc(TESContainer* apContainer, const TESObjectREFR::ContainerItemFunctor<ReEquipArmorItemFunctor>& arFunctor);
bool CompareObjectFormTypes(TESBoundObject* apObject, TESBoundObject* apOther);   // compares two objects' form types

namespace PowerArmor
{
TESObjectARMO* GetPowerArmorArmorObject(Actor& arWearer, bool abSecond);
const ExtraDataList* GetInventoryObjectFirstStackExtra(TESObjectREFR& arRefr, TESBoundObject& arObject);
void ReEquipArmor(Actor& arWearer);
}

class TESBoundObject
{
};

class TESObjectARMO : public TESBoundObject
{
};

// src: PC_PDB_2019 0x1409cb8b0
void PowerArmor::ReEquipArmor(Actor& arWearer)
{
    TESObjectARMO* pArmor = GetPowerArmorArmorObject(arWearer, false);
    PACKAGE_OBJECT_TYPE eout;
    if (arWearer.HasObjects(pArmor, POTYPE_NONE, 1, 0, eout))
    {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = const_cast<ExtraDataList*>(GetInventoryObjectFirstStackExtra(arWearer, *pArmor));
        TESObjectREFR::RemoveItemData data(pArmor, 1);
        data.StackIDsA.Add(0);
        arWearer.RemoveItem(data);
        pArmor = GetPowerArmorArmorObject(arWearer, true);
        spExtra->SetUniqueID(0, 0);
        arWearer.AddInventoryItem(pArmor, spExtra, 1, 0, 0, 0);
        BGSInventoryItem::FindEquippedStackFunctor findEquippedStack;
        BGSInventoryItem::SetFlagFunctor setShouldEquip(BGSInventoryItem::Stack::INV_SHOULD_EQUIP, true);
        arWearer.FindAndWriteStackDataForInventoryItem(pArmor, findEquippedStack, setShouldEquip, CompareObjectFormTypes, true);
        {
            BGSObjectInstance instance(reinterpret_cast<TESForm*>(pArmor), 0);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(&arWearer, instance, 0, 1, 0, false, false, true, false, false);
        }
        arWearer.SetEquipStateLocked(pArmor, true);
        arWearer.ForEachInventoryItem(ReEquipArmorItemFunctor(arWearer));
    }
    else
    {
        arWearer.spExtraList->RemoveExtra(0xbb);
    }
}
}   // namespace ns_PowerArmor_ReEquipArmor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409cbc40  game/ai/PowerArmor.cpp:1569
namespace ns_PowerArmor_FireFusionCore {
class ActorValueInfo;
class AlchemyItem;
class TESAmmo;

class BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() const { return _InterlockedDecrement(&lRefCount); }

    mutable volatile long lRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }

    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData = 0)
        : BGSObjectInstance(apObject, apInstanceData)
    {}
};


class ActorValueOwner
{
public:
    enum Modifier
    {
        kDamage = 2
    };

    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arValue) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arValue) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arValue) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arValue, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arValue, float afAmount);
    virtual void ModActorValue(Modifier aeModifier, const ActorValueInfo& arValue, float afAmount);
};

class TESObjectREFR : public TESForm
{
public:
    char pad020[0x58 - sizeof(TESForm)];
    ActorValueOwner ValueOwner;
};

class TESObjectWEAP : public TESForm
{
public:
    static void Fire(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESObjectREFR* apShooter,
                     BGSEquipIndex aEquipIndex, TESAmmo* apAmmo, AlchemyItem* apPoison);

    char pad020[0x200 - sizeof(TESForm)];
    TESAmmo* pAmmo;
};

class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
};

class ActorEquipManager
{
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiEquipIndex,
                     unsigned int auiCount, const BGSEquipSlot* apSlot, bool abQueue, bool abForce,
                     bool abPlaySounds, bool abApplyNow, bool abLocked);
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiCount,
                       const BGSEquipSlot* apSlot, unsigned int auiEquipIndex, bool abQueue, bool abForce,
                       bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apReplacementSlot);
};

class ActorValue
{
public:
    char pad000[0x190];
    ActorValueInfo* pPowerArmorBattery;
};


extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

namespace FusionCoreEjected
{
    void NotifyOfFusionCoreEjected();
}

namespace PowerArmor
{
    TESObjectWEAP* GetFusionCoreLaunchWeapon();
}

// src: PC_PDB_2019 0x1409cbc40
namespace PowerArmor
{
    void FireFusionCore(Actor& arWearer)
    {
        TESObjectWEAP* pWeapon = GetFusionCoreLaunchWeapon();
        if (!pWeapon)
            return;

        TESAmmo* pAmmo = pWeapon->pAmmo;
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(&arWearer, BGSObjectInstanceT<TESObjectWEAP>(pWeapon),
                                  0, 1, 0, false, false, false, false, false);
        TESObjectWEAP::Fire(BGSObjectInstanceT<TESObjectWEAP>(pWeapon), &arWearer,
                            arWearer.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(pWeapon)),
                            pAmmo, 0);

        const ActorValueInfo& rBattery = *BSTSingletonImplicit<ActorValue>::QInstance().pPowerArmorBattery;
        const ActorValueInfo& rDamageValue = *BSTSingletonImplicit<ActorValue>::QInstance().pPowerArmorBattery;
        arWearer.ValueOwner.ModActorValue(ActorValueOwner::kDamage, rDamageValue,
                                         -arWearer.ValueOwner.GetActorValue(rBattery));

        BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(&arWearer, BGSObjectInstanceT<TESObjectWEAP>(pWeapon),
                                    1, 0, static_cast<unsigned int>(-1), false, false, false, false, 0);
        FusionCoreEjected::NotifyOfFusionCoreEjected();
    }
}
}   // namespace ns_PowerArmor_FireFusionCore

// @f4 0x1409cc290  game/ai/PowerArmor.cpp:1765
namespace ns_PowerArmor_HandleItemTransfer {
class TESObjectREFR;

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}


// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class ExtraDataList
{
public:
    ~ExtraDataList();
    bool IsBroken() const;
    BSExtraData* GetByType(unsigned char aucType);
    BSExtraData* AddExtra(BSExtraData* apExtra);

    void IncRef() const { _InterlockedIncrement(&uiRefCount); }
    long DecRef() const { return _InterlockedDecrement(&uiRefCount); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    mutable volatile long uiRefCount;   // 0x00
};

// src: reasoned names (form type values)
enum
{
    ARMO_ID = 0x1d
};

// Slot 1 is the keyword test.  src: PC_PDB_2019 (class name), reasoned member name
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};


class TESBoundObject : public TESForm
{
};

class TESObjectARMO : public TESBoundObject
{
public:
    unsigned char unk020[0x1f0];
    IKeywordFormBase Keywords;   // 0x210
};


BGSBipedObjectForm* BGSBipedObjectForm_GetFormAsBipedObject(TESForm* apForm);   // BGSBipedObjectForm::GetFormAsBipedObject
BGSKeyword* PowerArmor_GetArmorKeyword();                           // PowerArmor::GetFrameKeyword


// Only the layout and the walk ends of the engine's array.
template <class T>
class BSTArray
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // 0x10
    unsigned int uiPad14;
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x00
    void* spStackData;         // 0x08
};

// A plain forward iterator over the inventory list's items.
class BGSInventoryItemIterator
{
public:
    explicit BGSInventoryItemIterator(BGSInventoryItem* apItem) : pItem(apItem) {}
    BGSInventoryItem& operator*() const { return *pItem; }
    BGSInventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BGSInventoryItemIterator& arOther) const { return pItem != arOther.pItem; }

    BGSInventoryItem* pItem;
};

class BGSInventoryList
{
public:
    unsigned char unk00[0x58];
    BGSInventoryItem* pData;     // 0x58, the item array's buffer
    unsigned int uiCapacity;     // 0x60
    unsigned int uiPad64;        // 0x64
    unsigned int uiSize;         // 0x68
    unsigned int uiPad6c;        // 0x6c
    float fCachedWeight;         // 0x70
    unsigned int hOwner;         // 0x74
    BSReadWriteLock RWLock;      // 0x78
};

class TESObjectREFR
{
public:
    // The list walk's adapter for a plain container: the scratch item and the caller's functor.
    template <class F>
    struct ContainerItemFunctor
    {
        ContainerItemFunctor(BGSInventoryItem& aItem, F& aFunctor) : arItem(aItem), arFunctor(aFunctor) {}

        BGSInventoryItem& arItem;
        F& arFunctor;
    };

    TESContainer* HasContainer();   // TESObjectREFR::HasContainer

    // Calls the functor on each inventory item: the list under its read lock, or else the base container's objects.
    template <class F>
    __forceinline void ForEachInventoryItem(F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock lock(&pList->RWLock);
            BGSInventoryItemIterator it(pList->uiSize == 0 ? 0 : pList->pData);
            BGSInventoryItemIterator itEnd(pList->uiSize == 0 ? 0 : pList->pData + pList->uiSize);
            for (; it != itEnd; ++it)
            {
                if (arFunctor(*it) != BSContainer::CONTINUE)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = HasContainer();
            if (pContainer)
            {
                TESContainer_ForEachContainerObject_lambda_99958991(pContainer, ContainerItemFunctor<F>(BGSInventoryItem::GetScratchItem(), arFunctor));
            }
        }
    }

    bool IsFurniture() const;
    NiNode* Get3D() const;   // a virtual in the game (slot 140)

    unsigned char unk000[0xe0];
    TESBoundObject* pLoadedData;                  // 0xe0
    unsigned char unk0e8[0x10];
    BGSInventoryList* pInventoryList;   // 0xf8
    ExtraDataList* pExtraList;          // 0x100
};

// The data handler's list of the forms of one type.
class TESDataHandler
{
public:
    unsigned char unk000[0xdd0];
    BSTArray<TESForm*> Forms;    // 0xdd0, the forms of the type this function walks
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler singleton

class TaskQueueInterface
{
public:
    void QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR* apFurniture, bool abFlag, BGSInventoryItem* apItem, bool abAddedFusionCore,
                                             bool abFlag2);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

namespace
{
void MoveItemToPlayerInventory(TESObjectREFR& arFurniture, TESBoundObject& arObject, unsigned int auiStackID);
}

// The form walk's closure (the original is a lambda; its body is at 0x1409d3700).
struct AttachItemFunctor
{
    AttachItemFunctor(TESBoundObject& aItem, TESObjectREFR& aFurniture, bool& aFound, bool& aFromContainer, bool& aAttaches,
                      bool& aAddedFusionCore) :
        arItem(aItem), arArmorFurniture(aFurniture), bfound(aFound), abFromContainer(aFromContainer),
        battachesToArmor(aAttaches), baddedFusionCore(aAddedFusionCore)
    {
    }
    BSContainer::ForEachResult PowerArmor_lambda_14c69e20_operator_call(TESForm* apForm) const;

    TESBoundObject& arItem;
    TESObjectREFR& arArmorFurniture;
    bool& bfound;
    bool& abFromContainer;
    bool& battachesToArmor;
    bool& baddedFusionCore;
};

// What the form walk's closure works with; only what its body reads.
class BGSObjectInstanceExtra;

namespace BGSMod
{
namespace Attachment
{
class Mod
{
public:
    bool TryAttach3DRecurse(NiNode* apRoot, const char* apName, const TBO_InstanceData* apData) const;

    unsigned char unk000[0xc2];
    unsigned char cTargetFormType;   // 0xc2
};
}
}

class BGSObjectInstanceExtra
{
public:
    BGSObjectInstanceExtra();
    static void* operator new(size_t auiSize);
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucIndex);
    void AddMod(const BGSMod::Attachment::Mod& arMod, unsigned char aucIndex, unsigned char aucRank, bool abFlag);
};

// A recipe: the items it needs and the form it makes.
class BGSConstructibleObject : public TESForm
{
public:
    struct Component
    {
        TESForm* pForm;         // 0x00
        unsigned int uiCount;   // 0x08
    };

    unsigned char unk020[0x30];
    BSTArray<Component>* pRequiredItems;   // 0x50
    TESConditionItem* Conditions_pHead;
    TESForm* pCreatedItem;                 // 0x60
};

// The mods one walk collects.
struct CollectedMods
{
    CollectedMods() : uiCount(0) {}

    BGSMod::Attachment::Mod* apMods[8];
    unsigned int uiCount;
};

// src: reasoned names (the extra data type of BGSObjectInstanceExtra; the form types of a recipe and of an object mod)
enum
{
    EXTRA_OBJECT_INSTANCE = 0x35,
    COBJ_ID = 0x8f,
    OMOD_ID = 0x90
};

// src: reasoned name (the scene graph update the body ends with)
void UpdateNode(NiNode* apNode);

// The inner walks the closure's body runs: other functions of the game's file, declared here by what they are given
// rather than with the closures the game passes them.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(BGSObjectInstanceExtra* apExtra, BGSConstructibleObject*& arpRecipe, CollectedMods& arMods);
void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f(TESObjectREFR& arRef, BGSMod::Attachment::Mod*& arpMod, bool& arbAttaches);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(BGSObjectInstanceExtra* apExtra, BGSMod::Attachment::Mod*& arpMod, TESBoundObject& arItem, bool& arbAddedFusionCore,
                   TESObjectREFR& arRef, bool& arbAdd, CollectedMods& arMods);
BSContainer::ForEachResult PowerArmor_lambda_c8558838_operator_call(NiNode*& arpRoot, BGSMod::Attachment::Mod* apMod);

namespace PowerArmor
{
bool IsPowerArmorBattery(const TESBoundObject* apObject);
}

// The closure's body: when the form is the recipe that turns the item into an object mod, takes that mod off the
// furniture's armor (the item is leaving) or puts it on (the item is arriving). The game compiles it in the same file
// as its caller, and the caller depends on the body being visible. It follows the game's function but is not checked
// byte for byte here.
BSContainer::ForEachResult AttachItemFunctor::PowerArmor_lambda_14c69e20_operator_call(TESForm* apForm) const
{
    if (apForm && apForm->cFormType == COBJ_ID)
    {
        BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apForm);
        if (pRecipe->pRequiredItems)
        {
            BSTArray<BGSConstructibleObject::Component>::iterator it = pRecipe->pRequiredItems->begin();
            if (it != pRecipe->pRequiredItems->end() && (*it).pForm && (*it).pForm->iFormID == arItem.iFormID && pRecipe->pCreatedItem &&
                pRecipe->pCreatedItem->cFormType == OMOD_ID)
            {
                BGSObjectInstanceExtra* pInstanceExtra =
                    reinterpret_cast<BGSObjectInstanceExtra*>(arArmorFurniture.pExtraList->GetByType(EXTRA_OBJECT_INSTANCE));
                bfound = true;
                if (abFromContainer)
                {
                    if (pInstanceExtra)
                    {
                        CollectedMods mods;
                        BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(pInstanceExtra, pRecipe, mods);
                        if (mods.uiCount)
                        {
                            pInstanceExtra->RemoveMod(mods.apMods[0], 0xff);
                            NiNode* pRoot = arArmorFurniture.Get3D();
                            if (pRoot)
                            {
                                for (unsigned int i = 0; i < mods.uiCount; ++i)
                                {
                                    if (PowerArmor_lambda_c8558838_operator_call(pRoot, mods.apMods[i]) != BSContainer::CONTINUE)
                                        break;
                                }
                                UpdateNode(pRoot);
                            }
                        }
                    }
                }
                else
                {
                    BGSMod::Attachment::Mod* pMod = reinterpret_cast<BGSMod::Attachment::Mod*>(pRecipe->pCreatedItem);
                    if (pMod->cTargetFormType == ARMO_ID)
                    {
                        if (arArmorFurniture.pLoadedData && arArmorFurniture.IsFurniture())
                            BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f(arArmorFurniture, pMod, battachesToArmor);
                        if (battachesToArmor)
                        {
                            bool bAdd = true;
                            if (pInstanceExtra)
                            {
                                CollectedMods mods;
                                BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(pInstanceExtra, pMod, arItem, baddedFusionCore, arArmorFurniture, bAdd, mods);
                                if (mods.uiCount)
                                {
                                    NiNode* pRoot = arArmorFurniture.Get3D();
                                    if (pRoot)
                                    {
                                        for (unsigned int i = 0; i < mods.uiCount; ++i)
                                        {
                                            if (PowerArmor_lambda_c8558838_operator_call(pRoot, mods.apMods[i]) != BSContainer::CONTINUE)
                                                break;
                                        }
                                    }
                                    for (unsigned int i = 0; i < mods.uiCount; ++i)
                                        pInstanceExtra->RemoveMod(mods.apMods[i], 0xff);
                                }
                            }
                            else
                            {
                                pInstanceExtra = new BGSObjectInstanceExtra();
                                arArmorFurniture.pExtraList->AddExtra(reinterpret_cast<BSExtraData*>(pInstanceExtra));
                            }
                            if (bAdd)
                            {
                                pInstanceExtra->AddMod(*pMod, 0, 1, true);
                                NiNode* pRoot = arArmorFurniture.Get3D();
                                if (pRoot)
                                {
                                    pMod->TryAttach3DRecurse(pRoot, 0, 0);
                                    if (PowerArmor::IsPowerArmorBattery(&arItem))
                                        baddedFusionCore = true;
                                    UpdateNode(pRoot);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bfound ? BSContainer::STOP : BSContainer::CONTINUE;
}

struct FindArmorStackFunctor;

// The stack walk's closure (the original is a lambda inside the item walk's lambda).
struct MatchStackFunctor
{
    MatchStackFunctor(BSTSmartPointer<const ExtraDataList>& aExtra, BSContainer::ForEachResult& aResult, BGSInventoryItem& aItem,
                      unsigned int& aStackID) :
        aspItemExtra(aExtra), containerResult(aResult), arInvItem(aItem), uiarmorStackID(aStackID)
    {
    }

    BSTSmartPointer<const ExtraDataList>& aspItemExtra;
    BSContainer::ForEachResult& containerResult;
    BGSInventoryItem& arInvItem;
    unsigned int& uiarmorStackID;
};

void BGSInventoryItem_ForEachStack_lambda_5cdb3bfc(BGSInventoryItem* apItem, const MatchStackFunctor& arFunctor);   // BGSInventoryItem::ForEachStack

// The item walk's closure (the original is a lambda): finds the furniture's armor piece that fills the item's slots.
struct FindArmorStackFunctor
{
    FindArmorStackFunctor(TESBoundObject*& aObj, BGSBipedObjectForm*& aBipObj, TESBoundObject& aItem, unsigned int& aStackID,
                          BSTSmartPointer<const ExtraDataList>& aExtra, BSContainer::ForEachResult& aResult) :
        pobj(aObj), pbipObj(aBipObj), arItem(aItem), uiarmorStackID(aStackID), aspItemExtra(aExtra), containerResult(aResult)
    {
    }

    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem& arInvItem) const
    {
        pobj = arInvItem.pObject;
        if (pobj && pobj->cFormType == ARMO_ID)
        {
            BGSBipedObjectForm* pInvBipObj = BGSBipedObjectForm_GetFormAsBipedObject(pobj);
            if (pInvBipObj && pInvBipObj->FillsMatchingBipedSlots(pbipObj))
            {
                if (pobj->iFormID == arItem.iFormID)
                {
                    uiarmorStackID = 0;
                    BGSInventoryItem_ForEachStack_lambda_5cdb3bfc(&arInvItem, MatchStackFunctor(aspItemExtra, containerResult, arInvItem, uiarmorStackID));
                }
                else
                {
                    uiarmorStackID = 0;
                    containerResult = BSContainer::STOP;
                }
            }
        }
        return containerResult;
    }

    TESBoundObject*& pobj;
    BGSBipedObjectForm*& pbipObj;
    TESBoundObject& arItem;
    unsigned int& uiarmorStackID;
    BSTSmartPointer<const ExtraDataList>& aspItemExtra;
    BSContainer::ForEachResult& containerResult;
};

void TESContainer_ForEachContainerObject_lambda_99958991(TESContainer* apContainer, const TESObjectREFR::ContainerItemFunctor<FindArmorStackFunctor>& arFunctor);

namespace PowerArmor
{
void HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                        BSTSmartPointer<const ExtraDataList> aspItemExtra);
}

// src: PC_PDB_2019 0x1409cc290
void PowerArmor::HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                                    BSTSmartPointer<const ExtraDataList> aspItemExtra)
{
    MemoryContextScope memoryContext(0x65);
    bool bfound = false;
    bool battachesToArmor = false;
    bool baddedFusionCore = false;
    AttachItemFunctor attachItem(arItem, arArmorFurniture, bfound, abFromContainer, battachesToArmor, baddedFusionCore);
    BSTArray<TESForm*>& rForms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->Forms;
    for (BSTArray<TESForm*>::iterator it = rForms.begin(), itEnd = rForms.end(); it != itEnd; ++it)
    {
        TESForm* pForm = *it;
        if (pForm && attachItem.PowerArmor_lambda_14c69e20_operator_call(pForm) == BSContainer::STOP)
            break;
    }
    if (!battachesToArmor && !abFromContainer)
    {
        if (arItem.cFormType == ARMO_ID && static_cast<TESObjectARMO&>(arItem).Keywords.HasKeyword(PowerArmor_GetArmorKeyword(), 0) &&
            !(aspItemExtra && aspItemExtra->IsBroken()))
        {
            BGSBipedObjectForm* pbipObj = BGSBipedObjectForm_GetFormAsBipedObject(&arItem);
            if (pbipObj)
            {
                unsigned int uiarmorStackID = 0;
                TESBoundObject* pobj = 0;
                BSContainer::ForEachResult containerResult = BSContainer::CONTINUE;
                FindArmorStackFunctor findArmorStack(pobj, pbipObj, arItem, uiarmorStackID, aspItemExtra, containerResult);
                arArmorFurniture.ForEachInventoryItem(findArmorStack);
                if (containerResult == BSContainer::STOP)
                {
                    MoveItemToPlayerInventory(arArmorFurniture, *pobj, uiarmorStackID);
                }
            }
        }
        else
        {
            MoveItemToPlayerInventory(arArmorFurniture, arItem, 0);
        }
    }
    TaskQueueInterface_pInstance->QueueSyncPowerArmorFurnitureVisuals(&arArmorFurniture, true, 0, baddedFusionCore, false);
}
}   // namespace ns_PowerArmor_HandleItemTransfer

// @f4 0x1409cc6a0  game/ai/PowerArmor.cpp:1632
namespace ns_PowerArmor_HandleKill {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;




template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};


class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    TESFileArray* pUnknown08;
    uint32_t iFormFlags;                  // +0x10
    uint32_t iFormID;                     // +0x14
    uint16_t sInGameFormFlags;            // +0x18
    uint8_t cFormType;                    // +0x1a
};


class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

// Extra data type ids, passed as a byte.
const unsigned char EXTRA_DATA_CD = 0xCD;
const unsigned char EXTRA_DATA_CE = 0xCE;


class ExtraDataList {
public:
    char GetPowerArmorState() const;
    bool GetPowerArmorHandle(ObjectRefHandle& arHandle) const;

    void RemoveByType(unsigned char aeType) {
        BSAutoWriteLock kLock(&ExtraRWLock);
        BaseExtraList_.RemoveExtra(aeType);
    }

    void* pUnknown00;
    BaseExtraList BaseExtraList_;     // +0x08
    BSReadWriteLock ExtraRWLock;      // +0x20
};

class TESRace;

class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136(void* apUnknown, bool abUnknown);
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    TESObjectCELL* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    TESBoundObject* pUnknown0E0;
    void* pUnknown0E8;
    LOADED_REF_DATA* pUnknown0F0;
    BGSInventoryList* pUnknown0F8;
    ExtraDataList* pExtraList;        // +0x100
};

class Actor : public TESObjectREFR {
};

class BGSDynamicPersistenceManager {
public:
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apForm, bool abUnknown);
};

// BGSDynamicPersistenceManager::pInstanceS (set at run time).
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

namespace PowerArmor {
    TESRace* GetPowerArmorRace();
    void HandleKill(Actor& arWearer);
}

class TESRace : public TESForm {
};

// src: PC_PDB_2019 0x1409cc6a0
void PowerArmor::HandleKill(Actor& arWearer)
{
    const char cState = arWearer.pExtraList->GetPowerArmorState();
    if (static_cast<unsigned char>(cState - 3) <= 1) {
        arWearer.pExtraList->RemoveByType(EXTRA_DATA_CD);
        arWearer.pExtraList->RemoveByType(EXTRA_DATA_CE);
        ObjectRefHandle harmorFurniture;
        arWearer.pExtraList->GetPowerArmorHandle(harmorFurniture);
        NiPointer<TESObjectREFR> sparmorFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(harmorFurniture, sparmorFurniture);
        if (sparmorFurniture) {
            sparmorFurniture->VirtualSlot136(nullptr, true);
            sparmorFurniture->VirtualSlot176();
            if (cState == 3) {
                BGSDynamicPersistenceManager* pManager = BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
                pManager->DemoteReference(sparmorFurniture, GetPowerArmorRace(), false);
            }
        }
    }
}
}   // namespace ns_PowerArmor_HandleKill

// @f4 0x1409cc980  game/ai/PowerArmor.cpp:2036
namespace ns_PowerArmor_QActorInPowerArmor {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class TESRace;

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
}

struct ExtraDataList
{
    uint8_t pad[8];
    uint8_t list[0x18];
    BSReadWriteLock ExtraRWLock;     // 0x20
};

bool BaseExtraList_HasExtra(void* list, uint8_t keyword);

struct Actor
{
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESRace* GetRace();
    uint8_t pad[0x100 - 8];
    ExtraDataList* data;        // 0x100

    bool PowerArmor_QActorInPowerArmor();
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw() { if (lock) lock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock* lock;
};

bool Actor::PowerArmor_QActorInPowerArmor()
{
    bool has;
    {
        ExtraDataList* d = data;
        BSAutoWriteLock guard(&d->ExtraRWLock);
        has = BaseExtraList_HasExtra(d->list, 0xbb);
    }
    if (has && GetRace() == PowerArmor::GetPowerArmorRace())
        return true;
    return false;
}
}   // namespace ns_PowerArmor_QActorInPowerArmor

// @f4 0x1409cca10  game/ai/PowerArmor.cpp:1164
namespace ns_PowerArmor_GetExitLocation {

// src: PC_PDB_2019 (NiRefObject: the virtual functions and the reference count)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();   // src: modding-community layout (virtual slot 1)
    long uiRefCount;
};


// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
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
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;  // the value of an empty handle

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t uiHandle;   // src: reasoned name
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};


class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};







class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class BGSInventoryList;
class TESBoundObject;
class TESObjectREFR;

class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x140099b90
    bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR>& ahPowerArmor) const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

// src: reasoned name (looks a reference up by its handle)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}




class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class MovementControllerNPC;
class TESPackage;
class TESFaction;
class TESRace;
class TESFurniture;
class TESNPC;
class TESClass;
class TESCombatStyle;
class TESObjectARMO;

enum SEX
{
    SEX_MALE,     // guess
    SEX_FEMALE    // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    // src: PC_PDB_2019 0x140d74610
    SEX GetSex() const;
    // src: PC_PDB_2019 0x140da4320
    TESNPC* GetNPC() const;
    // src: reasoned name (the race member)
    TESRace* GetRace() const { return pRace; }
    // src: reasoned name (whether this actor is the player character)
    bool IsPlayerRef() const;

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
    ActorMover* pActorMover;                 // +308
    BGSKeyword* pSpeakingAnimArchType;       // +310
    BSTSmartPointer<MovementControllerNPC> spMovementController;  // +318
    TESPackage* pInitialPackage;             // +320
    CombatController* pCombatController;     // +328
    TESFaction* pVendorFaction;              // +330
    // +338 AVStorage (56 bytes, ActorValueStorage)
    uint64_t uiUnknown338;  // meaning unknown
    uint64_t uiUnknown340;  // meaning unknown
    uint64_t uiUnknown348;  // meaning unknown
    uint64_t uiUnknown350;  // meaning unknown
    uint64_t uiUnknown358;  // meaning unknown
    uint64_t uiUnknown360;  // meaning unknown
    uint64_t uiUnknown368;  // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;     // +370
    uint32_t eCriticalStage;                 // +378 ACTOR_CRITICAL_STAGE, simplified to its 4 bytes
    uint32_t hDialogueItemTarget;            // +37C BSPointerHandle, simplified to its 4 bytes
    uint32_t hCurrentCombatTarget;           // +380 BSPointerHandle, simplified to its 4 bytes
    uint32_t hMyKiller;                      // +384 BSPointerHandle, simplified to its 4 bytes
    float fCheckMyDeadBodyTimer;             // +388
    float fVoiceTimer;                       // +38C
    float fVoiceLengthTotal;                 // +390
    float fUnderWaterTimer;                  // +394
    int iThiefCrimeStamp;                    // +398
    int iActionValue;                        // +39C
    float fTimeronAction;                    // +3A0
    uint32_t fCalculateVendorFactionTimer;   // +3A4 AITimeStamp, simplified to its 4 bytes
    unsigned int iIntimidateBribeDayStamp;   // +3A8
    float fEquippedWeight;                   // +3AC
    // +3B0 AddedSpellsA (24 bytes, BSTSmallArray)
    uint64_t uiUnknown3B0;  // meaning unknown
    uint64_t uiUnknown3B8;  // meaning unknown
    uint64_t uiUnknown3C0;  // meaning unknown
    // +3C8 pMagicCastersA (32 bytes, ActorMagicCaster*[32B])
    uint64_t uiUnknown3C8;  // meaning unknown
    uint64_t uiUnknown3D0;  // meaning unknown
    uint64_t uiUnknown3D8;  // meaning unknown
    uint64_t uiUnknown3E0;  // meaning unknown
    // +3E8 pSelectedSpell (32 bytes, MagicItem*[32B])
    uint64_t uiUnknown3E8;  // meaning unknown
    uint64_t uiUnknown3F0;  // meaning unknown
    uint64_t uiUnknown3F8;  // meaning unknown
    uint64_t uiUnknown400;  // meaning unknown
    CastPowerItem* pCastPowerItems;          // +408
    TESForm* pSelectedPower;                 // +410
    TESRace* pRace;                          // +418
};

// Only the fields this function reaches; the base classes (TESActorBase and others) are collapsed.
class TESNPC
{
public:
    uint64_t uiUnknown000;   // meaning unknown (base classes)
    uint64_t uiUnknown008;   // meaning unknown (base classes)
    uint64_t uiUnknown010;   // meaning unknown (base classes)
    uint64_t uiUnknown018;   // meaning unknown (base classes)
    uint64_t uiUnknown020;   // meaning unknown (base classes)
    uint64_t uiUnknown028;   // meaning unknown (base classes)
    uint64_t uiUnknown030;   // meaning unknown (base classes)
    uint64_t uiUnknown038;   // meaning unknown (base classes)
    uint64_t uiUnknown040;   // meaning unknown (base classes)
    uint64_t uiUnknown048;   // meaning unknown (base classes)
    uint64_t uiUnknown050;   // meaning unknown (base classes)
    uint64_t uiUnknown058;   // meaning unknown (base classes)
    uint64_t uiUnknown060;   // meaning unknown (base classes)
    uint64_t uiUnknown068;   // meaning unknown (base classes)
    uint64_t uiUnknown070;   // meaning unknown (base classes)
    uint64_t uiUnknown078;   // meaning unknown (base classes)
    uint64_t uiUnknown080;   // meaning unknown (base classes)
    uint64_t uiUnknown088;   // meaning unknown (base classes)
    uint64_t uiUnknown090;   // meaning unknown (base classes)
    uint64_t uiUnknown098;   // meaning unknown (base classes)
    uint64_t uiUnknown0A0;   // meaning unknown (base classes)
    uint64_t uiUnknown0A8;   // meaning unknown (base classes)
    uint64_t uiUnknown0B0;   // meaning unknown (base classes)
    uint64_t uiUnknown0B8;   // meaning unknown (base classes)
    uint64_t uiUnknown0C0;   // meaning unknown (base classes)
    uint64_t uiUnknown0C8;   // meaning unknown (base classes)
    uint64_t uiUnknown0D0;   // meaning unknown (base classes)
    uint64_t uiUnknown0D8;   // meaning unknown (base classes)
    uint64_t uiUnknown0E0;   // meaning unknown (base classes)
    uint64_t uiUnknown0E8;   // meaning unknown (base classes)
    uint64_t uiUnknown0F0;   // meaning unknown (base classes)
    uint64_t uiUnknown0F8;   // meaning unknown (base classes)
    uint64_t uiUnknown100;   // meaning unknown (base classes)
    uint64_t uiUnknown108;   // meaning unknown (base classes)
    uint64_t uiUnknown110;   // meaning unknown (base classes)
    uint64_t uiUnknown118;   // meaning unknown (base classes)
    uint64_t uiUnknown120;   // meaning unknown (base classes)
    uint64_t uiUnknown128;   // meaning unknown (base classes)
    uint64_t uiUnknown130;   // meaning unknown (base classes)
    uint64_t uiUnknown138;   // meaning unknown (base classes)
    uint64_t uiUnknown140;   // meaning unknown (base classes)
    uint64_t uiUnknown148;   // meaning unknown (base classes)
    uint64_t uiUnknown150;   // meaning unknown (base classes)
    uint64_t uiUnknown158;   // meaning unknown (base classes)
    uint64_t uiUnknown160;   // meaning unknown (base classes)
    uint64_t uiUnknown168;   // meaning unknown (base classes)
    uint64_t uiUnknown170;   // meaning unknown (base classes)
    uint64_t uiUnknown178;   // meaning unknown (base classes)
    uint64_t uiUnknown180;   // meaning unknown (base classes)
    uint64_t uiUnknown188;   // meaning unknown (base classes)
    uint64_t uiUnknown190;   // meaning unknown (base classes)
    uint64_t uiUnknown198;   // meaning unknown (base classes)
    uint64_t uiUnknown1A0;   // meaning unknown (base classes)
    uint64_t uiUnknown1A8;   // meaning unknown (base classes)
    uint64_t uiUnknown1B0;   // meaning unknown (base classes)
    uint64_t uiUnknown1B8;   // meaning unknown (base classes)
    uint64_t uiUnknown1C0;   // meaning unknown (base classes)
    uint64_t uiUnknown1C8;   // meaning unknown (base classes)
    uint64_t uiUnknown1D0;   // meaning unknown (base classes)
    uint64_t uiUnknown1D8;   // meaning unknown (base classes)
    uint64_t uiUnknown1E0;   // meaning unknown (base classes)
    uint64_t uiUnknown1E8;   // meaning unknown (base classes)
    uint64_t uiUnknown1F0;   // meaning unknown (base classes)
    uint64_t uiUnknown1F8;   // meaning unknown (base classes)
    uint64_t uiUnknown200;   // meaning unknown (base classes)
    uint64_t uiUnknown208;   // meaning unknown (base classes)
    uint64_t uiUnknown210;   // meaning unknown (base classes)
    uint64_t uiUnknown218;   // meaning unknown (base classes)
    // +220 AttachParents (BGSAttachParentArray, 24 bytes)
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // data (NPC_DATA), meaning unknown here
    TESClass* pCl;                       // +240
    void* pHeadRelatedData;              // +248 TESNPC::HeadRelatedData*, simplified
    BGSListForm* pGiftFilter;            // +250
    TESCombatStyle* pCombatStyle;        // +258
    unsigned int iFileOffset;            // +260
    TESRace* pOriginalRace;              // +268
    TESNPC* pFaceNPC;                    // +270
    NiPoint3 MorphWeight;                // +278
    float fHeight;                       // +284
    float fHeightMax;                    // +288
    TESNPC* pSoundCreature;              // +290
    uint64_t uiUnknown298;   // ShortName (BGSLocalizedString), meaning unknown here
    TESObjectARMO* pFarSkin;             // +2A0
    TESFurniture* pPowerArmorFurn;       // +2A8

    // src: reasoned name (the power armor furniture member)
    TESFurniture* GetPowerArmorFurniture() const { return pPowerArmorFurn; }
};

extern Actor* TESObjectREFR_pPlayerRefr;  // the player character

inline bool Actor::IsPlayerRef() const { return this == TESObjectREFR_pPlayerRefr; }

namespace InteractionUtils
{
    // src: PC_PDB_2019 0x14019b650
    bool GetFurnitureExitPosition(const TESObjectREFR& arActor, const TESRace& arRace, SEX eSex, bool bIsPlayer,
                                  TESObjectREFR& arFurniture, NiPoint3& arPosition);
    // src: PC_PDB_2019 0x14019bd80
    bool GetFurnitureExitPosition(const TESObjectREFR& arActor, const TESRace& arRace, SEX eSex, bool bIsPlayer,
                                  TESFurniture& arFurniture, NiPoint3& arPosition);
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1401e2c70
    TESFurniture* GetDefaultFrameFurniture();
    NiPoint3A GetExitLocation(const Actor& arActor);
}

// src: PC_PDB_2019 0x1409cca10
NiPoint3A PowerArmor::GetExitLocation(const Actor& arActor)
{
    NiPoint3A ExitLocation;

    // Find the power armor frame the actor is linked to.
    BSPointerHandle<TESObjectREFR> hPowerArmor;
    arActor.spExtraList->GetPowerArmorHandle(hPowerArmor);
    // Q14: the lookup fills a plain pointer inside an inline helper and a second holder takes over the release.
    // With one holder that releases in its destructor handed straight to the lookup, the pointer is read back
    // from the stack after the calls and the function grows by 12 bytes.
    BSScopedHandleRef<TESObjectREFR> spfurniture(LookupRefByHandle(hPowerArmor));

    // Exit beside the frame itself, else beside the actor's own power armor furniture, else the default frame.
    if (arActor.GetRace())
    {
        if (spfurniture)
        {
            InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(),
                                                       arActor.IsPlayerRef(), *spfurniture, ExitLocation);
        }
        else if (arActor.GetNPC() && arActor.GetNPC()->GetPowerArmorFurniture())
        {
            InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(),
                                                       arActor.IsPlayerRef(),
                                                       *arActor.GetNPC()->GetPowerArmorFurniture(), ExitLocation);
        }
        else if (GetDefaultFrameFurniture())
        {
            InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(),
                                                       arActor.IsPlayerRef(), *GetDefaultFrameFurniture(),
                                                       ExitLocation);
        }
    }
    return ExitLocation;
}
}   // namespace ns_PowerArmor_GetExitLocation

// @f4 0x1409cdec0  game/ai/PowerArmor.cpp:3615
namespace ns_PowerArmor_FinalizePowerArmorExit {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

class Actor : public TESObjectREFR
{
public:
    // pCombatController (offset 0x328) is not in the shared headers yet.
    CombatController* QCombatController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const char*>(this) + 0x328); }
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

class ExtraDataList
{
public:
    bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR>& arhPowerArmor) const;
    bool GetPowerArmorCollisionGroup(unsigned int& aruiCollisionGroup) const;
    void DestroyPowerArmorExtraData();
};


class PlayerCamera
{
public:
    static void RestoreReferenceCollisionGroup(TESObjectREFR& arRef, unsigned int auiCollisionGroup);
};

namespace PowerArmor
{
    void FinalizePowerArmorExit(Actor& arWearer);
}

// src: PC_PDB_2019 0x1409cdec0
void PowerArmor::FinalizePowerArmorExit(Actor& arWearer)
{
    BSPointerHandle<TESObjectREFR> hArmorFurniture = BSUntypedPointerHandle_21_5_hNull;
    if (arWearer.QExtraList()->GetPowerArmorHandle(hArmorFurniture))
    {
        unsigned int uiarmorCollisionGroup = 0xFFFFFFFF;
        if (arWearer.QExtraList()->GetPowerArmorCollisionGroup(uiarmorCollisionGroup) && uiarmorCollisionGroup != 0xFFFFFFFF)
        {
            NiPointer<TESObjectREFR> sparmorFurniture;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hArmorFurniture, sparmorFurniture);
            if (sparmorFurniture)
                PlayerCamera::RestoreReferenceCollisionGroup(*sparmorFurniture, uiarmorCollisionGroup);
        }
        if (arWearer.QCombatController())
            arWearer.QCombatController()->UpdateCurrentCombatStyle();
    }
    arWearer.QExtraList()->DestroyPowerArmorExtraData();
}
}   // namespace ns_PowerArmor_FinalizePowerArmorExit

// @f4 0x1409ce4e0  game/ai/PowerArmor.cpp:3129
namespace ns_PowerArmor_AddRemoveBatteryMod {
class Actor;
class TESAmmo;
class TESBoundObject;
class TESObjectARMO;
class TBO_InstanceData;
class ActorValueInfo;
namespace BGSMod { namespace Attachment { class Mod; } }

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class BipedAnim {
public:
    ~BipedAnim();
    void BipedAnim_RemovePart_BIPED_OBJECT(int aiIndex, bool abQueue);
    __forceinline void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
    long iRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    T* pObject;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long iRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance((TESForm*)apObject, apInstanceData) {}
};

class BGSInventoryList {
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apLHS, TESBoundObject* apRHS);
};

class BGSInventoryItem {
public:
    class Stack;
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
    };
    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
        virtual bool CompareData(const Stack& arStack);
        unsigned int uiTargetIndex;
    };
    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;
        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };
    class ModifyModDataFunctor : public StackDataWriteFunctor {
    public:
        ModifyModDataFunctor(BGSMod::Attachment::Mod* apMod, unsigned char aucSlotIndex, bool abAttach, bool* apSuccess, bool abEquipLocked)
            : pMod(apMod), pFoundObject(0), pSuccess(apSuccess), ucSlotIndex(aucSlotIndex), bAttach(abAttach), bEquipLocked(abEquipLocked) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        BGSMod::Attachment::Mod* pMod;
        TESBoundObject* pFoundObject;
        bool* pSuccess;
        unsigned char ucSlotIndex;
        bool bAttach;
        bool bEquipLocked;
    };
};


class TESBoundObject {
public:
    virtual void BoundSlot000();
    char pad08[0x1d8];
};

class TESObjectARMO : public TESBoundObject, public BGSBipedObjectForm {
public:
};

class ActorValueOwner {
public:
    virtual void OwnerSlot000();
    virtual void OwnerSlot001();
    virtual void OwnerSlot002();
    virtual void OwnerSlot003();
    virtual void OwnerSlot004();
    virtual void OwnerSlot005();
    virtual void OwnerSlot006();
    virtual void OwnerSlot007();
    virtual void OwnerSlot008();
    virtual void SetActorValue(const ActorValueInfo& arInfo, float afValue);
};

class PlayerCharacter {
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot076();
    virtual void Slot077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abValue);
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual bool Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const;
    char pad08[0x50];
};

class TESObjectREFR : public PlayerCharacter, public ActorValueOwner {
public:
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompareFunc,
        BGSInventoryItem::StackDataWriteFunctor& arWriteFunc, bool (*apCompare)(TESBoundObject*, TESBoundObject*), bool abArg);
};

class Actor : public TESObjectREFR {
public:
};

class ActorValue {
public:
    char pad00[0x190];
    ActorValueInfo* pPowerArmorBattery;
};


class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
        const BGSEquipSlot* apSlot, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow, bool abLocked);
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber, const BGSEquipSlot* apSlot,
        unsigned int auiStackID, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

struct BatteryModFinder {
    TESAmmo** ppBatteryObj;
    BGSMod::Attachment::Mod** ppBatteryMod;
};

class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType_lambda_9b9aee67(unsigned int aeType, BatteryModFinder& arFunctor);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;

namespace PowerArmor {
TESAmmo* GetDefaultBatteryObject();
TESObjectARMO* GetPowerArmorArmorObject(Actor& arWearer, bool abArg);
void AddRemoveBatteryMod(Actor& arWearer, bool abAdd);
}

// src: PC_PDB_2019 0x1409ce4e0
void PowerArmor::AddRemoveBatteryMod(Actor& arWearer, bool abAdd)
{
    TESAmmo* pbatteryObj = GetDefaultBatteryObject();
    BGSMod::Attachment::Mod* pbatteryMod = 0;
    BatteryModFinder finder;
    finder.ppBatteryObj = &pbatteryObj;
    finder.ppBatteryMod = &pbatteryMod;
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_ForEachFormOfType_lambda_9b9aee67(COBJ_ID, finder);
    if (pbatteryMod) {
        TESObjectARMO* parmor = GetPowerArmorArmorObject(arWearer, false);
        if (!abAdd) {
            ActorValue& rvalues = BSTSingletonImplicit<ActorValue>::QInstance();
            arWearer.SetActorValue(*rvalues.pPowerArmorBattery, -1.0f);
        }
        if (parmor) {
            BGSInventoryItem::CheckStackIDFunctor compareFunc(0);
            BGSInventoryItem::ModifyModDataFunctor recreateFunc(pbatteryMod, 0xff, abAdd, 0, false);
            arWearer.FindAndWriteStackDataForInventoryItem(parmor, compareFunc, recreateFunc, &BGSInventoryList::StandardObjectCompareCallbackFn, false);
            arWearer.SetEquipStateLocked(parmor, false);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(&arWearer, BGSObjectInstanceT<TESObjectARMO>(parmor, 0), 1, 0, 0xffffffff, false, false, false, false, 0);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(&arWearer, BGSObjectInstanceT<TESObjectARMO>(parmor, 0), 0, 1, 0, false, false, false, false, false);
            arWearer.SetEquipStateLocked(parmor, true);
            const BSTSmartPointer<BipedAnim>* pref = &arWearer.GetCurrentBiped();
            BipedAnim* pbiped = pref->pObject;
            if (pref->pObject)
                _InterlockedIncrement(&pref->pObject->iRefCount);
            if (pbiped) {
                for (unsigned int i = 0; i < 0x2c; i++) {
                    if (parmor->FillsBipedSlot(i))
                        pbiped->BipedAnim_RemovePart_BIPED_OBJECT(i, true);
                }
            }
            if (&arWearer == TESObjectREFR_pPlayerRefr) {
                pref = &arWearer.GetBiped(pPlayer_2->Is3rdPersonVisible());
                if (pref->pObject != pbiped) {
                    BipedAnim* pold = pbiped;
                    pbiped = pref->pObject;
                    if (pbiped)
                        _InterlockedIncrement(&pbiped->iRefCount);
                    if (pold && _InterlockedDecrement(&pold->iRefCount) == 0)
                        delete pold;
                }
                if (pbiped) {
                    for (unsigned int j = 0; j < 0x2c; j++) {
                        if (parmor->FillsBipedSlot(j))
                            pbiped->BipedAnim_RemovePart_BIPED_OBJECT(j, true);
                    }
                }
            }
            if (pbiped && _InterlockedDecrement(&pbiped->iRefCount) == 0)
                delete pbiped;
        }
    }
}
}   // namespace ns_PowerArmor_AddRemoveBatteryMod

// @f4 0x1409cf3f0  game/ai/PowerArmor.cpp:2870
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PowerArmor_QueueFurnitureVisualsSync {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1409cf3f0 (the function and the parameters)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, template and parameter names, the captured
// variables' names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the overload and its parameters), with the body of the game's own copy 0x140014400
inline unsigned int BSMAX(unsigned int iA, unsigned int iB)
{
    return iA > iB ? iA : iB;
}





// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the const begin and end, the member
// template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template BSTSmartPointer: the member, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESObjectREFR;
class ExtraDataList;
struct QueueData;


// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (members, GetScratchItem and SetBaseObject; the nested class Stack: its virtual slot, the base, the
// members and SetCount; the sizes, 0x10 and 0x28); the bodies of SetBaseObject and SetCount as the game's own copies
// 0x14012cb70 and 0x14012cbb0 have them
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        void SetCount(unsigned int auiCount) { uiCount = auiCount; }

        BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;  // 10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;                // 18
        unsigned int uiCount;                                                                    // 20
        unsigned short usFlags;                                                                  // 24
    };

    // src: PC_PDB_2019 0x1401a5f80
    static BGSInventoryItem& GetScratchItem();

    void SetBaseObject(TESBoundObject* apObject, unsigned int auiCount)
    {
        pObject = apObject;
        if (spStackData.GetPtr())
            spStackData->SetCount(auiCount);
    }

    TESBoundObject* pObject;                                                                 // 0
    BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spStackData;  // 8
};

// src: PDB 1.10.155 (class, the members, QEmpty and the member template ForEach; the base at 0x00 is a gap); the body of
// QEmpty as the game's own copy 0x14042d060 has it
class BGSInventoryList
{
public:
    bool QEmpty() const { return DataA.size == 0; }

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.ForEach(arFunctor);
    }

    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;                // 58
    float fCachedWeight;                                                    // 70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 74
    mutable BSReadWriteLock RWLock;                                         // 78
};


// src: PDB 1.10.155 (class ContainerObject: the members)
class ContainerObject
{
public:
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

// src: PDB 1.10.155 (class TESContainer: the member template ForEachContainerObject)
class TESContainer
{
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const TFunctor& arFunc)
#ifdef __clang__   // never reached: the caller has checked that there is an inventory list
    { return BSContainer::Continue; }
#else
    ;
#endif
};

// src: PDB 1.10.155 (member, HasContainer and the member template ForEachInventoryItem; the size, 0x110)
class TESObjectREFR
{
public:
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
    TESContainer* TESObjectREFR_HasContainer() const;

    template <class TFunctor>
    void ForEachInventoryItem(const TFunctor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (!abSkipIfOriginalContainer)
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer();
            if (pContainer)
            {
                BGSInventoryItem& ritem = BGSInventoryItem::GetScratchItem();
                pContainer->ForEachContainerObject(
                    [&ritem, &arFunctor](ContainerObject* apContObj) -> BSContainer::ForEachResult
                    {
                        // Q14: the lambda's answer, kept for the bytes (the PDB lists no such local)
                        BSContainer::ForEachResult eResult = BSContainer::Continue;
                        if (apContObj)
                        {
                            ritem.SetBaseObject(apContObj->pObj, BSMAX(1u, static_cast<unsigned int>(apContObj->i_count)));
                            eResult = arFunctor(ritem);
                        }
                        return eResult;
                    });
            }
        }
    }

    uint8_t unknown000[0xf8];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};


// src: PDB 1.10.155 (class, the base, the members and the method; the size, 0x28); the body of the method as the game's
// own copy 0x1400436a0 has it
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(ExtraRWLock);
        return ExtraData.GetExtraData(acType);
    }

    BaseExtraList ExtraData;              // 8
    mutable BSReadWriteLock ExtraRWLock;  // 20
};

// src: PDB 1.10.155 (class, the base and the method; the shared map carries two names at the Queue address and the
// PDB's name is this one; the size, 0x28)
class BGSObjectInstanceExtra : public BSExtraData
{
public:
    unsigned int Queue(const QueueData& arData) const;

    uint8_t unknown018[0x10];
};

namespace TESModelDB
{
    // src: PDB 1.10.155 (class; the size, 0xd0)
    class TESQueuedHandles
    {
    public:
        uint8_t unknown000[0xd0];
    };
}

namespace BSModelDB
{
    // src: PDB 1.10.155 (struct DBTraits and its nested struct ArgsType)
    struct DBTraits
    {
        struct ArgsType;
    };
}

// src: PDB 1.10.155 (class, the base; the size, 0xd8)
class QueuedModel : public TESModelDB::TESQueuedHandles
{
public:
    unsigned int uiBaseModelIndex;  // d0
};

// src: PDB 1.10.155 (class, the base; the size, 0x328)
class QueuedReference : public QueuedModel
{
public:
    uint8_t unknown0d8[0x250];
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PDB 1.10.155 (class, the method)
        class Mod
        {
        public:
            // src: PC_PDB_2019 0x1402f2cd0
            unsigned int Queue(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs,
                               bool aForPlayer) const;
        };
    }
}

// src: PDB 1.10.155 (struct, the members; the size, 0x20)
struct QueueData
{
    TESObjectREFR* pRef;                   // 0
    QueuedReference* pQueue;               // 8
    BSModelDB::DBTraits::ArgsType* pArgs;  // 10
    unsigned int uiIndex;                  // 18
};

namespace
{
    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
    // because the checker binds only placeholders.
    // (The lambda is GetModConstructedByObject's, defined below; the game inlines that function here.)
    // src: PDB 1.10.155 (the lambda of `anonymous namespace'::GetModConstructedByObject: its constructor, its captures in
    // their order and its call operator)
    class lambda_0676c622f58f1ca55dadecf387547c7f
    {
    public:
        lambda_0676c622f58f1ca55dadecf387547c7f(TESBoundObject& _ArObject, BGSMod::Attachment::Mod*& _PreturnMod)
            : arObject(_ArObject), preturnMod(_PreturnMod)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apForm) const;

        TESBoundObject& arObject;
        BGSMod::Attachment::Mod*& preturnMod;
    };
}

// src: PDB 1.10.155 (class, the member template ForEachFormOfType)
class TESDataHandler
{
public:
    // The member template, declared only (its one instance here is called under its placeholder below).
    template <class TFunctor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const TFunctor& arFunc);

    // TESDataHandler::ForEachFormOfType for the lambda of GetModConstructedByObject (src: PDB 1.10.155): the shared map
    // has no name at this address.
    void ForEachFormOfType(ENUM_FORM_ID aeType, const lambda_0676c622f58f1ca55dadecf387547c7f& arFunc);
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base (src: PDB 1.10.155).
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

namespace
{
    // src: PDB 1.10.155 (the function of this unit's anonymous namespace, its parameter and its local); defined here as
    // the original unit defines it, beside this function, and the compiler inlines it here, as in the game
    BGSMod::Attachment::Mod* GetModConstructedByObject(TESBoundObject& arObject)
    {
        BGSMod::Attachment::Mod* preturnMod = 0;
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(COBJ_ID,   // COBJ_ID
                                     lambda_0676c622f58f1ca55dadecf387547c7f(arObject, preturnMod));
        return preturnMod;
    }
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1409cb2f0
    bool IsPowerArmorBattery(const TESBoundObject* apItemData);

    // src: PC_PDB_2019 0x1409cf3f0
    void QueueFurnitureVisualsSync(TESObjectREFR& arFurniture, QueueData& arQueueData)
    {
        if (arFurniture.pInventoryList && !arFurniture.pInventoryList->QEmpty())
        {
            arFurniture.ForEachInventoryItem(
                [&arQueueData](const BGSInventoryItem& arItem) -> BSContainer::ForEachResult
                {
                    // Q14: the item's object, read once, kept for the bytes (the PDB lists no such local)
                    TESBoundObject* pObject = arItem.pObject;
                    if (pObject)
                    {
                        if (pObject->cFormType == 0x1d)   // ARMO_ID
                        {
                            BSExtraData* pExtraData = arItem.spStackData->spExtra->GetExtraData(0x35);   // EXTRA_OBJECTINSTANCE
                            if (pExtraData)
                                static_cast<BGSObjectInstanceExtra*>(pExtraData)->Queue(arQueueData);
                        }
                        else if (IsPowerArmorBattery(pObject))
                        {
                            BGSMod::Attachment::Mod* pMod = GetModConstructedByObject(*pObject);
                            if (pMod)
                                pMod->Queue(*arQueueData.pQueue, *arQueueData.pArgs, false);
                        }
                    }
                    return BSContainer::Continue;
                },
                true);
        }
    }
}
}   // namespace ns_PowerArmor_QueueFurnitureVisualsSync
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1409cfe60  game/ai/PowerArmor.cpp:3644
namespace ns_PowerArmor_LoadGame {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0x50 - 0x30];
  IKeywordFormBase keywordBase; // 0x50
  char pad58[0x100 - 0x58];
  ExtraDataList *spExtraList; // 0x100
};
class Actor : public TESObjectREFR {
public:
  char pad108[0x300 - 0x108];
  AIProcess *currentProcess; // 0x300
};
class TESFurniture {
public:
  char pad[0xd8];
  IKeywordFormBase keywordBase; // 0xd8
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self) throw();
extern bool BaseExtraList_RemoveExtra_uchar(BaseExtraList *self, unsigned char acType) throw();
struct WriteGuard {
  BSReadWriteLock *lock;
  explicit WriteGuard(BSReadWriteLock &r) throw() : lock(&r) { BSReadWriteLock_LockForWrite(lock); }
  ~WriteGuard() throw() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void Remove(unsigned char type) throw() {
    WriteGuard write(ExtraRWLock);
    BaseExtraList_RemoveExtra_uchar(&ExtraData, type);
  }
};

extern TESRace *PowerArmor_GetPowerArmorRace() throw();
extern void ExtraDataList_SetPowerArmorRace(ExtraDataList *self, TESRace *pRace) throw();
extern int Actor_GetProcessLevel(const Actor *self) throw();
extern bool AIProcess_Get3DUpdateFlag(const AIProcess *self, int aeFlag) throw();
extern void AIProcess_ClearAll3DUpdateFlags(AIProcess *self) throw();
extern void AIProcess_Set3DUpdateFlag(AIProcess *self, int aeFlag) throw();
extern void TESObjectREFR_Events_RegisterForHit(void *apSink) throw();
extern void TESObjectREFR_Events_RegisterForTriggerEnter(void *apSink) throw();
extern void TESObjectREFR_Events_RegisterForTriggerLeave(void *apSink) throw();
extern bool ExtraDataList_GetPowerArmorHandle(const ExtraDataList *self, RefHandle &arPowerArmorFurnitureHandle) throw();
extern TESFurniture *PowerArmor_GetDefaultFrameFurniture() throw();
extern void ExtraDataList_CreateFurnitureEntryData_IO_TASK_PRIORITY(ExtraDataList *self, const IKeywordFormBase &arRefrC, int aePriority) throw();

extern BSSpinLock PowerArmor_EventHandlerInstance_SpinLock_OwningThread;
extern unsigned PowerArmor_EventHandlerInstance_uiUseCount;
extern char PowerArmor_EventHandlerInstance[];
extern char PowerArmor_EventHandlerInstance_at_8[];
extern char PowerArmor_EventHandlerInstance_at_10[];
extern Actor *TESObjectREFR_pPlayerRefr;
extern bool ImageSpaceEffectModMenu_UsePowerArmorColor;

static __forceinline NiPointer<TESObjectREFR> GetFurniture(Actor &arWearer) {
  RefHandle hfurniture(BSUntypedPointerHandle_21_5_hNull);
  ExtraDataList_GetPowerArmorHandle(arWearer.spExtraList, hfurniture);
  NiPointer<TESObjectREFR> sp;
  RefManager::GetSmartPointer(hfurniture, sp);
  return sp;
}
namespace PowerArmor {
// src: PC_PDB_2019 0x1409cfe60
void LoadGame(Actor &arWearer) {
  ExtraDataList_SetPowerArmorRace(arWearer.spExtraList, PowerArmor_GetPowerArmorRace());
  if (arWearer.currentProcess) {
    int flags = 0x500;
    if (Actor_GetProcessLevel(&arWearer) <= 1 && !AIProcess_Get3DUpdateFlag(arWearer.currentProcess, RESET_KEEP_HEAD))
      flags = 0x520;
    AIProcess_ClearAll3DUpdateFlags(arWearer.currentProcess);
    AIProcess_Set3DUpdateFlag(arWearer.currentProcess, flags);
  }
  {
    BSAutoLock<BSSpinLock> lock(PowerArmor_EventHandlerInstance_SpinLock_OwningThread);
    if (!PowerArmor_EventHandlerInstance_uiUseCount) {
      TESObjectREFR_Events_RegisterForHit(PowerArmor_EventHandlerInstance);
      TESObjectREFR_Events_RegisterForTriggerEnter(PowerArmor_EventHandlerInstance_at_8);
      TESObjectREFR_Events_RegisterForTriggerLeave(PowerArmor_EventHandlerInstance_at_10);
    }
    ++PowerArmor_EventHandlerInstance_uiUseCount;
  }
  NiPointer<TESObjectREFR> spfurnitureRef = GetFurniture(arWearer);
  if (spfurnitureRef.ptr) {
    spfurnitureRef.ptr->spExtraList->Remove(0x35);
    ExtraDataList_CreateFurnitureEntryData_IO_TASK_PRIORITY(arWearer.spExtraList, spfurnitureRef.ptr->keywordBase, 0);
  } else if (PowerArmor_GetDefaultFrameFurniture()) {
    TESFurniture *pfurniture = PowerArmor_GetDefaultFrameFurniture();
    ExtraDataList_CreateFurnitureEntryData_IO_TASK_PRIORITY(arWearer.spExtraList, *(pfurniture ? &pfurniture->keywordBase : 0), 0);
  }
  if (&arWearer == TESObjectREFR_pPlayerRefr)
    ImageSpaceEffectModMenu_UsePowerArmorColor = true;
}
} // namespace PowerArmor
}   // namespace ns_PowerArmor_LoadGame

// @f4 0x1409d0050  game/ai/PowerArmor.cpp:3691
namespace ns_PowerArmor_Update {
class HandleManager;
class NiAVObject;
class TESObjectREFR;

enum SEX
{
    kMale = 0,    // names guessed
    kFemale = 1
};

// Only the values this function uses; names guessed.
enum PROCESS_TYPE
{
    kProcessMiddleHigh = 1,  // the process levels below the highest start here
    kProcessValue4 = 4       // meaning unknown
};

enum IO_TASK_PRIORITY
{
    kIOPriority7 = 7  // meaning unknown
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess (slot 1, called when the count reaches zero)

    long uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

extern const unsigned int BSUntypedPointerHandle_21_5_hNull;  // the value of an empty handle

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int iHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x14000ab60 here).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)arspObject->uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;  // guess
};


class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;      // +00 guess
    uint64_t uiUnknown08;    // meaning unknown
    uint64_t uiUnknown10;    // meaning unknown
};


class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    bool HasExtra(unsigned char aucType) const;
    BSExtraData* GetExtraData(unsigned char aucType) const;
    bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR>& arhHandle) const;
    char GetPowerArmorState() const;

    BaseExtraList ExtraData;      // +08
    BSReadWriteLock ExtraRWLock;  // +20
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool HasAnimationGraphManager() const;
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();

    uint64_t uiUnknown08;  // meaning unknown (the constructor clears it)
    uint64_t uiUnknown10;  // meaning unknown (the constructor clears it)
};

// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real inline element storage of a small array
    } kData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// 8 bytes: a small array of two of them has a 16-byte local buffer.
struct SubgraphHandle
{
    uint64_t uiValue;  // meaning unknown
};

// Destroyed by DestroyPagedQueue; the constructor points +08 at +00.
struct PagedQueue
{
    void* pHead;           // +00 guess
    void* pTailLink;       // +08 guess: the address of the last link, pHead while empty
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint32_t uiUnknown30;  // meaning unknown
};

// Extra data type 0xCE. Layout from its constructor and destructor.
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder
{
public:
    bool IsFinishedLoading();

    BSTArray<BSTSmallArray<SubgraphHandle, 2> > SubgraphsA;  // +30 guess: name
    PagedQueue QueueA;                              // +48 guess: name
    PagedQueue QueueB;                              // +80 guess: name
    PagedQueue QueueC;                              // +B8 guess: name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayA;             // +F0 guess: element type and name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayB;             // +110 guess: element type and name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayC;             // +130 guess: element type and name
    unsigned int uiUnknown150;                                // meaning unknown
    bool bUnknown154;                                         // meaning unknown (the destructor tests it)
    bool bUnknown155;                                         // meaning unknown (the destructor tests it)
    bool bUnknown156;                                         // set once the preload has finished; meaning guessed
};

class QueuedFile
{
public:
    bool GetAllChildrenFinished() const;
};

// Extra data type 0xCD; class name guessed (its vtable sits next to ExtraAnimGraphPreload's).
class ExtraPowerArmorPreload : public BSExtraData
{
public:
    QueuedFile* pQueuedFile;  // +18 guess
    bool bQueuedAddons;       // +20 guess: set once the armor addons were queued
};

class TESPackage
{
public:
    bool IsInterruptPackage();
};


class ActorPackage
{
public:
    BSSpinLock PackageLock;                         // +00
    TESPackage* pPackage;                           // +08
    ActorPackageData* pData;                        // +10
    BSPointerHandle<TESObjectREFR> hTarget;         // +18
    int iCurrentProcedureIndex;                     // +1C
    float fPackageStartTime;                        // +20
    unsigned int iModifiedPackageFlag;              // +24
    unsigned short iModifiedInterruptFlag;          // +28
    unsigned char ucActorPackageFlags;              // +2A
    unsigned char ucPreferredSpeed;                 // +2B
};


class Actor;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;

class AIProcess
{
public:
    bool AreInitialSubGraphsLoaded(const Actor& arActor, IO_TASK_PRIORITY aePriority) const;
    unsigned short GetAll3DUpdateFlags() const;

    MiddleLowProcessData* pMiddleLow;                       // +00
    MiddleHighProcessData* pMiddleHigh;                     // +08
    HighProcessData* pHigh;                                 // +10
    ActorPackage CurrentPackage;                            // +18
    float fHourLastProcessed;                               // +48
    float fTimeAdjustmentsMade;                             // +4C
    unsigned int iDateLastProcessed;                        // +50
    CachedValues* pCachedValues;                            // +58
    int iNumberItemsActivate;                               // +60
    BSSimpleList<ObjectstoAcquire*> ObjectList;             // +68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;      // +78
    ObjectstoAcquire* pAcquireObject;                       // +88
    ObjectstoAcquire* pSavedAcquireObject;                  // +90
    float fEssentialDownTimer;                              // +98
    float fDeathTime;                                       // +9C
    float fTrackedDamage;                                   // +A0
    TESBoundObject* pItemBeingUsed;                         // +A8
    AITimer fCombatDelayTimer;                              // +B0
    BSPointerHandle<TESObjectREFR> hFollowTarget;           // +B8
    BSPointerHandle<TESObjectREFR> hTarget;                 // +BC
    BSPointerHandle<TESObjectREFR> hGenericLocation;        // +C0
    BSPointerHandle<TESObjectREFR> hGenericSecondLocation;  // +C4
    BGSListForm* pTargetFormList;                           // +C8
    unsigned int CurrentSpeakingTopicID;                    // +D0
    BSPointerHandle<TESObjectREFR> hPatrolLocation;         // +D4
    BSPointerHandle<TESObjectREFR> hIdleTarget;             // +D8
    short sFormListNumb;                                    // +DC
    unsigned char ucLowProcessFlags;                        // +DE
    unsigned char ucProcessLevel;                           // +DF
};

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileArray* SourceFiles;                // +08 (a TESFileContainer)
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};


template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual NiAVObject* Get3D() const;      // slot 0x460
    virtual NiAVObject* UnknownVirtual468();  // returns the loaded 3D, like Get3D
    virtual bool UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};


class ActorState
{
public:
    virtual ~ActorState();
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual float UnknownVirtual30();  // Actor reads it from its process

    unsigned int uiUnknown08;  // meaning unknown
    unsigned int uiUnknown0C;  // state bits; meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void DrawWeaponMagicHands(bool abDraw);  // slot 0x648

    bool IsRunning() const;
    SEX GetSex() const;
    void StopMoving(float afDelay);
    void InitiateClearPowerArmorExit();

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

class PlayerCharacter : public Actor
{
};

extern Actor* TESObjectREFR_pPlayerRefr;            // the player (guess)
extern PlayerCharacter* pPlayer_2;  // the player character singleton

extern SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning;
extern SettingT<INISettingCollection> PowerArmor_bPreloadPAExit;  // the INI setting bPreloadPAExit:GamePlay

namespace
{
// Member names guessed: the sex picks the addon models; the flag stays set when every addon was queued.
class QueueAddonsFunctor
{
public:
    explicit QueueAddonsFunctor(SEX aeSex) : eSex(aeSex), bAllQueued(true) {}

    SEX eSex;
    bool bAllQueued;
};
}

// `anonymous namespace'::ForEachArmorAddonToBeReequipped<`anonymous namespace'::QueueAddonsFunctor>
void ForEachArmorAddonToBeReequipped_SetAddonTextureDegradeFunctor(Actor& arActor, QueueAddonsFunctor& arFunctor);

namespace PowerArmor
{
void DrainPlayerBattery(float afAmount);
bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** appBlocker);
void PreloadSwitchFromPowerArmor(Actor& arWearer, TESObjectREFR& arFurniture);
void SwitchFromPowerArmorFurnitureLoaded(Actor& arWearer, PROCESS_TYPE aeProcess);
void SwitchFromPowerArmorActorLoaded(Actor& arWearer, PROCESS_TYPE aeProcess);
void DoActorToFurnitureSwap(Actor& arWearer, TESObjectREFR& arFurniture, PROCESS_TYPE aeProcess);
void Update(Actor& arWearer, float afDelta);
}

// src: PC_PDB_2019 0x1409d0050
void PowerArmor::Update(Actor& arWearer, float afDelta)
{
    if (&arWearer == TESObjectREFR_pPlayerRefr && arWearer.IsRunning())
        DrainPlayerBattery(fPowerArmorPowerDrainPerSecondRunning.uValue.f * afDelta);

    BSPointerHandle<TESObjectREFR> hArmorFurniture;
    if (!arWearer.spExtraList.pPtr->GetPowerArmorHandle(hArmorFurniture))
        return;

    NiPointer<TESObjectREFR> sparmorFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hArmorFurniture, sparmorFurniture);
    if (!sparmorFurniture)
        return;

    ExtraAnimGraphPreload* pPreload;
    {
        ExtraDataList* pExtraList = arWearer.spExtraList.pPtr;
        BSAutoReadLock lock(&pExtraList->ExtraRWLock);
        pPreload = static_cast<ExtraAnimGraphPreload*>(pExtraList->ExtraData.GetExtraData(0xCE));
    }

    char cState = arWearer.spExtraList.pPtr->GetPowerArmorState();
    if (cState >= 3 && (int)((arWearer.uiUnknown0C >> 1) & 7) >= 3)
    {
        arWearer.DrawWeaponMagicHands(false);
    }
    else if (cState >= 3 && static_cast<ActorState&>(arWearer).UnknownVirtual30() > 5.0f)
    {
        arWearer.StopMoving(1.0f);
    }
    else if (cState == 3)
    {
        if (sparmorFurniture->UnknownVirtual468())
            SwitchFromPowerArmorFurnitureLoaded(arWearer, kProcessValue4);
    }
    else if (cState == 5)
    {
        if (!pPreload && arWearer.UnknownVirtual468() && arWearer.HasAnimationGraphManager()
            && !(arWearer.uiUnknown0C & 0xC0000)
            && (&arWearer != TESObjectREFR_pPlayerRefr || pPlayer_2->UnknownVirtual470()))
        {
            AIProcess* pProcess = arWearer.pCurrentProcess;
            if (pProcess && pProcess->AreInitialSubGraphsLoaded(arWearer, kIOPriority7)
                && (pProcess->ucProcessLevel >= kProcessMiddleHigh || !pProcess->GetAll3DUpdateFlags()))
            {
                if (&arWearer == TESObjectREFR_pPlayerRefr || IsExitLocationClear(arWearer, 0))
                {
                    SwitchFromPowerArmorActorLoaded(arWearer, kProcessValue4);
                }
                else if (arWearer.pCurrentProcess)
                {
                    TESPackage* pPackage = arWearer.pCurrentProcess->CurrentPackage.pPackage;
                    if (!pPackage || !pPackage->IsInterruptPackage())
                        arWearer.InitiateClearPowerArmorExit();
                }
            }
        }
    }
    else if (cState == 4)
    {
        if (!pPreload || pPreload->IsFinishedLoading())
        {
            if (pPreload)
                pPreload->bUnknown156 = true;
            DoActorToFurnitureSwap(arWearer, *sparmorFurniture, kProcessValue4);
        }
    }

    if (PowerArmor_bPreloadPAExit.uValue.b && &arWearer == TESObjectREFR_pPlayerRefr && arWearer.spExtraList.pPtr->GetPowerArmorState() == 2)
    {
        if (arWearer.spExtraList.pPtr->HasExtra(0xCE))
        {
            ExtraPowerArmorPreload* pArmorPreload =
                static_cast<ExtraPowerArmorPreload*>(arWearer.spExtraList.pPtr->GetExtraData(0xCD));
            if (pArmorPreload && pArmorPreload->pQueuedFile && !pArmorPreload->bQueuedAddons
                && pArmorPreload->pQueuedFile->GetAllChildrenFinished())
            {
                QueueAddonsFunctor degradeFunctor(arWearer.GetSex());
                ForEachArmorAddonToBeReequipped_SetAddonTextureDegradeFunctor(arWearer, degradeFunctor);
                if (degradeFunctor.bAllQueued)
                    pArmorPreload->bQueuedAddons = true;
            }
        }
        else
        {
            PreloadSwitchFromPowerArmor(arWearer, *sparmorFurniture);
        }
    }
}
}   // namespace ns_PowerArmor_Update

// @f4 0x1409d05d0  game/ai/PowerArmor.cpp:180
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PowerArmor_lambda_df568f18_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1409d05d0 (the target)
// src: PDB 1.10.155 (namespace, class, struct, union, enumeration, member, method and parameter names, the captured
// locals' names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class EnchantmentItem;


// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the const begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (struct template BSTTuple: the pair's two members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (union SharedVal: the value as an integer or a float)
    union SharedVal
    {
        unsigned int i;
        float f;
    };

    // src: PDB 1.10.155 (the free function template)
    template <class TFunctor>
    void ForEachPair(const TFunctor& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);
}


// src: PDB 1.10.155 (class TESObjectARMO, the class of its nested struct; struct TESObjectARMO::InstanceData: the base,
// the members up to the damage types and the member template ForEachDamageType; the size, 0x58)
class TESObjectARMO
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        template <class TFunctor>
        void ForEachDamageType(const TFunctor& arFunc) const;

        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;   // 10
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;  // 18
        BGSBlockBashData* pBlockBashData;                                   // 20
        BGSKeywordForm* pKeywords;                                          // 28
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;  // 30
        uint8_t unknown038[0x20];
    };
};

namespace
{
    // The lambda of this function, written out as the closure the compiler generates (its constructor, its captures and
    // its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda inside the call operator of GetArmorDamageResistance's lambda: its constructor, its
    // captures in their order, its call operator and their parameters)
    class lambda_f1e13723063e08eff8ec9aa4633260da
    {
    public:
        lambda_f1e13723063e08eff8ec9aa4633260da(TESForm*& _ApwResistedTypeForm, float& _FtotalDamageResistance,
                                                bool& _BfoundMatchingResistance)
            : apwResistedTypeForm(_ApwResistedTypeForm),
              ftotalDamageResistance(_FtotalDamageResistance),
              bfoundMatchingResistance(_BfoundMatchingResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwArmorResistTypeForm, unsigned int auiArmorResistValue) const
        {
            if (apwResistedTypeForm == apwArmorResistTypeForm)
            {
                ftotalDamageResistance += static_cast<float>(auiArmorResistValue);
                bfoundMatchingResistance = true;
            }
            return bfoundMatchingResistance ? BSContainer::Stop : BSContainer::Continue;
        }

        TESForm*& apwResistedTypeForm;
        float& ftotalDamageResistance;
        bool& bfoundMatchingResistance;
    };

    // The lambda of GetArmorDamageResistance, written out as the closure the compiler generates (its constructor, its
    // captures and its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda of `anonymous namespace'::GetArmorDamageResistance: its constructor, its captures in
    // their order and its call operator)
    class lambda_df568f18541b45a21491b5a12813e931
    {
    public:
        lambda_df568f18541b45a21491b5a12813e931(const TESObjectARMO::InstanceData& _ArArmorInstance,
                                                float& _FtotalDamageResistance)
            : arArmorInstance(_ArArmorInstance), ftotalDamageResistance(_FtotalDamageResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwResistedTypeForm, float) const;

        const TESObjectARMO::InstanceData& arArmorInstance;
        float& ftotalDamageResistance;
    };
}

// src: PDB 1.10.155 (BGSTypedFormValuePair::ForEachPair, the instance for the inner lambda; the game inlines it here)
template <>
inline void BGSTypedFormValuePair::ForEachPair<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc,
    const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs)
    {
        for (const BSTTuple<TESForm*, SharedVal>& pair : *apPairs)
        {
            if (arFunc(pair.First, pair.Second.i) == BSContainer::Stop)
                break;
        }
    }
}

// src: PDB 1.10.155 (TESObjectARMO::InstanceData::ForEachDamageType, the instance for the inner lambda; the game inlines
// it here)
template <>
inline void TESObjectARMO::InstanceData::ForEachDamageType<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc) const
{
    BGSTypedFormValuePair::ForEachPair(arFunc, pDamageTypesA);
}

// src: PDB 1.10.155 0x1409d05d0 (the lambda's call operator)
BSContainer::ForEachResult lambda_df568f18541b45a21491b5a12813e931::operator()(TESForm* apwResistedTypeForm, float) const
{
    bool bfoundMatchingResistance = false;
    arArmorInstance.ForEachDamageType(
        lambda_f1e13723063e08eff8ec9aa4633260da(apwResistedTypeForm, ftotalDamageResistance, bfoundMatchingResistance));
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmor_lambda_df568f18_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1409d1200  game/ai/PowerArmor.cpp:419
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerArmor_lambda_6da538b7_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

// <lambda_6da538b705a8d3c27e2963d7bcbb7bc2>::operator() (Game/AI/PowerArmor.cpp):
// unequips one worn armor piece and moves it into the power armor furniture.

class TESBoundObject : public TESForm {};      // first base of TESObjectARMO
class TESObjectARMO : public TESBoundObject {};
class Actor;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long iRefCount;   // 0x08
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);   // 0x1402f7b50

    TESForm* pObject;                    // 0x00
    TBO_InstanceData* spInstanceData;    // 0x08
};

class ActorEquipManager {
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber,
        const BGSEquipSlot* apSlot, unsigned int auiStackID, bool abQueueEquip, bool abForceEquip,
        bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;   // ActorEquipManager::pinstanceS

class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() { uiAllocSize = 0; uiUsingInternalBuffer = 1; }
    void Deallocate();   // 0x141b11be0

    unsigned int uiAllocSize : 31;            // 0x00
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalBuffer[8];
        void* pExternalBuffer;
    } Buffer;                                 // 0x08
    unsigned char Extra[8];                   // 0x10
};

// BSTSmallArray<unsigned int, 1>: the allocator at 0x00, the element count at 0x18
struct StackIDArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
    ~StackIDArray()
    {
        if (uiUsingInternalBuffer || Buffer.pExternalBuffer) {
            Deallocate();
            size = 0;
        }
    }
};

enum ITEM_REMOVE_REASON {
    IRR_NONE = 0,
    IRR_STORE_IN_CONTAINER = 4
};

struct RemoveItemData {
    StackIDArray StackDataA;            // 0x00
    TESBoundObject* pObject;            // 0x20
    int iNumber;                        // 0x28
    ITEM_REMOVE_REASON eReason;         // 0x2C
    TESObjectREFR* pOtherContainer;     // 0x30
    const NiPoint3* pDropLoc;           // 0x38
    const NiPoint3* pRotate;            // 0x40
};

struct ObjectRefHandle {
    unsigned int iBits;
};

class Actor {
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void v005(); virtual void v006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v050(); virtual void v051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void v076(); virtual void v077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);   // vtable +0x368
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

struct ArmorStackPair {
    TESObjectARMO* pArmor;        // 0x00
    unsigned int uiStackID;       // 0x08
};

struct PowerArmorUnequipLambda {
    Actor* pActor;                    // 0x00 (captured Actor)
    TESObjectREFR** ppFurniture;      // 0x08 (captured by reference)

    BSContainer::ForEachResult PowerArmor_lambda_6da538b7_operator_call(const ArmorStackPair& arArmorStackPair) const;
};

// src: PC_PDB_2019 0x1409d1200
BSContainer::ForEachResult PowerArmorUnequipLambda::PowerArmor_lambda_6da538b7_operator_call(const ArmorStackPair& arArmorStackPair) const
{
    BGSObjectInstance object(arArmorStackPair.pArmor, 0);

    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(pActor, object, 1, 0, 0xFFFFFFFF, false, true, false, false, 0);

    TBO_InstanceData* pInstanceData = object.spInstanceData;
    if (pInstanceData && _InterlockedDecrement(&pInstanceData->iRefCount) == 0) {
        delete pInstanceData;
    }

    ITEM_REMOVE_REASON eReason = *ppFurniture ? IRR_STORE_IN_CONTAINER : IRR_NONE;
    unsigned int uiStackID = arArmorStackPair.uiStackID;
    TESBoundObject* pArmor = arArmorStackPair.pArmor;

    RemoveItemData data;
    data.pObject = pArmor;
    data.pOtherContainer = 0;
    data.pDropLoc = 0;
    data.iNumber = 1;
    data.eReason = eReason;
    data.pRotate = 0;

    if (uiStackID != 0xFFFFFFFF) {
        const BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(reinterpret_cast<BSTSmallArrayHeapAllocator<16>*>(&data.StackDataA));
        unsigned int uiIndex = data.StackDataA.AddUninitialized(allocator, data.StackDataA.uiAllocSize, 4);
        if (uiIndex != 0xFFFFFFFF) {
            void* pBuffer = data.StackDataA.uiUsingInternalBuffer ? (void*)&data.StackDataA.Buffer
                                                                             : data.StackDataA.Buffer.pExternalBuffer;
            unsigned int* pSlot = (unsigned int*)pBuffer + uiIndex;
            if (pSlot) {
                *pSlot = uiStackID;
            }
        }
    }

    data.pOtherContainer = *ppFurniture;
    pActor->RemoveItem(data);

    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_PowerArmor_lambda_6da538b7_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409d1bc0  game/ai/PowerArmor.cpp:725
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerArmor_DoActorToFurnitureSwap {
#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject : public TESForm {};
class TESObjectARMO : public TESBoundObject {};
class TESObjectREFR;
class Actor;
class PlayerCharacter {
public:
  struct ScopedInventoryChangeMessageContext {
    bool state[2];
    ScopedInventoryChangeMessageContext(bool, bool);
    ~ScopedInventoryChangeMessageContext();
  };
};
template <class L> struct WritePolicy {
  static void Lock(L &lock) { lock.LockForWrite(); }
  static void Unlock(L &lock) { lock.UnlockWrite(); }
};
template <class L> struct ReadPolicy {
  static void Lock(L &lock) { lock.LockForRead(); }
  static void Unlock(L &lock) { lock.UnlockRead(); }
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void Remove(unsigned char type) {
    BSAutoLock<BSReadWriteLock, WritePolicy> guard(ExtraRWLock);
    ExtraData.RemoveExtra(type);
  }
};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  static BGSInventoryItem &GetScratchItem();
  ~BGSInventoryItem();
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    unsigned *heap;
    unsigned buffer[4];
  };
  BSTSmallArrayHeapAllocatorCore() {
    capacity = 0;
    local = 1;
  }
  void Deallocate();
};
struct StackIndices : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  ~StackIndices() {
    if (local || heap) {
      Deallocate();
      size = 0;
    }
  }
};
struct RemoveItemData {
  StackIndices stacks;
  TESBoundObject *object;
  int count, reason;
  TESObjectREFR *otherContainer;
  void *dropLocation, *rotation;
  RemoveItemData(TESBoundObject *obj)
      : object(obj), count(1), reason(0), otherContainer(0), dropLocation(0),
        rotation(0) {}
};
struct BGSInventoryList {
  char eventSource[0x58];
  char data[0x20];
  BSReadWriteLock lock;
};
class TESObjectREFR : public TESForm {
public:
  struct Methods {
    void *prior[109];
    void (*RemoveItem)(TESObjectREFR *, unsigned *, RemoveItemData *);
    void *inventory[4];
    void (*SetEquipStateLocked)(TESObjectREFR *, TESBoundObject *, bool);
  };
  Methods *methods() { return *reinterpret_cast<Methods **>(this); }
  char referenceComponents[0xf8 - 0x20];
  BGSInventoryList *inventoryList;
  ExtraDataList *extraList;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
enum PROCESS_TYPE { PROCESS_NONE = 4 };
struct Items : BSTArrayHeapAllocator, BSTArrayBase {
  Items() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, 6, sizeof(BGSInventoryItem));
  }
  ~Items() {
    if (BGSInventoryItem *entry = static_cast<BGSInventoryItem *>(data)) {
      if (size) {
        size_t count = size;
        do {
          entry->~BGSInventoryItem();
          ++entry;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    BGSInventoryItem *current;
    explicit Iterator(BGSInventoryItem *p) : current(p) {}
    Iterator &operator++() {
      ++current;
      return *this;
    }
    BGSInventoryItem &operator*() const { return *current; }
    bool operator!=(const Iterator &rhs) const {
      return current != rhs.current;
    }
  };
  Iterator begin() const {
    BGSInventoryItem *first = static_cast<BGSInventoryItem *>(data);
    if (!size)
      first = 0;
    return Iterator(first);
  }
  Iterator end() const {
    BGSInventoryItem *last;
    if (!size)
      last = 0;
    else
      last = static_cast<BGSInventoryItem *>(data) + size;
    return Iterator(last);
  }
};
struct CollectItems {
  Items &items;
};
struct CollectContainer {
  BGSInventoryItem &scratch;
  CollectItems &collect;
};
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(void *, CollectItems &);
extern void TESContainer_ForEachContainerObject_lambda_4115239c(TESContainer *, CollectContainer &);
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instance;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instance;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class ActorEquipManager;
extern int Actor_GetProcessLevel(Actor const *self);
extern class TESContainer *TESObjectREFR_HasContainer(TESObjectREFR const *self);
extern class TESObjectARMO *PowerArmor_GetPowerArmorArmorObject(class Actor &arForActor,
                                          bool abIgnoreInArmor);
extern void TransferWornArmorToFurniture(class TESObjectREFR *apArmorFurniture,
                          class Actor &arWearer,
                          class TESObjectARMO &arPowerArmorObject);
extern void TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(TaskQueueInterface *self,
                          class TESObjectREFR *apFurniture,
                          bool abForceFurnitureUpdate,
                          class BGSInventoryItem *apTempItemToAdd,
                          bool abHideCore, bool abRevealFurniture);
extern bool ActorEquipManager_UnequipObject(ActorEquipManager *self, class Actor *apActor,
                          class BGSObjectInstance const &arObject,
                          unsigned int auiNumber,
                          class BGSEquipSlot const *apSlot,
                          unsigned int auiStackID, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                          class BGSEquipSlot const *apSlotBeingReplaced);
extern void ExtraDataList_SetPowerArmorRace(ExtraDataList *self, class TESRace *pRace);
extern void Actor_ReEquipAll(Actor *self);
extern void AIProcess_Set3DUpdateFlag(AIProcess *self, int aeFlag);
extern void PowerArmor_RepositionFurnitureOnExit(class Actor &arWearer,
                          class TESObjectREFR &arFurniture);
extern void ExtraDataList_SetPowerArmorState(ExtraDataList *self, char acNewState);
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
namespace PowerArmor {
// src: PC_PDB_2019 0x1409d1bc0
void DoActorToFurnitureSwap(Actor &arWearer, TESObjectREFR &arFurniture,
                            PROCESS_TYPE aProcessTypeOverride) {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(
      true, false);
  int process = aProcessTypeOverride == PROCESS_NONE ? Actor_GetProcessLevel(&arWearer)
                                                     : aProcessTypeOverride;
  arFurniture.extraList->Remove(0x35);
  arWearer.extraList->Remove(0xd4);
  Items aItemsToRemove;
  CollectItems collect = {aItemsToRemove};
  if (BGSInventoryList *list = arFurniture.inventoryList) {
    BSAutoLock<BSReadWriteLock, ReadPolicy> guard(list->lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(list->data, collect);

  } else if (TESContainer *container = TESObjectREFR_HasContainer(&arFurniture)) {
    CollectContainer fromContainer = {BGSInventoryItem::GetScratchItem(),
                                      collect};
    TESContainer_ForEachContainerObject_lambda_4115239c(container, fromContainer);
  }
  for (auto &item : aItemsToRemove) {
    RemoveItemData data(item.pObject);
    unsigned handle;
    arFurniture.methods()->RemoveItem(&arFurniture, &handle, &data);
  }
  if (TESObjectARMO *armor = PowerArmor_GetPowerArmorArmorObject(arWearer, false)) {
    TransferWornArmorToFurniture(&arFurniture, arWearer, *armor);
    if (process < 2)
      TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(TaskQueueInterface_pInstance, &arFurniture, false, 0, false, true);
    arWearer.methods()->SetEquipStateLocked(&arWearer, armor, false);
    {
      BGSObjectInstance instance(armor, 0);
      ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, &arWearer, instance, 1, 0, ~0u, false, true,
                    false, false, 0);
    }
    RemoveItemData data(armor);
    unsigned handle;
    arWearer.methods()->RemoveItem(&arWearer, &handle, &data);
  }
  ExtraDataList_SetPowerArmorRace(arWearer.extraList, 0);
  Actor_ReEquipAll(&arWearer);
  if (process < 2) {
    AIProcess_Set3DUpdateFlag(arWearer.pCurrentProcess, 0x520);
  }
  PowerArmor_RepositionFurnitureOnExit(arWearer, arFurniture);
  ExtraDataList_SetPowerArmorState(arWearer.extraList, 5);
}
} // namespace PowerArmor
}   // namespace ns_PowerArmor_DoActorToFurnitureSwap
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409d21b0  game/ai/PowerArmor.cpp:923
namespace ns_PowerArmor_EventHandler_ProcessEvent_TESHitEvent {
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0
};

class BGSBodyPartData;

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo
{
public:
    char pad_0000[0x170];
    int eAVType;   // 0x170
};

// The actor value singleton; only the health entry is read here.  src: PC_PDB_2019 (ActorValue)
class ActorValue
{
public:
    char pad_0000[0xd8];
    ActorValueInfo* pHealth;   // 0xd8
};

// src: PC_PDB_2019 (BGSBodyPart)
class BGSBodyPart
{
public:
    struct PART_DATA
    {
        ActorValueInfo* pActorValue;   // 0x100
        char pad_0008[0xe];
        unsigned char cHealthPercent;  // 0x116
    };

    char pad_0000[0x100];
    PART_DATA Data;   // 0x100
};

// src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;                   // 0x00
    TBO_InstanceData* spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// src: PC_PDB_2019 (HitData)
class HitData
{
public:
    char pad_0000[0x40];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;          // 0x40
    unsigned int uiPad44;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;  // 0x48
    unsigned int uiPad4C;
    BGSAttackData* pUnk50;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                                     // 0x58
    char pad_0068[0x28];
    float fHealthDamage;                                                          // 0x90
    float fUnk94;
    float fUnk98;
    float fLimbDamage;                                                            // 0x9c
    char pad_00a0[0x30];
    int eDamageLimb;                                                              // 0xd0
    char pad_00d4[0xc];
};

// src: PC_PDB_2019 (TESHitEvent)
class TESHitEvent
{
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;

    HitData kHitData;           // 0x00
    char pad_00e0[0x20];
    bool bUsesHitData;          // 0x100
};

// src: PC_PDB_2019 (Explosion)
class Explosion
{
public:
    struct ExplodedLimb
    {
        int eLimb;          // 0x00
        char pad_0004[0x14];
    };

    const BSTArray<ExplodedLimb, BSTArrayHeapAllocator>* GetAffectedLimbArray(TESObjectREFR* apRef);
};

// Walks the limbs an explosion hit.  src: PC_PDB_2019 (BSTArray iterator)
struct ExplodedLimbIterator
{
    ExplodedLimbIterator(const Explosion::ExplodedLimb* apLimb) : pLimb(apLimb) {}
    ExplodedLimbIterator(const ExplodedLimbIterator& arOther) : pLimb(arOther.pLimb) {}
    const Explosion::ExplodedLimb& operator*() const { return *pLimb; }
    ExplodedLimbIterator& operator++()
    {
        ++pLimb;
        return *this;
    }
    bool operator!=(const ExplodedLimbIterator& arOther) const { return pLimb != arOther.pLimb; }

    const Explosion::ExplodedLimb* pLimb;
};

// src: PC_PDB_2019 (BGSBodyPartData)
class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(int aeLimb) const;   // GetBodyPart
};

// The actor calls of this handler.  src: PC_PDB_2019 (Actor)
class PowerArmorActor : public Actor
{
public:
    BGSBodyPartData* Actor_GetBodyPartData() const;                                                          // GetBodyPartData
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const;                                         // GetUnarmedWeapon
    void Actor_ModActorValue_Actor_ActorValueOwner_2(int aeModifier, const ActorValueInfo& arInfo, float afDelta, Actor* apCause);   // ModActorValue
};

// src: PC_PDB_2019 (ActorValueOwner, slots 0-3)
class ActorValueReader
{
public:
    virtual ~ActorValueReader();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 (IKeywordFormBase, slot 1)
class KeywordFormReader
{
public:
    virtual ~KeywordFormReader();
    virtual bool HasKeyword(const void* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR, slot 180)
class ExplosionCastable
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual Explosion* AsExplosion();
};



// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the pointer when the handle is stale. The game compiles this template member out of
    // line in every file that uses it, and this handler depends on its body being visible: the compiler can then see
    // what the call does with arSmartPointer, and that decides which registers hold the two references below and
    // where they are read again. The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
                arSmartPointer = 0;
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};
const void* PowerArmor_GetPreventArmorDamageKeyword();                // the keyword that keeps power armor from taking damage
void* ExtraDataList_GetPowerArmorRace(const void* apExtra);   // ExtraDataList::GetPowerArmorRace
// src: PC_PDB_2019 (BGSEntryPoint); the two entry points this handler runs keep their numbers as names
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ENTRY_POINT_4 = 4,
        ENTRY_POINT_115 = 0x73
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};
namespace PowerArmor
{
BGSBodyPart* GetInternalBodyPartForDamage(Actor* apActor, BGSBodyPart* apBodyPart);
}
namespace
{
void DamageExternalLimb(Actor& arActor, const HitData& arHitData, BGSBodyPart& arPart);
}

extern TESObjectWEAP* pDefaultUnarmedWeapon;   // the default unarmed weapon

namespace PowerArmor
{
class EventHandler
{
public:
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*);
};
}

// src: PC_PDB_2019 0x1409d21b0
BSEventNotifyControl PowerArmor::EventHandler::ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*)
{
    bool bPreventsDamage = false;
    TESObjectREFR* pTarget = arEvent.GetTarget();
    if (!pTarget || !ExtraDataList_GetPowerArmorRace(pTarget->spExtraList.pPtr) || !arEvent.bUsesHitData)
        return BSEventNotifyControl_Continue;

    PowerArmorActor* pActor = pTarget->cFormType == 0x41 ? static_cast<PowerArmorActor*>(pTarget) : nullptr;
    if (pActor)
    {
        NiPointer<TESObjectREFR> spsourceRef;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSource = arEvent.kHitData.hSourceRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSource, spsourceRef);
        Explosion* pExplosion = spsourceRef.m_pObject ? reinterpret_cast<ExplosionCastable*>(spsourceRef.m_pObject)->AsExplosion() : nullptr;

        bPreventsDamage = reinterpret_cast<KeywordFormReader*>(static_cast<IKeywordFormBase*>(pTarget))->HasKeyword(PowerArmor_GetPreventArmorDamageKeyword(), nullptr);

        if (pExplosion)
        {
            BGSBodyPartData* pBodyPartData = pActor->Actor_GetBodyPartData();
            const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>* pLimbs = pExplosion->GetAffectedLimbArray(pActor);
            if (pBodyPartData && pLimbs)
            {
                ExplodedLimbIterator kIter(pLimbs->size == 0 ? 0 : static_cast<const Explosion::ExplodedLimb*>(pLimbs->data));
                ExplodedLimbIterator kEnd(pLimbs->size == 0 ? 0 : static_cast<const Explosion::ExplodedLimb*>(pLimbs->data) + pLimbs->size);
                for (; kIter != kEnd; ++kIter)
                {
                    BGSBodyPart* pBodyPart = pBodyPartData->GetBodyPart((*kIter).eLimb);
                    BGSBodyPart* pInternalPart = PowerArmor::GetInternalBodyPartForDamage(pActor, pBodyPartData->GetBodyPart((*kIter).eLimb));
                    if (pInternalPart)
                    {
                        ActorValueInfo* pActorValue = pInternalPart->Data.pActorValue;
                        if (pActorValue && pActorValue->eAVType == 5)
                        {
                            float fDamage = arEvent.kHitData.fHealthDamage;
                            if (fDamage > 0.0f)
                            {
                                unsigned char cHealthPercent = pInternalPart->Data.cHealthPercent;
                                ActorValue& rActorValues = BSTSingletonImplicit<ActorValue>::QInstance();
                                float fBaseHealth = reinterpret_cast<ActorValueReader*>(static_cast<ActorValueOwner*>(pActor))->GetBaseActorValue(*rActorValues.pHealth);
                                float fconditionPercent = fDamage / (fBaseHealth * (cHealthPercent * 0.01f)) * 100.0f;

                                TESObjectREFR* pCause = arEvent.GetCause();
                                Actor* pSourceActor = nullptr;
                                if (pCause)
                                    pSourceActor = pCause->cFormType == 0x41 ? static_cast<Actor*>(pCause) : nullptr;
                                BGSObjectInstance causeInstance(pCause, nullptr);
                                BGSObjectInstance unarmedInstance(pSourceActor ? static_cast<PowerArmorActor*>(pSourceActor)->Actor_GetUnarmedWeapon() : BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon, nullptr));
                                const BGSObjectInstance* pWeapon = arEvent.kHitData.Weapon.pObject ? &arEvent.kHitData.Weapon : &unarmedInstance;
                                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_4, pActor, &causeInstance, pWeapon, &fconditionPercent);
                                if (pSourceActor)
                                {
                                    BGSObjectInstance targetInstance(pActor, nullptr);
                                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_115, pSourceActor, &targetInstance, pWeapon, &fconditionPercent);
                                }
                                pActor->Actor_ModActorValue_Actor_ActorValueOwner_2(AVM_DAMAGE, *pActorValue, -fconditionPercent, pSourceActor);
                            }
                        }
                    }
                    else if (!bPreventsDamage)
                    {
                        DamageExternalLimb(*pActor, arEvent.kHitData, *pBodyPart);
                    }
                }
            }
        }
        else
        {
            int eLimb = arEvent.kHitData.eDamageLimb;
            if (eLimb != 17 && eLimb != -1)
            {
                BGSBodyPartData* pBodyPartData = pActor->Actor_GetBodyPartData();
                BGSBodyPart* pBodyPart = pBodyPartData ? pBodyPartData->GetBodyPart(eLimb) : nullptr;
                BGSBodyPart* pInternalPart = PowerArmor::GetInternalBodyPartForDamage(pActor, pBodyPart);
                if (pInternalPart)
                {
                    ActorValueInfo* pActorValue = pInternalPart->Data.pActorValue;
                    if (pActorValue && pActorValue->eAVType == 5)
                    {
                        float flimbDamage = arEvent.kHitData.fLimbDamage;
                        const BGSObjectInstance& rHitWeapon = arEvent.kHitData.Weapon;
                        NiPointer<Actor> spaggressor;
                        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor = arEvent.kHitData.hAggressor;
                        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hAggressor, spaggressor);
                        Actor* pAggressor = spaggressor.m_pObject;
                        BGSObjectInstance aggressorInstance(pAggressor, nullptr);
                        BGSObjectInstance unarmedInstance(pAggressor ? static_cast<PowerArmorActor*>(pAggressor)->Actor_GetUnarmedWeapon() : BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon, nullptr));
                        const BGSObjectInstance* pWeapon = rHitWeapon.pObject ? &rHitWeapon : &unarmedInstance;
                        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_4, pActor, &aggressorInstance, pWeapon, &flimbDamage);
                        if (Actor* pAggressorRef = spaggressor.m_pObject)
                        {
                            BGSObjectInstance targetInstance(pActor, nullptr);
                            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_115, pAggressorRef, &targetInstance, pWeapon, &flimbDamage);
                        }
                        pActor->Actor_ModActorValue_Actor_ActorValueOwner_2(AVM_DAMAGE, *pActorValue, -flimbDamage, spaggressor.m_pObject);
                    }
                }
                else if (pBodyPart && !bPreventsDamage)
                {
                    DamageExternalLimb(*pActor, arEvent.kHitData, *pBodyPart);
                }
            }
        }
        return BSEventNotifyControl_Continue;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_PowerArmor_EventHandler_ProcessEvent_TESHitEvent

// @f4 0x1409d3100  game/ai/PowerArmor.cpp:1371
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerArmor_lambda_c8558838_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    // Calls the functor on each item until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& aFunctor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (aFunctor(*it) != BSContainer::CONTINUE)
                return BSContainer::STOP;
        }
        return BSContainer::CONTINUE;
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};



namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

class NiNode;

namespace BGSMod
{
void DetachParentsAddedByNode(NiPointer<NiAVObject>& arNode, NiNode& arParent);
}


extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

// The child visitor's captures: the mod and the list it fills.
struct CollectNodesAddedByMod
{
    CollectNodesAddedByMod(const BGSMod::Attachment::Mod*& arMod, BSScrapArray<NiAVObject*>& arNodes) :
        pmod(arMod), nodesToRemove(arNodes)
    {
    }

    const BGSMod::Attachment::Mod*& pmod;
    BSScrapArray<NiAVObject*>& nodesToRemove;
};

class NiNode
{
public:
    void ForEachChild(const CollectNodesAddedByMod& arFunctor);   // NiNode::ForEachChild for that visitor
};

// The inner step's closure: culls a collected node, unhooks it from the parents the mod added and queues its detach.
struct DetachCollectedNode
{
    DetachCollectedNode(NiNode*& arNode) : pNode(arNode) {}

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        apChild->SetAppCulled(true);
        NiPointer<NiAVObject> spChild(apChild);
        BGSMod::DetachParentsAddedByNode(spChild, *pNode);
        TaskQueueInterface_pInstance->QueueNodeDetach(apChild);
        return BSContainer::CONTINUE;
    }

    NiNode*& pNode;
};

// RemoveModGeometry's per-mod step. The original is a lambda (its parameter pmod and its local nodesToRemove keep
// their names); its closure, which holds the node by reference, is written out as a struct, and so are the two
// lambdas it uses.
struct RemoveModGeometryFunctor
{
    BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* pmod) const;

    NiNode*& pNode;
};

// src: PC_PDB_2019 0x1409d3100
BSContainer::ForEachResult RemoveModGeometryFunctor::operator()(const BGSMod::Attachment::Mod* pmod) const
{
    BSScrapArray<NiAVObject*> nodesToRemove(2);
    NiNode& rNode = *pNode;
    rNode.ForEachChild(CollectNodesAddedByMod(pmod, nodesToRemove));
    nodesToRemove.ForEach(DetachCollectedNode(pNode));
    return BSContainer::CONTINUE;
}
}   // namespace ns_PowerArmor_lambda_c8558838_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409d5000  game/ai/PowerArmor.cpp:2995
namespace ns_PowerArmor_lambda_9e61a92d_operator_call {
class BGSMod;


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
    BSReadWriteLock* pLock;
};


enum { EXTRA_OBJECT_INSTANCE = 0x35 };

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    BSExtraData* GetByType(uint8_t aeType)
    {
        BSAutoReadLock lock(&ExtraLock);
        return List.GetExtraData(aeType);
    }
    void* vtable;
    BaseExtraList List;
    BSReadWriteLock ExtraLock;
};


class TESObjectARMOPad
{
public:
    virtual ~TESObjectARMOPad();
    char pad08[0x1E0 - 0x8];
};

class TESObjectARMO : public TESObjectARMOPad, public BGSBipedObjectForm
{
};

struct BGSObjectInstance {
    TESObjectARMO* pObject;
    TBO_InstanceData* pInstanceData;
};

struct Stack {
    void* vtable;
    uint32_t uiRefCount;
    Stack* pNextStack;
    ExtraDataList* pExtra;
};

struct ModVisitInner {
    void*& rModList;
    TBO_InstanceData*& rpInstanceData;
    void*& rResult;
};

struct ModVisitOuter {
    bool& rbFound;
    ModVisitInner& rInner;
};

struct ModVisitor {
    ModVisitOuter& rOuter;
};

// BGSObjectInstanceExtra::ForEachModIndexData<lambda>
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(BSExtraData* apInstanceExtra, ModVisitor& arVisitor);

struct EquipStackVisitor {
    BGSObjectInstance*& rpInstance;
    BGSObjectInstance& rIgnoredInstance;
    Stack*& rpIgnoredStack;
    TESObjectARMO*& rpArmor;
    void*& rModList;
    void*& rResult;
};

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

BSContainer::ForEachResult PowerArmor_lambda_9e61a92d_operator_call(EquipStackVisitor& arSelf, Stack& arStack)
{
    BGSObjectInstance* pInstance = arSelf.rpInstance;
    bool bVisit = true;
    if (pInstance && (pInstance != &arSelf.rIgnoredInstance || arSelf.rpIgnoredStack != &arStack)) {
        TESObjectARMO* pArmor = arSelf.rpArmor;
        bVisit = !pArmor->FillsMatchingBipedSlots(pInstance->pObject);
    }
    if (bVisit) {
        BSExtraData* pInstanceExtra = arStack.pExtra->GetByType(EXTRA_OBJECT_INSTANCE);
        if (pInstanceExtra) {
            TBO_InstanceData* parmorinstdata = arStack.pExtra->GetInstanceData();
            bool bFound = false;
            ModVisitInner inner = { arSelf.rModList, parmorinstdata, arSelf.rResult };
            ModVisitOuter outer = { bFound, inner };
            ModVisitor visitor = { outer };
            BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(pInstanceExtra, visitor);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_PowerArmor_lambda_9e61a92d_operator_call

// @f4 0x1409d5320  game/ai/PowerArmor.cpp:3194
namespace ns_HandleBatteryAddedToEnteringActor {
class TESBoundObject;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}



class BSExtraData {
public:
    BSExtraData(uint8_t aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BGSObjectInstanceExtra() : BSExtraData(0x35), pValues(0) {}
    virtual ~BGSObjectInstanceExtra();

    void AddMod(const BGSMod::Attachment::Mod& arMod, uint8_t aucAttachIndex, uint8_t aucRank, bool abRemove);

    void* pValues;
    uint64_t unk20;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);

    BSExtraData* pHead;
    void* pPresenceBitfield;
    uint64_t pFlags;
};

class ExtraDataList {
public:
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    ExtraDataList();

    BSExtraData* GetExtraData(uint8_t aucType) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(m_lock);
        return m_extraData.GetExtraData(aucType);
    }

    BSExtraData* AddExtra(BSExtraData* apExtra) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(m_lock);
        return m_extraData.AddExtra(apExtra);
    }

    uint64_t refCount;
    BaseExtraList m_extraData;
    BSReadWriteLock m_lock;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apPtr);

    T* pPtr;
};

struct FindBatteryModFunctor {
    FindBatteryModFunctor(TESBoundObject& arBattery, BGSMod::Attachment::Mod*& arpMod)
        : pBattery(&arBattery), ppMod(&arpMod) {}

    TESBoundObject* pBattery;
    BGSMod::Attachment::Mod** ppMod;
};

class TESDataHandler {
public:
    void ForEachFormOfType(int aFormType, const FindBatteryModFunctor& aFunctor);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

static inline BGSMod::Attachment::Mod* FindBatteryMod(TESBoundObject& arBattery) {
    BGSMod::Attachment::Mod* pBatteryMod = 0;
    FindBatteryModFunctor functor(arBattery, pBatteryMod);
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(COBJ_ID, functor);
    return pBatteryMod;
}

namespace {

// src: PC_PDB_2019 0x1409d5320
void HandleBatteryAddedToEnteringActor(
    TESBoundObject& arBattery,
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>& arspNewArmorExtra)
{
    BGSMod::Attachment::Mod* pBatteryMod = FindBatteryMod(arBattery);

    if (pBatteryMod) {
        if (!arspNewArmorExtra.pPtr) {
            arspNewArmorExtra = new ExtraDataList();
        }

        ExtraDataList* pExtra = arspNewArmorExtra.pPtr;
        BGSObjectInstanceExtra* pObjInst =
            static_cast<BGSObjectInstanceExtra*>(pExtra->GetExtraData(0x35));
        if (!pObjInst) {
            pObjInst = new BGSObjectInstanceExtra();
            arspNewArmorExtra.pPtr->AddExtra(pObjInst);
        }

        pObjInst->AddMod(*pBatteryMod, 0, 1, true);
    }
}

} // namespace
}   // namespace ns_HandleBatteryAddedToEnteringActor

// @f4 0x1409d8120  bscore/BSTArray.h:700
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ForEach_lambda_e17eb040 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};

	template <class Container, class Functor>
	ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
	{
		ForEachResult eResult = kContinue;
		for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it)
		{
			eResult = arFunctor(*it);
			if (eResult != kContinue)
				break;
		}
		return eResult;
	}
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	typedef BSTArrayIterator<T> iterator;
	iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
	iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};



namespace BGSMod { void DetachParentsAddedByNode(NiPointer<NiAVObject>& rspObject, NiNode& arNode); }
extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct DetachFunctor
{
	NiNode*& rpNode;
	BSContainer::ForEachResult operator()(NiAVObject* apObject) const
	{
		apObject->SetAppCulled(true);
		NiPointer<NiAVObject> spObject(apObject);
		BGSMod::DetachParentsAddedByNode(spObject, *rpNode);
		TaskQueueInterface_pInstance->QueueNodeDetach(apObject);
		return BSContainer::kContinue;
	}
};

BSContainer::ForEachResult BSTArray_NiAVObject_BSScrapArrayAllocator_ForEach_lambda_e17eb040(BSTArray<NiAVObject*, BSScrapArrayAllocator>& arArray, DetachFunctor& functor)
{
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	BSTArray<NiAVObject*, BSScrapArrayAllocator>::iterator itBegin = arArray.begin();
	BSTArray<NiAVObject*, BSScrapArrayAllocator>::iterator& it = itBegin;
	for (BSTArray<NiAVObject*, BSScrapArrayAllocator>::iterator itEnd = arArray.end(); it != itEnd; ++it)
	{
		eResult = functor(*it);
		if (eResult != BSContainer::kContinue)
			break;
	}
	return eResult;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ForEach_lambda_e17eb040

// @f4 0x1409d8a20  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm {
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    BGSInventoryItem(BGSInventoryItem& other);

    TESBoundObject* pObject;
    void* pStackData;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<BGSInventoryItem> on the heap allocator.
class Unknown_Items : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BGSInventoryItem& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSInventoryItem));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSInventoryItem*>(data) + index) BGSInventoryItem(item);
        }
    }
};

// Copies every item of form type 0x1d into another array.
struct Unknown_Lambda {
    Unknown_Result operator()(BGSInventoryItem& item) const
    {
        if (item.pObject->cFormType == 0x1d) {
            rItems.Add(item);
        }
        return kContinue;
    }

    Unknown_Items& rItems;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(BGSInventoryItem* item) : item(item) {}
    BGSInventoryItem*& Get() { return item; }
    BGSInventoryItem& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    BGSInventoryItem* item;
};

// A BSTArray<BGSInventoryItem> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<BGSInventoryItem*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSInventoryItem*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Visits every item until the functor stops.  src: PC_PDB_2019 0x1409d8a20 (BSTArray::ForEach)
    Unknown_Result BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(Unknown_Lambda& functor);
};

Unknown_Result Unknown_Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(Unknown_Lambda& functor)
{
    Unknown_Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d

// @f4 0x1409da6b0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_037cda40 {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_bbf2af62(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_bbf2af62(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_037cda40

// @f4 0x1409da740  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_053df561 {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_053df561(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_4ddb5175(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_053df561(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_4ddb5175(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_053df561

// @f4 0x1409da7d0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d6afe4bd {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_35866f85(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_35866f85(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d6afe4bd

// @f4 0x1409da860  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6471e187 {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6471e187(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_50683bdc(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6471e187(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_50683bdc(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6471e187

// @f4 0x1409da8f0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_9b45627d {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9b45627d(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_c3f739a5(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9b45627d(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_c3f739a5(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_9b45627d

// @f4 0x1409daa10  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_58ed5df1 {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_329ee52b(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_329ee52b(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_58ed5df1

// @f4 0x1409daaa0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0d312ab5 {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0d312ab5(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_126c710e(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0d312ab5(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_126c710e(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0d312ab5

// @f4 0x1409dab30  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_eaddc55d {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_4115239c(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_4115239c(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_eaddc55d

// @f4 0x1409dabc0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_f59a42b8 {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f59a42b8(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_99958991(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f59a42b8(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_99958991(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_f59a42b8

// @f4 0x1409dac50  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_fde4714d {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fde4714d(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_79eb443c(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fde4714d(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_79eb443c(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_fde4714d

// @f4 0x1409db4a0  shared/formcomponents/TESForm.h:1585
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_df568f18 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1409db4a0 (the target)
// src: PDB 1.10.155 (namespace, class, struct, union, enumeration, member, method and parameter names, the captured
// locals' names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class EnchantmentItem;



// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin and end, const and not)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (struct template BSTTuple: the pair's two members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (union SharedVal: the value as an integer or a float)
    union SharedVal
    {
        unsigned int i;
        float f;
    };

    // src: PDB 1.10.155 (the free function templates)
    template <class TFunctor>
    void ForEachPair(const TFunctor& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);

    template <class TFunctor>
    void ForEachPairFloat(const TFunctor& arFunc, BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);
}


// src: PDB 1.10.155 (class TESObjectARMO, the class of its nested struct; struct TESObjectARMO::InstanceData: the base,
// the members up to the damage types and the member template ForEachDamageType; the size, 0x58)
class TESObjectARMO
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        template <class TFunctor>
        void ForEachDamageType(const TFunctor& arFunc) const;

        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;   // 10
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;  // 18
        BGSBlockBashData* pBlockBashData;                                   // 20
        BGSKeywordForm* pKeywords;                                          // 28
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;  // 30
        uint8_t unknown038[0x20];
    };
};

namespace
{
    // The lambda inside this function's functor, written out as the closure the compiler generates (its constructor, its
    // captures and its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda inside the call operator of GetArmorDamageResistance's lambda: its constructor, its
    // captures in their order, its call operator and their parameters)
    class lambda_f1e13723063e08eff8ec9aa4633260da
    {
    public:
        lambda_f1e13723063e08eff8ec9aa4633260da(TESForm*& _ApwResistedTypeForm, float& _FtotalDamageResistance,
                                                bool& _BfoundMatchingResistance)
            : apwResistedTypeForm(_ApwResistedTypeForm),
              ftotalDamageResistance(_FtotalDamageResistance),
              bfoundMatchingResistance(_BfoundMatchingResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwArmorResistTypeForm, unsigned int auiArmorResistValue) const
        {
            if (apwResistedTypeForm == apwArmorResistTypeForm)
            {
                ftotalDamageResistance += static_cast<float>(auiArmorResistValue);
                bfoundMatchingResistance = true;
            }
            return bfoundMatchingResistance ? BSContainer::Stop : BSContainer::Continue;
        }

        TESForm*& apwResistedTypeForm;
        float& ftotalDamageResistance;
        bool& bfoundMatchingResistance;
    };

    // The lambda of GetArmorDamageResistance (this function's functor), written out as the closure the compiler
    // generates (its constructor, its captures and its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda of `anonymous namespace'::GetArmorDamageResistance: its constructor, its captures in
    // their order and its call operator)
    class lambda_df568f18541b45a21491b5a12813e931
    {
    public:
        lambda_df568f18541b45a21491b5a12813e931(const TESObjectARMO::InstanceData& _ArArmorInstance,
                                                float& _FtotalDamageResistance)
            : arArmorInstance(_ArArmorInstance), ftotalDamageResistance(_FtotalDamageResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwResistedTypeForm, float) const;

        const TESObjectARMO::InstanceData& arArmorInstance;
        float& ftotalDamageResistance;
    };
}

// src: PDB 1.10.155 (BGSTypedFormValuePair::ForEachPair, the instance for the inner lambda; the game inlines it here)
template <>
inline void BGSTypedFormValuePair::ForEachPair<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc,
    const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs)
    {
        for (const BSTTuple<TESForm*, SharedVal>& pair : *apPairs)
        {
            if (arFunc(pair.First, pair.Second.i) == BSContainer::Stop)
                break;
        }
    }
}

// src: PDB 1.10.155 (TESObjectARMO::InstanceData::ForEachDamageType, the instance for the inner lambda; the game inlines
// it here)
template <>
inline void TESObjectARMO::InstanceData::ForEachDamageType<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc) const
{
    BGSTypedFormValuePair::ForEachPair(arFunc, pDamageTypesA);
}

// src: PDB 1.10.155 0x1409d05d0 (the lambda's call operator; the game inlines it here)
inline BSContainer::ForEachResult lambda_df568f18541b45a21491b5a12813e931::operator()(TESForm* apwResistedTypeForm,
                                                                                      float) const
{
    bool bfoundMatchingResistance = false;
    arArmorInstance.ForEachDamageType(
        lambda_f1e13723063e08eff8ec9aa4633260da(apwResistedTypeForm, ftotalDamageResistance, bfoundMatchingResistance));
    return BSContainer::Continue;
}

// The instance of the namespace's free function template for GetArmorDamageResistance's lambda, written as its explicit
// specialization (the primary template is declared only; an explicit instantiation does not bind).
// src: PDB 1.10.155 0x1409db4a0 (BGSTypedFormValuePair::ForEachPairFloat, the instance for that lambda)
template <>
void BGSTypedFormValuePair::ForEachPairFloat<lambda_df568f18541b45a21491b5a12813e931>(
    const lambda_df568f18541b45a21491b5a12813e931& arFunc,
    BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs)
    {
        for (BSTTuple<TESForm*, SharedVal>& pair : *apPairs)
        {
            if (arFunc(pair.First, pair.Second.f) == BSContainer::Stop)
                break;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_df568f18
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
