#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "TESFileContainer.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/BGSObjectInstance.h"
#include "shared/BGSEquipIndex.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140ea6bb0 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes no member names are gaps named
// by their offset; the TESForm, IKeywordFormBase and BSTEventSource stand-ins are private copies (flag-only debt) because
// the shared headers declare no GetFile / HasKeyword / Notify)

class Actor;
class AIProcess;
class ActorCause;
class BGSAnimationSequencer;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSScene;
class BGSKeyword;
class BGSScene;
class BGSLocation;
class BGSOutfit;
struct BGSBehaviorRootData;
class BSFixedString;
class BSFaceGenNiNode;
class BipedAnim;
class DialogueResponse;
class Explosion;
class HandleManager;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiTransform;
class Projectile;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;
class TESTopicInfo;
class TESPackage;
class TESRace;
struct LOADED_REF_DATA;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class ActorValueInfo;
class BGSEquipSlot;
class TESFile;
class TESNPC;
class TrapData;
class TrapEntry;
class TESModel;
enum BIPED_OBJECT;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
enum RESET_3D_FLAGS;
struct FORM;
struct FORM_GROUP;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
struct hknpBodyId;
class hkVector4f;
struct BSAnimationUpdateData;
class TargetEntry;
class BShkbAnimationGraph;
class BSAnimationGraphManager;
class PlayerCharacter;
template <class T> class BGSObjectInstanceT;
template <class T> class BSScrapArray;
template <class TScatterTableKey, class TScatterTableValue> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BGSInventoryItem
{
    class Stack;
}
template <unsigned int> class BSStaticStringT;
namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T> class BSTEventSink;
enum BSEventNotifyControl;

// src: PDB 1.10.155 (enumeration ENUM_FORM_ID: the enumerators this function uses)
enum ENUM_FORM_ID
{
    WEAP_ID = 0x2b,
    AMMO_ID = 0x2c,
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumeration AQUIRE_TYPE)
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

// src: PDB 1.10.155 (enumeration OBJECT_ACTION: the enumerator this function uses)
enum OBJECT_ACTION
{
    OBJECT_ACTION_ACTIVATE = 2
};

// src: PDB 1.10.155 (enumeration EXTRA_FLAGS_ENUM: the enumerator this function uses)
enum EXTRA_FLAGS_ENUM
{
    EXTRA_FLAG_PLAYER_HAS_TAKEN = 0x20
};

// src: PDB 1.10.155 (enumeration DIALOGUE_TYPE: the enumerator this function uses)
enum DIALOGUE_TYPE
{
    DT_MISCELLANEOUS = 7
};

// src: PDB 1.10.155 (enumeration DIALOGUE_SUBTYPE: the enumerator this function uses)
enum DIALOGUE_SUBTYPE
{
    DST_MISC_PLAYER_AQUIRE_FEATURED_ITEM = 0x7c
};

// src: PDB 1.10.155 (class, base, the constructors and the __m128 conversion as the header defines them; the size, 0x10)
// align(16): measured need; the function differs on both unit flag sets without it
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arPoint) : NiPoint3(arPoint) {}
    NiPoint3A(const __m128& aPoint) { _mm_store_ps(&x, aPoint); }
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& arPoint) const { return NiPoint3A(_mm_sub_ps(*this, arPoint)); }
    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
};

// src: PDB 1.10.155 (struct: members at their offsets, the size, 0x30)
struct OBJ_REFR
{
    NiPoint3A Angle;              // 0x0
    NiPoint3A Location;           // 0x10
    TESBoundObject* pObjectReference; // 0x20
};

class TESForm : public BaseFormComponent
{
public:
    struct AllFormsByEditorID;
    struct InitItemFunctor;

    TESForm(const TESForm&);
    TESForm();
    TESForm& operator=(const TESForm&);

