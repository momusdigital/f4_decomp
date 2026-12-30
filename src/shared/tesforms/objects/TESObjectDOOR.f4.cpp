// Functions of shared/tesforms/objects/TESObjectDOOR in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <stddef.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "MagicTarget.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "shared/HandleManager.h"
#include "shared/BSTValueEvent.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSKeyword.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSDestructibleObjectForm.h"
#include "shared/BGSOpenCloseForm.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSDialogueBranch.h"
#include "NiAVObject.h"
#include "types/TESObjectCELL.h"
#include "AIProcess.h"
#include "types/Calendar.h"
#include "types/BSGeometry.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSFadeNode.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "types/NavMeshArray.h"
#include "types/BGSLightingTemplate.h"
#include "types/INTERIOR_DATA.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/GridCellArray.h"
#include "types/NiRTTI.h"
#include "shared/Handler.h"
#include "types/TESFullName.h"
#include "types/ScrapHeap.h"
#include "types/NiUpdateData.h"
#include "NiObject.h"
#include "types/NiNode.h"
#include "types/bhkWorld.h"
#include "types/BGSTransform.h"
#include "shared/ProcessLists.h"
#include "types/NiCamera.h"
#include "types/NiCollisionObject.h"
#include "NiExtraData.h"
#include "enums/BSContainer.h"

// @f4 0x14033b140  shared/tesforms/objects/TESObjectDOOR.cpp:210
namespace ns_TESObjectDOOR_ClearData {
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool release)
    {
        if (data) {
            if (release)
                Deallocate();
            size = 0;
        }
    }
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    BSStringPool::Entry* pData;
};

class BGSLocalizedString {
public:
    BGSLocalizedString(const char*);
    BSFixedStringCS StringData;
};

class TESObject : public TESForm {};
namespace BGSMod { namespace Template {
    class Items : public BaseFormComponent { BSTArray<void*> uiUnknown08; /* meaning unknown */ };
}}
class TESBoundObject : public TESObject {
    struct BOUND_DATA {
        short uiUnknown00;  // meaning unknown
        short uiUnknown02;  // meaning unknown
        short uiUnknown04;  // meaning unknown
        short uiUnknown06;  // meaning unknown
        short uiUnknown08;  // meaning unknown
        short uiUnknown0A;  // meaning unknown
    } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class TESFullName : public BaseFormComponent { BGSLocalizedString uiUnknown08; /* meaning unknown */ };
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned* pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};

class TESBoundAnimObject : public TESBoundObject {};
class TESMagicCasterForm {};
class TESMagicTargetForm {};
class DestructibleObjectData;

class TESObjectDOOR : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap,
                      public TESMagicCasterForm, public TESMagicTargetForm, public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm, public BGSKeywordForm, public BGSNativeTerminalForm {
public:
    virtual void ClearData();
    BGSLocalizedString AltOpenText;
    BGSLocalizedString AltCloseText;
    BGSSoundDescriptorForm* pOpenSound;
    BGSSoundDescriptorForm* pCloseSound;
    BGSSoundDescriptorForm* pLoopSound;
    unsigned char cFlags;
    BSTArray<TESForm*> RandomTeleports;
};

extern __declspec(thread) unsigned int etMemContextS;
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

extern unsigned int BGSLocalizedString_QEmptyString_local_static_guard;
extern BGSLocalizedString BGSLocalizedString_QEmptyString_empty;  // empty
extern void atexit_BGSLocalizedString_QEmptyString_empty();  // destroys empty at exit

// src: PC_PDB_2019 0x14033b140
void TESObjectDOOR::ClearData()
{
    AutoMemContext doorContext(static_cast<MEM_CONTEXT>(98), false, 0, 0);
    {
        AutoMemContext arrayContext(static_cast<MEM_CONTEXT>(98), false, 0, 0);
        RandomTeleports.Clear(true);
    }

    if (!(BGSLocalizedString_QEmptyString_local_static_guard & 1)) {
        BGSLocalizedString_QEmptyString_local_static_guard |= 1;
        new (&BGSLocalizedString_QEmptyString_empty) BGSLocalizedString("");
        atexit(atexit_BGSLocalizedString_QEmptyString_empty);
    }
    AltOpenText = BGSLocalizedString_QEmptyString_empty;
    if (!(BGSLocalizedString_QEmptyString_local_static_guard & 1)) {
        BGSLocalizedString_QEmptyString_local_static_guard |= 1;
        new (&BGSLocalizedString_QEmptyString_empty) BGSLocalizedString("");
        atexit(atexit_BGSLocalizedString_QEmptyString_empty);
    }
    AltCloseText = BGSLocalizedString_QEmptyString_empty;
}
}   // namespace ns_TESObjectDOOR_ClearData

// @f4 0x14033b720  shared/tesforms/objects/TESObjectDOOR.cpp:239
namespace ns_TESObjectDOOR_InitItemImpl {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };
struct TESObjectDOOR;
struct LinkFunctor_TESObjectDOOR_InitItemImpl { TESObjectDOOR* owner;unsigned* id; };
struct Container_BSTArray_TESForm_BSTArrayHeapAllocator_ConditionalRemove_lambda_2be1e6d6 { void BSTArray_TESForm_BSTArrayHeapAllocator_ConditionalRemove_lambda_2be1e6d6(LinkFunctor_TESObjectDOOR_InitItemImpl*,bool); };
void TESForm_AddCompileIndex(unsigned&,void*);void* BGSAudio_GetSoundDescriptor_uint(unsigned);
struct TESObjectDOOR { char first[16];unsigned flags;char rest[0x104];void* sound1;void* sound2;void* sound3;void* p130;Container_BSTArray_TESForm_BSTArrayHeapAllocator_ConditionalRemove_lambda_2be1e6d6 links;
 bool IsDeleted()const{return(flags>>3)&1;}void* TESForm_GetFile(int);void TESForm_SetInitialized(bool);void TESObjectDOOR_InitItemImpl(); };
void TESObjectDOOR::TESObjectDOOR_InitItemImpl(){Context context(0x62);if(!IsDeleted()){unsigned uitempint=0;LinkFunctor_TESObjectDOOR_InitItemImpl linker={this,&uitempint};links.BSTArray_TESForm_BSTArrayHeapAllocator_ConditionalRemove_lambda_2be1e6d6(&linker,true);
 uitempint=(unsigned)(size_t)sound1;if(uitempint){TESForm_AddCompileIndex(uitempint,TESForm_GetFile(-1));sound1=BGSAudio_GetSoundDescriptor_uint(uitempint);}
 uitempint=(unsigned)(size_t)sound2;if(uitempint){TESForm_AddCompileIndex(uitempint,TESForm_GetFile(-1));sound2=BGSAudio_GetSoundDescriptor_uint(uitempint);}
 uitempint=(unsigned)(size_t)sound3;if(uitempint){TESForm_AddCompileIndex(uitempint,TESForm_GetFile(-1));sound3=BGSAudio_GetSoundDescriptor_uint(uitempint);}
 TESForm_SetInitialized(true);}}
}   // namespace ns_TESObjectDOOR_InitItemImpl

// @f4 0x14033b860  shared/tesforms/objects/TESObjectDOOR.cpp:894
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectDOOR_Activate {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// A point in a 16-byte vector; aligned, as the game reads it with aligned moves.
// src: PDB 1.10.155 (NiPoint3A, its constructors and operators)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    explicit NiPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    operator __m128() const { return _mm_load_ps(&x); }   // ours: the aligned load the game does where a point meets a vector operation
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// A row of a matrix. The shared header lacks the empty constructor, without which the function is 4488 B with 3061 bytes differing.
// src: PDB 1.10.155 (NiPoint4, its members, constructor, Set and operator=)
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x, y, z, w; };

    NiPoint4() {}
    void Set(float afX, float afY, float afZ, float afW) { v.x = afX; v.y = afY; v.z = afZ; v.w = afW; }
    const NiPoint4& operator=(const NiPoint4& arPt) { Set(arPt.v.x, arPt.v.y, arPt.v.z, arPt.v.w); return *this; }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// The first three lanes of a vector, each spread over a whole vector.
// Q14: a helper of our own, kept for the bytes: 4424 B with it (exact), 4424 B with plain locals for rows 0 and 1 too, 256 bytes differing.
struct Splats
{
    explicit Splats(const __m128& row)
        : x(_mm_shuffle_ps(row, row, 0x00)), y(_mm_shuffle_ps(row, row, 0x55)), z(_mm_shuffle_ps(row, row, 0xaa)) {}

    __m128 x, y, z;
};

// src: PDB 1.10.155 (NiMatrix3, m_pEntry, QXMCol, SetXMCol, Inverse, ToEulerAnglesXYZ and the products)
class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const __m128& col0, const __m128& col1, const __m128& col2)
    {
        SetXMCol(0, col0);
        SetXMCol(1, col1);
        SetXMCol(2, col2);
    }

    __m128 QXMCol(unsigned int auiIndex) const { return _mm_load_ps(m_pEntry[auiIndex].m_pt); }
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { _mm_store_ps(m_pEntry[auiIndex].m_pt, arRow); }

    NiPoint3A operator*(const NiPoint3A& pt) const
    {
        const __m128 col0 = QXMCol(0);
        const __m128 col1 = QXMCol(1);
        const __m128 col2 = QXMCol(2);
        return NiPoint3A(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(pt, pt, 0x00), col0),
                                               _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0x55), col1)),
                                    _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0xaa), col2)));
    }

    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        const __m128 right0 = mat.QXMCol(0);
        const __m128 left0 = QXMCol(0);
        const __m128 left1 = QXMCol(1);
        const __m128 left2 = QXMCol(2);
        const Splats splat0(right0);
        // Q14: right1 and right2 are each read before the sum of the row before, kept for the bytes; 4424 B with it (exact), 4424 B with each
        // read just before its own splats, 281 bytes differing.
        const __m128 right1 = mat.QXMCol(1);
        const __m128 row0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(splat0.y, left1), _mm_mul_ps(splat0.x, left0)), _mm_mul_ps(splat0.z, left2));
        const Splats splat1(right1);
        const __m128 right2 = mat.QXMCol(2);
        const __m128 row1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(splat1.y, left1), _mm_mul_ps(splat1.x, left0)), _mm_mul_ps(splat1.z, left2));
        const __m128 x2 = _mm_shuffle_ps(right2, right2, 0x00);
        const __m128 y2 = _mm_shuffle_ps(right2, right2, 0x55);
        const __m128 z2 = _mm_shuffle_ps(right2, right2, 0xaa);
        const __m128 row2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(y2, left1), _mm_mul_ps(x2, left0)), _mm_mul_ps(z2, left2));
        return NiMatrix3(row0, row1, row2);
    }

    bool Inverse(NiMatrix3& arInverse) const;
    bool ToEulerAnglesXYZ(float& arfX, float& arfY, float& arfZ) const;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (NiTransform, its members, constructor and Invert)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;

    NiTransform() : m_fScale(1.0f) {}

    // The inverse transform: the transposed rotation, the inverse scale, and the translation taken back through both.
    void Invert(NiTransform& arDest) const
    {
        __m128 row0 = m_Rotate.QXMCol(0);
        __m128 row1 = m_Rotate.QXMCol(1);
        __m128 row2 = m_Rotate.QXMCol(2);
        __m128 low01 = _mm_shuffle_ps(row0, row1, 0x44);
        __m128 high01 = _mm_shuffle_ps(row0, row1, 0xee);
        __m128 low23 = _mm_shuffle_ps(row2, _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f), 0x44);
        __m128 high23 = _mm_shuffle_ps(row2, _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f), 0xee);
        __m128 translate = _mm_load_ps(&m_Translate.x);
        row0 = _mm_shuffle_ps(low01, low23, 0x88);
        row1 = _mm_shuffle_ps(low01, low23, 0xdd);
        row2 = _mm_shuffle_ps(high01, high23, 0x88);
        __m128 scale = _mm_shuffle_ps(translate, translate, 0xff);
        __m128 inverseScale = _mm_div_ps(_mm_set1_ps(1.0f), scale);
        translate = _mm_sub_ps(_mm_setzero_ps(), translate);
        __m128 moved = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translate, translate, 0x00), row0),
                                             _mm_mul_ps(_mm_shuffle_ps(translate, translate, 0x55), row1)),
                                  _mm_mul_ps(_mm_shuffle_ps(translate, translate, 0xaa), row2));
        moved = _mm_mul_ps(moved, inverseScale);
        // the inverse scale goes into the fourth lane, beside the translation
        moved = _mm_shuffle_ps(moved, moved, 0x27);
        moved = _mm_move_ss(moved, inverseScale);
        moved = _mm_shuffle_ps(moved, moved, 0x27);
        arDest.m_Rotate.SetXMCol(0, row0);
        arDest.m_Rotate.SetXMCol(1, row1);
        arDest.m_Rotate.SetXMCol(2, row2);
        _mm_store_ps(&arDest.m_Translate.x, moved);
    }
};

