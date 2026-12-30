// Functions of game/interface/menus/ContainerMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "OBJ_REFR.h"
#include <new>
#include "MemoryManager.h"
#include "shared/HandleManager.h"
#include "BSFixedString.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "ActorValueOwner.h"
#include "AIProcess.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSEquipSlot.h"
#include "types/ActorCause.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSKeyword.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/BGSFeaturedItemMessage.h"
#include "types/BGSLocation.h"
#include "types/BGSOutfit.h"
#include "types/BGSScene.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSRefAlias.h"

// @f4 0x1412668d0  game/interface/menus/ContainerMenu.cpp:1303
namespace ns_ContainerMenu_ShouldPlantExplosiveWeapon {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};
class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x12];
  unsigned char formType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void DecRef() throw() {
    if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
      DeleteThis();
  }
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refrData[0x100 - 0x30];
  ExtraDataList *extraList;
  char refrData2[0x110 - 0x108];
};
class MagicTarget {
public:
  virtual ~MagicTarget() throw();
  virtual bool AddTarget() throw();
  virtual TESObjectREFR *GetTargetStatsObject() throw();
  virtual bool MagicTargetIsActor() const throw();
  virtual bool IsInvulnerable() const throw();
  char magicTargetData[0x10];
  bool QInvulnerable() const throw() { return IsInvulnerable(); }
};
class Actor : public TESObjectREFR, public MagicTarget {
public:
  char actorData[0x300 - 0x128];
  AIProcess *currentProcess;
};
class BGSExplosion;
class BGSProjectile : public TESForm {
public:
  char projData[0xe8 - 0x20];
  BGSExplosion *explosion;
};
class TESAmmo;
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData;
  char weapData[0x200 - 0x20];
  TESAmmo *ammo;
  char weapData2[0x2cf - 0x208];
  unsigned char type;
  BGSProjectile *GetProjectile(const TESAmmo *apAmmo, const InstanceData *apData) const throw();
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *p = spInstanceData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT {};
  static bool HandleEntryPoint(ENTRY_POINT aEntryPoint, Actor *apPerkOwner, ...) throw();
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(reinterpret_cast<TESForm *>(reinterpret_cast<char *>(rEntry.spPointer.ptr) - 0x20));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned int)spSmartPointerOut.ptr->refCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
extern Actor *pPlayer_2;

class BGSInventoryItem {
public:
  TESForm *object;
};

class ContainerMenuBase {
public:
  virtual ~ContainerMenuBase();
  char pad08[0x410 - 0x8];
  int eMode;
  char pad414[0x428 - 0x414];
  BSPointerHandle<TESObjectREFR> hContainerRef;
  unsigned pad42c;
};
class ContainerMenu : public ContainerMenuBase {
public:
  BSGFxShaderFXTarget* pPickpocketInfo_mc;
  unsigned int uiValueStolenFromContainer;
  bool bContainerAccessed;
  bool bAddedTempItems;
  bool bPlantedExplosiveWeapon;
  bool ContainerIsAnimatingOpen;

protected:
  bool ShouldPlantExplosiveWeapon(const BGSInventoryItem &arItem) const;
};

// src: PC_PDB_2019 0x1412668d0
bool ContainerMenu::ShouldPlantExplosiveWeapon(const BGSInventoryItem &arItem) const {
  bool bResult = false;
  if (eMode == 2 && !bPlantedExplosiveWeapon) {
    float fhasPerk = 0.0f;
    NiPointer<TESObjectREFR> spcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainerRef, spcontainer);
    if (spcontainer.ptr) {
      BGSObjectInstance contRefInst(spcontainer.ptr, spcontainer.ptr->extraList->GetInstanceData());
      BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x92, pPlayer_2, &contRefInst, &fhasPerk);
      if (fhasPerk != 0.0f) {
        TESForm *pObject = arItem.object;
        TESObjectWEAP *pWeapon = pObject->formType == 0x2b ? static_cast<TESObjectWEAP *>(pObject) : 0;
        if (pWeapon && (unsigned char)(pWeapon->type - 10) <= 1) {
          BGSProjectile *pProjectile = pWeapon->GetProjectile(pWeapon->ammo, 0);
          if (pProjectile && pProjectile->explosion) {
            Actor *pActor = spcontainer.ptr->formType == 0x41 ? static_cast<Actor *>(spcontainer.ptr) : 0;
            if (pActor && !pActor->QInvulnerable() && !pActor->currentProcess->GetPlantedExplosive())
              bResult = true;
          }
        }
      }
    }
  }
  return bResult;
}
}   // namespace ns_ContainerMenu_ShouldPlantExplosiveWeapon