    virtual ~TESForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile*);
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData*) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile*);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile*);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char*);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData*, const TESForm*) const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static TESForm* GetFormByNumericID(unsigned int aiSearchID);
    TESFile* GetFile(int aiIndex) const;
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    Actor* IsActor();


    TESFileContainer SourceFiles; // 0x8
    unsigned int iFormFlags;        // 0x10
    unsigned int iFormID;           // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;        // 0x1a
    unsigned char unknown01b[0x5];
};

// src: PDB 1.10.155 (class: the destructor, virtual slots 0 to 2; the size, 0x8)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apData) const = 0;
};


class ExtraDataList;

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten
// bits of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because
// the shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer, Acquire and Release); the bodies as the game's own copies of the
// reference instance have them
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject);
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arOther.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge); the bodies as the game's own
// copies of the 21 / 5 instance have them
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template and its base, the assignment from bits)
template <class T, class TUntyped>
class BSPointerHandle : public TUntyped
{
public:
    BSPointerHandle& operator=(unsigned int auiBits)
    {
        this->iBits = auiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies
// as the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer; // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template GetSmartPointer and its parameter names)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = rentry.spPointer.getPtr();
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                spSmartPointerOut = 0;
                aHandle = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base NiPointer, the constructors from a handle and their parameter)
template <class THandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename THandleManagerInterface::ObjectType>
{
public:
    typedef BSPointerHandle<typename THandleManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5> > HandleType;

    BSPointerHandleSmartPointer(HandleType& aHandle)
    {
        THandleManagerInterface::GetSmartPointer(aHandle, *this);
    }
    BSPointerHandleSmartPointer(const HandleType& aHandle)
    {
        THandleManagerInterface::GetSmartPointer(aHandle, *this);
    }
};

// src: PC_PDB_2019 0x140ba7c70 (the assignment of a pointer); src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        T* pOldPtr = pPtr;
        if (arspOther.pPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(arspOther.pPtr);
            pPtr = arspOther.pPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator!=(const T* apPtr) const { return pPtr != apPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, the destructor, members, the constructor, the methods used and their parameter names; the
// size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraDataList();
    ~ExtraDataList();

    TBO_InstanceData* GetInstanceData() const;
    bool GetOwnedNoCrime() const;
    void RemoveOwnership();
    void SetOwnership(TESForm* apOwner, bool abNoCrime);
    bool GetExtraFlag(EXTRA_FLAGS_ENUM aeFlag) const;

    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (class; the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (class; the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class TESActorBase, base TESBoundObject; class TESNPC, base TESActorBase)
class TESActorBase : public TESBoundObject
{
};

class TESNPC : public TESActorBase
{
};

// src: PDB 1.10.155 (struct AMMO_DATA: members at their offsets; the size, 0x18)
struct AMMO_DATA
{
    Projectile* pProjectile;      // 0x0
    unsigned int uiHealth;        // 0x8
    unsigned char cFlags;         // 0xc
    uint8_t unknown00d[0x3];
    float fDamage;                // 0x10
};

// src: PDB 1.10.155 (class, base, the member at its offset; the size, 0x1b0)
class TESAmmo : public TESBoundObject
{
public:
    uint8_t unknown068[0xf8];
    AMMO_DATA data; // 0x160
    uint8_t unknown178[0x38];
};

// src: PDB 1.10.155 (class, the virtual destructor; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (class TESObjectWEAP, the nested structs Data and InstanceData with uiFlags; the size, 0x300)
class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        uint8_t unknown010[0x100];
        unsigned int uiFlags; // 0x110
        uint8_t unknown114[0x24];
    };
    struct Data : public InstanceData
    {
    };

    uint8_t unknown068[0x130];
    Data WeaponData; // 0x198
    uint8_t unknown2d0[0x30];
};


// src: PDB 1.10.155 (class template, member, the destructor, begin, end, operator[] and Clear)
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

// src: PDB 1.10.155 (class template over the kit's allocator base: the constructor, the destructor, begin, end,
// operator[] and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    bool SetSize(unsigned int aiNewSize);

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
};

// src: PDB 1.10.155 (class template over the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (class template: the lock, the sink arrays and Notify with its parameter; the size, 0x58)
template <class TEvent>
class BSTEventSource
{
public:
    void Notify(const TEvent& arEvent);