class Actor;
class AIProcess;
class NiAVObject;
class TESImageSpaceModifier;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
struct REFR_LOCK;
class DoorTeleportData;
class ExtraLock;
class BSSoundHandle;

extern unsigned int BSUntypedPointerHandle_21_5_hNull; // BSUntypedPointerHandle<21, 5>::hNull, which the shared header does not declare

// A handle to nothing: the null handle is a static member of the handle class, which the shared header does not declare, so it is read by its address.
inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > MakeNullHandle()
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    handle.iBits = BSUntypedPointerHandle_21_5_hNull;
    return handle;
}

// One slot of the handle table: the age and in-use bits of its handle, and the object.
struct HandleEntry
{
    enum { INDEX_MASK = 0x1FFFFF, AGE_MASK = 0x3E00000, IN_USE = 0x4000000 };
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (BSPointerHandleManagerInterface::GetSmartPointer)
template <class T, class TManager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits != 0)
        {
            const unsigned int uiIndex = uiBits & HandleEntry::INDEX_MASK;
            const unsigned int uiAge = uiBits & HandleEntry::AGE_MASK;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & HandleEntry::IN_USE) || (rEntry.uiBits & HandleEntry::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

// The object a handle refers to, held by a smart pointer: the handle constructor looks it up.
// src: PDB 1.10.155 (BSPointerHandleSmartPointer and its handle constructor)
template <class TInterface> class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const REFRHandle& arHandle) { TInterface::GetSmartPointer(arHandle, *this); }
};

class ExtraDataList
{
public:
    void GetActivateLoopSound(BSSoundHandle& arHandle) const;
    void SetActivateLoopSound(const BSSoundHandle& arHandle);
    void AddBadPositionExtra();
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // 0x00
    NiPoint3A Location;                 // 0x10
    TESBoundObject* pObjectReference;   // 0x20
};

class TESBoundObject : public TESForm
{
public:
    unsigned char boundData[0x48];
};

class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250(); virtual void unknown258(); virtual void unknown260(); virtual void unknown268(); virtual void unknown270(); virtual void unknown278();
    virtual void unknown280(); virtual void unknown288(); virtual void unknown290(); virtual void unknown298(); virtual void unknown2a0(); virtual void unknown2a8();
    virtual void unknown2b0(); virtual void unknown2b8(); virtual void unknown2c0(); virtual void unknown2c8(); virtual void unknown2d0(); virtual void unknown2d8();
    virtual void unknown2e0(); virtual void unknown2e8(); virtual void unknown2f0(); virtual void unknown2f8(); virtual void unknown300(); virtual void unknown308();
    virtual void unknown310(); virtual void unknown318(); virtual void unknown320(); virtual void unknown328(); virtual void unknown330(); virtual void unknown338();
    virtual void unknown340(); virtual void unknown348(); virtual void unknown350(); virtual void unknown358(); virtual void unknown360(); virtual void unknown368();
    virtual void unknown370(); virtual void unknown378(); virtual void unknown380(); virtual void unknown388(); virtual void unknown390(); virtual void unknown398();
    virtual void unknown3a0(); virtual void unknown3a8(); virtual void unknown3b0(); virtual void unknown3b8(); virtual void unknown3c0(); virtual void unknown3c8();
    virtual void unknown3d0(); virtual void unknown3d8(); virtual void unknown3e0(); virtual void unknown3e8(); virtual void unknown3f0(); virtual void unknown3f8();
    virtual void unknown400(); virtual void unknown408(); virtual void unknown410(); virtual void unknown418(); virtual void unknown420(); virtual void unknown428();
    virtual void unknown430(); virtual void unknown438(); virtual void unknown440(); virtual void unknown448(); virtual void unknown450(); virtual void unknown458();
    virtual NiAVObject* Get3D() const;  // slot 140

    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    ExtraLock* GetExtraLock();
    TESForm* GetOwner() const;
    TESWorldSpace* GetWorldSpace() const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;
    bool GetInterior() const;
    NiMatrix3& GetOrientation(NiMatrix3& arRotation) const;
    void GetTransform(NiTransform& arTransform) const;
    void AddLockChange();
    void RemoveTeleport();
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool ab1, bool ab2, bool ab3);
    void SetAngleOnReferenceX(float afAngle);
    void SetAngleOnReferenceZ(float afAngle);
    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apCell, TESWorldSpace* apWorld);
    bool QFormFlag(unsigned int auiBit) const { return (iFormFlags & (1u << auiBit)) != 0; }   // ours: tests one bit of the form flags

    unsigned char eventData[0x88];      // 0x30
    TESObjectCELL* pParentCell;         // 0xB8
    OBJ_REFR data;                      // 0xC0
    LOADED_REF_DATA* pLoadedData;                  // 0xF0
    BGSInventoryList* pInventoryList;               // 0xF8
    ExtraDataList* pExtraList;          // 0x100
    uint64_t uiModelState;              // 0x108
};
static_assert(sizeof(TESObjectREFR) == 0x110 && offsetof(TESObjectREFR, data) == 0xC0, "TESObjectREFR");

class ActorState
{
public:
    virtual void unknown0(); virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles(); virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed(); virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch(); virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters(); virtual void DoGetFlightAngleGain(); virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter();
    virtual void DoCanRotate(); virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation(); virtual void DoGetSprinting(); virtual void DoIsHovering(); virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState();
    virtual int DoGetSitSleepState() const;   // slot 36
};

enum PACKAGE_OBJECT_TYPE { POTYPE_NONE };
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void unknown468(); virtual void unknown470(); virtual void unknown478(); virtual void unknown480(); virtual void unknown488(); virtual void unknown490();
    virtual void unknown498(); virtual void unknown4a0(); virtual void unknown4a8(); virtual void unknown4b0(); virtual void unknown4b8(); virtual void unknown4c0();
    virtual void unknown4c8(); virtual void unknown4d0(); virtual void unknown4d8(); virtual void unknown4e0(); virtual void unknown4e8(); virtual void unknown4f0();
    virtual void unknown4f8(); virtual void unknown500(); virtual void unknown508(); virtual void unknown510(); virtual void unknown518(); virtual void unknown520();
    virtual void unknown528(); virtual void unknown530(); virtual void unknown538(); virtual void unknown540(); virtual void unknown548(); virtual void unknown550();
    virtual void unknown558(); virtual void unknown560(); virtual void unknown568(); virtual void unknown570(); virtual void unknown578(); virtual void unknown580();
    virtual void unknown588(); virtual void unknown590(); virtual void unknown598(); virtual void unknown5a0(); virtual void unknown5a8(); virtual void unknown5b0();
    virtual void unknown5b8(); virtual void unknown5c0(); virtual void unknown5c8(); virtual void unknown5d0(); virtual void unknown5d8(); virtual void unknown5e0();
    virtual void unknown5e8(); virtual void unknown5f0(); virtual void unknown5f8(); virtual void unknown600(); virtual void unknown608(); virtual void unknown610();
    virtual void unknown618(); virtual void unknown620(); virtual void unknown628(); virtual void unknown630(); virtual void unknown638(); virtual void unknown640();
    virtual void unknown648();
    virtual void SetPosition(const NiPoint3& arPosition, bool abUpdateCharacter);   // slot 202

    bool IsOnMount() const;
    void TrespassAlarm(TESObjectREFR* apRef, TESForm* apOwner, int aiCrime);
    bool AdjustTeleportLocationForFollowers(TESObjectCELL* apCell, TESWorldSpace* apWorld, float afAngle, NiPoint3& arPosition);
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags, PACKAGE_OBJECT_TYPE& areType) const;
    float GetLooking() const;
    bool IsEscortingPlayer();
    void ClearPath();

    unsigned char actorData[0x1A0];     // 0x130
    uint32_t m_uFlags;                  // 0x2D0
    unsigned char actorData2[0x2C];
    AIProcess* pCurrentProcess;         // 0x300
};
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor");

// Where the player goes next: the space, the place in it, and how to arrive.
struct PLAYER_TARGET_LOC {
    typedef void ArrivalFunc(int64_t);
    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    ArrivalFunc* pfnArrivalFunc;
    int64_t iArrivalFuncData;
    REFRHandle hFurnitureRef;
    REFRHandle hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
    PLAYER_TARGET_LOC() : pWorld(0), pInterior(0), pTransitionTel(0),
        Location(NiPoint3::ZERO), Angle(NiPoint3::ZERO), pWalkThroughDoor(0),
        pfnArrivalFunc(0), iArrivalFuncData(0), hFurnitureRef(MakeNullHandle()), hFastTravelMarker(MakeNullHandle()), fFastTravelDist(0.0f),
        bResetWeather(false), bAllowAutoSave(true), bPreventLoadMenu(false),
        bSkyTransition(false), bIsValid(true) {
    }
};
static_assert(sizeof(PLAYER_TARGET_LOC) == 0x60, "Player destination layout");
static_assert(offsetof(PLAYER_TARGET_LOC, bIsValid) == 0x58, "Player destination flags");


class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& arLocation);
    bool TryUnlockObject(TESObjectREFR* apRef, bool abForced);
    void SetEscaping(bool abEscaping, bool abEscaped);
    REFRHandle QCommandTarget() const { return hCommandTarget; }   // ours: reads the member

    unsigned char playerData[0x720];    // 0x310
    int iEscaping;                      // 0xA30
    unsigned char playerData2[0x24];
    REFRHandle hCommandTarget;          // 0xA58
};
static_assert(offsetof(PlayerCharacter, hCommandTarget) == 0xA58, "PlayerCharacter");

enum DIALOGUE_TYPE { DT_MISCELLANEOUS = 7 };
enum DIALOGUE_SUBTYPE { DST_MISC_PLAYER_ACTIVATE_DOOR = 0x77 };
class AIProcess
{
public:
    enum FADE_STATE { FADE_NORMAL, FADE_IN, FADE_OUT, FADE_TELEPORT_IN, FADE_TELEPORT_OUT, FADE_OUT_DISABLE, FADE_OUT_DELETE, FADE_STATE_COUNT };
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool ab1, bool ab2, bool ab3, bool ab4);
    FADE_STATE GetFadeState() const;
    void FadeOut(Actor* apActor, TESObjectREFR* apDoor, bool abThroughDoor);
    REFRHandle GetCurrentFurniture() const;   // GetCurrentFurniture
};
int Actor_GetProcessLevel(const Actor* apActor); // Actor::GetProcessLevel