// @f4 0x1412692b0  game/interface/menus/ContainerMenu.cpp:203
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_nsContainerMenu_ValidFunc_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1412692b0 (function name, the parameters arItem and auiStackID and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, enumerator, member, method, virtual function and template
// argument names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class BGSObjectInstance;
class TESPackage;
class TESTopicInfo;
class DialogueResponse;
class NiAVObject;
class TESActorBase;
class BGSVoiceType;
class TBO_InstanceData;
class TESWaterForm;
class TrapEntry;
class TargetEntry;
class MagicTarget;
class MagicCaster;
class TrapData;
class BSFaceGenNiNode;
class DynamicMemoryManagementPol;
template <class T, int CharacterCount, class Policy>
class BSStringT;
namespace MagicSystem
{
    enum CastingSource {};
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
enum BIPED_OBJECT {};
enum RESET_3D_FLAGS {};
enum IO_TASK_PRIORITY {};
enum MENU_RENDER_CONTEXT {};
class ActorValueInfo;
class TESFaction;
class TESGlobal;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer;
class ExtraDataList;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_STEALING = 1,
    IRR_SELLING = 2,
    IRR_DROPPING = 3,
    IRR_STORE_IN_CONTAINER = 4,
    IRR_STORE_IN_TEAMMATE = 5
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum AQUIRE_TYPE
{
    AQUIRE_TYPE_NONE = 0,
    AQUIRE_TYPE_STEAL = 1,
    AQUIRE_TYPE_BUY = 2,
    AQUIRE_TYPE_PICKPOCKET = 3,
    AQUIRE_TYPE_PICKUP = 4,
    AQUIRE_TYPE_CONTAINER = 5,
    AQUIRE_TYPE_DEADBODY = 6,
    AQUIRE_TYPE_COUNT = 7
};

// src: PDB 1.10.155 (enumeration, the enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex and IsBitwiseNull; the handle manager's interface reads
// the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << AgeBits) - 1) << IndexBits
    };

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

public:
    bool operator!=(const BSUntypedPointerHandle& arOther) const { return iBits != arOther.iBits; }

protected:

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (the Actor and TESObjectREFR instances)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};



// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, member, the comparison, the dereference and the decrement)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator--()
    {
        --pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the shared allocator and base: the constructor, the destructor, operator[],
// AddUninitialized, Add, Clear with its parameter, RBegin and REnd, and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    BSTArrayIterator<T> RBegin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : &this->QBuffer()[size - 1]);
    }
    BSTArrayIterator<T> REnd()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : this->QBuffer() - 1);
    }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor) const;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

class TESObject;
class TESBoundObject;

// src: PDB 1.10.155 (class, base)
class TESObject : public TESForm
{
public:
    virtual bool IsBoundAnimObject();
    virtual TESWaterForm* GetWaterType() const;
    virtual bool IsAutoCalc();
    virtual void SetAutoCalc(bool);
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&, bool);
    virtual void UnClone3D(TESObjectREFR*);
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool ReplaceModel();
    virtual unsigned int IncRef();
    virtual unsigned int DecRef();
    virtual NiAVObject* LoadGraphics(TESObjectREFR*);
};

