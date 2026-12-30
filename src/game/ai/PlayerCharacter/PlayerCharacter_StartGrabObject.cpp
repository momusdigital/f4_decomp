#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BaseExtraList.h"

// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
class NiAVObject;
class BGSInventoryList;
class TESObjectCELL;
struct LOADED_REF_DATA;
template <class T> class hkRefPtr;
class hknpBSMouseSpringAction;

// src: PDB 1.10.155 (enumeration EXTRA_DATA_TYPE: the enumerator the code passes)
enum EXTRA_DATA_TYPE
{
    EXTRA_GUARDED_REF_DATA = 0x78
};


// src: PDB 1.10.155 (member, the constructors, the assignment from a pointer, the conversion,
// operator->, operator* and getPtr, Acquire and Release with their parameters)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }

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
    TObject& operator*() const { return *m_pObject; }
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

// src: PDB 1.10.155 (the class template BSPointerHandle: base, the constructors and the assignment from a value,
// with their parameters)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiBits) { this->iBits = aiBits; }

    const BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (base, the constructors from a handle and their parameter)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    typedef typename TManagerInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
    BSPointerHandleSmartPointer(const H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (class NiAVObject: base; the size, 0x120)
class NiAVObject : public NiRefObject
{
public:
    uint8_t unknown010[0x120 - 0x10];
};

// src: PDB 1.10.155 (struct hknpBodyId: the base's member m_value; the size, 0x4)
struct hknpBodyId
{
    unsigned int m_value;
};

// src: PDB 1.10.155 (class bhkNPCollisionObject, GetBodyId)
class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
};

// src: PDB 1.10.155 (namespace bhkUtilFunctions, FindRootCollisionObject and FindFirstCollisionObject with their parameters)
namespace bhkUtilFunctions
{
    NiAVObject* FindRootCollisionObject(NiAVObject* apPickObj, NiAVObject* apRefRoot);
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

// src: PDB 1.10.155 (namespace TESHavokUtilities, GetSceneGraphMass and its parameter)
namespace TESHavokUtilities
{
    float GetSceneGraphMass(NiAVObject* apObject);
}





// src: PDB 1.10.155 (base, members, NotifyGuardsAboutActivation and RemoveExtra with their parameters; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    void NotifyGuardsAboutActivation(TESObjectREFR* apObject, TESObjectREFR* apActionRef, bool abRemoveOnNotify);
    bool RemoveExtra(unsigned char acType);

    BaseExtraList ExtraData;       // 0x08
    BSReadWriteLock ExtraRWLock;   // 0x20
};

// src: PDB 1.10.155 (bases, the members and the size, 0x110); its other slots by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    static bool IsAshPile(const TESForm& arForm);
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apAVObjectIn);

    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    unsigned char unknown10c[0x4];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x490 - 0x110];
};

// BSUntypedPointerHandle<21, 5>::hNull, the null handle: a static member the shared map does not name,
// read through its placeholder
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (struct GrabObjectData: the constructor, members at their offsets; the size, 0x20)
struct GrabObjectData
{
    GrabObjectData()
        : PickContactPoint(NiPoint3::ZERO), hActivatePickRef(BSUntypedPointerHandle_21_5_hNull), pAVObject(0), pShapeCastAVObject(0)
    {
    }

    NiPoint3 PickContactPoint;                                            // 0x00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivatePickRef; // 0x0c
    NiAVObject* pAVObject;                                                // 0x10
    NiAVObject* pShapeCastAVObject;                                       // 0x18
};

// src: PDB 1.10.155 (class ViewCasterBase: GetGrabObjectData and its parameter; the size, 0x68)
class ViewCasterBase
{
public:
    void GetGrabObjectData(GrabObjectData& arOutData) const;

    uint8_t unknown000[0x68];
};

// src: PDB 1.10.155 (base)
class ViewCaster : public ViewCasterBase
{
};