class DoorTeleportData
{
public:
    const NiPoint3& GetTeleportPosition();
    const NiPoint3& GetTeleportRotation();
    TESObjectCELL* GetTeleportCell();
    TESWorldSpace* GetTeleportWorldSpace();
    REFRHandle QLinkedDoor() const { return hLinkedDoor; }
    bool QFlag(unsigned int auiBit) const { return (cFlags & (1u << auiBit)) != 0; }   // ours: tests one bit of the flags

    TESObjectCELL* pTransitionCell;     // 0x00
    REFRHandle hLinkedDoor;             // 0x08
    NiPoint3 position;                  // 0x0C
    NiPoint3 rotation;                  // 0x18
    unsigned char cFlags;              // 0x24
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void unknown28(); virtual void unknown30();
    virtual void GetFullNameLength();
    virtual const char* GetFullName() const;   // slot 8
    void* pName;
};
class TESKey : public TESBoundObject, public TESFullName {};
struct REFR_LOCK
{
    void SetLocked(bool abLocked);
    bool IsLocked() const { return (cFlags & 1) != 0; }
    unsigned char cBaseLevel;           // 0x00
    TESKey* pKey;                       // 0x08
    char cFlags;                        // 0x10
    unsigned int uiNumTries;            // 0x14
};
class ExtraLock
{
public:
    unsigned char extraData[0x18];
    REFR_LOCK* pLock;                   // 0x18
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
    virtual ~BSISoundDescriptor();
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
    bool Play();
    bool SetPosition(const NiPoint3& arPosition);
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};
bool BSSoundHandle_IsValid(const BSSoundHandle& arHandle); // BSSoundHandle::IsValid
class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& arPosition) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};
BSAudioManager* BSAudioManager_QInstance(); // BSAudioManager::QInstance

class TES { public: bool IsCellLoaded(TESObjectCELL* apCell, bool abCheckDistant); };
class ImageSpaceModifierInstanceForm
{
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier* apModifier, float afStrength, NiAVObject* apTarget);
};
class BGSOpenCloseForm
{
public:
    enum OPEN_STATE { OBJECT_NONE, OBJECT_OPEN, OBJECT_OPENING, OBJECT_CLOSED, OBJECT_CLOSING };
    static void HandleActivate(TESObjectREFR* apRef, TESObjectREFR* apActionRef);
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap);
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};
namespace SendHUDMessage { void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning); }
namespace UIUtils { void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abMenu); }
int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

// An event that carries a value, and a value that may be absent.
// src: PDB 1.10.155 (BSTOptional<bool>, BSTValueEvent<bool> and PickRefStateChangedEvent, their members and constructors)
template <class T> class BSTOptional
{
public:
    BSTOptional(T&& arValue) : hasValue(false) { Create(static_cast<T&&>(arValue)); }
    void Create(T&& arValue)
    {
        new (QBuffer()) T(arValue);
        hasValue = true;
    }
    void* QBuffer() { return &AlignedBuffer; }

    char AlignedBuffer;
    bool hasValue;
};
struct PickRefStateChangedEvent : public BSTValueEvent<bool>
{
    PickRefStateChangedEvent() : BSTValueEvent<bool>(true) {}
};
// src: PDB 1.10.155 (BSTEventSource, BSTGlobalEvent, its nested classes, QInitialized, InitSDM, QInstance and Notify)
template <class T> class BSTEventSource
{
public:
    void Notify(const T& arEvent);

    unsigned char sourceData[0x58];
};
class BSTGlobalEvent
{
public:
    class KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    class KillSDMEventSink
    {
    public:
        virtual ~KillSDMEventSink();
        unsigned char unknown008[8];
    };
    // The source of one kind of event, created in a static buffer when it is first used.
    template <class T> class EventSource : public KillSDMEventSink, public BSTEventSource<T>
    {
    public:
        EventSource(KillSDMEventSource* apKiller);

        static bool QInitialized();
        template <class TArg> static void InitSDM(TArg aArg);
        static EventSource& QInstance();
    };

    static BSTGlobalEvent& QInstance();   // ours: the owner of the event sources, read from its global pointer
    template <class T> static void Notify(const T& arEvent);

    unsigned char unknown000[0x10];
    KillSDMEventSource EventSourceSDMKiller; // 0x10
};
static_assert(sizeof(BSTGlobalEvent) == 0x68 && sizeof(BSTGlobalEvent::EventSource<PickRefStateChangedEvent>) == 0x68, "BSTGlobalEvent");

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;                                                 // the owner of the event sources
extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;          // this event's source, once created
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent[];                                                          // and its static buffer

inline BSTGlobalEvent& BSTGlobalEvent::QInstance() { return *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer; }
template <class T> inline bool BSTGlobalEvent::EventSource<T>::QInitialized() { return BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent != 0; }
template <class T> inline BSTGlobalEvent::EventSource<T>& BSTGlobalEvent::EventSource<T>::QInstance() { return *BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent; }
template <class T> template <class TArg> inline void BSTGlobalEvent::EventSource<T>::InitSDM(TArg aArg)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent) EventSource(aArg);
}
template <class T> inline void BSTGlobalEvent::Notify(const T& arEvent)
{
    if (!EventSource<T>::QInitialized())
        EventSource<T>::InitSDM(&QInstance().EventSourceSDMKiller);
    EventSource<T>::QInstance().Notify(arEvent);
}

extern const char* sRandomDoorTeleportFailureMessage_uValue_str;
extern const char* sOpenWithKey_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TESBoundObject* pLockpick;
extern PlayerCharacter* pPlayer_2;
extern TESImageSpaceModifier* TransitionCellExitEffect_pForm;
extern TESImageSpaceModifier* TransitionCellEnterEffect_pForm;
extern float real_3f800000;
extern TES* tes_2;

class TESObjectDOOR : public TESBoundObject
{
public:
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject*, int);
    static bool CanActorIgnoreLock(TESObjectREFR* apDoor, Actor* apActor, bool ab1, bool ab2);
    static bool IsRefInTransitionCell(const TESObjectREFR& arRef, const TESObjectREFR& arDoor);
    static void AttachTransitionCell(TESObjectREFR& arDoor);
    static void ReleaseTransitionCell(TESObjectCELL& arCell);
    static void LinkRandomTeleportDoors(TESObjectREFR* apDoor, TESObjectREFR* apDestination);
    TESObjectREFR* FindRandomTeleportTarget(TESObjectREFR* apDoor, TESObjectREFR* apActionRef);

    unsigned char doorData[0xB0];       // 0x68
    BGSSoundDescriptorForm* pOpenSound; // 0x118
    BGSSoundDescriptorForm* pCloseSound;
    BGSSoundDescriptorForm* pLoopSound;
    unsigned char cFlags;               // 0x130
    unsigned char arrayData[0x17];
    uint32_t uiRandomTeleports;         // 0x148
};
static_assert(offsetof(TESObjectDOOR, uiRandomTeleports) == 0x148, "TESObjectDOOR");

TESObjectREFR* FindTransitionCellDeltaTransform(NiTransform& arDelta, const TESObjectREFR& arDoor); // FindTransitionCellDeltaTransform