// src: PDB 1.10.155 (class, base, the destructor; its members are one gap)
class TESBoundObject : public TESObject
{
public:
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData*) const;
    virtual const TBO_InstanceData* GetBaseInstanceData() const;
    virtual bool GetAttachedMarkersVisible() const;
    virtual void SetAttachedMarkersVisible(NiAVObject*);
    virtual bool QSupportsCountPerInstance() const;
    virtual void SetObjectVoiceType(BGSVoiceType*);
    virtual BGSVoiceType* GetObjectVoiceType() const;
    virtual BGSSoundTagComponent* GetSoundForTag(const BSFixedString&);
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&);
    virtual bool ReplaceModel(const char*);
    virtual bool GetActivateText(TESObjectREFR*, BSStringT<char, -1, DynamicMemoryManagementPol>&);
    virtual int CalculateDoFavor(Actor*, bool, TESObjectREFR*, float) const;
    virtual void HandleRemoveItemFromContainer(TESObjectREFR*);
    virtual void OnRemove3D(NiAVObject*);

    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (the virtual destructor and HasKeyword in their slots); a private stand-in, because the shared
// header's IKeywordFormBase leaves HasKeyword unresolved
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (bases); private stand-ins until include/ has them
class TESFullName : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class, base)
class TESRaceForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class, base)
class TESEnchantableForm : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};



// src: PDB 1.10.155 (class, base)
class TESBipedModelForm : public BaseFormComponent
{
    uint8_t unknown008[0x100];
};


// src: PDB 1.10.155 (class, base)
class BGSBipedObjectForm : public BaseFormComponent
{
public:
    virtual bool FillsBipedSlot(BIPED_OBJECT) const;

private:
    uint8_t unknown008[0x8];
};


// src: PDB 1.10.155 (bases, HasKeyword); a private stand-in until include/ has it
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

private:
    uint8_t unknown010[0x10];
};

// src: PDB 1.10.155 (class, base)
class TESDescription : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};



// src: PDB 1.10.155 (class, base)
class TESIcon : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class, base)
class TESValueForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};



// src: PDB 1.10.155 (bases); a private stand-in until include/ has it
class TESObjectARMO : public TESBoundObject,
                      public TESFullName,
                      public TESRaceForm,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSPickupPutdownSounds,
                      public TESBipedModelForm,
                      public BGSEquipType,
                      public BGSBipedObjectForm,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm
{
};

// src: PC_PDB_2019 0x14016a290 (GetFormWeight); src: PDB 1.10.155 (class, base)
class TESWeightForm : public BaseFormComponent
{
public:
    static float GetFormWeight(const TESForm*, const TBO_InstanceData*);

private:
    uint8_t unknown008[0x8];
};

template <class TupleFirst, class TupleSecond>
class BSTTuple;

namespace BGSTypedFormValuePair
{
    struct SharedVal;
}

// src: PDB 1.10.155 (bases); a private stand-in until include/ has it
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
private:
    uint8_t unknown098[0x38];
};

// src: PDB 1.10.155 (bases); a private stand-in until include/ has it
class AlchemyItem : public MagicItem
{
};

// src: PDB 1.10.155 (bases, the two members); a private stand-in until include/ has it
class TESObjectMISC : public TESBoundObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESIcon,
                      public TESValueForm,
                      public TESWeightForm,
                      public BGSDestructibleObjectForm,
                      public BGSMessageIcon,
                      public BGSPickupPutdownSounds,
                      public BGSKeywordForm,
                      public BGSFeaturedItemMessage
{
public:
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA;   // 158
    unsigned char* pDisplayIndexA;                                                                             // 160
};

class BGSInventoryItem;
class ContainerItemExtra;

class BGSInventoryList;

// src: PDB 1.10.155 (namespace, class, members, QInvHandle)
namespace InventoryInterface
{
    // src: PDB 1.10.155 (namespace, class, member)
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }

    private:
        unsigned int uiID;   // 00
    };
}

