#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "BSHandleRefObject.h"
#include "shared/BGSObjectInstance.h"
#include "types/BGSObjectInstanceExtra.h"

// src: PC_PDB_2019 0x1401c4150 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases, layouts
// and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern __declspec(thread) unsigned int etMemContextS;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT: the enumerator used here, its value)
enum MEM_CONTEXT
{
    MC_HAVOK_BEHAVIOR = 0x73
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = static_cast<unsigned int>(memContext);
    }

    void Leave() { etMemContextS = static_cast<unsigned int>(iOldMemContext); }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41e60, 0x141b41fe0; src: PDB 1.10.155 (its member and QString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

namespace BSTSmartPointerPrivate
{
    void IfHelperDummy();
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, operator->, operator! and the
// conversion to a function pointer, with their parameters)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apRhs) : pPtr(apRhs) { RefCountPolicy<T>::Acquire(apRhs); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOldPtr = pPtr;
        if (aRhs.pPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apRhs);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }
    typedef void (__cdecl *SafeBoolFn)();
    operator SafeBoolFn() const { return !pPtr ? 0 : &BSTSmartPointerPrivate::IfHelperDummy; }

    T* pPtr;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the constructors and the assignment from a value, with their parameters)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle& aOther) : Handle(aOther) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}

    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), a static the shared map does not name, read through
// its placeholder
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;


// src: PDB 1.10.155 (member, the default constructor and the one from a pointer, the copy constructor, the
// destructor, the assignment from a pointer, the conversion, operator->, getPtr, Acquire and Release, with
// their parameters)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

class NiExtraData;
class BSAnimationGraphEvent;
class BSAnimationGraphManager;
class ModelReferenceEffect;
class TESObjectARMA;
class TESModel;
class BGSTextureSet;
struct NamedEntry;

// src: PDB 1.10.155 (base; the size, 0x10)
// src: PDB 1.10.155 (base and its member; the size, 0x18)
class NiExtraData : public NiObject
{
public:
    BSFixedString m_kName;
};

// BSBehaviorGraphExtraData::TagS (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString BSBehaviorGraphExtraData_TagS;

// src: PDB 1.10.155 (base, QTag, QControlsBaseSkel and its members; the size, 0x28)
class BSBehaviorGraphExtraData : public NiExtraData
{
public:
    static const BSFixedString& QTag() { return BSBehaviorGraphExtraData_TagS; }
    const bool QControlsBaseSkel() const { return bCtrlBaseSkel; }

    BSFixedString GraphPath;
    bool bCtrlBaseSkel;
};

// src: PDB 1.10.155 (base and its members; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    bool AddExtraData(const BSFixedString& kKey, NiExtraData* pkExtra);

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    unsigned char unknown028[0xf8];
};

// src: PDB 1.10.155 (base; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned char unknown120[0x20];
};

// BGSRetargetOnDeleteExtraData::RetargetExtraName (src: PDB 1.10.155), a static the shared map does not name,
// read through its placeholder
extern const BSFixedString BGSRetargetOnDeleteExtraData_RetargetExtraName;

// src: PDB 1.10.155 (base, its constructor and its parameter, and its members; the size, 0x20)
class BGSRetargetOnDeleteExtraData : public NiExtraData
{
public:
    BGSRetargetOnDeleteExtraData(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhObjectToRetarget);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hObjectToRetarget;
    bool bShouldRetarget;
};

// src: PDB 1.10.155 (the class template: the virtual destructor)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PDB 1.10.155 (the virtual destructor, GetAnimationGraphProjectName and its parameter, Retarget3D and
// its parameter; the size, 0x8)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    void GetAnimationGraphProjectName(BSFixedString& arProjectName) const;
    bool Retarget3D(bool abRemapBones);   // Retarget3D
};

// src: PDB 1.10.155 (bases, its constructor, CreateWeaponManager and TargetWeaponManager with their parameters,
// and its members; the size, 0x28)
class WeaponAnimationGraphManagerHolder : public IAnimationGraphManagerHolder,
                                          public BSTEventSink<BSAnimationGraphEvent>,
                                          public BSIntrusiveRefCounted
{
public:
    WeaponAnimationGraphManagerHolder();
    virtual ~WeaponAnimationGraphManagerHolder();
    bool CreateWeaponManager(const char* apProjectPath, IAnimationGraphManagerHolder& arParentHolder,
                             BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);
    bool TargetWeaponManager(NiAVObject& ar3DToAnimate);

    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
};