// A door reference is activated: random destinations, locks and keys, the open sound, and the move through the door.
// src: PC_PDB_2019 0x14033b860
bool TESObjectDOOR::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject*, int)
{
    if (!apItemActivated || apItemActivated->QFormFlag(23))
        return false;
    PACKAGE_OBJECT_TYPE eunused = POTYPE_NONE;
    DoorTeleportData* pteleport = apItemActivated->GetTeleport();
    REFR_LOCK* plock = apItemActivated->GetLock();
    Actor* pactor = 0;
    if (apActionRef)
        pactor = apActionRef->cFormType == 0x41 ? static_cast<Actor*>(apActionRef) : 0;
    if (!pteleport && uiRandomTeleports > 0)
    {
        TESObjectREFR* ptarget = FindRandomTeleportTarget(apItemActivated, apActionRef);
        if (!ptarget)
        {
            SendHUDMessage::ShowHUDMessage(sRandomDoorTeleportFailureMessage_uValue_str, 0, true, true);
            return false;
        }
        LinkRandomTeleportDoors(apItemActivated, ptarget);
        pteleport = apItemActivated->GetTeleport();
        if (!pteleport)
            return false;
    }
    ExtraLock* pextraLock = apItemActivated->GetExtraLock();
    AIProcess* pprocess = 0;
    if (pactor)
    {
        pprocess = pactor->pCurrentProcess;
        if (!pprocess)
            return false;
        if ((pprocess->GetCurrentFurniture().iBits != 0 && pactor->DoGetSitSleepState() != 0)
            || (pactor->IsOnMount() && pteleport && (pactor != TESObjectREFR_pPlayerRefr || !BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(pPlayer_2->QCommandTarget()))))
            return false;
        if (pactor == TESObjectREFR_pPlayerRefr)
            pactor->pCurrentProcess->ProcessGreet(pactor, DT_MISCELLANEOUS, DST_MISC_PLAYER_ACTIVATE_DOOR, apItemActivated, 0, false, false, false, false);
        if (plock && plock->IsLocked() && !CanActorIgnoreLock(apItemActivated, pactor, true, true))
        {
            if (plock->pKey && pactor->HasObjects(plock->pKey, POTYPE_NONE, 1, 0, eunused))
            {
                if (pactor == TESObjectREFR_pPlayerRefr)
                {
                    if (pextraLock)
                    {
                        pextraLock->pLock->SetLocked(false);
                        apItemActivated->AddLockChange();
                    }
                    const char* pformat = sOpenWithKey_uValue_str;
                    char pkeymessage[255];
                    BSsprintf(pkeymessage, 255, pformat, plock->pKey->GetFullName());
                    SendHUDMessage::ShowHUDMessage(pkeymessage, "UILockpickingUnlock", true, true);
                    apItemActivated->ActivateRef(pPlayer_2, 0, 1, false, false, false);
                    return true;
                }
            }
            else
            {
                bool bunlocked = pactor->HasObjects(pLockpick, POTYPE_NONE, 1, 0, eunused);
                if (pactor == TESObjectREFR_pPlayerRefr)
                    bunlocked = pPlayer_2->TryUnlockObject(apItemActivated, false);
                if (!bunlocked)
                    return false;
                if (pextraLock)
                {
                    if (apItemActivated->GetOwner())
                        pactor->TrespassAlarm(apItemActivated, apItemActivated->GetOwner(), -1);
                    pextraLock->pLock->SetLocked(false);
                    apItemActivated->AddLockChange();
                }
            }
        }
    }
    if (!pteleport && pextraLock)
    {
        pextraLock->pLock->SetLocked(false);
        apItemActivated->AddLockChange();
    }
    if (!pactor || pactor == TESObjectREFR_pPlayerRefr || !pteleport || !pteleport->pTransitionCell)
        BGSOpenCloseForm::HandleActivate(apItemActivated, apActionRef);
    if (!pteleport || !pactor)
    {
        if (pactor == pPlayer_2)
        {
            BSTGlobalEvent::Notify(PickRefStateChangedEvent());
            if (pPlayer_2->iEscaping)
                pPlayer_2->SetEscaping(true, false);
        }
        return true;
    }
    if (pPlayer_2->IsSleepingorResting() || Actor_GetProcessLevel(pactor) || pprocess->GetFadeState() == AIProcess::FADE_TELEPORT_OUT
        || (pprocess->GetFadeState() == AIProcess::FADE_OUT && (cFlags & 2)))
    {
        TESObjectCELL* pcell = pteleport->GetTeleportCell();
        TESWorldSpace* pworld = pteleport->GetTeleportWorldSpace();
        if (pactor == TESObjectREFR_pPlayerRefr)
            return true;
        NiPoint3 teleportLocation = pteleport->GetTeleportPosition();
        pactor->AdjustTeleportLocationForFollowers(pcell, pworld, pteleport->GetTeleportRotation().z, teleportLocation);
        pactor->SetPosition(teleportLocation, true);
        pactor->pExtraList->AddBadPositionExtra();
        pactor->m_uFlags &= ~0x2000;
        if (pactor->IsEscortingPlayer())
            pactor->ClearPath();
        if (pcell && tes_2->IsCellLoaded(pcell, false))
        {
            apActionRef->SetAngleOnReferenceZ(pteleport->GetTeleportRotation().z);
            apActionRef->SetAngleOnReferenceX(0.0f);
        }
        TESObjectREFR::MoveRefToNewSpace(apActionRef, pcell, pworld);
        return true;
    }
    if (pOpenSound)
    {
        if (pactor == pPlayer_2)
            UIUtils::PlayMenuSound(pOpenSound, true);
        else if (apItemActivated->Get3D())
        {
            BSSoundHandle hnpcDoorSound;
            apItemActivated->pExtraList->GetActivateLoopSound(hnpcDoorSound);
            if (!BSSoundHandle_IsValid(hnpcDoorSound))
            {
                float fdistance = BSAudioManager_QInstance()->GetListenerDistance(apItemActivated->data.Location);
                const BSISoundDescriptor* pdescriptor = pOpenSound;
                BSAudioManager_QInstance()->GetSoundHandle(hnpcDoorSound, *pdescriptor, fdistance, 0x10, 0);
                hnpcDoorSound.SetPosition(apItemActivated->data.Location);
                hnpcDoorSound.Play();
                apItemActivated->pExtraList->SetActivateLoopSound(hnpcDoorSound);
            }
        }
    }
    if (pactor == pPlayer_2 && pteleport->pTransitionCell)
    {
        if (pPlayer_2->pParentCell == pteleport->pTransitionCell)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spotherdoor(pteleport->QLinkedDoor());
            if (spotherdoor)
            {
                AttachTransitionCell(*spotherdoor);
                BGSOpenCloseForm::SetOpenState(spotherdoor, true, false);
                NiTransform deltatrans;
                TESObjectREFR* pdoor = FindTransitionCellDeltaTransform(deltatrans, *spotherdoor);
                if (!pdoor)
                    pdoor = apItemActivated;
                NiTransform playertrans;
                pPlayer_2->GetTransform(playertrans);
                PLAYER_TARGET_LOC loc;
                NiPoint3A offset; // Q14: from the door to the player, kept for the bytes (the PDB lists no such local): 4424 B with it in both blocks (exact), 4424 B with the subtraction written inside the expression in both, 524 bytes differing
                offset.x = playertrans.m_Translate.x - pdoor->data.Location.x;
                offset.y = playertrans.m_Translate.y - pdoor->data.Location.y;
                offset.z = playertrans.m_Translate.z - pdoor->data.Location.z;
                loc.Location = spotherdoor->data.Location + deltatrans.m_Rotate * offset;
                playertrans.m_Rotate = playertrans.m_Rotate * deltatrans.m_Rotate;
                playertrans.m_Rotate.ToEulerAnglesXYZ(loc.Angle.x, loc.Angle.y, loc.Angle.z);
                loc.Angle.x = pPlayer_2->GetLooking();
                loc.pWorld = spotherdoor->GetWorldSpace();
                if (!loc.pWorld)
                    loc.pInterior = spotherdoor->pParentCell;
                loc.bAllowAutoSave = !pteleport->QFlag(1);
                loc.bPreventLoadMenu = true;
                pPlayer_2->RequestPositionPlayer(loc);
                ReleaseTransitionCell(*pteleport->pTransitionCell);
                pdoor->RemoveTeleport();
                if (TransitionCellExitEffect_pForm)
                    ImageSpaceModifierInstanceForm::Trigger(TransitionCellExitEffect_pForm, real_3f800000, 0);
            }
        }
        else if (BGSOpenCloseForm::GetOpenState(apItemActivated) == BGSOpenCloseForm::OBJECT_OPEN || BGSOpenCloseForm::GetOpenState(apItemActivated) == BGSOpenCloseForm::OBJECT_CLOSING)
        {
            if (IsRefInTransitionCell(*pPlayer_2, *apItemActivated) && TransitionCellEnterEffect_pForm)
                ImageSpaceModifierInstanceForm::Trigger(TransitionCellEnterEffect_pForm, real_3f800000, 0);
        }
        else
            AttachTransitionCell(*apItemActivated);
    }
    else if (pactor == pPlayer_2 && (pteleport->cFlags & 4))
    {
        NiPointer<TESObjectREFR> spotherdoor;
        if (cFlags & 2)
            spotherdoor = apItemActivated->GetLinkedRef(0);
        if (!spotherdoor)
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pteleport->QLinkedDoor(), spotherdoor);
        if (spotherdoor)
        {
            NiTransform trans;
            NiTransform inv;
            trans.m_Translate = apItemActivated->data.Location - spotherdoor->data.Location;
            NiMatrix3 rot;
            spotherdoor->GetOrientation(rot);
            NiMatrix3 rotinv;
            rot.Inverse(rotinv);
            NiMatrix3 rotparent;
            apItemActivated->GetOrientation(rotparent);
            trans.m_Rotate = rotinv * rotparent;
            trans.Invert(inv);
            NiTransform playertrans;
            pPlayer_2->GetTransform(playertrans);
            PLAYER_TARGET_LOC loc;
            NiPoint3A offset; // Q14: as in the block above
            offset.x = playertrans.m_Translate.x - apItemActivated->data.Location.x;
            offset.y = playertrans.m_Translate.y - apItemActivated->data.Location.y;
            offset.z = playertrans.m_Translate.z - apItemActivated->data.Location.z;
            loc.Location = spotherdoor->data.Location + inv.m_Rotate * offset;
            playertrans.m_Rotate = playertrans.m_Rotate * inv.m_Rotate;
            playertrans.m_Rotate.ToEulerAnglesXYZ(loc.Angle.x, loc.Angle.y, loc.Angle.z);
            loc.Angle.x = pPlayer_2->GetLooking();
            if (spotherdoor->GetInterior())
                loc.pInterior = spotherdoor->pParentCell;
            else
                loc.pWorld = spotherdoor->GetWorldSpace();
            if (!(cFlags & 2))
                loc.pWalkThroughDoor = spotherdoor;
            loc.bAllowAutoSave = !pteleport->QFlag(1);
            loc.bPreventLoadMenu = true;
            loc.bSkyTransition = true;
            pPlayer_2->RequestPositionPlayer(loc);
            BGSOpenCloseForm::SetOpenState(apItemActivated, false, true);
        }
    }
    else if (pactor != pPlayer_2 && !Actor_GetProcessLevel(pactor) && !pprocess->GetFadeState())
        pprocess->FadeOut(pactor, apItemActivated, true);
    if (pactor == pPlayer_2)
    {
        if (pPlayer_2->iEscaping)
            pPlayer_2->SetEscaping(false, true);
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectDOOR_Activate
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14033d320  shared/tesforms/objects/TESObjectDOOR.cpp:1353
namespace ns_TESObjectDOOR_HandleOpenFinish {
// src: PC_PDB_2019 0x14033d320

extern __declspec(thread) uint32_t etMemContextS;
extern void* NormalDoorFadeCallback_vftable[];
extern float fNormalDoorFadeWait_uValue_str;
extern float fNormalDoorFadeSecs_uValue_str;
class TESObjectREFR;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

void* AllocateDefaultAlignedBytes(uint64_t auiSize);
class TaskQueueInterface;
void TaskQueueInterface_QueueAlertActorsToDoorOpen(TaskQueueInterface* apQueue, TESObjectREFR* apRef);

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

template<int A, int B> class BSUntypedPointerHandle;

template<class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs) { uiHandle = aRhs.uiHandle; return *this; }
    uint32_t uiHandle;
};


class DoorTeleportData
{
public:
    TESObjectCELL* pLinkedDoor;
    char pad08[0x24 - 0x08];
    uint8_t cFlags;
};


class TESObjectREFR
{
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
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
    virtual void v032();
    virtual void v033();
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
    virtual void v04c();
    virtual void v04d();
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
    virtual void v070();
    virtual void v071();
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
    virtual void v08b();
    virtual NiAVObject* Get3D() const;

    DoorTeleportData* GetTeleport() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad08[0x14 - 0x08];
    uint32_t iFormID;
    char pad18[0xe0 - 0x18];
    TESForm* pObjectReference;
};

class TaskQueueInterface
{
public:
    void QueueAlertActorsToDoorOpen(TESObjectREFR* apDoor);
};

class IFadeDoneCallback;

namespace SendUIMessage
{
    void StartLoadingScreenFade(bool abFadeIn, float afFadeTime, IFadeDoneCallback* apCallback, float afDelay);
}

namespace BSPrecomputedVisibility
{
    namespace DoorStateData
    {
        void SetDoorIDOpen(uint32_t auiDoorID, bool abOpen);
    }
}

class BGSOpenCloseForm
{
public:
    virtual void v000();
    virtual void HandleOpenStart();
    virtual void HandleCloseStart();
    virtual void HandleOpenFinish(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    static void HandleActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
};

class TESObjectDOORBase
{
public:
    virtual ~TESObjectDOORBase();
    char pad08[0xc8 - 0x08];
};

class TESObjectDOOR;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

struct FadeVtable
{
    FadeVtable() {}
    void** pVtable;
};

class IFadeDoneCallback : public FadeVtable, public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    IFadeDoneCallback(void** apVtable) { pVtable = apVtable; }
};

class NormalDoorFadeCallback : public IFadeDoneCallback
{
public:
    NormalDoorFadeCallback(TESObjectDOOR* apDoor, const BSPointerHandle<TESObjectREFR>& ahRef) : IFadeDoneCallback(NormalDoorFadeCallback_vftable), pDoor(apDoor), hRef(ahRef) {}
    TESObjectDOOR* pDoor;
    BSPointerHandle<TESObjectREFR> hRef;
};