// src: PC_PDB_2019 0x140aec830 (GetEntryCount); src: PDB 1.10.155 (class, members, QStackID with its parameter auiIndex,
// QInvHandle)
class InventoryUserUIInterfaceEntry
{
public:
    unsigned int GetEntryCount() const;
    unsigned int QStackID(unsigned int auiIndex) const { return usStackIndexA[auiIndex]; }
    const InventoryInterface::Handle& QInvHandle() const { return hInvHandle; }

protected:
    InventoryInterface::Handle hInvHandle;             // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;    // 08
};

// src: PDB 1.10.155 (class, members; the base is one gap)
class InventoryUserUIInterface
{
protected:
    unsigned char unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
    unsigned char unknown079[0x7];
};

// src: PDB 1.10.155 (struct, member, DecRef)
struct BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, Release with its parameter apPtr)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the typedefs PolicyType and ObjectType, member, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    typedef RefCountPolicy<T> PolicyType;
    typedef T ObjectType;

    ~BSTSmartPointer() { PolicyType::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (class, base, the destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};


namespace TESObjectREFRDef
{
    // src: PDB 1.10.155 (class, base)
    class IAliasFunctor;
}

// src: PC_PDB_2019 0x1400989a0 (HasQuestObjectAlias), 0x1400828d0 (CompareListForUI), 0x1400987f0
// (ForEachAliasInExtraInstanceArray); src: PDB 1.10.155 (class)
class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
    bool CompareListForUI(const ExtraDataList& arOther) const;
    void ForEachAliasInExtraInstanceArray(TESObjectREFRDef::IAliasFunctor&) const;
};

namespace TESObjectREFRDef
{
    // src: PDB 1.10.155 (class, base)
    class IAliasFunctor
    {
    public:
        virtual ~IAliasFunctor() {}
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias&) = 0;
    };
}

// src: PDB 1.10.155 (enumeration, the enumerator used)
enum EXTRA_DATA_TYPE
{
    EXTRA_REFERENCE_HANDLE = 0x1c
};

// src: PC_PDB_2019 0x1401a5f80 (GetScratchItem), 0x1401a7c70 (GetStackAt), 0x1401a61f0 (GetInstanceData),
// 0x1401a6390 (IsQuestObject), 0x1401a6c20 (IsEquipped), 0x1401a6d20 (HasExtra), 0x1401a6e50 (GetExtraDataAt),
// 0x1401a6cd0 (GetEquippedStackID); src: PDB 1.10.155 (class, base, member, QObject, the nested stack with its members)
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;          // 10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;      // 18
        unsigned int uiCount;                                                          // 20
        unsigned short usFlags;                                                        // 24
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* QObject() const { return pObject; }
    const Stack* GetStackAt(unsigned int auiIndex) const;
    TBO_InstanceData* GetInstanceData(unsigned int auiStackID) const;
    bool IsQuestObject(unsigned int auiStackID) const;
    bool IsEquipped(unsigned int auiStackID) const;
    bool HasExtra(EXTRA_DATA_TYPE aeExtraType) const;
    const ExtraDataList* GetExtraDataAt(unsigned int auiStackID) const;
    unsigned int GetEquippedStackID() const;

    TESBoundObject* pObject;   // 00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

class TESObjectCELL;
struct LOADED_REF_DATA;
class TESObjectREFR;


// src: PC_PDB_2019 0x1403fc730 (RemoveTemporaryInventoryItems); src: PDB 1.10.155 (class, the first eight bases, the destructor,
// GetBaseActorValue and the new virtual functions up to Is3rdPersonVisible in the PDB's order, the nested struct RemoveItemData,
// GetOwner, the members; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int,
        unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
        int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;

    TESForm* GetOwner() const;

    // src: PC_PDB_2019 0x140411410 (GetHandle); src: PDB 1.10.155 (method)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint8_t unknown060[0x58];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    uint8_t unknown100[0x10];
};

