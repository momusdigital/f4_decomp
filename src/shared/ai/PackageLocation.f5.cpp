// Functions of shared/ai/PackageLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"

// @f4 0x1407283a0  shared/ai/PackageLocation.cpp:759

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


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (BGSKeyword: TESForm at 0)
class BGSKeyword : public TESForm
{
};

// src: RTTI (TESWorldSpace: TESForm at 0)
class TESWorldSpace : public TESForm
{
};

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    // Q14: the copy is written out member by member; with the implicit copy PackageLocation::IsAtLocation
    // copies the start value of its two points through integer registers (772 bytes instead of 792).
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28 and the cell flags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: modding-community layout (GetEditorLocation is slot 77, hexadecimal 4d, of the primary virtual
    // table; the slots before it, those of TESForm and of this class, are not used here and carry their number)
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    // src: PC_PDB_2019 0x1403edd80 (the point and rotation the reference was placed with, and the cell or
    // worldspace it was placed in)
    virtual bool GetEditorLocation(NiPoint3& arPoint, NiPoint3& arAngle, TESForm*& arpForm, TESForm* apForm);   // 4d

    TESWorldSpace* GetWorldSpace() const;                              // src: PC_PDB_2019 0x14040f290
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;       // src: PC_PDB_2019 0x14040f5b0
    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool, bool, bool) const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;          // src: PC_PDB_2019 0x140481000
    const NiPoint3& GetPackageStartLocationCoord();                    // src: PC_PDB_2019 0x140482e70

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
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added, or adds one of its own to an object handed
// over as a plain pointer, and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    explicit BSScopedHandleRef(T* apObject)
    {
        this->m_pObject = apObject;
        if (apObject)
            apObject->IncRefCount();
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: reasoned name (the handle that stands for no reference, kept as an object of the engine)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;
// src: reasoned name (the point the two locals of the editor-location cases start as: an object in the part of
// the engine's data that is zero when the program starts, taken to be the engine's zero point)
extern const NiPoint3 NiPoint3_ZERO;
// src: STRING "fAIDistanceRadiusMinLocation" (the key of the game setting at 0x14371b430: the smallest radius a
// location that is a point is tested with)
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;

// src: reasoned name (0x140482e40: the form kept as the reference's package start location when that form is a
// cell, form type 63; null otherwise)
void* GetTypedExtraForm63(const void* apRef);
// src: reasoned name (0x140482e10: the form kept as the reference's package start location when that form is a
// worldspace, form type 74; null otherwise)
void* GetTypedExtraForm74(const void* apRef);

// src: PC_PDB_2019 (PackageLocation, 0x20 bytes; its IAIWorldLocationHandle base, which owns the virtual table
// pointer, is folded in)
class PackageLocation
{
public:
    virtual ~PackageLocation();   // src: PC_PDB_2019 0x1407265f0

    bool IsAtLocation(Actor* apActor, unsigned int aiRadius);

    // src: reasoned name (the handle of the reference of a near-reference location; the handle that stands for no
    // reference for any other location type)
    BSPointerHandle<TESObjectREFR> GetLocRefHandle() const
    {
        BSPointerHandle<TESObjectREFR> hRef(BSUntypedPointerHandle_21_5_hNull);
        if (eLocType == PACK_LOC_NEAR_REFERENCE)
            hRef.m_handle.m_handle = iRefHandle;
        return hRef;
    }

    // src: reasoned name (the keyword of a near-linked-reference location; null for any other location type)
    BGSKeyword* GetLocKeyword() const
    {
        return eLocType == PACK_LOC_NEAR_LINKED_REFERENCE ? static_cast<BGSKeyword*>(pObject) : 0;
    }

    // src: reasoned name (the cell of an in-cell location; null for any other location type)
    TESObjectCELL* GetLocCell() const
    {
        return eLocType == PACK_LOC_IN_CELL ? pCell : 0;
    }

    // src: PC_PDB_2019 (the members; the last three share the storage at 18)
    char eLocType;                      // 08  a PACK_LOC_TYPE value
    uint32_t iRad;                      // 0c
    uint32_t uiRefCollectionIndex;      // 10
    union
    {
        TESForm* pObject;               // 18
        uint32_t iRefHandle;            // 18
        TESObjectCELL* pCell;           // 18
    };
};

// src: PC_PDB_2019 0x1407283a0
bool PackageLocation::IsAtLocation(Actor* apActor, unsigned int aiRadius)
{
    // The answer stays false unless the test that belongs to the location's type is met.
    bool bAtLocation = false;
    TESObjectCELL* pActorCell = apActor->parentCell;
    // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
    // function compiles to different code (4 bytes longer).
    switch (eLocType) {
    case PACK_LOC_NEAR_REFERENCE: {
        // Within the radius of the location's reference.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single owning
        // holder that the lookup fills directly compiles to different code (68 bytes longer).
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(GetLocRefHandle()));
        if (spref && apActor->GetDistanceSqFromReference(spref, false, false, true) <= (float)(aiRadius * aiRadius))
            bAtLocation = true;
        break;
    }
    case PACK_LOC_NEAR_LINKED_REFERENCE: {
        // Within the radius of the reference the actor is linked to with the location's keyword.
        BSScopedHandleRef<TESObjectREFR> spref(apActor->GetLinkedRef(GetLocKeyword()));
        if (spref && apActor->GetDistanceSqFromReference(spref, false, false, true) <= (float)(aiRadius * aiRadius))
            bAtLocation = true;
        break;
    }
    case PACK_LOC_NEAR_PACKAGE_START: {
        // The form kept as the actor's package start location, as a cell and as a worldspace.
        TESObjectCELL* pCell = static_cast<TESObjectCELL*>(GetTypedExtraForm63(apActor));
        TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(GetTypedExtraForm74(apActor));
        // Without a start cell, or while the actor is in an interior cell, the worldspace is not used; otherwise
        // the cell is not used.
        if (!pCell || (pActorCell && pActorCell->IsInterior()))
            pWorld = 0;
        else
            pCell = 0;
        // The radius is at least the game setting.
        float fRadius = (float)aiRadius;
        if (fRadius <= fAIDistanceRadiusMinLocation.uValue.f)
            fRadius = fAIDistanceRadiusMinLocation.uValue.f;
        // In that cell or worldspace, and within the radius of the point the package started at.
        if ((pCell && pCell == pActorCell) || (pWorld && pWorld == apActor->GetWorldSpace())) {
            if (apActor->GetDistanceSqFromPoint(apActor->GetPackageStartLocationCoord()) <= fRadius * fRadius)
                bAtLocation = true;
        }
        break;
    }
    case PACK_LOC_NEAR_EDITOR_LOCATION:
    case PACK_LOC_NEAR_EDITOR_LOCATION_CELL: {
        // Where the actor was placed: the point, the rotation, and the cell or worldspace as one form.
        NiPoint3 point(NiPoint3_ZERO);
        NiPoint3 angle(NiPoint3_ZERO);
        TESForm* pform = 0;
        if (apActor->GetEditorLocation(point, angle, pform, 0) && pform) {
            // The form is taken as a cell only when it is one (form type 63) and the actor is in an interior
            // cell; otherwise it is taken as a worldspace.
            TESObjectCELL* pCell = 0;
            TESWorldSpace* pWorld = 0;
            if (pform->formType == 63 && pActorCell && pActorCell->IsInterior())
                pCell = static_cast<TESObjectCELL*>(pform);
            else
                pWorld = static_cast<TESWorldSpace*>(pform);
            if (eLocType == PACK_LOC_NEAR_EDITOR_LOCATION_CELL && pCell) {
                // The cell location is met by being in that cell.
                bAtLocation = pCell == pActorCell;
            } else {
                // The radius is at least the game setting.
                float fRadius = (float)aiRadius;
                if (fRadius <= fAIDistanceRadiusMinLocation.uValue.f)
                    fRadius = fAIDistanceRadiusMinLocation.uValue.f;
                // In that cell or worldspace, and within the radius of the point the actor was placed at.
                if ((pCell && pCell == pActorCell) || (pWorld && pWorld == apActor->GetWorldSpace())) {
                    if (apActor->GetDistanceSqFromPoint(point) <= fRadius * fRadius)
                        bAtLocation = true;
                }
            }
        }
        break;
    }
    case PACK_LOC_IN_CELL: {
        // In the location's cell.
        TESObjectCELL* pLocCell = GetLocCell();
        if (pLocCell && pActorCell == pLocCell)
            bAtLocation = true;
        break;
    }
    case PACK_LOC_NEAR_SELF:
        // The actor is always near itself.
        bAtLocation = true;
        break;
    }
    // Every other location type leaves the answer false.
    return bAtLocation;
}