    BSSpinLock mLock; // 0x0
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA; // 0x8
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA; // 0x20
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA; // 0x38
    unsigned char cNotifying; // 0x50
    uint8_t unknown051[0x7];
};

// src: PDB 1.10.155 (bases in their order, the members used with their offsets, the methods used with their
// parameter names, primary virtual slots 74 to 197 in the PDB's order (overload groups in descending slot order);
// the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    TESObjectREFR();
protected:
    ~TESObjectREFR();
public:
    // TESObjectREFR::GetAction and TESObjectREFR::GetRefPersists (src: PDB 1.10.155): the shared map has no names at
    // these addresses, so the calls go through the placeholders.
    bool TESObjectREFR_GetAction(OBJECT_ACTION type) const;
    bool TESObjectREFR_GetRefPersists() const;

    TESForm* GetOwner() const;
    bool IsAnOwner(const Actor* apTestOwner, bool abUseFaction, bool abRequiresOwner) const;
    BGSLocation* GetCurrentLocation() const;
    void AddReferenceItem(TESObjectREFR* apObject, int aiNumber);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

virtual void Predestroy();
virtual void PreModelLoaderQueueing();
virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
virtual BGSLocation* GetEditorLocation() const;
virtual bool IsTalking() const;
virtual void ForceEditorLocation(BGSLocation* apLocation);
virtual void Update3DPosition(bool abWarp);
virtual void UpdateSoundCallBack(bool abEndSceneAction);
virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
virtual void AddDynamicIdleCRC(unsigned int auiCRC);
virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
virtual bool GetFullLODRef() const;
virtual void SetFullLODRef(bool abVal);
virtual BGSAnimationSequencer* GetSequencer() const;
virtual bool QCanUpdateSync() const;
virtual bool GetAllowPromoteToPersistent() const;
virtual bool DoesFloat() const;
virtual TESPackage* CheckForCurrentAliasPackage();
virtual BGSScene* GetCurrentScene() const;
virtual void SetCurrentScene(BGSScene* apScene);
virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
virtual BGSDialogueBranch* GetExclusiveBranch() const;
virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
virtual void StopCurrentDialogue(bool aForce);
virtual void FadeCurrentDialogue();
virtual void PauseCurrentDialogue();
virtual void ResumeCurrentDialogue();
virtual void SetActorCause(ActorCause* apActorCause);
virtual ActorCause* GetActorCause() const;
virtual float GetActorWidthOrRefDiameter() const;
virtual float GetActorHeightOrRefBound() const;
virtual NiPoint3 GetStartingAngle();
virtual NiPoint3 GetStartingLocation();
virtual void SetStartingPosition(const NiPoint3& aposition);
virtual void UpdateRefLight(float afDelta);
virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
virtual void DoTrap(TrapEntry*, TargetEntry*);
virtual void DoTrap(TrapData&);
virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
virtual void RemoveAllObjectsWorn();
virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
virtual void ClearAll3DUpdateFlags();
virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
virtual NiPoint3 GetLookingAtLocation() const;
virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
virtual MagicTarget* GetMagicTarget();
virtual bool IsChild() const;
virtual TESActorBase* GetTemplateActorBase();
virtual void SetTemplateActorBase(TESActorBase*);
virtual BSFaceGenNiNode* GetFaceNodeSkinned();
virtual BSFaceGenNiNode* GetFaceNode();
virtual bool ClampToGround();
virtual bool DetachHavok(NiAVObject* ap3d);
virtual void InitHavok();
virtual NiAVObject* Load3D(bool abBackgroundLoading);
virtual void Release3DRelatedData();
virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
virtual bool ShouldBackgroundClone() const;
virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
virtual NiAVObject* Get3D() const;
virtual NiAVObject* Get3D(bool abFirstPerson) const;
virtual NiAVObject* GetFullyLoaded3D() const;
virtual bool Is3rdPersonVisible() const;
virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
virtual TESModel* GetTESModel() const;
virtual TESRace* GetVisualsRace() const;
virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
virtual NiPoint3 GetBoundMin() const;
virtual NiPoint3 GetBoundMax() const;
virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
virtual void OnHeadInitialized();
protected:
virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
public:
virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
virtual bool ShouldSaveAnimationOnUnloading() const;
virtual bool ShouldSaveAnimationOnSaving() const;
virtual bool ShouldPerformRevert() const;
virtual void UpdateAnimation(float afDelta);
virtual void CollectPickNodes();
virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
virtual void CreateInventoryList(const TESContainer* apContainer);
virtual void DestroyInventoryList();
virtual void SetRunsInLow(bool);
virtual void SetObjectReference(TESBoundObject* apObject);
virtual void MoveHavok(bool abForceRec);
virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
virtual void SetActionComplete(bool);
virtual void SetMovementComplete(bool);
virtual void Disable();
virtual void ResetInventory(bool abLeveledOnly);
virtual NiAVObject* GetCurrent3D() const;
virtual Explosion* IsExplosion();
virtual const Explosion* IsExplosion() const;
virtual Projectile* IsProjectile();
virtual const Projectile* IsProjectile() const;
virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
virtual void DoMoveToHigh();
virtual void TryMoveToMiddleLow();
virtual bool TryChangeSkyCellActorsProcessLevel();
virtual void SetDisplayGeometry(bool);
virtual void TryUpdateActorLastSeenTime();
virtual void SaveGameTest();
virtual TESObjectCELL* GetSaveParentCell() const;
virtual void SetParentCell(TESObjectCELL* apCell);
virtual bool IsDead(bool) const;
virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
virtual BGSDecalGroup* GetDecalGroup() const;
protected:
virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
public:
virtual bool HasKeywordHelper(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    TESObjectCELL* pParentCell; // 0xb8
    OBJ_REFR data;              // 0xc0
    uint8_t unknown0f0[0x10];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    uint8_t unknown108[0x8];
};

// src: PDB 1.10.155 (class, base, the member at its offset, the methods used with their parameter names,
// PlayPickUpSound as its first new virtual slot; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual void PlayPickUpSound(TESBoundObject* apBoundObj, bool abPickUp, bool abUse);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentPackageTarget();
    void SetCurrentTarget(TESObjectREFR* apRef);
    float GetEyeLevel() const;
    void StealAlarm(TESObjectREFR* apRef, BGSObjectInstance* apObj, int ainumb, int aiTotal, TESForm* apowner, bool abAllowWarning);
    TESNPC* GetNPC() const;
    bool EquipAmmo(BGSEquipIndex aEquipIndex);