// src: PC_PDB_2019 0x140236510 (the constructor and its parameters); src: PDB 1.10.155 (members)
struct TESObjectREFR::RemoveItemData
{
    RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                   TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
        : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc),
          pRotate(apRotate)
    {
        if (auiStackID != 0xffffffff) StackDataA.Add(auiStackID);
    }

    BSTSmallArray<unsigned int, 4> StackDataA;  // 00
    TESBoundObject* pObject;                     // 20
    int iNumber;                                 // 28
    ITEM_REMOVE_REASON eReason;                  // 2c
    TESObjectREFR* pOtherContainer;              // 30
    const NiPoint3* pDropLoc;                    // 38
    const NiPoint3* pRotate;                     // 40
};

class TESRace;

// src: PDB 1.10.155 (struct, the members up to eBodyObject)
struct RACE_DATA
{
    float fHeight[2];                // 00
    NiPoint3 kWeight[2];             // 08
    int iFlags;                      // 20
    float fAccelerate;               // 24
    float fDecelerate;               // 28
    int eRaceSize;                   // 2c (RACE_SIZE)
    BIPED_OBJECT eHeadObject;        // 30
    BIPED_OBJECT eHairObject;        // 34
    BIPED_OBJECT eBeardObject;       // 38
    float fInjuredHealthPercent;     // 3c
    BIPED_OBJECT eShieldObject;      // 40
    BIPED_OBJECT eBodyObject;        // 44
};

// src: PDB 1.10.155 (class, base, member Data)
class TESRace : public TESForm
{
public:
    uint8_t unknown020[0x160];
    RACE_DATA Data;   // 180
};

// src: PDB 1.10.155 (class, the first base, member pRace)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x308];
    TESRace* pRace;   // 418
    uint8_t unknown420[0x70];
};

// src: PDB 1.10.155 (class, the first base)
class PlayerCharacter : public Actor
{
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem), 0x1401a38f0 (GetStealValue); src: PDB 1.10.155 (class)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
    unsigned int GetStealValue(const unsigned int&, unsigned int, TESObjectREFR*, int, bool) const;
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders: the
// zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// src: PC_PDB_2019 0x14065d360 (ComputePickpocketSuccess); src: PDB 1.10.155 (class)
class AiFormulas
{
public:
    static int ComputePickpocketSuccess(float, float, unsigned int, float, Actor*, Actor*, TESForm*, bool);
};

// src: PDB 1.10.155 (the overload and its parameters), with the body of the game's own copy 0x140014400
inline unsigned int BSMAX(unsigned int iA, unsigned int iB)
{
    return iA > iB ? iA : iB;
}

// src: PC_PDB_2019 0x1402f7b50 (the constructor); src: PDB 1.10.155 (class, members)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

protected:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PC_PDB_2019 0x140560d00 (HandleEntryPoint); src: PDB 1.10.155 (class, the nested enumeration, the enumerator used)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        CAN_PICKPOCKET_EQUIPPED_ITEM = 0x3d
    };

    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

namespace InventoryUserUIUtils
{
    // src: PC_PDB_2019 0x140aed530 (IsValidItem); src: PDB 1.10.155 (function)
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackID);
}

// src: PC_PDB_2019 0x14014f320 (IsGold); src: PDB 1.10.155 (class)
class TESContainer
{
public:
    static bool IsGold(const TESObject* apObject);
};

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1409cb2f0 (IsPowerArmorBattery); src: PDB 1.10.155 (function)
    bool IsPowerArmorBattery(const TESBoundObject* apItemData);
}

// PowerArmor::GetArmorKeyword (src: PDB 1.10.155): the shared map has no name at this address.
BGSKeyword* PowerArmor_GetArmorKeyword();

// src: PDB 1.10.155 (enumeration, enumerators)
enum ContainerMenuMode
{
    LOOT = 0,
    STEALING_FROM_CONTAINER = 1,
    PICKPOCKET = 2,
    TEAMMATE = 3,
    POWER_ARMOR = 4,
    JUNK_JET_RELOAD = 5,
    WORKBENCH = 6,
    SYRINGER_RELOAD = 7,
    STEALING_FROM_POWER_ARMOR = 8
};