class TESObjectDOOR : public TESObjectDOORBase, public BGSOpenCloseForm
{
public:
    virtual void HandleOpenFinish(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    void HandlePlayerTeleport(BSPointerHandle<TESObjectREFR> ahRef);

    char padd0[0x130 - 0xd0];
    uint8_t cFlags;
};

inline bool IsFlagSet4(uint32_t auiFlags) { return (auiFlags >> 4) & 1; }

void TESObjectDOOR::HandleOpenFinish(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef)
{
    MemoryContextScope ctx(0x66);
    if (!apItemActivated)
        return;
    if (apItemActivated->GetTeleport() && !apItemActivated->GetTeleport()->pLinkedDoor) {
        BGSOpenCloseForm::HandleActivate(apItemActivated, apActionRef);
        if (apActionRef && apActionRef == TESObjectREFR_pPlayerRefr) {
            BSPointerHandle<TESObjectREFR> href = apItemActivated->GetHandle();
            if (!(cFlags & 2) && !(apItemActivated->GetTeleport()->cFlags & 2)) {
                SendUIMessage::StartLoadingScreenFade(true, fNormalDoorFadeSecs_uValue_str, new NormalDoorFadeCallback(this, href), fNormalDoorFadeWait_uValue_str);
            } else {
                HandlePlayerTeleport(href);
            }
        } else if (apItemActivated->Get3D()) {
            TaskQueueInterface_QueueAlertActorsToDoorOpen(TaskQueueInterface_pInstance, apItemActivated);
        }
    }
    if (apItemActivated->Get3D() && !IsFlagSet4(apItemActivated->pObjectReference->iFormFlags))
        BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(apItemActivated->iFormID, true);
}
}   // namespace ns_TESObjectDOOR_HandleOpenFinish

// @f4 0x14033dbb0  shared/tesforms/objects/TESObjectDOOR.cpp:1749
namespace ns_TESObjectDOOR_PlayerPullFollower {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk5();
  virtual void Unk6();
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
  virtual void Unk50();
  virtual void Unk51();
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
  virtual void Unk76();
  virtual void Unk77();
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
  virtual void Unk112();
  virtual void Unk113();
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
  virtual void Unk139();
  virtual void Unk140();
  virtual void GetFullyLoaded3D();
  virtual void Is3rdPersonVisible();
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
  virtual void Unk161();
  virtual void Unk162();
  virtual void GetCurrentBiped();
  virtual void SetBiped();
  virtual void AttachWeapon();
  virtual void RemoveWeapon();
  virtual void CreateInventoryList();
  virtual void DestroyInventoryList();
  virtual void SetRunsInLow();
  virtual void SetObjectReference();
  virtual void MoveHavok();
  virtual void GetLinearVelocity();
  virtual void ApplyMovementDelta();
  virtual void SetActionComplete();
  virtual void SetMovementComplete();
  virtual void Disable();
  virtual void ResetInventory();
  virtual void GetCurrent3D();
  virtual void Unk179();
  virtual void Unk180();
  virtual void Unk181();
  virtual void Unk182();
  virtual void OnAddCellPerformQueueReference();
  virtual void DoMoveToHigh();
  virtual void TryMoveToMiddleLow();
  virtual void TryChangeSkyCellActorsProcessLevel();
  virtual void SetDisplayGeometry();
  virtual void TryUpdateActorLastSeenTime();
  virtual void SaveGameTest();
  virtual void GetSaveParentCell();
  virtual void SetParentCell();
  virtual void IsDead();
  virtual void ProcessInWater();
  virtual void ApplyCurrent();
  virtual void GetDecalGroup();
  virtual void InitDefaultWornImpl();
  virtual void HasKeywordHelper();
  virtual void PlayPickUpSound();
  virtual void GetHeading();
  virtual void SetAvoidanceDisabled();
  virtual void DrawWeaponMagicHands();
  virtual void SetPosition();
  virtual void KillDying();
  virtual void Resurrect();
  virtual void PutActorInChairBedQuick();
  virtual void PutActorOnMountQuick();
  virtual void Update();
  virtual void UpdateNoAI();
  virtual void UpdateMotionDrivenState();
  virtual void UpdateCharacterControllerSimulationSettings();
  virtual void PotentiallyFixRagdollState();
  virtual void UpdateNonRenderSafe();
  virtual void ShouldHandleEquipNow();
  virtual void SetCrimeGoldValue();
  virtual void ModCrimeGoldValue();
  virtual void RemoveCrimeGoldValue();
  virtual void GetCrimeGoldValue();
  virtual void GoToPrison();
  virtual void ServePrisonTime();
  virtual void PayFine();
  virtual void GetCurrentEyeLevel();
  virtual void SetInDialoguewithPlayer();
  virtual void GetCannibal();
  virtual void SetCannibal();
  virtual void GetVampireFeed();
  virtual void SetVampireFeed();
  virtual void InitiateVampireFeedPackage();
  virtual void InitiateCannibalPackage();
  virtual void GetEyeHeading();
  virtual void GetEyeAngles();
  virtual void GetEyeVector();
  virtual void SetRefraction();
  virtual void GetAcrobatics();
  virtual void Get3DUpdateFlag();
  virtual void DropObject();
  virtual void PickUpObject();
  virtual void AttachArrow();
  virtual void DetachArrow();
  virtual void ReloadWeapon();
  virtual void UseAmmo();
  virtual void CalculateCachedOwnerIsInCombatantFaction();
  virtual void GetCombatGroup();
  virtual void SetCombatGroup();
  virtual void CheckValidTarget();
  virtual void InitiateDialogue();
  virtual void EndDialogue();
  virtual void SetUpTalkingActivatorActor();
  virtual void InitiateFlee();
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage();
  virtual void UpdateAlpha();
  virtual void SetAlpha();
  virtual void GetAlpha();
  virtual bool IsInCombat() const;
  virtual void UpdateCombat();
  virtual void StopCombat();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refrData[0x300 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  AIProcess *currentProcess;
  void StopMoving(float afDecelerationMult) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
  operator T *() const { return ptr; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
extern float Calendar_GetHour(const Calendar *self) throw();
extern void ProcessLists_BuildFollowerListRecursive(ProcessLists *self, Actor *apActor, void *aReturnArray) throw();
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator *) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern Actor *pPlayer_2;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern __declspec(thread) unsigned etMemContextS;

struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() throw() { etMemContextS = previous; }
};

template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  HeapArray() throw() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~HeapArray() throw() {
    if (data) {
      BSTArrayHeapAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  Iterator begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return Iterator(first);
  }
  Iterator end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return Iterator(last);
  }
};

class TESObjectDOOR {
public:
  static void PlayerPullFollower();
};

// src: PC_PDB_2019 0x14033dbb0
void TESObjectDOOR::PlayerPullFollower() {
  ScopedMemoryContext context(102);
  HeapArray<BSPointerHandle<Actor> > followersA;
  ProcessLists_BuildFollowerListRecursive(BSTSingletonSDMBase_pinstanceS_ProcessLists, pPlayer_2, &followersA);
  for (BSPointerHandle<Actor> it : followersA) {
    NiPointer<Actor> spfollower;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(it, spfollower);
    if (spfollower) {
      if (spfollower->IsInCombat())
        spfollower->StopCombat();
      spfollower->StopMoving(1.0f);
      AIProcess *process = spfollower->currentProcess;
      if (process)
        process->SetLastTimeProcessed(Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - 1.0f, true);
    }
  }
}
}   // namespace ns_TESObjectDOOR_PlayerPullFollower

// @f4 0x14033e510  shared/tesforms/objects/TESObjectDOOR.cpp:700
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESObjectDOOR_AttachTransitionCell {
class NiPoint3A;
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSPortalGraph;
class bhkWorld;
struct bhkIAddToWorld;
class NiNode;
class NiSwitchNode;
class NiRTTI;
class TESWorldSpace;
class TESObjectCELL;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: PC_PDB_2019 (class key; members not in the shared header yet)
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// A reference-counting smart pointer.  src: PC_PDB_2019 (class key; only the layout is used here)
template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
class NiTimeController;
class TESObjectLAND;

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace BSContainer {
enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

namespace BSVisit {
enum BSVisitControl { BSVISIT_CONTINUE = 0, BSVISIT_STOP = 1 };
}

// A smart pointer that holds a reference on a NiRefObject.  src: Gamebryo
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = nullptr) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& aPtr) : m_pObject(aPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// A Gamebryo array: the item buffer, its allocated size and the used slots.  src: Gamebryo (NiTArray)
template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// A dynamic array on the heap.  src: PC_PDB_2019 (class key)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() { return !size ? nullptr : static_cast<T*>(QBuffer()); }
    T* end() { return !size ? nullptr : static_cast<T*>(QBuffer()) + size; }
};

// One row of a matrix: four floats, copied one by one.  src: Gamebryo (NiPoint4)
class NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& aRow)
    {
        x = aRow.x;
        y = aRow.y;
        z = aRow.z;
        w = aRow.w;
        return *this;
    }
    float x, y, z, w;
};

// src: Gamebryo (NiMatrix3: three rows of four floats in this engine)
class NiMatrix3 {
public:
    class NiPoint3A operator*(const NiPoint3& aPoint) const;

    NiMatrix3& operator=(const NiMatrix3& aMatrix)
    {
        for (int i = 0; i < 3; ++i)
            entry[i] = aMatrix.entry[i];
        return *this;
    }

    NiPoint4 entry[3];
};

// A 16-byte aligned point, worked on with SSE.  src: PC_PDB_2019 (class key)
class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A operator-(const NiPoint3A& aPoint) const
    {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&aPoint.x)));
        return result;
    }

    union {
        struct {
            float x;
            float y;
            float z;
            float w;
        };
        __m128 m128;
    };
};

inline NiPoint3A NiMatrix3::operator*(const NiPoint3& aPoint) const
{
    NiPoint3A result;
    result.x = entry[0].x * aPoint.x + entry[1].x * aPoint.y + entry[2].x * aPoint.z;
    result.y = entry[0].y * aPoint.x + entry[1].y * aPoint.y + entry[2].y * aPoint.z;
    result.z = entry[0].z * aPoint.x + entry[1].z * aPoint.y + entry[2].z * aPoint.z;
    return result;
}

// src: Gamebryo (NiTransform)
class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}
    NiTransform operator*(const NiTransform& aXform) const;
    NiTransform& operator=(const NiTransform& aXform)
    {
        m_Rotate = aXform.m_Rotate;
        m_Translate = aXform.m_Translate;
        m_fScale = aXform.m_fScale;
        return *this;
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The arguments of a scene graph update.  src: Gamebryo (NiUpdateData)
class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), uiFlags(0), unresolved_18(0) {}

    float fTime;   // 0x0
    NiCamera* pCamera;   // 0x8
    uint64_t uiFlags;   // 0x10
    uint32_t unresolved_18;   // 0x18
};

// src: RTTI and the vtables of NiObject, NiAVObject, NiNode and BSGeometry
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2
    virtual NiNode* IsNode();   // slot 4 (the const overload below takes slot 3)
    virtual const NiNode* IsNode() const;   // slot 3
    virtual NiSwitchNode* IsSwitchNode();   // slot 5
    virtual BSFadeNode* IsFadeNode();   // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();   // slot 7
    virtual BSGeometry* IsGeometry();   // slot 8

    NiObject* Clone();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
};


class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET {
public:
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
    virtual void UpdateWorldData(NiUpdateData* apData);   // slot 52
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();

    void Update(NiUpdateData& arData);

    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    NiBound m_kWorldBound;   // 0xb0
    NiTransform m_kPreviousWorld;   // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 0x100
    uint64_t m_uFlags;   // 0x108
    uint64_t uiUserData;   // 0x110
    float fFadeAmount;   // 0x118
    unsigned char eMultType;   // 0x11c
    unsigned char cMeshLODFadingLevel;   // 0x11d
    unsigned char ucCurrentMeshLODLevel;   // 0x11e
    unsigned char ucPreviousMeshLODLevel;   // 0x11f
};

class NiNode : public NiAVObject {
public:
    explicit NiNode(unsigned int auiChildArraySize);
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58

    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    volatile long DirtyState;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c
};


// NiObjectNET::SetName (0x141b97810)
void NiObjectNET_SetName(NiObjectNET* apObject, const BSFixedString& arName);