    uint8_t unknown110[0x1f0];
    AIProcess* pCurrentProcess; // 0x300
    uint8_t unknown308[0x188];
};

class AIProcess
{
public:
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget,
                      BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
};

// src: PDB 1.10.155 (class: the member at its offset and the method used with its parameter)
class bhkWorld;

class TESObjectCELL
{
public:
    TESForm* GetOwner() const;
    bhkWorld* GetbhkWorld() const;

    uint8_t unknown000[0xb8];
};


// src: PC_PDB_2019 0x140f069f0 (GetActorTargetinganObject and its parameters), 0x140f0d2d0 (FindOwnerSellsObject and
// its parameter); src: PDB 1.10.155 (class)
class ProcessLists
{
public:
    void GetActorTargetinganObject(unsigned int aId, TESObjectREFR* apTarget,
                                   BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >& arOutArray);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > FindOwnerSellsObject(TESObjectREFR* pRef);
};

// src: PC_PDB_2019 0x14018bf80; src: PDB 1.10.155 (class, PromoteReference and its parameters)
class BGSDynamicPersistenceManager
{
public:
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner);
};

// src: PC_PDB_2019 0x1401f3b50; src: PDB 1.10.155 (Workshop::UnstackItem and its parameter)
namespace Workshop
{
    void UnstackItem(TESObjectREFR& arChild);
}