// the view-caster singleton instance pointer, read through its placeholder
extern ViewCaster* BSTSingletonSDMBase_pinstanceS_ViewCaster;

// src: PDB 1.10.155 (namespace SendHUDMessage, ShowHUDMessage and its parameters)
namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning);
}

// a float global with no name in the shared map, read through its placeholder
extern const float fGrabMaxWeightWalking_uValue_str;

// a string pointer global with no name in the shared map, read through its placeholder
extern const char* sItemTooHeavy_uValue_str;

// src: PDB 1.10.155 (class, base, the nested enumeration GrabbingType, CreateMouseSpring and StartGrabObject with
// their parameters, the members at their offsets; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    enum GrabbingType
    {
        GRAB_NONE = 0,
        GRAB_NORMAL = 1,
        GRAB_TELEKINESIS = 2
    };

    bool CreateMouseSpring(TESObjectREFR* apObject, GrabbingType aeGrabType, float afHoldDistance, NiAVObject* apFuzzyAVObject,
                           const NiPoint3& arPickContactPoint);
    void StartGrabObject();

    uint8_t unknown490[0xb38 - 0x490];
    BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator> GrabSpringA; // 0xb38
    uint8_t unknownb50[0xce8 - 0xb50];
    GrabbingType eGrabType; // 0xce8
    uint8_t unknowncec[0xe10 - 0xcec];
};

// src: PC_PDB_2019 0x140eadab0
void PlayerCharacter::StartGrabObject()
{
    if (eGrabType != GRAB_NONE)
        return;

    GrabObjectData currentGrabData;
    BSTSingletonSDMBase_pinstanceS_ViewCaster->GetGrabObjectData(currentGrabData);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sppickRef(currentGrabData.hActivatePickRef);
    TESObjectREFR* pPickRef = sppickRef.getPtr(); // read again after the calls below; without this local the extent is 500 B instead of 496 B
    if (!pPickRef)
        return;
    if (TESObjectREFR::IsAshPile(*pPickRef))
    {
        pPickRef->DecRefCount();
        return;
    }

    NiAVObject* pCollisionObject = TESObjectREFR::FindReferenceFor3D(currentGrabData.pAVObject) == pPickRef ? currentGrabData.pAVObject : currentGrabData.pShapeCastAVObject; // chosen by the reference test and read again after later calls; without this local the extent is 509 B instead of 496 B

    NiAVObject* pRootCollisionObject = bhkUtilFunctions::FindRootCollisionObject(pCollisionObject, pPickRef->Get3D()); // read again after later calls; without this local the extent is 528 B instead of 496 B
    if (pRootCollisionObject)
    {
        bhkNPCollisionObject* pFirstCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(pRootCollisionObject); // Q14: the first collision object, kept for the bytes (the PDB lists no such local); 496 B with it, 504 B without
        if (pFirstCollisionObject && pFirstCollisionObject->GetBodyId().m_value != 0x7fffffff)
        {
            if (fGrabMaxWeightWalking_uValue_str >= TESHavokUtilities::GetSceneGraphMass(pRootCollisionObject))
            {
                CreateMouseSpring(pPickRef, GRAB_NORMAL, 1000.0f, pCollisionObject, currentGrabData.PickContactPoint);
                if (GrabSpringA.size != 0)
                    pPickRef->AddChange(6);
                pPickRef->spExtraList.pPtr->NotifyGuardsAboutActivation(pPickRef, this, false);
                BSReadWriteLock* pLock = &pPickRef->spExtraList.pPtr->ExtraRWLock; // read again for the unlock after the removal call; the scoped guard form measures longer (see the note)
                pLock->LockForWrite();
                pPickRef->spExtraList.pPtr->RemoveExtra(EXTRA_GUARDED_REF_DATA);
                if (pLock)
                    pLock->UnlockWrite();
            }
            else
            {
                SendHUDMessage::ShowHUDMessage(sItemTooHeavy_uValue_str, 0, true, true);
            }
        }
    }
    pPickRef->DecRefCount();
}