class BSActiveGraphIfInactiveEvent;
class TESObjectCELL;

namespace BGSInventoryListEvent
{
    class Event;
}

// src: PDB 1.10.155 (bases through IAnimationGraphManagerHolder, GetHandle and its members; the size, 0x110;
// the bases after IAnimationGraphManagerHolder are a gap named by their offset)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    unsigned char unknown050[0x68];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char unknown0f0[0x20];
};

// src: PDB 1.10.155 (base, the virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};


namespace BSModelDB
{
// src: PDB 1.10.155 (member)
class HandleListHead
{
public:
    struct HandleList;

    HandleList* pHead;
};
}

// src: PDB 1.10.155 (members, the destructor; the size, 0x58)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};

// src: PDB 1.10.155 (enumeration BIPED_OBJECT: the enumerators and values used here)
enum BIPED_OBJECT
{
    BO_WEAPON_HAND = 0x20,
    BO_QUIVER = 0x28,
    BO_WEAPON_GUN = 0x29
};

class BipedAnim;

// src: PDB 1.10.155 (Is1stPersonBiped and its parameter)
class PlayerCharacter
{
public:
    bool Is1stPersonBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
};

// pPlayer (src: PDB 1.10.155), the player: a global the shared map does not name
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PDB 1.10.155 (base, members, the destructor, CreateAnimationGraphManagerHolder (private) with its
// parameters and RetrieveProjectForBipedSlot (private) with its parameters; the size, 0x1e58)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

private:
    bool CreateAnimationGraphManagerHolder(const BIPED_OBJECT aeSlotC, TESObjectREFR& arParentHolder);
    bool RetrieveProjectForBipedSlot(BIPED_OBJECT aeSlot, BSFixedString& arProjectPath);

public:
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};

// src: PC_PDB_2019 0x1401c4150
bool BipedAnim::CreateAnimationGraphManagerHolder(const BIPED_OBJECT aeSlotC, TESObjectREFR& arParentHolder)
{
    AutoMemContext kMemContext(MC_HAVOK_BEHAVIOR, false, 0, 0);
    bool bResult = false;  // Q14: the result returned at the end, kept for the bytes (the PDB lists no such local); 950 B with it, 921 B without
    BSFixedString projectPath;
    BIPOBJECT& rObject = object[aeSlotC];
    if (!rObject.spObjectGraphManager && RetrieveProjectForBipedSlot(aeSlotC, projectPath))
    {
        BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spHolder(new WeaponAnimationGraphManagerHolder());
        bool b1stPerson = pPlayer_2->Is1stPersonBiped(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>(this));
        if (spHolder)
        {
            if (spHolder->CreateWeaponManager(projectPath.QString(), arParentHolder, b1stPerson ? BSUntypedPointerHandle_21_5_hNull : hActorRef))
            {
                rObject.spObjectGraphManager = spHolder;
                bResult = true;
            }
        }
    }
    if (rObject.spPartClone)
    {
        if (rObject.spObjectGraphManager)
        {
            BSBehaviorGraphExtraData* pGraphData = static_cast<BSBehaviorGraphExtraData*>(rObject.spPartClone->GetExtraData(BSBehaviorGraphExtraData::QTag()));
            NiAVObject* pTarget = (pGraphData && pGraphData->QControlsBaseSkel()) ? NiPointer<NiAVObject>(pRoot) : rObject.spPartClone;
            if (pTarget)
            {
                bResult = rObject.spObjectGraphManager->TargetWeaponManager(*pTarget);
            }
            else
            {
                BSFixedString projectName;
                rObject.spObjectGraphManager->GetAnimationGraphProjectName(projectName);
                rObject.spObjectGraphManager = 0;
            }
        }
        if (((aeSlotC >= BO_WEAPON_HAND && aeSlotC < BO_QUIVER) || aeSlotC == BO_WEAPON_GUN) && rObject.spPartClone)
        {
            arParentHolder.Retarget3D(true);
            rObject.spPartClone->AddExtraData(BGSRetargetOnDeleteExtraData_RetargetExtraName, new BGSRetargetOnDeleteExtraData(arParentHolder.GetHandle()));
        }
    }
    return bResult;
}