namespace {
struct AttachReferenceFunctor;
struct UpdateGeometryFunctor;
}

namespace BSVisit {
// TraverseScenegraphGeometries<lambda> itself: the game's out-of-line copy (0x1403415f0), which the call below recurses into.
BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_701ccec3(NiAVObject* apObject, const UpdateGeometryFunctor& arFunctor);

// Visits every geometry under an object.  src: PC_PDB_2019 (BSVisit::TraverseScenegraphGeometries)
template <class F>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, const F& arFunctor)
{
    BSVisitControl result = BSVISIT_CONTINUE;
    if (!apObject)
        return result;
    BSGeometry* pgeometry = apObject->IsGeometry();
    if (pgeometry)
        return arFunctor(pgeometry);
    NiNode* pnode = apObject->IsNode();
    if (pnode) {
        unsigned int uiCount = pnode->m_kChildren.GetSize();
        for (unsigned int i = 0; i < uiCount; ++i) {
            if (result == BSVISIT_STOP)
                break;
            result = BSVisit_TraverseScenegraphGeometries_lambda_701ccec3(pnode->m_kChildren.GetAt(i), arFunctor);
        }
    }
    return result;
}
}

class BSPortalGraph {
public:
    void AttachAlwaysRenderChild(NiAVObject* apChild);
};

class bhkWorld {
public:
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abForce, unsigned int auiGroup, bool abActivate,
                    const bhkIAddToWorld* apAddToWorld);
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void RegisterDynamicObject(NiAVObject* apObject);
};
}

// The 3D a loaded cell keeps.  src: PC_PDB_2019 (struct key); only CombinedGeometry (0xc0) is read here, the fields
// before it are not identified yet.
struct LOADED_CELL_DATA {
    void* unresolved_00;
    void* unresolved_08;
    void* unresolved_10;
    BSTArray<NiPointer<NiAVObject> > unresolved_18;
    BSTArray<NiPointer<NiAVObject> > unresolved_30;
    BSTArray<NiPointer<NiAVObject> > unresolved_48;
    BSTArray<NiPointer<NiAVObject> > unresolved_60;
    BSTArray<NiPointer<NiAVObject> > unresolved_78;
    BSTArray<NiPointer<NiAVObject> > unresolved_90;
    BSTArray<NiPointer<NiAVObject> > unresolved_a8;
    BSTArray<NiPointer<NiAVObject> > CombinedGeometry;   // 0xc0: the cell's precombined objects (reasoned name)
};

class TESFullName : public BaseFormComponent {
public:
    BSFixedString strFullName;
};

// A hash set (BSTScatterTable).  src: PC_PDB_2019 (class key); its fields are not used here.
template <class T>
class BSTSet {
public:
    uint64_t unresolved_00;
    uint32_t unresolved_08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    void* pSentinel;
    void* unresolved_20;
    void* pEntries;
};

namespace BGSWaterCollisionManager {
class AutoWater;
class BGSWaterUpdateI;
}

// src: PC_PDB_2019 (layout)
class TESObjectCELL : public TESForm, public TESFullName {
public:
    template <class F>
    BSContainer::ForEachResult ForEachReference(const F& afunctor);
    BSPortalGraph* GetPortalGraph() const;
    NiNode* GetAttachedTransitionCell(const BSFixedString& arName) const;
    void AddAttachedTransitionCell(NiNode* apNode);
    bhkWorld* GetbhkWorld() const;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    BSSpinLock GrassCreateLock;   // 0x30
    BSSpinLock GrassTaskLock;   // 0x38
    unsigned short sCellFlags;   // 0x40
    unsigned short sCellGameFlags;   // 0x42
    unsigned char cCellState;   // 0x44
    bool bAutoWaterLoaded;   // 0x45
    bool bCellDetached;   // 0x46
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x48
    INTERIOR_DATA* pCellData;   // 0x50
    TESObjectLAND* pCellLand;   // 0x58
    float fWaterHeight;   // 0x60
    NavMeshArray* pNavMeshes;   // 0x68
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;   // 0x70
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;   // 0x88
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount> > WaterSet;   // 0x90
    BSSpinLock kSpinLock;   // 0xc0
    TESWorldSpace* pWorldSpace;   // 0xc8
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
    BGSLightingTemplate* pLightingTemplate;   // 0xd8
};

// TESObjectCELL::ForEachReference<lambda> (0x140340fb0)
BSContainer::ForEachResult TESObjectCELL_ForEachReference_lambda_967a3103(TESObjectCELL* apCell, const AttachReferenceFunctor& afunctor);

template <class F>
inline BSContainer::ForEachResult TESObjectCELL::ForEachReference(const F& afunctor)
{
    return TESObjectCELL_ForEachReference_lambda_967a3103(this, afunctor);
}

// The teleport a door leads to.  src: PC_PDB_2019 (class key); the field names are reasoned (GetTeleportCell reads the
// handle at 0x8).
class DoorTeleportData {
public:
    TESObjectCELL* GetTransitionCell() const { return pTransitionCell; }

    TESObjectCELL* pTransitionCell;   // 0x0: the door's transition cell (reasoned name)
    uint32_t hLinkedDoor;   // 0x8
};


template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> eventSinks;
    BSTArray<BSTEventSink<T>*> pendingRegisters;
    BSTArray<BSTEventSink<T>*> pendingUnregisters;
    uint64_t lock;
    bool bNotifying;
};





struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (layout)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    DoorTeleportData* GetTeleport() const;
    TESWorldSpace* GetWorldSpace() const;
    void GetTransform(NiTransform& arTransform) const;
    NiAVObject* Get3DObject() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class TESObjectDOOR {
public:
    static void AttachTransitionCell(TESObjectREFR& arDoorRef);
};

class NiDirectionalLight;
class NiFogProperty;
class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abCheckAttached);
    void PreloadInterior(TESObjectCELL* apCell);
    void PreloadWorld(TESWorldSpace* apWorld, int aiX, int aiY, bool abForce);

    // 0x00-0x57 are not identified yet.
    void* unresolved_00;
    void* unresolved_08;
    void* unresolved_10;
    GridCellArray* unresolved_18;
    NiNode* unresolved_20;
    NiNode* unresolved_28;
    NiNode* unresolved_30;
    NiDirectionalLight* unresolved_38;
    NiFogProperty* unresolved_40;
    void* unresolved_48;
    void* unresolved_50;
    TESObjectCELL* pInteriorCell;   // 0x58: the loaded interior cell (reasoned name)
};

class ModelLoader {
public:
    bool IsFileQueuedForCell(TESObjectCELL* apCell, bool abCheckAll);
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_HIGH = 5 };

class IOManager {
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

extern TES* tes_2;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern IOManager* pIOManager_2;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

namespace {
// The delta from the door's own cell to its transition cell (0x14033fa30): returns the reference the transition is anchored to.
TESObjectREFR* FindTransitionCellDeltaTransform(NiTransform& arDeltaTransform, TESObjectREFR& arDoorRef);
bool ShouldRefMoveWithTransCell(TESForm& arForm);
// Moves a reference that goes along with the transition cell (0x14033fce0).
void MoveRefToLinkedCell(const NiTransform& arDeltaTransform, TESObjectREFR& arAnchorRef, TESObjectREFR& arDoorRef, TESObjectREFR* apRef);

// The cell index of a coordinate.
inline float FloorCoordinate(float afValue)
{
    float fresult = static_cast<float>(static_cast<int>(afValue));
    return afValue - fresult >= 0.0f ? fresult : fresult - 1.0f;
}


// Clones each reference of the transition cell into the transition node, or moves it along with the cell (the game's
// lambda in AttachTransitionCell; its call operator is the game's 0x1403400a0).
struct AttachReferenceFunctor {
    AttachReferenceFunctor(NiTransform& arDeltaTransform, TESObjectREFR*& arpAnchorRef, TESObjectREFR& arDoorRef, bool& arbNewNode,
                           NiNode*& arpNode, NiUpdateData& arUpdateData, bhkWorld*& arpWorld)
        : rDeltaTransform(arDeltaTransform), rpAnchorRef(arpAnchorRef), rDoorRef(arDoorRef), rbNewNode(arbNewNode), rpNode(arpNode),
          rUpdateData(arUpdateData), rpWorld(arpWorld)
    {
    }
    BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const
    {
        if (apRef != TESObjectREFR_pPlayerRefr) {
            if (ShouldRefMoveWithTransCell(*apRef)) {
                MoveRefToLinkedCell(rDeltaTransform, *rpAnchorRef, rDoorRef, apRef);
            } else if (rbNewNode && apRef != rpAnchorRef && apRef->Get3DObject()) {
                NiPointer<NiAVObject> spclone = static_cast<NiAVObject*>(apRef->Get3DObject()->Clone());
                rpNode->AttachChild(spclone, true);
                spclone->Update(rUpdateData);
                rpWorld->AddObjects(spclone, true, true, 0, true, nullptr);
            }
        }
        return BSContainer::CONTINUE;
    }

    NiTransform& rDeltaTransform;
    TESObjectREFR*& rpAnchorRef;
    TESObjectREFR& rDoorRef;
    bool& rbNewNode;
    NiNode*& rpNode;
    NiUpdateData& rUpdateData;
    bhkWorld*& rpWorld;
};

// Refreshes the world data of each geometry of a cloned combined object (the game's lambda in AttachTransitionCell).
struct UpdateGeometryFunctor {
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        apGeometry->UpdateWorldData(nullptr);
        return BSVisit::BSVISIT_CONTINUE;
    }
};
}