// src: PC_PDB_2019 0x140169b10; src: PDB 1.10.155 (TESValueForm::GetFormValue and its parameters)
class TESValueForm
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData);
};

// src: PC_PDB_2019 0x14038ad70, 0x1407ed840; src: PDB 1.10.155 (class templates and members BSTSingletonImplicit::QInstance and
// BGSStoryEventManager::AddEvent with its parameters)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
    friend class PlayerCharacter;

protected:
    unsigned int AddEvent(unsigned int auiIndex, const void* apEvent);
};

// src: PC_PDB_2019 0x1407e7480; src: PDB 1.10.155 (event class and its constructor parameters; uiIndex, the static
// member read at its use)
class BGSAddToPlayerInventoryEvent
{
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR* apOwner, BGSLocation* apLocation, TESObjectREFR* apContainer, TESForm* apBaseObject,
                                 AQUIRE_TYPE aeAquireType, unsigned int auiVal);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwnerRef;     // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef; // 0x4
    BGSLocation* pLocation;                                                       // 0x8
    TESForm* pItemBase;                                                           // 0x10
    AQUIRE_TYPE eAquiretype;                                                      // 0x18
    unsigned int uiItemValue;                                                     // 0x1c
};

// src: PDB 1.10.155 (struct, member and the constructor with its parameter, defined in the class as the header has it)
namespace ItemSteal
{
    struct Event
    {
        Event(unsigned int auiNumStolen) : uiNumStolen(auiNumStolen) {}

        unsigned int uiNumStolen;
    };

    namespace
    {
        // src: PC_PDB_2019 0x140ec2ec0
        BSTEventSource<Event>& QEventSource();
    }
}

// src: PC_PDB_2019 0x1412b9820; src: PDB 1.10.155 (SendUIMessage::SendInventoryUpdateMessage and its parameters)
namespace SendUIMessage
{
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahInventoryRef,
                                    const TESBoundObject* apUpdateObj);
}

// src: PC_PDB_2019 0x140d593a0; src: PDB 1.10.155 (class and QueuePickedUpObjectRemoval with its parameters)
class TaskQueueInterface
{
public:
    void QueuePickedUpObjectRemoval(TESObjectREFR* __restrict apPickUpRef, bool abDelete); // ?QueuePickedUpObjectRemoval@TaskQueueInterface@@QEAAXPEIAVTESObjectREFR@@_N@Z
};

// The scoped context's two thread-local counters, read and written through their placeholders because the shared map
// names none of them.
extern __declspec(thread) unsigned int PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter; // ScopedInventoryChangeMessageContext::SuppressMessageCounter (src: PDB 1.10.155)
extern __declspec(thread) unsigned int PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter; // ScopedInventoryChangeMessageContext::SuppressAudioCounter (src: PDB 1.10.155)