// src: PC_PDB_2019 0x140b0c2f0 (UpdateList_Helper); src: PDB 1.10.155 (class, the nested class IValidFunc with its
// members, the constructor with its parameters ahInventoryRef and arMenu, the copy constructor, operator() and the assignment)
class ContainerMenuBase
{
public:
    class IValidFunc
    {
    public:
        IValidFunc(BSPointerHandle<TESObjectREFR> ahInventoryRef, ContainerMenuBase& arMenu) : hInventoryRef(ahInventoryRef), rMenu(arMenu) {}

        virtual bool operator()(const BGSInventoryItem&, unsigned int) const = 0;

    protected:
        IValidFunc(const IValidFunc&);
        IValidFunc& operator=(const IValidFunc&);

        BSPointerHandle<TESObjectREFR> hInventoryRef;   // 08
        ContainerMenuBase& rMenu;                       // 10
    };
};

namespace nsContainerMenu
{
    // src: PC_PDB_2019 0x1412692b0 (operator()); src: PDB 1.10.155 (namespace, class, base, members, operator(), the copy
    // constructor and the assignment)
    class ValidFunc : public ContainerMenuBase::IValidFunc
    {
    public:
        virtual bool operator()(const BGSInventoryItem& arItem, unsigned int auiStackID) const;

    private:
        ValidFunc(const ValidFunc&);
        ValidFunc& operator=(const ValidFunc&);

        ContainerMenuMode eMode;   // 18
        int iDetectionLevel;       // 1c
    };

    // src: PDB 1.10.155 (namespace, class, base, member, the constructor, QCanPickpocket and the call operator)
    class CanPickPocketAliasChecker : public TESObjectREFRDef::IAliasFunctor
    {
    public:
        CanPickPocketAliasChecker() : bCanPickPocket(true) {}

        bool QCanPickpocket() const { return bCanPickPocket; }
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias&);

    private:
        bool bCanPickPocket;   // 08
    };
}

// a .data global with no name in the shared map: the player's handle (hPlayer, src: PDB 1.10.155)
extern BSPointerHandle<Actor> hPlayer_2;

// a .data global with no name in the shared map: the player reference (pPlayerRefr, src: PDB 1.10.155)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// .data globals with no name in the shared map: the default objects' keywords (ObjectTypeSyringerAmmo_DO,
// NotJunkJetAmmo_DO and ShowWornItemsKeyword_DO, each at offset 0x20 of its BGSDefaultObject, src: PDB 1.10.155)
extern BGSKeyword* ObjectTypeSyringerAmmo_DO_pForm;
extern BGSKeyword* NotJunkJetAmmo_DO_pForm;
extern BGSKeyword* ShowWornItemsKeyword_DO_pForm;