// src: PC_PDB_2019 0x14033e510
void TESObjectDOOR::AttachTransitionCell(TESObjectREFR& arDoorRef)
{
    DoorTeleportData* pteleport = arDoorRef.GetTeleport();
    TESObjectCELL* ptransdoor = pteleport ? pteleport->GetTransitionCell() : nullptr;
    if (!ptransdoor)
        return;

    if (tes_2->pInteriorCell != ptransdoor) {
        if (!tes_2->IsCellLoaded(ptransdoor, false) || BSTSingletonSDMBase_pinstanceS_ModelLoader->IsFileQueuedForCell(ptransdoor, true)) {
            tes_2->PreloadInterior(ptransdoor);
            pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
        }
    } else {
        TESObjectCELL* pcell = arDoorRef.pParentCell;
        if (!pcell || !tes_2->IsCellLoaded(pcell, false) || BSTSingletonSDMBase_pinstanceS_ModelLoader->IsFileQueuedForCell(pcell, true)) {
            if (pcell && pcell->IsInterior()) {
                tes_2->PreloadInterior(pcell);
                pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
            } else if (TESWorldSpace* pworld = arDoorRef.GetWorldSpace()) {
                tes_2->PreloadWorld(pworld, static_cast<int>(FloorCoordinate(arDoorRef.data.Location.x)) >> 12,
                                            static_cast<int>(FloorCoordinate(arDoorRef.data.Location.y)) >> 12, false);
                pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
            }
        }
    }

    NiTransform deltatrans;
    TESObjectREFR* trans = FindTransitionCellDeltaTransform(deltatrans, arDoorRef);
    if (!trans)
        return;

    char pname[260];
    BSsprintf(pname, sizeof(pname), "TransitionCell%08X", arDoorRef.iFormID);
    BSFixedString name(pname);
    NiNode* pnode = nullptr;
    BSPortalGraph* pportalGraph = arDoorRef.pParentCell->GetPortalGraph();
    pnode = arDoorRef.pParentCell->GetAttachedTransitionCell(name);
    bool bnewnode = false;
    NiUpdateData ud;
    if (!pnode) {
        pnode = new NiNode(0);
        NiObjectNET_SetName(pnode, name);
        pportalGraph->AttachAlwaysRenderChild(pnode);
        NiTransform reftrans;
        trans->GetTransform(reftrans);
        NiTransform newtrans;
        newtrans = reftrans * deltatrans;
        NiPoint3A location = arDoorRef.data.Location - deltatrans.m_Rotate * reftrans.m_Translate;
        NiTransform& rlocal = pnode->m_kLocal;
        rlocal.m_Rotate = newtrans.m_Rotate;
        rlocal.m_Translate.x = location.x;
        rlocal.m_Translate.y = location.y;
        rlocal.m_Translate.z = location.z;
        rlocal.m_fScale = newtrans.m_fScale;
        pnode->Update(ud);
        bnewnode = true;
    }

    bhkWorld* phkworld = arDoorRef.pParentCell->GetbhkWorld();
    ptransdoor->ForEachReference(AttachReferenceFunctor(deltatrans, trans, arDoorRef, bnewnode, pnode, ud, phkworld));

    if (bnewnode) {
        // Q14: the node and the world are read once, into their own variables, before the loop.
        bhkWorld* pworld = phkworld;
        NiNode* pparent = pnode;
        LOADED_CELL_DATA* ploaded = ptransdoor->pLoadedData;
        if (ploaded) {
            // Q14: a one-element array keeps the iterator in memory, as the game's code does (its twin
            // DetachCombinedObjectArt 0x1403b42e0 does the same).
            NiPointer<NiAVObject>* it[1] = {ploaded->CombinedGeometry.begin()};
            NiPointer<NiAVObject>* end = ploaded->CombinedGeometry.end();
            for (; it[0] != end; ++it[0]) {
                NiAVObject* pobject = *it[0];
                if (pobject) {
                    NiPointer<NiAVObject> spobject = pobject;
                    NiAVObject* pclone = static_cast<NiAVObject*>(spobject->Clone());
                    NiPointer<NiAVObject> spclone = pclone;
                    pparent->AttachChild(pclone, true);
                    spclone->Update(ud);
                    BSVisit::TraverseScenegraphGeometries(spclone, UpdateGeometryFunctor());
                    pworld->AddObjects(spclone, true, true, 0, true, nullptr);
                }
            }
        }
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(pnode);
        arDoorRef.pParentCell->AddAttachedTransitionCell(pnode);
    }
}
}   // namespace ns_TESObjectDOOR_AttachTransitionCell
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14033ed40  shared/tesforms/objects/TESObjectDOOR.cpp:1787
namespace ns_TESObjectDOOR_Clone3D {
// src: PC_PDB_2019 0x14033ed40

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

void* operator_new(size_t size);
class TESObjectREFR;
class NiTimeController;
class NiObjectNET;
class BSPlayerDistanceCheckController;
class TESBoundObject;

template<class T>
class NiPointer
{
public:
    T* m_pObject;
};

class TESForm
{
public:
    uint8_t pad00[0x10];
    uint32_t flags;
    bool GetFlagBit23() const { return (flags >> 23) & 1; }
};

class TESObjectREFR : public TESForm
{
public:
    float GetScale() const;
};

class NiTimeController
{
public:
    virtual ~NiTimeController();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void Attach(NiAVObject* object);
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    NiTimeController* GetController(const NiRTTI* type) const;
    void RemoveController(NiTimeController* controller);
};

class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    BSPlayerDistanceCheckController();
    void* operator new(size_t size) { return operator_new(size); }
    void SetCheckDistance(float distance, unsigned int flag);
    uint8_t pad08[0x58];
};

class DispatchResult
{
public:
    uint8_t pad00[0x18];
    uint32_t flags;
};

class DispatchArg
{
public:
    uint64_t value;
};

void* NiObjectNET_GetOrCreateExtraData_lambda_8cce1953(void* object, void* self, void* arg);

extern NiRTTI BSPlayerDistanceCheckController_ms_RTTI;
extern uint8_t BSXFlags_TagS;
extern float real_3f800000;
extern float fAutoDoorActivateDistance_uValue_str;
extern float fAutoDoorDisplayDistance_uValue_str;

void BSPlayerDistanceCheckController_SetCallback(BSPlayerDistanceCheckController* controller, void (*callback)(NiAVObject*, uint32_t, bool));

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
};

class TESObjectDOOR : public TESBoundObject
{
public:
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
    static void AutoDoorCallback(NiAVObject* object, uint32_t type, bool flag);
};

void TESObjectDOOR::Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d)
{
    MemoryContextScope scope(0x64);

    TESBoundObject::Clone3D(apRequester, arsp3d);

    if (arsp3d.m_pObject)
    {
        float scale = apRequester ? apRequester->GetScale() : real_3f800000;
        NiTimeController* controller = ((NiObjectNET*)arsp3d.m_pObject)->GetController(&BSPlayerDistanceCheckController_ms_RTTI);

        if ((*(uint8_t*)((uint8_t*)this + 0x130) & 2) != 0 &&
            (!apRequester || !apRequester->GetFlagBit23()))
        {
            if (!controller)
            {
                controller = new BSPlayerDistanceCheckController;
                BSPlayerDistanceCheckController* distanceController = (BSPlayerDistanceCheckController*)controller;
                distanceController->SetCheckDistance(fAutoDoorDisplayDistance_uValue_str - fAutoDoorActivateDistance_uValue_str + fAutoDoorActivateDistance_uValue_str * scale, 0u);
                distanceController->SetCheckDistance(fAutoDoorActivateDistance_uValue_str * scale, 1u);
                BSPlayerDistanceCheckController_SetCallback(distanceController, &TESObjectDOOR::AutoDoorCallback);
                controller->Attach(arsp3d.m_pObject);
            }
            else
            {
                ((BSPlayerDistanceCheckController*)controller)->SetCheckDistance(fAutoDoorDisplayDistance_uValue_str - fAutoDoorActivateDistance_uValue_str + fAutoDoorActivateDistance_uValue_str * scale, 0u);
                ((BSPlayerDistanceCheckController*)controller)->SetCheckDistance(fAutoDoorActivateDistance_uValue_str * scale, 1u);
            }

            DispatchArg arg;
            DispatchResult* result = (DispatchResult*)NiObjectNET_GetOrCreateExtraData_lambda_8cce1953(arsp3d.m_pObject, &BSXFlags_TagS, &arg);
            result->flags |= 1;
        }
        else if (controller)
        {
            ((NiObjectNET*)arsp3d.m_pObject)->RemoveController(controller);
        }
    }
}
}   // namespace ns_TESObjectDOOR_Clone3D

// @f4 0x14033f040  shared/tesforms/objects/TESObjectDOOR.cpp:1942
namespace ns_TESObjectDOOR_RemoveRandomTeleport {
extern __declspec(thread) uint32_t etMemContextS;

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_UNK_62 = 0x62
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

// The form types.  src: PC_PDB_2019 (ENUM_FORM_ID; the enumerator names are reasoned)
enum ENUM_FORM_ID {
    kFormTypeCELL = 0x3F,
    kFormTypeWRLD = 0x4A
};


// The base of every game object.  src: PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};


// src: PC_PDB_2019 (layout)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    // Cell flag bits.  src: reasoned
    enum {
        CF_INTERIOR = 1
    };

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Returns the index of the first element equal to item, or 0xFFFFFFFF.
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
            if (static_cast<T*>(this->data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    // src: PC_PDB_2019 0x1400b4f40
    void RemoveFast(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (layout)
class TESObjectDOOR
{
public:
    void RemoveRandomTeleport(TESForm* apSpace);

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName_StringData_pData;
    uint64_t unk078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk0a0;
    uint64_t pSwapForm;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t pData;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t pKeywordsA;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pTerminal;
    uint64_t unk100;
    uint64_t AltOpenText;
    uint64_t AltCloseText;
    BGSSoundDescriptorForm* pOpenSound;
    BGSSoundDescriptorForm* pCloseSound;
    BGSSoundDescriptorForm* pLoopSound;
    uint8_t cFlags;
    BSTArray<TESForm*, BSTArrayHeapAllocator> RandomTeleports;
};

// Removes an interior cell or a worldspace from the door's random teleport destinations.
// src: PC_PDB_2019 0x14033f040
void TESObjectDOOR::RemoveRandomTeleport(TESForm* apSpace)
{
    AutoMemContext context(MC_UNK_62, false, 0, 0);

    if (apSpace) {
        switch (apSpace->GetFormType()) {
        case kFormTypeCELL:
            if (!static_cast<TESObjectCELL*>(apSpace)->IsInterior()) {
                break;
            }
        case kFormTypeWRLD:
            {
                uint32_t index = RandomTeleports.GetItemIndex(apSpace);
                if (index != 0xFFFFFFFF) {
                    RandomTeleports.RemoveFast(index, 1);
                }
            }
            break;
        }
    }
}
}   // namespace ns_TESObjectDOOR_RemoveRandomTeleport

// @f4 0x14033f1b0  shared/tesforms/objects/TESObjectDOOR.cpp:1999
namespace ns_TESObjectDOOR_FindRandomTeleportTarget {
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }
};


class TESWorldSpace;
class TESObjectREFR;

class TESObjectCELL : public TESForm
{
public:
    static TESObjectREFR* PickRandomTeleportDoorInSpace(TESForm* apDestination, TESForm* apSpace, TESObjectREFR** appBackup);

    char pad20[0x20];
    uint16_t cCellFlags;

    bool IsInterior() const { return (cCellFlags & 1) != 0; }
};

class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    char pad20[0xb8 - 0x20];
    TESObjectCELL* pParentCell;
};

class TESObjectDOOR;

class PlayerCharacter
{
public:
    unsigned char GetLastSpaceForDoor(TESObjectDOOR* apDoor);
    void SetLastSpaceForDoor(TESObjectDOOR* apDoor, unsigned char aucSpace);
};

extern "C" PlayerCharacter* pPlayer_2;

namespace BSRandom
{
    uint32_t UnsignedInt(uint32_t auiMax);
}

class TESObjectDOOR : public TESForm
{
public:
    TESObjectREFR* FindRandomTeleportTarget(TESObjectREFR* apStartDoor, TESObjectREFR*);

    char pad20[0x138 - 0x20];
    BSTArray<TESForm*, BSTArrayHeapAllocator> RandomTeleports;
};

// src: PC_PDB_2019 0x14033f1b0
TESObjectREFR* TESObjectDOOR::FindRandomTeleportTarget(TESObjectREFR* apStartDoor, TESObjectREFR*)
{
    TESObjectREFR* pTarget = 0;
    TESObjectREFR* pbackup = 0;
    if (apStartDoor)
    {
        TESForm* pSpace = (TESForm*)apStartDoor->GetWorldspace();
        if (!pSpace)
        {
            TESObjectCELL* pCell = apStartDoor->pParentCell;
            if (pCell && pCell->IsInterior())
                pSpace = pCell;
        }
        if (pSpace)
        {
            BSScrapArray<bool> checked(RandomTeleports.size);
            for (uint32_t i = 0; i < checked.size; ++i)
                checked[i] = false;
            uint32_t uiCount = RandomTeleports.size;
            uint32_t uiIndex = (uint32_t)-1;
            uint32_t uiTries = 0;
            uint32_t uiBackupIndex = (uint32_t)-1;
            uint32_t uiLastSpace = pPlayer_2->GetLastSpaceForDoor(this);
            while (uiTries < uiCount && !pTarget)
            {
                ++uiTries;
                uiIndex = BSRandom::UnsignedInt((uint32_t)-1) % uiCount;
                while (checked[uiIndex])
                    uiIndex = BSRandom::UnsignedInt((uint32_t)-1) % uiCount;
                pTarget = TESObjectCELL::PickRandomTeleportDoorInSpace(RandomTeleports[uiIndex], pSpace, &pbackup);
                if (pbackup && uiBackupIndex == (uint32_t)-1)
                    uiBackupIndex = uiIndex;
                if (pTarget && uiIndex == uiLastSpace)
                {
                    pbackup = pTarget;
                    uiBackupIndex = uiIndex;
                    pTarget = 0;
                }
                checked[uiIndex] = true;
            }
            if (uiIndex != (uint32_t)-1)
                pPlayer_2->SetLastSpaceForDoor(this, (unsigned char)uiIndex);
        }
    }
    return pTarget;
}
}   // namespace ns_TESObjectDOOR_FindRandomTeleportTarget