// src: PDB 1.10.155 (class PlayerCharacter, the nested ScopedInventoryChangeMessageContext with its members, the
// constructor and the destructor, and their parameters; the members at their offsets; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    struct ScopedInventoryChangeMessageContext
    {
        ScopedInventoryChangeMessageContext(bool aSuppressMessages, bool aSuppressAudio)
            : SuppressMessages(aSuppressMessages), SuppressAudio(aSuppressAudio)
        {
            if (SuppressMessages) ++PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
            if (SuppressAudio) ++PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter;
        }
        ~ScopedInventoryChangeMessageContext()
        {
            if (SuppressMessages) --PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
            if (SuppressAudio) --PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressAudioCounter;
        }


        const bool SuppressMessages;
        const bool SuppressAudio;
    };

    virtual void PlayPickUpSound(TESBoundObject* apBoundObj, bool abPickUp, bool abUse);

    void PickUpObject(TESObjectREFR* apObjREFR, int aiCount, bool abPlayPickUpSounds);
    bool UseLeftSideDialogueCameras() const;
    BGSScene* QSceneAllowsDialogueCamera() { return GetCurrentScene() ? GetCurrentScene() : pAllowDialogueCameraScene; }
    void AddPlayerAddItemEvent(TESObject* pObject, TESForm* apOwner, TESObjectREFR* apContainer, AQUIRE_TYPE aeType);

    uint8_t unknown490[0x8e0];
    BGSScene* pAllowDialogueCameraScene; // 0xd70
    uint8_t unknown0d78[0x98];
};

// The singleton instance pointers and the other .data globals this function reads, through their placeholders because
// the shared map names none of them; pPlayer below it names.
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager; // BGSDynamicPersistenceManager's instance pointer (src: PDB 1.10.155)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // ProcessLists' instance pointer (src: PDB 1.10.155)
extern BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spContainerOwner; // spContainerOwner (src: PDB 1.10.155)
extern unsigned int BGSAddToPlayerInventoryEvent_uiIndex;                  // BGSAddToPlayerInventoryEvent::uiIndex (src: PDB 1.10.155)
extern BGSKeyword* FeaturedItem_DO_pForm;                   // BGSDefaultObject FeaturedItem_DO's pForm (src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;                 // BGSEquipIndex::DEFAULT (src: PDB 1.10.155)
extern TaskQueueInterface* TaskQueueInterface_pInstance;           // TaskQueueInterface::pInstance (src: PDB 1.10.155)
class TESObject;

class TESQuest;

class BGSScene : public TESForm
{
public:
    TESQuest* QParentQuest() const { return pParentQuest; }
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& GetActors() const;
    NiPoint3 FindSceneCenterPoint(bool abIgnoreParentScene);

    uint8_t unknown020[0x88];
    TESQuest* pParentQuest; // 0xa8
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int aiAliasID) const;
};