// The engine's global deallocation, through its memory manager
// src: PC_PDB_2019 0x140003110 (the parameter apPtr)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1412692b0
bool nsContainerMenu::ValidFunc::operator()(const BGSInventoryItem& arItem, unsigned int auiStackID) const
{
    bool bValid = InventoryUserUIUtils::IsValidItem(arItem, auiStackID);
    const BGSInventoryItem::Stack* pStack = arItem.GetStackAt(auiStackID);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spContainerRef(hInventoryRef);
    // the container reference is an actor when its form type is the PDB's ACHR_ID (0x41); the shared header's TESForm
    // declares no IsActor helper, so the form type is read here
    Actor* pContainerActor = spContainerRef
        ? (spContainerRef->cFormType == 0x41 ? reinterpret_cast<Actor*>(spContainerRef.getPtr()) : 0)
        : 0;

    if (TESContainer::IsGold(arItem.QObject()))
        bValid = (hInventoryRef != pPlayer_2->GetHandle());
    if (arItem.QObject() && arItem.QObject()->cFormType == 0x2f)   // KEYM_ID
        bValid = (hInventoryRef != pPlayer_2->GetHandle());

    switch (eMode)
    {
    case POWER_ARMOR:
    case STEALING_FROM_POWER_ARMOR:
    {
        TESBoundObject* pObject = arItem.QObject();
        if (pObject->cFormType != 0x1d)   // ARMO_ID
            bValid = bValid && PowerArmor::IsPowerArmorBattery(pObject);
        else
            bValid = bValid && static_cast<TESObjectARMO*>(pObject)->HasKeyword(PowerArmor_GetArmorKeyword(), arItem.GetInstanceData(auiStackID));
        break;
    }

    case SYRINGER_RELOAD:
    {
        TESBoundObject* pObject = arItem.QObject();
        AlchemyItem* pAlchemyItem = (pObject && pObject->cFormType == 0x30) ? static_cast<AlchemyItem*>(pObject) : 0;   // ALCH_ID
        bValid = bValid && pAlchemyItem && pAlchemyItem->HasKeyword(ObjectTypeSyringerAmmo_DO_pForm, 0) && !arItem.HasExtra(EXTRA_REFERENCE_HANDLE);
        break;
    }

    case JUNK_JET_RELOAD:
    {
        TESBoundObject* pObject = arItem.QObject();
        TESObjectMISC* pMiscItem = (pObject && pObject->cFormType == 0x23) ? static_cast<TESObjectMISC*>(pObject) : 0;   // MISC_ID
        bValid = bValid && pMiscItem && !pMiscItem->HasKeyword(NotJunkJetAmmo_DO_pForm, 0) &&
                 !arItem.HasExtra(EXTRA_REFERENCE_HANDLE) && pMiscItem->pComponentDataA && pMiscItem->pComponentDataA->size &&
                 !arItem.IsQuestObject(auiStackID);
        break;
    }

    case TEAMMATE:
    {
        bValid &= pStack && !pStack->spExtra->HasQuestObjectAlias();
        if (bValid && pContainerActor && pContainerActor != TESObjectREFR_pPlayerRefr && arItem.QObject()->cFormType == 0x1d)   // ARMO_ID
        {
            const unsigned int uiEquippedStackID = arItem.GetEquippedStackID();
            if (uiEquippedStackID == auiStackID ||
                (uiEquippedStackID != 0xffffffff &&
                 !arItem.GetStackAt(uiEquippedStackID)->spExtra->CompareListForUI(*pStack->spExtra)))
            {
                if (!pContainerActor->HasKeyword(ShowWornItemsKeyword_DO_pForm, 0))
                {
                    bValid = !static_cast<TESObjectARMO*>(arItem.QObject())
                                  ->FillsBipedSlot(pContainerActor->pRace->Data.eBodyObject);
                }
            }
        }
        break;
    }
    }

    if (eMode == STEALING_FROM_CONTAINER || eMode == PICKPOCKET || eMode == STEALING_FROM_POWER_ARMOR)
    {
        // Q14: whether the stack is equipped when the inventory is not the player's, kept for the bytes (the PDB lists no such local)
        const bool bEquipped = (hInventoryRef != hPlayer_2) && arItem.IsEquipped(auiStackID);
        if (bValid && bEquipped)
        {
            if (iDetectionLevel <= 0)
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spInventoryRef(hInventoryRef);
                float fcheck = 0.0f;
                BGSObjectInstance refInstance(spInventoryRef, 0);
                BGSObjectInstance itemInstance(arItem.QObject(), arItem.GetInstanceData(0));
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::CAN_PICKPOCKET_EQUIPPED_ITEM, pPlayer_2, &refInstance,
                    &itemInstance, &fcheck);
                bValid = fcheck != 0.0f;
            }
            else
                bValid = false;
        }

        if (bValid)
        {
            const ExtraDataList* pExtra = arItem.GetExtraDataAt(auiStackID);
            if (pExtra)
            {
                nsContainerMenu::CanPickPocketAliasChecker checker;
                pExtra->ForEachAliasInExtraInstanceArray(checker);
                bValid = checker.QCanPickpocket();
            }
        }
    }

    return bValid;
}
}   // namespace ns_nsContainerMenu_ValidFunc_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
