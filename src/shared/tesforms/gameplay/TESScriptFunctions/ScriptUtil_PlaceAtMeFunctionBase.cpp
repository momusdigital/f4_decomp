#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "shared/HandleManager.h"

class TESObject;
class TESObjectCELL;
class BGSInventoryList;
struct LOADED_REF_DATA;

// The 3D object's local transform (stand-in: the transform member at offset 0x30; layout otherwise unproven)
class NiAVObject
{
public:
    uint8_t unknown000[0x30];
    NiTransform m_kLocal;
};

// src: PDB 1.10.155 (base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;

    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (member, the dereference)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (member, the constructor)
template<class T>
class NiPointer
{
public:
    NiPointer() : pPtr(nullptr) {}

    T* pPtr;
};


template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle,
                                NiPointer<T>& reference);
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases, the members, the Get3D slots; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();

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
    virtual NiAVObject* Get3D(bool abLoadNow) const;

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;  // 0xb8
    OBJ_REFR data;  // 0xc0
    LOADED_REF_DATA* pLoadedData;  // 0xf0
    BGSInventoryList* pInventoryList;  // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 0x100
    unsigned short usRefScale;  // 0x108
    unsigned char eModelState;  // 0x10a
    bool bPredestroyed;  // 0x10b
    unsigned char unknown10c[0x4];
};

namespace ScriptUtil
{
    // src: PC_PDB_2019 0x1405123e0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlaceAtMeFunctionBase(TESObjectREFR*, TESObject*, unsigned int,
                                         const NiPoint3&, const NiPoint3&, float, bool, bool);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlaceAtMeFunctionBase(TESObjectREFR*, TESObject*, int, int, int, float, bool);
}

// src: PC_PDB_2019 0x1405121d0
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ScriptUtil::PlaceAtMeFunctionBase(TESObjectREFR* apPlaceAtRef, TESObject* apObject,
                                                 int aiCount, int aiDistance, int aiDirection,
                                                 float afHealthPerc, bool abForcePersist)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > result;  // the return handle, zeroed on entry and filled by the overload before the release (the PDB lists no such local)
    if (apPlaceAtRef && apObject)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spplaceatref(
            apPlaceAtRef->spExtraList.pPtr->GetContainerReferenceHandle());
        if (!spplaceatref.pPtr)
        {
            apPlaceAtRef->IncRefCount();
            spplaceatref.pPtr = apPlaceAtRef;
        }

        TESObjectREFR* __restrict placeAt = spplaceatref.pPtr;  // Q14: the resolved place-at reference, kept for the bytes (508 B with it, 518 B without; its restrict keeps the six angle and location copies in the game's order, without it six float stores are ordered differently; the PDB lists no such local)
        NiPoint3 pos;
        NiPoint3 rotation;
        rotation = placeAt->data.Angle;
        pos = placeAt->data.Location;
        if (aiDistance != 0)
        {
            NiAVObject* p3D = placeAt->Get3D();  // the 3d object, used for the rotation and the translation below (the PDB lists no such local)
            if (p3D)
            {
                NiMatrix3 rotMatrix = p3D->m_kLocal.m_Rotate;
                NiPoint3 origin = p3D->m_kLocal.m_Translate;  // the translation of the 3d object, adjusted below (the PDB lists no such local)
                NiPoint3 offset;  // the scaled direction row, adjusted below (the PDB lists no such local)
                if (static_cast<unsigned int>(aiDirection) - 2 <= 1)
                {
                    offset.x = rotMatrix.m_pEntry[0].v.x;
                    offset.y = rotMatrix.m_pEntry[0].v.y;
                    offset.z = rotMatrix.m_pEntry[0].v.z;
                }
                else
                {
                    offset.x = rotMatrix.m_pEntry[1].v.x;
                    offset.y = rotMatrix.m_pEntry[1].v.y;
                    offset.z = rotMatrix.m_pEntry[1].v.z;
                }
                offset *= static_cast<float>(aiDistance);
                if (static_cast<unsigned int>(aiDirection) - 1 <= 1)
                    origin -= offset;
                else
                    origin += offset;
                pos.z = origin.z;
                pos.y = origin.y;
                pos.x = origin.x;
            }
        }

        result = PlaceAtMeFunctionBase(apPlaceAtRef, apObject, static_cast<unsigned int>(aiCount), pos,
                                       rotation, afHealthPerc, abForcePersist, true);
        if (placeAt)
            placeAt->DecRefCount();
    }
    return result;
}