inline Actor* TESForm::IsActor()
{
    return GetFormType() == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

// src: PDB 1.10.155 (enumeration CameraStates: the enumerator this function uses)
enum CameraStates
{
    CS_DIALOGUE = 12
};

// src: PDB 1.10.155 (enumeration COL_LAYER: the enumerator this function uses)
enum COL_LAYER
{
    L_LOS = 0x29
};

class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (class, member, FromEulerAnglesXYZ and its parameters, the multiplication by a point)
class NiMatrix3
{
public:
    NiMatrix3() {}

    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (class: the member and its offset; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    bool InputEventHandlingEnabled; // 0x8
};

// src: PDB 1.10.155 (bases in their order, members at their offsets, the size, 0x28)
class TESCamera;

class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted
{
public:
    virtual ~TESCameraState();

    TESCamera& rCamera;  // 0x18
    unsigned int uiID;   // 0x20
};

class ThirdPersonState : public TESCameraState
{
public:
    uint8_t unknown028[0x110];
};

// src: PDB 1.10.155 (base, the member at its offset, QPrimary; the size, 0x220)
class DialogueCameraState : public ThirdPersonState
{
public:
    const NiPointer<TESObjectREFR>& QPrimary() const { return spDialoguePrimary; }

    uint8_t unknown138[0x60];
    NiPointer<TESObjectREFR> spDialoguePrimary; // 0x198
    uint8_t unknown1a0[0x80];
};

// src: PDB 1.10.155 (class, the virtual destructor, members at their offsets; the size, 0x38)
class TESCamera
{
public:
    virtual ~TESCamera();

    uint8_t unknown008[0x20];
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState; // 0x28
    bool bEnabled;                                                                      // 0x30
};

class PlayerCamera;

// The PlayerCamera singleton's instance pointer, read at its use through its placeholder because the shared map names
// none of it (src: PDB 1.10.155: BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera, ...> >::QInstancePtr's pinstanceS).
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: PDB 1.10.155 (base TESCamera)
class PlayerCamera : public TESCamera
{
};

extern SettingT<INISettingCollection> fDialogueCameraCollisionCheckDist;

// bhkConvert::fHk2BSScaleSC and this unit's own bhkConvert::fBS2HkScaleSC, the scale from game units to Havok units
// (src: PDB 1.10.155)
extern const float fHk2BSScaleSC_TESObjectREFR;
static const float fBS2HkScaleSC_TESObjectREFR = 1.0f / fHk2BSScaleSC_TESObjectREFR;

// DEG_45 (src: PDB 1.10.155)
extern const float DEG_45_PlayerCharacter;

// src: Havok 2014.1.0 SDK, Common/Base/Math/Functions/hkMathFuncs.h
#define HK_FLOAT_MAX 3.40282e+38f

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h
#define HK_ACC_RAYCAST HK_ACC_MID

class hknpCollisionFilter;
class hknpCollisionQueryCollector;

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h
struct hkcdRay
{
    __forceinline void setOriginDirection(hkVector4Parameter origin, hkVector4Parameter direction, hkSimdRealParameter fraction);

    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h
struct hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0
    };
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay_setDirection(hkVector4Parameter direction, hkSimdRealParameter fraction, hkcdRay* __restrict ray)
{
    hkVector4 directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero()); // Avoid negative zeros to ensure that the reciprocals of zeros are positive.

    hkVector4 invDirection;
    invDirection.setReciprocal<HK_ACC_RAYCAST, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay::setOriginDirection(hkVector4Parameter origin, hkVector4Parameter direction, hkSimdRealParameter fraction)
{
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = origin;
}

// src: PDB 1.10.155 (hknpMaterialId and its presets)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (hknpBodyId and its presets)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (hknpCollisionQuery)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (hknpRayCastQuery)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery() : m_flags(hkcdRayQueryFlags::NO_FLAGS) {}

    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};

// src: PDB 1.10.155 (hknpCollisionQueryType)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
};

// src: PDB 1.10.155 (hknpCollisionResult)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
        m_fraction = HK_FLOAT_MAX;
        m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155 (hknpRayCastQueryResult)
struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

class hknpBSWorld : public hkReferencedObject
{
};

// src: PDB 1.10.155 (NI2HK, NI2HKNS and their parameter names)
inline hkVector4f& NI2HK(hkVector4f& arhkV, const NiPoint3& arNiP)
{
    arhkV(0) = arNiP.x * fBS2HkScaleSC_TESObjectREFR;
    arhkV(1) = arNiP.y * fBS2HkScaleSC_TESObjectREFR;
    arhkV(2) = arNiP.z * fBS2HkScaleSC_TESObjectREFR;
    arhkV(3) = 0.0f;
    return arhkV;
}

inline hkVector4f& NI2HKNS(hkVector4f& arhkV, const NiPoint3& arNiP)
{
    arhkV(0) = arNiP.x;
    arhkV(1) = arNiP.y;
    arhkV(2) = arNiP.z;
    arhkV(3) = 0.0f;
    return arhkV;
}

inline float NI2HK(float afBS)
{
    return afBS * fBS2HkScaleSC_TESObjectREFR;
}

// src: PDB 1.10.155 (class CFilter, the member and the constructor with its parameter)
class CFilter
{
public:
    CFilter(unsigned int iV) : uiFilter(iV) {}

    unsigned int uiFilter;
};