// @f4 0x1403401f0  shared/tesforms/objects/TESObjectDOOR.cpp:808
namespace ns_TESObjectDOOR_lambda_3b9fe944_operator_call {





struct bhkIAddToWorld;


// Visits the geometry under a scene graph object with a functor.
struct GeometryFunctor {};
void BSVisit_TraverseScenegraphGeometries_lambda_701ccec3(NiAVObject* apObject, const GeometryFunctor& arFunctor);

struct DoorCloneVisitor {
    int TESObjectDOOR_lambda_3b9fe944_operator_call(NiPointer<NiAVObject> aspRoot) const;

    bhkWorld* pWorld;
    NiNode* pParent;
    NiUpdateData* pUpdateData;
};

// src: PC_PDB_2019 0x1403401f0 (a lambda in TESObjectDOOR.cpp)
int DoorCloneVisitor::TESObjectDOOR_lambda_3b9fe944_operator_call(NiPointer<NiAVObject> aspRoot) const {
    NiAVObject* pRoot = aspRoot;
    if (pRoot) {
        NiAVObject* pClone = static_cast<NiAVObject*>(pRoot->Clone());
        NiPointer<NiAVObject> spClone(pClone);
        pParent->AttachChild(pClone, true);
        spClone->Update(*pUpdateData);
        BSVisit_TraverseScenegraphGeometries_lambda_701ccec3(spClone, GeometryFunctor());
        pWorld->AddObjects(spClone, true, true, 0, true, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_3b9fe944_operator_call

// @f4 0x140340ed0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_789b5c97 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct TESObjectCELL {
    uint8_t unk0[0x70];
    void** ReferencesA_pBuffer;
    uint64_t unk78;
    uint32_t ReferencesA_iSize;
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;
};

struct Arg {
    void** p0;
    void* p8;
    void** p10;
};

extern void* TESObjectREFR_pPlayerRefr;
extern bool ShouldRefMoveWithTransCell(void* item);
extern bool TESObjectDOOR_IsRefInTransitionCell(void* item, void* a);
extern void MoveRefToLinkedCell(void* a, void* b, void* c, void* item);

int TESObjectCELL_ForEachReference_lambda_789b5c97(TESObjectCELL* self, Arg* aFunc) {
    LockGuard guard(&self->lock);
    for (int64_t i = static_cast<int32_t>(self->ReferencesA_iSize) - 1; i >= 0; --i) {
        void* item = self->ReferencesA_pBuffer[i];
        if (item && item != TESObjectREFR_pPlayerRefr && ShouldRefMoveWithTransCell(item) && TESObjectDOOR_IsRefInTransitionCell(item, *aFunc->p0)) {
            MoveRefToLinkedCell(aFunc->p8, *aFunc->p0, *aFunc->p10, item);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_789b5c97

// @f4 0x140341050  gamebryo/corelibs/nimain/NiExtraData.h:166
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_8cce1953 {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct Entry;
void* BSXFlags_ctor(void* memory);

struct NiExtraDataContainer
{
    Entry** ExtraA_pBuffer;  // 00
    uint64_t capacity;          // 08
    uint32_t ExtraA_iSize;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry* NiExtraDataContainer_GetOrCreate_lambda_8cce1953(const void* key);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* map, const void* key);
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(NiExtraDataContainer* map, Entry* entry);
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* map);

Entry* NiExtraDataContainer::NiExtraDataContainer_GetOrCreate_lambda_8cce1953(const void* arKey)
{
    BSAutoWriteLock locker(&lock);
    Entry* result;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0) {
        result = ExtraA_pBuffer[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry*)BSXFlags_ctor(memory) : 0;
        if (result) {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_8cce1953

// @f4 0x140341c30  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 32 (0x20); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectDOOR;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_ctor

// @f4 0x140341c70  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct AutoLoadDoorRolloverEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<AutoLoadDoorRolloverEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<AutoLoadDoorRolloverEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent = static_cast<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor

// @f4 0x140341d20  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ClearQuickContainerEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ClearQuickContainerEvent>* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ClearQuickContainerEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ClearQuickContainerEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent = static_cast<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor

// @f4 0x140342380
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_dtor {
// The destructor of ConcreteFormFactory<TESObjectDOOR, 32>: clears the factory slot of form type 32 (0x20), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectDOOR;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectDOOR, 32>::ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_dtor

// @f4 0x140342c20  bscore/BSTOptional.h:348
extern void BSFixedStringCS_ctor_2(void *destination, const void *source);
struct CopiedPayload {
  uint32_t identifier;
  void *value;
  CopiedPayload(const CopiedPayload &source) : identifier(source.identifier) {
    BSFixedStringCS_ctor_2(&value, &source.value);
  }
};
struct PayloadResult {
  CopiedPayload payload;
  bool ready;
};
// src: reasoned — constructs a result payload in place and marks the result
// ready.
void CopyConstructPayloadResult(PayloadResult *destination,
                                const PayloadResult *source) {
  new (&destination->payload) CopiedPayload(source->payload);
  destination->ready = true;
}

// @f4 0x1429c6030  shared/tesforms/objects/TESObjectDOOR.cpp:97
namespace ns_init_fAutoDoorDisplayDistance {
// src: PC_PDB_2019 0x1429c6030: fAutoDoorDisplayDistance. One definition, two functions: its dynamic initializer 0x1429c6030 and its atexit
// destructor 0x142b653a0.
SettingT<GameSettingCollection> fAutoDoorDisplayDistance("fAutoDoorDisplayDistance", 700.0f);
}   // namespace ns_init_fAutoDoorDisplayDistance

// @f4 0x1429c60a0  shared/tesforms/objects/TESObjectDOOR.cpp:99
namespace ns_init_fAutoDoorFadeSecs {
// src: PC_PDB_2019 0x1429c60a0: fAutoDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c60a0 and its atexit
// destructor 0x142b653e0.
SettingT<INISettingCollection> fAutoDoorFadeSecs("fAutoDoorFadeSecs:General", 0.5f);
}   // namespace ns_init_fAutoDoorFadeSecs

// @f4 0x1429c6170  shared/tesforms/objects/TESObjectDOOR.cpp:101
namespace ns_init_fNormalDoorFadeSecs {
// src: PC_PDB_2019 0x1429c6170: fNormalDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c6170 and its atexit
// destructor 0x142b65420.
SettingT<INISettingCollection> fNormalDoorFadeSecs("fNormalDoorFadeSecs:General", 0.4f);
}   // namespace ns_init_fNormalDoorFadeSecs

// @f4 0x1429c6250  shared/tesforms/objects/TESObjectDOOR.cpp:94
// src: PC_PDB_2019 0x1429c6250: fRandomDoorDistance. One definition, two functions: its dynamic initializer 0x1429c6250 and its atexit
// destructor 0x142b654a0.
SettingT<GameSettingCollection> fRandomDoorDistance("fRandomDoorDistance", 150.0f);

// @f4 0x1429c6330  shared/tesforms/objects/TESObjectDOOR.cpp:109
namespace ns_init_sRandomDoorTeleportFailureMessage {
// src: PC_PDB_2019 0x1429c6330: sRandomDoorTeleportFailureMessage. One definition, two functions: its dynamic initializer 0x1429c6330 and its atexit
// destructor 0x142b65510.
SettingT<GameSettingCollection> sRandomDoorTeleportFailureMessage("sRandomDoorTeleportFailureMessage", "This door leads nowhere.");
}   // namespace ns_init_sRandomDoorTeleportFailureMessage

// @f4 0x142b65360
// src: PC_PDB_2019 0x1429c5fc0: fAutoDoorActivateDistance. One definition, two functions: its dynamic initializer 0x1429c5fc0 and its atexit
// destructor 0x142b65360.
SettingT<GameSettingCollection> fAutoDoorActivateDistance("fAutoDoorActivateDistance", 350.0f);

// @f4 0x142b653a0
namespace ns_atexit_fAutoDoorDisplayDistance {
// src: PC_PDB_2019 0x1429c6030: fAutoDoorDisplayDistance. One definition, two functions: its dynamic initializer 0x1429c6030 and its atexit
// destructor 0x142b653a0.
SettingT<GameSettingCollection> fAutoDoorDisplayDistance("fAutoDoorDisplayDistance", 700.0f);
}   // namespace ns_atexit_fAutoDoorDisplayDistance

// @f4 0x142b653e0
// src: PC_PDB_2019 0x1429c60a0: fAutoDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c60a0 and its atexit
// destructor 0x142b653e0.
SettingT<INISettingCollection> fAutoDoorFadeSecs("fAutoDoorFadeSecs:General", 0.5f);

// @f4 0x142b65420
namespace ns_atexit_fNormalDoorFadeSecs {
// src: PC_PDB_2019 0x1429c6170: fNormalDoorFadeSecs. One definition, two functions: its dynamic initializer 0x1429c6170 and its atexit
// destructor 0x142b65420.
SettingT<INISettingCollection> fNormalDoorFadeSecs("fNormalDoorFadeSecs:General", 0.4f);
}   // namespace ns_atexit_fNormalDoorFadeSecs

// @f4 0x142b654a0
namespace ns_atexit_fRandomDoorDistance {
// src: PC_PDB_2019 0x1429c6250: fRandomDoorDistance. One definition, two functions: its dynamic initializer 0x1429c6250 and its atexit
// destructor 0x142b654a0.
SettingT<GameSettingCollection> fRandomDoorDistance("fRandomDoorDistance", 150.0f);
}   // namespace ns_atexit_fRandomDoorDistance

// @f4 0x142b654e0
namespace ns_atexit_sDoorFactory {
// Destroys the global ConcreteFormFactory<TESObjectDOOR, 32>: clears the factory slot of form type 32 (0x20), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectDOOR;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectDOOR (form type 32).
extern ConcreteFormFactory<TESObjectDOOR, 32> sDoorFactory;

// Destroys the global factory at shutdown.
void atexit_sDoorFactory()
{
    sDoorFactory.ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sDoorFactory

// @f4 0x142b65510
namespace ns_atexit_sRandomDoorTeleportFailureMessage {
// src: PC_PDB_2019 0x1429c6330: sRandomDoorTeleportFailureMessage. One definition, two functions: its dynamic initializer 0x1429c6330 and its atexit
// destructor 0x142b65510.
SettingT<GameSettingCollection> sRandomDoorTeleportFailureMessage("sRandomDoorTeleportFailureMessage", "This door leads nowhere.");
}   // namespace ns_atexit_sRandomDoorTeleportFailureMessage