// src: PDB 1.10.155 (class bhkPickData, its nested enumeration, the constructor and its parameters with the body as
// the game's header defines it, SetFilter and HasHit)
class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        ALL_HIT = 0,
        CLOSEST_HIT = 1,
        ALL_HIT_TEMP = 2,
        INVALID = 3
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen)
        : CustomCollideLayers(0),
          pnpCollector(0),
          eCollectorType(INVALID),
          IncrementPickTime(true),
          AllowFailedPicks(true),
          bPickFailed(false)
    {
        hkVector4f start;
        NI2HK(start, arStart);
        hkVector4f dir;
        NI2HKNS(dir, arDir);
        npCastQuery.m_ray.setOriginDirection(start, dir, NI2HK(afLen));
        SetFilter(aiFilter);
    }

    void SetFilter(CFilter aiFilter) { npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter; }

    bool HasHit() const;

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

// src: PDB 1.10.155 (class and PickObject with its parameter)
class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);
};

// src: PC_PDB_2019 0x140ea2a20
bool PlayerCharacter::UseLeftSideDialogueCameras() const
{
    bool buseLeftSide = false;
    BGSScene* pscene = pPlayer->QSceneAllowsDialogueCamera();
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spcameraState =
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->spCurrentState;
    bhkWorld* pworld = pParentCell ? pParentCell->GetbhkWorld() : 0;
    if (pscene && spcameraState != 0 && spcameraState->uiID == CS_DIALOGUE && pworld)
    {
        TESObjectREFR* pprimary = static_cast<DialogueCameraState*>(spcameraState.GetPtr())->QPrimary();
        unsigned int uiActorIndex = 0;
        unsigned int uiPrimaryIndex = 0;
        const BSTArray<unsigned int, BSTArrayHeapAllocator>& actors = pscene->GetActors();
        BSTArray<unsigned short, BSTArrayHeapAllocator> ihitArray;
        NiPoint3 centerPos = pscene->FindSceneCenterPoint(false);
        centerPos += (pprimary->data.Location - centerPos) * 0.5f;
        ihitArray.SetSize(actors.size);
        for (const unsigned int& uiAliasID : actors)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(
                pscene->QParentQuest()->GetAliasedRef(uiAliasID));
            if (spref)
            {
                Actor* pactor = spref->IsActor();
                if (pactor)
                {
                    if (pactor == pprimary) uiPrimaryIndex = uiActorIndex;
                    unsigned short usHits = 0;
                    const float fcheckDist = fDialogueCameraCollisionCheckDist.uValue.f;
                    NiPoint3 origin = pactor->data.Location;
                    origin.z += pactor->GetEyeLevel();
                    NiPoint3 direction = NiPoint3::ZERO;
                    direction.y = 1.0f;
                    NiPoint3 posDelta = centerPos - origin;
                    NiMatrix3 rot;

                    if (posDelta.x != 0.0f || posDelta.y != 0.0f)
                    {
                        rot.FromEulerAnglesXYZ(0.0f, 0.0f, posDelta.GetZAngleFromVector());
                        direction = rot * direction;
                        rot.FromEulerAnglesXYZ(0.0f, 0.0f, DEG_45_PlayerCharacter);
                        for (unsigned short i = 0; i < 8; ++i)
                        {
                            bhkPickData pd(CFilter(L_LOS), origin, direction, fcheckDist);
                            pworld->PickObject(pd);
                            if (pd.HasHit()) usHits |= 1 << i;
                            direction = rot * direction;
                        }
                        ihitArray[uiActorIndex++] = usHits;
                    }
                }
            }
        }

        if (actors.size == 2)
        {
            for (unsigned int i = 0; !buseLeftSide && i < ihitArray.size; ++i)
            {
                if (i == uiPrimaryIndex)
                {
                    if (ihitArray[uiPrimaryIndex] & 0xC) buseLeftSide = true;
                }
                else if (ihitArray[i] & 0x60)
                {
                    buseLeftSide = true;
                }
            }
        }
    }
    return buseLeftSide;
}

