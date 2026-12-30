// Functions of gamebryo/corelibs/nimain/NiAVObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include "NiObject.h"
#include <windows.h>
#include <new>
#include "shared/NiBinaryStream.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiAVObject.h"
#include "NiObjectNET.h"
#include "fields/NiAVObject.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiCamera.h"

// @f4 0x141ba3730  gamebryo/corelibs/nimain/NiAVObject.cpp:442
// src: PC_PDB_2019 0x141ba3730 (declaration types; members are read and written at byte offsets)

void NiObjectNET_CopyMembers(uint8_t*, uint8_t*, uint8_t*);

void NiAVObject_CopyMembers(uint8_t* self, uint8_t* pkDest, uint8_t* kCloning)
{
    uint64_t v0;
    float t0;
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;
    float t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t r11;
    uint8_t* t12;
    uint64_t t13;
    int32_t interlockedDecrement;
    NiObjectNET_CopyMembers(self, pkDest, kCloning);
    *(uint64_t *)&((fields::NiAVObject *)pkDest)->m_uFlags_Flags = *(uint64_t *)&((fields::NiAVObject *)self)->m_uFlags_Flags;
    t0 = *(float*)(self + 0x3c);
    t1 = *(float*)(self + 0x38);
    t2 = *(float*)(self + 0x34);
    *(uint32_t*)(pkDest + 0x30) = *(uint32_t*)(self + 0x30);
    *(float*)(pkDest + 0x34) = t2;
    *(float*)(pkDest + 0x38) = t1;
    *(float*)(pkDest + 0x3c) = t0;
    t3 = *(float*)(self + 0x44);
    t4 = *(float*)(self + 0x48);
    t5 = *(float*)(self + 0x4c);
    *(uint32_t*)(pkDest + 0x40) = *(uint32_t*)(self + 0x40);
    *(float*)(pkDest + 0x44) = t3;
    *(float*)(pkDest + 0x48) = t4;
    *(float*)(pkDest + 0x4c) = t5;
    t6 = *(float*)(self + 0x54);
    t7 = *(float*)(self + 0x58);
    t8 = *(float*)(self + 0x5c);
    *(uint32_t*)(pkDest + 0x50) = *(uint32_t*)(self + 0x50);
    *(float*)(pkDest + 0x54) = t6;
    *(float*)(pkDest + 0x58) = t7;
    *(float*)(pkDest + 0x5c) = t8;
    *(uint32_t *)&((fields::NiAVObject *)pkDest)->m_kLocal_m_Translate_x = *(uint32_t *)&((fields::NiAVObject *)self)->m_kLocal_m_Translate_x;
    *(uint32_t *)&((fields::NiAVObject *)pkDest)->m_kLocal_m_Translate_y = *(uint32_t *)&((fields::NiAVObject *)self)->m_kLocal_m_Translate_y;
    *(uint32_t *)&((fields::NiAVObject *)pkDest)->m_kLocal_m_Translate_z = *(uint32_t *)&((fields::NiAVObject *)self)->m_kLocal_m_Translate_z;
    *(uint32_t *)&((fields::NiAVObject *)pkDest)->m_kLocal_m_fScale = *(uint32_t *)&((fields::NiAVObject *)self)->m_kLocal_m_fScale;
    t9 = *(uint64_t *)&((fields::NiAVObject *)self)->m_spCollisionObject_m_pObject;
    if ((t9 != (uint64_t)0)) {
        t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9);
        r11 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0xd0))(t9, kCloning);
        t12 = *(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0xd0);
        t13 = *(uint64_t *)&((fields::NiAVObject *)pkDest)->m_spCollisionObject_m_pObject;
        if ((t13 != r11)) {
            if ((r11 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)r11 + 0x8));
                v0 = r11;
            } else {
                v0 = (uint64_t)0;
            }
            *(uint64_t *)&((fields::NiAVObject *)pkDest)->m_spCollisionObject_m_pObject = v0;
            if ((t13 != (uint64_t)0)) {
                interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
                if ((interlockedDecrement == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t13) + 0x8))();
                }
            }
        }
        if ((*(uint64_t *)&((fields::NiAVObject *)pkDest)->m_spCollisionObject_m_pObject != (uint64_t)0)) {
            if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::NiAVObject *)pkDest)->m_spCollisionObject_m_pObject + 0x10) != (uint64_t)pkDest)) {
                ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::NiAVObject *)pkDest)->m_spCollisionObject_m_pObject) + 0x140))(*(uint64_t *)&((fields::NiAVObject *)pkDest)->m_spCollisionObject_m_pObject, pkDest);
            }
        }
    }
}

// @f4 0x141ba3860  gamebryo/corelibs/nimain/NiAVObject.cpp:478
namespace ns_NiAVObject_LoadBinary {
// src: PC_PDB_2019 0x141ba3860
// NiAVObject::LoadBinary

class NiStream;

struct NiPoint3
{
    float x;                     // +0x00
    float y;                     // +0x04
    float z;                     // +0x08

    void NiPoint3_LoadBinary(NiStream& kStream);
};

struct NiMatrix3
{
    float m_fEntry[0x30 / 4];    // +0x00

    void NiMatrix3_LoadBinary(NiStream& kStream);
};

struct NiTransform
{
    NiMatrix3 kRot;              // +0x00
    NiPoint3 kTranslate;         // +0x30
    float fScale;                // +0x3C
};

struct NiTFlags64
{
    unsigned __int64 uiFlags;    // +0x00
};

struct BSStreamHeader
{
    unsigned int uiVersion;      // +0x00
};

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void v1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual unsigned __int64 Read(void* pvBuffer, unsigned int uiBytes);

    unsigned __int64 m_uiBytesRead;   // +0x08
};

class NiStream
{
public:
    unsigned char pad_00[0x08];            // +0x00
    BSStreamHeader m_BSStreamHeader;       // +0x08
    unsigned char pad_10[0x398 - 0x10];    // +0x10
    NiBinaryStream* m_pkIstr;              // +0x398

    unsigned int NiStream_ReadMultipleLinkIDs();          // ReadMultipleLinkIDs
    void NiStream_ReadLinkID();                  // ReadLinkID
};

class NiObjectNET
{
public:
    virtual void NiObjectNET_LoadBinary(NiStream& kStream);

    unsigned char pad_08[0x28 - 0x08];     // +0x08
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                      // +0x28
    NiTransform m_kLocal;                  // +0x30
    NiTransform m_kWorld;                  // +0x70
    unsigned char m_kWorldBound[0x10];     // +0xB0
    NiTransform m_kPreviousWorld;          // +0xC0
    NiCollisionObject* m_spCollisionObject;             // +0x100
    NiTFlags64 m_uFlags;                   // +0x108

    virtual void LoadBinary(NiStream& kStream);
};

void NiAVObject::LoadBinary(NiStream& kStream)
{
    NiObjectNET::NiObjectNET_LoadBinary(kStream);

    NiBinaryStream* pIstr = kStream.m_pkIstr;
    unsigned int uflags = 0;
    pIstr->m_uiBytesRead += pIstr->Read(&uflags, 4);

    unsigned int uiObjectFlags = uflags;
    if (kStream.m_BSStreamHeader.uiVersion < 0x75)
    {
        uiObjectFlags &= ~0x1000;
        if (uiObjectFlags & 0x08000000)
        {
            uiObjectFlags &= ~0x08000000;
            uiObjectFlags |= 0x1000;
        }
    }

    m_uFlags.uiFlags = (m_uFlags.uiFlags & ~0xFFFFFFull) | (uiObjectFlags & 0xFFFFFF);

    m_kLocal.kTranslate.NiPoint3_LoadBinary(kStream);
    m_kLocal.kRot.NiMatrix3_LoadBinary(kStream);

    pIstr = kStream.m_pkIstr;
    pIstr->m_uiBytesRead += pIstr->Read(&m_kLocal.fScale, 4);

    if (kStream.m_BSStreamHeader.uiVersion < 0x44)
        kStream.NiStream_ReadMultipleLinkIDs();

    kStream.NiStream_ReadLinkID();

    m_uFlags.uiFlags = (m_uFlags.uiFlags & ~0x10ull) | 0xE;
}
}   // namespace ns_NiAVObject_LoadBinary

// @f4 0x141ba3950  gamebryo/corelibs/nimain/NiAVObject.cpp:525
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct NiRefObject_141ba3950
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_141ba3950 : NiRefObject_141ba3950
{
    virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21();
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26();
    virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41();
    virtual void Slot42();
    virtual void Apply(uint32_t value, uint32_t flag);
};

struct Node_141ba3950
{
    uint8_t pad00[0x200];
    uint32_t value;             // 0x200
};


void NiObjectNET_LinkObject(void* self, void* src) throw();
Target_141ba3950* NiStream_GetObjectFromLinkID(void* src) throw();


struct Obj_141ba3950
{
    uint8_t pad00[0x100];
    Target_141ba3950* held;    // 0x100

    void NiAVObject_LinkObject(Node_141ba3950* src);
};

void Obj_141ba3950::NiAVObject_LinkObject(Node_141ba3950* src)
{
    NiObjectNET_LinkObject(this, src);
    Target_141ba3950* newObj = NiStream_GetObjectFromLinkID(src);
    Target_141ba3950* old = held;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        held = newObj;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
    if (held)
        held->Apply(src->value, 0);
}

// @f4 0x141ba39d0  gamebryo/corelibs/nimain/NiAVObject.cpp:549
namespace ns_NiAVObject_RegisterStreamables {
// Registers a scene object with the stream: its base class's objects, then its collision object.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;





// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject
{
public:
    bool NiObjectNET_RegisterStreamables(NiStream& stream);   // NiObjectNET::RegisterStreamables, the base class's own
};


// src: RTTI (NiAVObject); collisionObject after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObjectNET
{
public:
    bool NiAVObject_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0xF0];
    NiCollisionObject* collisionObject;
};

bool NiAVObject::NiAVObject_RegisterStreamables(NiStream& kStream)
{
    if (!NiObjectNET::NiObjectNET_RegisterStreamables(kStream))
        return false;
    if (collisionObject)
        collisionObject->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiAVObject_RegisterStreamables

// @f4 0x141ba3a20  gamebryo/corelibs/nimain/NiAVObject.cpp:560
namespace ns_NiAVObject_SaveBinary {
// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    void *vtbl;
    char pad[0x398];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};




// NiObjectNET::SaveBinary // src: PDB 1.10.155
void __fastcall NiObjectNET_SaveBinary(NiAVObject *object, NiStream *stream);

// NiPoint3::SaveBinary // src: PDB 1.10.155
void __fastcall NiPoint3_SaveBinary(NiPoint3 *point, NiStream *stream);

// NiMatrix3::SaveBinary // src: PDB 1.10.155
void __fastcall NiMatrix3_SaveBinary(NiMatrix3 *matrix, NiStream *stream);

// NiAVObject::SaveBinary // src: PDB 1.10.155
void __fastcall NiAVObject_SaveBinary(NiAVObject *thisObj, NiStream& kStream)
{
    NiObjectNET_SaveBinary(thisObj, &kStream);

    uint32_t uflags = (uint32_t)thisObj->m_uFlags;
    NiBinaryStream *ostr = kStream.m_pkOstr;
    ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, &uflags, 4u);

    NiPoint3_SaveBinary(&thisObj->m_kLocal.m_Translate, &kStream);
    NiMatrix3_SaveBinary(&thisObj->m_kLocal.m_Rotate, &kStream);

    ostr = kStream.m_pkOstr;
    ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, &thisObj->m_kLocal.m_fScale, 4u);

    ((void (*)(NiStream *, void *))((void **)kStream.vtbl)[0x58 / 8])(&kStream, thisObj->m_spCollisionObject);
}
}   // namespace ns_NiAVObject_SaveBinary

// @f4 0x141ba3ac0  gamebryo/corelibs/nimain/NiAVObject.cpp:574
namespace ns_NiAVObject_IsEqual {


class NiTransform
{
public:
    bool operator!=(const NiTransform& xform) const;
    char data[0x40];
};


class NiAVObject : public NiObjectNET
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    NiNode* m_pkParent;                       // 0x28
    NiTransform m_kLocal;                   // 0x30
    char pad70[0x100 - 0x70];
    NiCollisionObject* m_spCollisionObject; // 0x100
    uint64_t m_uFlags;                      // 0x108
};

// src: PC_PDB_2019 0x141ba3ac0
bool NiAVObject::IsEqual(NiObject* pkObject)
{
    if (!NiObjectNET::IsEqual(pkObject))
        return false;
    NiAVObject* pkObj = (NiAVObject*)pkObject;
    if ((m_uFlags & 1) != (pkObj->m_uFlags & 1))
        return false;
    if (m_kLocal != pkObj->m_kLocal)
        return false;
    NiCollisionObject* pkThisCol = m_spCollisionObject;
    NiCollisionObject* pkOtherCol = pkObj->m_spCollisionObject;
    if (pkThisCol && pkOtherCol)
    {
        if (!pkThisCol->IsEqual(pkOtherCol))
            return false;
    }
    else if (pkThisCol != pkOtherCol)
    {
        return false;
    }
    return true;
}
}   // namespace ns_NiAVObject_IsEqual

// @f4 0x141ba3be0  gamebryo/corelibs/nimain/NiAVObject.cpp:193
namespace ns_NiAVObject_Update {
inline bool IsRequestForwardingSuppressed(uint32_t flags) {
  return (flags >> 9) & 1;
}

// src: reasoned initialization and conditional forwarding of a request.
void ProcessForwardableRequest(void *object, void *arData) {
  uint8_t *data = static_cast<uint8_t *>(arData);
  *reinterpret_cast<uint16_t *>(data + 0x12) = 0;
  *reinterpret_cast<uint32_t *>(data + 0x14) = 0;
  typedef void (*Initialize)(void *, void *, uint32_t);
  reinterpret_cast<Initialize>((*static_cast<void ***>(object))[48])(
      object, arData, 0);
  void *receiver = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(object) + 0x28);
  if (receiver && !IsRequestForwardingSuppressed(
                      *reinterpret_cast<const uint32_t *>(data + 0x10))) {
    typedef void (*Forward)(void *, void *);
    reinterpret_cast<Forward>((*static_cast<void ***>(receiver))[66])(
        receiver, arData);
  }
}
}   // namespace ns_NiAVObject_Update

// @f4 0x141ba3c40  gamebryo/corelibs/nimain/NiAVObject.cpp:241
namespace ns_NiAVObject_UpdateSelected {
inline bool IsRequestForwardingSuppressed(uint32_t flags) {
  return (flags >> 9) & 1;
}

// src: reasoned initialization and forwarding of an alternate request.
void ProcessAlternateForwardableRequest(void *object, void *arData) {
  uint8_t *data = static_cast<uint8_t *>(arData);
  *reinterpret_cast<uint16_t *>(data + 0x12) = 0;
  *reinterpret_cast<uint32_t *>(data + 0x14) = 0;
  typedef void (*Initialize)(void *, void *, uint32_t);
  reinterpret_cast<Initialize>((*static_cast<void ***>(object))[49])(
      object, arData, 0);
  void *receiver = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(object) + 0x28);
  if (receiver && !IsRequestForwardingSuppressed(
                      *reinterpret_cast<const uint32_t *>(data + 0x10))) {
    typedef void (*Forward)(void *, void *);
    reinterpret_cast<Forward>((*static_cast<void ***>(receiver))[66])(
        receiver, arData);
  }
}
}   // namespace ns_NiAVObject_UpdateSelected

// @f4 0x141ba3ca0  gamebryo/corelibs/nimain/NiAVObject.cpp:354
namespace ns_NiAVObject_UpdateControllers {
struct NiUpdateData
{
    std::aligned_storage<0x10, 8>::type updateState;
    uint8_t flags;
};

struct NiAVObject;
struct SceneObjectDispatch
{
    std::aligned_storage<0x150, 8>::type objectMethods;
    void (*Update)(NiAVObject* object, NiUpdateData& update);
};

struct NiAVObject
{
    const SceneObjectDispatch* dispatch;
    std::aligned_storage<0x10, 8>::type objectState;
    NiAVObject* m_spControllers;
    std::aligned_storage<0x20, 8>::type linkState;
    NiAVObject* nextLinkedObject;
};

void NiAVObject_UpdateControllers(NiAVObject* object, NiUpdateData& arData)
{
    if (arData.flags & 1)
    {
        for (NiAVObject* link = object->m_spControllers; link; link = link->nextLinkedObject)
            link->dispatch->Update(link, arData);
    }
}
}   // namespace ns_NiAVObject_UpdateControllers

// @f4 0x141ba3cf0  gamebryo/corelibs/nimain/NiAVObject.cpp:348
namespace ns_NiAVObject_PerformOp {
class NiAVObject;

// Visitor over scene-graph objects; slot 1 visits one object.
class PerformOpFunc
{
public:
    virtual ~PerformOpFunc();
    virtual void Visit(NiAVObject* object);
};

// Scene-graph object.  src: RTTI
class NiAVObject
{
public:
    void NiAVObject_PerformOp(PerformOpFunc& visitor);
};

// Lets the visitor visit this object.
void NiAVObject::NiAVObject_PerformOp(PerformOpFunc& arOperation)
{
    arOperation.Visit(this);
}
}   // namespace ns_NiAVObject_PerformOp

// @f4 0x141ba3d10  gamebryo/corelibs/nimain/NiAVObject.cpp:174
class BGSDecalNode;

void NiAVObject_SetMaterialNeedsUpdate(BGSDecalNode*)
{
}

// @f4 0x141ba3d20  gamebryo/corelibs/nimain/NiAVObject.cpp:178
class BGSDecalNode;

void NiAVObject_SetDefaultMaterialNeedsUpdateFlag(BGSDecalNode*)
{
}

// @f4 0x141ba3d30  gamebryo/corelibs/nimain/NiAVObject.cpp:713
namespace ns_NiAVObject_SetAppCulled {
struct NiAVObject;
struct Object2;

class NiNode;
struct NiAVObject
{
    uint8_t pad0[0x28];
    NiNode* m_pkParent; // +0x28
    uint8_t pad30[0xd8];
    unsigned char m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0xd8];
    unsigned __int64 m108; // +0x108
};


void NiAVObject_SetAppCulled(NiAVObject* apArg1, bool bAppCulled)
{
    if ((apArg1->m108 & 1) != bAppCulled)
    {
        if (bAppCulled != 0)
        {
            (*(__int64*)&apArg1->m108) |= 1;
        }
        else
        {
            (*(__int64*)&apArg1->m108) &= -2;
        }
        (*(__int64*)&apArg1->m108) |= 0x20000000;
        if ((&apArg1->m_pkParent)[0] != 0)
        {
            void* value4 = apArg1->m_pkParent;
            Object2* cur = (Object2*)value4;
            unsigned __int64 value6;
            do
            {
                if ((((uint8_t)(cur->m108 >> 29) & 1)) != 0)
                {
                    return;
                }
                value6 = cur->m108 >> 0x1d;
                cur->m108 = ((unsigned __int64)cur->m108) | 0x20000000;
                cur = (Object2*)cur->m28;
            } while (cur != 0);
        }
    }
}
}   // namespace ns_NiAVObject_SetAppCulled

// @f4 0x141ba3da0  gamebryo/corelibs/nimain/NiAVObject.cpp:426
// Reasoned: this node when it has the key, else NULL.
struct NiAVObject_GetObjectByName_Node
{
    NiAVObject_GetObjectByName_Node* NiAVObject_GetObjectByName(void* const* key);

    uint8_t unk00[0x10];
    void*   key; // 0x10
};

NiAVObject_GetObjectByName_Node* NiAVObject_GetObjectByName_Node::NiAVObject_GetObjectByName(void* const* k)
{
    return key == *k ? this : NULL;
}

// @f4 0x141ba3dc0  gamebryo/corelibs/nimain/NiAVObject.cpp:361
namespace ns_NiAVObject_SetSelectiveUpdateFlags {
class NiTimeController
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void SetTarget();
    virtual bool IsTransformController() const;  // slot 44

    uint8_t unk08[0x38];
    NiTimeController* next;  // 40
};

struct NiFlags
{
    uint64_t value;

    void SetBit(bool set, uint64_t mask)
    {
        if (set)
            value |= mask;
        else
            value &= ~mask;
    }
};

struct NiAVObject
{
    uint8_t unk00[0x18];
    NiTimeController* controllers;  // 18
    uint8_t unk20[0x108 - 0x20];
    NiFlags flags;  // 108

    bool IsFlag80Set() const { return (flags.value >> 7) & 1; }
    void NiAVObject_SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
};

// Works out the selective-update flags of the object from its controllers and flags.
void NiAVObject::NiAVObject_SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    bool hasTransform = false;
    for (NiTimeController* controller = controllers; controller; controller = controller->next)
    {
        if (controller->IsTransformController())
        {
            hasTransform = true;
            break;
        }
    }
    bRigid = !hasTransform && !IsFlag80Set();
    if (!bSelectiveUpdateTransforms)
        bSelectiveUpdateTransforms = !bRigid;
    if (bSelectiveUpdateTransforms || controllers)
        bSelectiveUpdate = true;
    else
        bSelectiveUpdate = false;
    flags.SetBit(bSelectiveUpdate, 2);
    flags.SetBit(bSelectiveUpdateTransforms, 4);
    flags.SetBit(true, 0x10);
}
}   // namespace ns_NiAVObject_SetSelectiveUpdateFlags

// @f4 0x141ba3ea0  gamebryo/corelibs/nimain/NiAVObject.cpp:218
struct UpdateData141ba3ea0 {
    char pad00[0x10];
    uint32_t flags;  // 10
};

// A time controller; slot 42 updates it; controllers are chained through +0x40.
struct Controller141ba3ea0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Update(UpdateData141ba3ea0& data);  // 42
    char pad08[0x38];
    Controller141ba3ea0* next;  // 40
};

// Stand-in for NiAVObject.
struct AVObject141ba3ea0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void UpdateWorldBound();                       // 51
    virtual void UpdateWorldData(UpdateData141ba3ea0& data);  // 52
    char pad08[0x10];
    Controller141ba3ea0* controllers;  // 18
    char pad20[0xe8];
    uint64_t flags;                    // 108

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    void NiAVObject_UpdateDownwardPass(UpdateData141ba3ea0& data);
};

// src: RTTI - NiAVObject, virtual function slot 48: run the controllers when asked, update world data and bound,
// and mark the update when the object is not flagged (bit 30).
void AVObject141ba3ea0::NiAVObject_UpdateDownwardPass(UpdateData141ba3ea0& data)
{
    if (data.flags & 1)
    {
        for (Controller141ba3ea0* controller = controllers; controller != NULL; controller = controller->next)
        {
            controller->Update(data);
        }
    }
    UpdateWorldData(data);
    UpdateWorldBound();
    if (!TestFlag(30))
    {
        data.flags |= 0x80000;
    }
}

// @f4 0x141ba3f30  gamebryo/corelibs/nimain/NiAVObject.cpp:267
namespace ns_NiAVObject_UpdateSelectedDownwardPass {
class NiCamera;
struct NiUpdateData
{
    float fTime;
    float deltaTime;
    NiCamera* pCamera;
    uint32_t Flags;

    bool UpdateControllers() const { return (static_cast<uint8_t>(Flags) & 1) != 0; }
    bool SkipTransform() const { return ((Flags >> 1) & 1) != 0; }

    void SetUpdateControllers(bool enabled)
    {
        if (enabled)
            Flags |= 1;
        else
            Flags &= ~1u;
    }
};

class NiObjectNET;
struct NiTimeController
{
    typedef void (*UpdateMethod)(NiTimeController*, NiUpdateData&);
    const void* const* methods;
    uint32_t referenceCount;
    uint16_t flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    float lastWeightedTime;
    NiObjectNET* target;
    NiTimeController* next;

    void Update(NiUpdateData& context)
    {
        reinterpret_cast<UpdateMethod>(methods[42])(this, context);
    }
};



class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
struct NiAVObject
{
    typedef void (*UpdateTransformMethod)(NiAVObject*, NiUpdateData&);
    typedef void (*UpdateBoundsMethod)(NiAVObject*);
    const void* const* methods;
    uint32_t referenceCount;
    const void* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;

    bool HasSelectiveControllerUpdate() const { return (static_cast<uint8_t>(flags >> 3) & 1) != 0; }
    bool HasSelectiveTransformUpdate() const { return (static_cast<uint8_t>(flags >> 2) & 1) != 0; }

    void NiAVObject_UpdateSelectedDownwardPass(NiUpdateData& context);
};

void NiAVObject::NiAVObject_UpdateSelectedDownwardPass(NiUpdateData& arData)
{
    const bool updateControllers = arData.UpdateControllers();
    arData.SetUpdateControllers(HasSelectiveControllerUpdate());
    if (arData.UpdateControllers())
    {
        for (NiTimeController* controller = controllers; controller; controller = controller->next)
            controller->Update(arData);
    }
    arData.SetUpdateControllers(updateControllers);

    if (!arData.SkipTransform() && HasSelectiveTransformUpdate())
    {
        reinterpret_cast<UpdateTransformMethod>(methods[52])(this, arData);
        reinterpret_cast<UpdateBoundsMethod>(methods[51])(this);
        if ((static_cast<uint8_t>(flags >> 30) & 1) == 0)
            arData.Flags |= 0x80000;
    }
}
}   // namespace ns_NiAVObject_UpdateSelectedDownwardPass

// @f4 0x141ba4010  gamebryo/corelibs/nimain/NiAVObject.cpp:325
namespace ns_NiAVObject_UpdateRigidDownwardPass {
// NiAVObject_UpdateRigidDownwardPass: NiAVObject's rigid downward update pass (slot 0x32 of its vtable; src: CommonLibF4 NiAVObject.h,
// UpdateRigidDownwardPass, the vtable from the f4decomp symbol map): its controllers run only when the object's flag
// bit 3 asks for it (the update's own bit 0 is restored after), then, unless the update's bit 1 is set, an object
// with flag bit 2 updates its world data and bound and, without flag bit 30, marks the update (bit 19).
// Stand-ins after the matched 0x141ba7af0 source and CommonLibF4 (NiObject.h, NiObjectNET.h, NiAVObject.h,
// NiTimeController.h); unnamed slots and fields by offset.


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiUpdateData
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown000[0x10];
    uint32_t flags;
};


class NiAlphaProperty;
class PerformOpFunc;
class NiNode;

// src: RTTI (NiTimeController); next after the NIF format (NifTools nif.xml: Next Controller).
class NiTimeController : public NiObject
{
public:
    // Slots 0x140-0x148 are not used here; named by their offsets.
    virtual void Start();
    virtual void Stop();
    virtual void Update(NiUpdateData& data);   // updates the controller

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

// NiAVObject's slots 28-34 after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    void NiAVObject_UpdateRigidDownwardPass(NiUpdateData& data, uint32_t updateFlags);   // UpdateRigidDownwardPass (slot 0x32)
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown010[0x8];
    NiTimeController* controllers;       // NiObjectNET's controller list (src: CommonLibF4 NiObjectNET.h)
    unsigned char unknown020[0xE8];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

void NiAVObject::NiAVObject_UpdateRigidDownwardPass(NiUpdateData& arData, uint32_t uFlags)
{
    bool controllersFlag = (arData.flags & 1) != 0;
    if (TestFlag(3))
        arData.flags |= 1;
    else
        arData.flags &= ~1;
    if (arData.flags & 1)
    {
        for (NiTimeController* controller = controllers; controller; controller = controller->next)
            controller->Update(arData);
    }
    if (controllersFlag)
        arData.flags |= 1;
    else
        arData.flags &= ~1;
    if (!arData.TestFlag(1) && TestFlag(2))
    {
        UpdateWorldData(&arData);
        UpdateWorldBound();
        if (!TestFlag(30))
            arData.flags |= 0x80000;
    }
}
}   // namespace ns_NiAVObject_UpdateRigidDownwardPass

// @f4 0x141ba40f0  gamebryo/corelibs/nimain/NiAVObject.cpp:728
namespace ns_NiAVObject_UpdateWorldData {
struct NiPoint4 {
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    NiPoint4& operator=(const NiPoint4& rhs) {
        Set(rhs.x, rhs.y, rhs.z, rhs.w);
        return *this;
    }
};
struct NiMatrix3 { NiPoint4 entry[3]; };
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform NiTransform_operator_mul_BGSInteractionUtils(const NiTransform& rhs) const;
};

struct NiUpdateData {
    float time;
    NiCamera* camera;
    unsigned flags;
    bool skipsCollisionUpdate() const { return (flags & (1u << 11)) != 0; }
};
struct NiCollisionObject;
struct CollisionOperations {
    void* inherited[41];
    void (*updateWorldData)(NiCollisionObject*, NiUpdateData&);
};
struct NiCollisionObject { CollisionOperations* operations; };
struct NiAVObject {
    unsigned char objectNet[0x28];
    NiAVObject* parent;
    NiTransform local, world;
    float worldBound[4];
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    unsigned __int64 flags;
    bool inheritsParentTransform() const { return (flags & (1ull << 45)) != 0; }
    void UpdateWorldData(NiUpdateData* data);
};

// src: public NiAVObject and NiCollisionObject virtual interfaces
void NiAVObject::UpdateWorldData(NiUpdateData* apData) {
    if (apData && collisionObject) {
        if (!apData->skipsCollisionUpdate())
            collisionObject->operations->updateWorldData(collisionObject, *apData);
        return;
    }
    previousWorld = world;
    if (parent) {
        if (inheritsParentTransform())
            world = parent->world;
        else
            world = parent->world.NiTransform_operator_mul_BGSInteractionUtils(local);
    } else {
        world = local;
    }
}
}   // namespace ns_NiAVObject_UpdateWorldData

// @f4 0x141ba4470  gamebryo/corelibs/nimain/NiAVObject.cpp:435
namespace ns_NiAVObject_CopyTransforms {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


class NiAVObject : public NiObjectNET
{
public:
    void CopyTransforms(const NiAVObject* pkSrc);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// src: PC_PDB_2019 0x141ba4470
void NiAVObject::CopyTransforms(const NiAVObject* pkSrc)
{
    m_kLocal = pkSrc->m_kLocal;
    m_kWorld = pkSrc->m_kWorld;
}
}   // namespace ns_NiAVObject_CopyTransforms

// @f4 0x141ba45d0  gamebryo/corelibs/nimain/NiAVObject.cpp:286
namespace ns_NiAVObject_UpdateTransformAndBounds {
struct NiUpdateData {
    char reserved[0x10];
    unsigned int flags;
};
class NiAVObject {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void UnusedSlot32();
    virtual void UnusedSlot33();
    virtual void UnusedSlot34();
    virtual void UnusedSlot35();
    virtual void UnusedSlot36();
    virtual void UnusedSlot37();
    virtual void UnusedSlot38();
    virtual void UnusedSlot39();
    virtual void UnusedSlot40();
    virtual void UnusedSlot41();
    virtual void UnusedSlot42();
    virtual void UnusedSlot43();
    virtual void UnusedSlot44();
    virtual void UnusedSlot45();
    virtual void UnusedSlot46();
    virtual void UnusedSlot47();
    virtual void UnusedSlot48();
    virtual void UnusedSlot49();
    virtual void UnusedSlot50();
    virtual void FinishUpdate();
    virtual void UpdateChildren(NiUpdateData& data);
    virtual void NiAVObject_UpdateTransformAndBounds(NiUpdateData& data);
    char reserved[0x100];
    uint64_t flags;   // 0x108
    bool GetBit2() const { return (flags >> 2) & 1; }
    bool GetBit30() const { return (flags >> 30) & 1; }
};
void NiAVObject::NiAVObject_UpdateTransformAndBounds(NiUpdateData& arData)
{
    if (GetBit2())
    {
        UpdateChildren(arData);
        FinishUpdate();
        if (!GetBit30())
            arData.flags |= 0x80000;
    }
}
}   // namespace ns_NiAVObject_UpdateTransformAndBounds

// @f4 0x141ba4630  gamebryo/corelibs/nimain/NiAVObject.cpp:302
namespace ns_NiAVObject_UpdateTransforms {
struct NiAVObject;

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
};


void NiAVObject_UpdateTransforms(NiAVObject* apArg1)
{
    apArg1->UpdateWorldData();
}
}   // namespace ns_NiAVObject_UpdateTransforms

// @f4 0x141ba4640  gamebryo/corelibs/nimain/NiAVObject.cpp:307
namespace ns_NiAVObject_PreAttachUpdate {
// Updates an object before it is attached: under its future parent for the update, then without a parent again.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiNode;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;


// src: RTTI (NiAVObject); slots 28-30 and parent after CommonLibF4 NiAVObject.h
class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* prop);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);

    void NiAVObject_PreAttachUpdate(NiNode* eventualParent, NiUpdateData& data);   // NiAVObject's PreAttachUpdate (src: CommonLibF4 NiAVObject.h, slot 37)

    NiNode* parent;   // 028
};

void NiAVObject::NiAVObject_PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData)
{
    parent = pEventualParent;
    UpdateDownwardPass(arData, 0);
    parent = NULL;
}
}   // namespace ns_NiAVObject_PreAttachUpdate

// @f4 0x141ba4680  gamebryo/corelibs/nimain/NiAVObject.cpp:317
namespace ns_NiAVObject_PostAttachUpdate {
// Stand-in for the small parameter block assembled on the stack and handed to both
// virtual calls: a float, two pointer-sized fields and a dword status field.
struct DecalParam {
    float        value;   // 0x00
    void*        unk08;   // 0x08
    void*        unk10;   // 0x10
    unsigned int flags;   // 0x18
};

struct NiNode;

// Stand-in for BGSDecalNode. src: RTTI (BGSDecalNode, virtual function slot 56).
// Only the virtual slots this function reaches and the manager pointer at +0x28 are
// known from its code; the other data members are unnamed.
struct BGSDecalNode {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void vm53(DecalParam* param);  // 0x1A8: receives the parameter block
    unsigned __int64 unk08;                // 0x08
    unsigned __int64 m_kName_pData;                // 0x10
    unsigned __int64 m_spControllers_m_pObject;                // 0x18
    unsigned __int64 pExtra;                // 0x20
    NiNode*    manager;              // 0x28: object driven by the second call
};

// Stand-in for the manager object: only the virtual slot reached here is known.
struct NiNode {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void vm53();
    virtual void vm54();
    virtual void vm55();
    virtual void vm56();
    virtual void vm57();
    virtual void vm58();
    virtual void vm59();
    virtual void vm60();
    virtual void vm61();
    virtual void vm62();
    virtual void vm63();
    virtual void vm64();
    virtual void vm65();
    virtual void vm66(DecalParam* param);  // 0x210: receives the parameter block
};

// Builds a zeroed parameter block, hands it to the node's own slot 53 and then to the
// manager held at node+0x28 through its slot 66.
void NiAVObject_PostAttachUpdate(BGSDecalNode* node)
{
    DecalParam data = { 0.0f, 0, 0, 0 };
    node->vm53(&data);
    node->manager->vm66(&data);
}
}   // namespace ns_NiAVObject_PostAttachUpdate

// @f4 0x141ba46d0  gamebryo/corelibs/nimain/NiAVObject.cpp:99
struct NiAVObject_AttachParent_Sub {
    virtual void NiAVObject_AttachParent_v000();
    virtual void NiAVObject_AttachParent_v008();
    virtual void NiAVObject_AttachParent_v010();
    virtual void NiAVObject_AttachParent_v018();
    virtual void NiAVObject_AttachParent_v020();
    virtual void NiAVObject_AttachParent_v028();
    virtual void NiAVObject_AttachParent_v030();
    virtual void NiAVObject_AttachParent_v038();
    virtual void NiAVObject_AttachParent_v040();
    virtual void NiAVObject_AttachParent_v048();
    virtual void NiAVObject_AttachParent_v050();
    virtual void NiAVObject_AttachParent_v058();
    virtual void NiAVObject_AttachParent_v060();
    virtual void NiAVObject_AttachParent_v068();
    virtual void NiAVObject_AttachParent_v070();
    virtual void NiAVObject_AttachParent_v078();
    virtual void NiAVObject_AttachParent_v080();
    virtual void NiAVObject_AttachParent_v088();
    virtual void NiAVObject_AttachParent_v090();
    virtual void NiAVObject_AttachParent_v098();
    virtual void NiAVObject_AttachParent_v0a0();
    virtual void NiAVObject_AttachParent_v0a8();
    virtual void NiAVObject_AttachParent_v0b0();
    virtual void NiAVObject_AttachParent_v0b8();
    virtual void NiAVObject_AttachParent_v0c0();
    virtual void NiAVObject_AttachParent_v0c8();
    virtual void NiAVObject_AttachParent_v0d0();
    virtual void NiAVObject_AttachParent_v0d8();
    virtual void NiAVObject_AttachParent_v0e0();
    virtual void NiAVObject_AttachParent_v0e8();
    virtual void NiAVObject_AttachParent_v0f0();
    virtual void NiAVObject_AttachParent_v0f8();
    virtual void NiAVObject_AttachParent_v100();
    virtual void NiAVObject_AttachParent_v108();
    virtual void NiAVObject_AttachParent_v110();
    virtual void NiAVObject_AttachParent_v118();
    virtual void NiAVObject_AttachParent_v120();
    virtual void NiAVObject_AttachParent_v128();
    virtual void NiAVObject_AttachParent_v130();
    virtual void NiAVObject_AttachParent_v138();
    virtual void NiAVObject_AttachParent_v140();
    virtual void NiAVObject_AttachParent_v148();
    virtual void NiAVObject_AttachParent_v150();
    virtual void NiAVObject_AttachParent_v158();
    virtual void NiAVObject_AttachParent_v160();
    virtual void NiAVObject_AttachParent_v168();
    virtual void NiAVObject_AttachParent_v170();
    virtual void NiAVObject_AttachParent_v178();
    virtual void NiAVObject_AttachParent_v180();
    virtual void NiAVObject_AttachParent_v188();
    virtual void NiAVObject_AttachParent_v190();
    virtual void NiAVObject_AttachParent_v198();
    virtual void NiAVObject_AttachParent_v1a0();
    virtual void NiAVObject_AttachParent_v1a8();
    virtual void NiAVObject_AttachParent_v1b0();
    virtual void NiAVObject_AttachParent_v1b8();
    virtual void NiAVObject_AttachParent_v1c0();
    virtual void NiAVObject_AttachParent_v1c8();
    virtual void NiAVObject_AttachParent_v1d0();
    virtual void NiAVObject_AttachParent_v1d8();
    virtual void NiAVObject_AttachParent_v1e0();
    virtual void NiAVObject_AttachParent_v1e8(void* obj);
};

struct NiAVObject_AttachParent_Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NiAVObject_AttachParent_Sub* unk28;
};

extern "C" void NiAVObject_AttachParent(NiAVObject_AttachParent_Obj* self, void* value)
{
    NiAVObject_AttachParent_Sub* sub = self->unk28;
    if (sub != nullptr) {
        sub->NiAVObject_AttachParent_v1e8(self);
    }
    self->unk28 = static_cast<NiAVObject_AttachParent_Sub*>(value);
}

// @f4 0x141ba4720  gamebryo/corelibs/nimain/NiAVObject.cpp:777
class Owner_141ba4720 {
public:
    virtual void Slot00();
};

class Listener_141ba4720 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61(void* object);
};

struct Object_141ba4720 {
    char unk00[0x28];
    Listener_141ba4720* listener;  // 28
};

// src: reasoned; tells the listener (slot 61) about this object, when there is one. Name unknown.
void NiAVObject_DetachFromScenegraph(Object_141ba4720* object)
{
    Listener_141ba4720* listener = object->listener;
    if (listener) {
        listener->Slot61(object);
    }
}

// @f4 0x141ba4740  gamebryo/corelibs/nimain/NiAVObject.cpp:414
class NiAVObject_Cull_Listener
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();    virtual void Notify(void* source); // 0xc8
};

// Reasoned: notifies the listener unless flag bit 0 (0x108) is set.
struct NiAVObject_Cull_Object
{
    void NiAVObject_Cull(NiAVObject_Cull_Listener* listener);

    uint8_t unk00[0x108];
    uint8_t flags; // 0x108
};

void NiAVObject_Cull_Object::NiAVObject_Cull(NiAVObject_Cull_Listener* listener)
{
    if ((flags & 1) == 0)
        listener->Notify(this);
}

// @f4 0x141ba4770  gamebryo/corelibs/nimain/NiAVObject.cpp:409
class NiAVObject;

void NiAVObject_OnVisible(NiAVObject*)
{
}

// @f4 0x141ba4780  gamebryo/corelibs/nimain/NiAVObject.cpp:464
namespace ns_NiAVObject_ProcessClone {
struct CloningProcess;

class NiCollisionObject {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void ProcessClone(CloningProcess* cloning);
};

struct NiAVObject {
    char reserved[0x100];
    NiCollisionObject* m_spCollisionObject;
};

void NiObjectNET_ProcessClone(NiAVObject* object, CloningProcess* cloning);

void NiAVObject_ProcessClone(NiAVObject* object, CloningProcess* kCloning) {
    NiObjectNET_ProcessClone(object, kCloning);
    if (object->m_spCollisionObject) {
        object->m_spCollisionObject->ProcessClone(kCloning);
    }
}
}   // namespace ns_NiAVObject_ProcessClone

// @f4 0x141ba47c0  gamebryo/corelibs/nimain/NiAVObject.cpp:138
namespace ns_NiAVObject_SetScenegraphChange {
// A scene graph object: parent node at 0x28, 64-bit flags at 0x108 (bit 29: scene graph changed).  src: modding community (F4SE NiAVObject)
class NiAVObject {
public:
    void SetScenegraphChange();

    NiAVObject* GetParent() const { return *reinterpret_cast<NiAVObject* const*>(reinterpret_cast<const char*>(this) + 0x28); }
    uint64_t& Flags() { return *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x108); }
    bool GetFlag(uint32_t bit) { return ((Flags() >> bit) & 1) != 0; }
};

// Marks this object and its parents as changed, up to the first parent already marked.  src: modding community (F4SE 0.6.23)
void NiAVObject::SetScenegraphChange()
{
    Flags() |= 0x20000000;
    for (NiAVObject* node = GetParent(); node; node = node->GetParent()) {
        if (node->GetFlag(29)) {
            break;
        }
        node->Flags() |= 0x20000000;
    }
}
}   // namespace ns_NiAVObject_SetScenegraphChange

// @f4 0x141ba4810  gamebryo/corelibs/nimain/NiAVObject.cpp:696
namespace ns_NiAVObject_ShouldMandatoryUpdate {
// Only the fields this function reads.
class NiTimeController
{
public:
    void* vtable;                    // 00
    uint32_t refCount;               // 08
    uint32_t pad0C;                  // 0C
    uint16_t flags;                  // 10
    uint16_t pad12;                  // 12
    float frequency;                 // 14
    float phase;                     // 18
    float loKeyTime;                 // 1C
    float hiKeyTime;                 // 20
    float startTime;                 // 24
    float lastTime;                  // 28
    float weightedLastTime;          // 2C
    float scaledTime;                // 30
    uint32_t pad34;                  // 34
    NiObjectNET* target;                    // 38
    NiTimeController* next;          // 40
};

class NiObjectNET
{
public:
    bool HasControllerWithFlag100() const;

    void* vtable;                    // 00
    uint32_t refCount;               // 08
    uint32_t pad0C;                  // 0C
    const char* name;                // 10
    NiTimeController* controllers;   // 18
};

// src: reasoned name (NiObjectNET walks its NiTimeController chain at +0x18 via next +0x40 and reports
// whether any controller has flag 0x100 set).
bool NiObjectNET::HasControllerWithFlag100() const
{
    bool found = false;
    for (NiTimeController* controller = controllers; controller && !found; controller = controller->next) {
        found = (controller->flags & 0x100) != 0;
    }
    return found;
}
}   // namespace ns_NiAVObject_ShouldMandatoryUpdate

// @f4 0x141ba4840  gamebryo/corelibs/nimain/NiAVObject.cpp:120
void NiAVObject_DetachParent(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x28) = 0;
}

// @f4 0x141ba4990  gamebryo/corelibs/nimain/NiAVObject.cpp:396
struct Node_141ba4990 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Node_141ba4990* next;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node_141ba4990* child;
};

extern "C" bool NiAVObject_HasTransformController(Node_141ba4990* self)
{
    Node_141ba4990* node = self->next;
    if (node != nullptr) {
        do {
            if (reinterpret_cast<bool (*)(Node_141ba4990*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node->vtable) + 0x160))(node)) {
                return true;
            }
            node = node->child;
        } while (node != nullptr);
    }
    return false;
}

// @f4 0x141ba4a10
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiAVObject_dtor(void*, int);

void* NiAVObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiAVObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x141ba4a70  gamebryo/corelibs/nimain/NiAVObject.h:118
class NiAVObject;

void NiAVObject_AttachProperty(NiAVObject*)
{
}

// @f4 0x141ba4a80  gamebryo/corelibs/nimain/NiStream.inl:88
struct Obj {
    char m_pad[0x200];
    int m_value;
};

int NiStream_GetFileVersion(Obj* self) { return self->m_value; }

// @f4 0x141ba4a90  gamebryo/corelibs/nimain/NiAVObject.h:58
namespace ns_NiAVObject_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiAVObject_ms_RTTI;

class NiAVObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAVObject::GetRTTI() const
{
    return &NiAVObject_ms_RTTI;
}
}   // namespace ns_NiAVObject_GetRTTI

// @f4 0x141ba4aa0  gamebryo/corelibs/nimain/NiAVObject.h:225
int NiAVObject_GetWorldBoundChange(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t value = *reinterpret_cast<const uint32_t *>(bytes + 0x108);
  return (value >> 30) & 1;
}

// @f4 0x141ba4ab0  gamebryo/corelibs/nimain/NiTimeController.inl:186
namespace ns_NiTimeController_QMandatoryUpdate {
// An object with packed flags at +0x10.  src: reasoned name
struct NiTimeController {
    char unknown000[0x10];
    uint16_t m_uFlags;

    uint32_t NiTimeController_QMandatoryUpdate() const;
};

// The 1-bit field at bit 8.
uint32_t NiTimeController::NiTimeController_QMandatoryUpdate() const
{
    return (m_uFlags >> 8) & 1;
}
}   // namespace ns_NiTimeController_QMandatoryUpdate

// @f4 0x141ba4ac0  gamebryo/corelibs/nimain/NiObject.h:108
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields12And14(uint8_t* fields) {
    *reinterpret_cast<uint16_t*>(fields + 18) = 0;
    *reinterpret_cast<uint32_t*>(fields + 20) = 0;
}

// @f4 0x141ba4ad0  gamebryo/corelibs/nimain/NiAVObject.inl:382
class NiAVObject;

void NiAVObject_UpdateWorldBound(NiAVObject*)
{
}

// @f4 0x141ba4ae0  gamebryo/corelibs/nimain/nismartpointer.h:191
__int64 NiPointer_NiCollisionObject_getPtr(const __int64* value)
{
    return *value;
}

// @f4 0x142aeec20  gamebryo/corelibs/nimain/NiAVObject.cpp:31
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float NiAVObject_NullBoundS;
extern float NiAVObject_NullBoundS_m_kCenter_y;
extern float NiAVObject_NullBoundS_m_kCenter_z;

void init_NiAVObject_NullBoundS()
{
    NiAVObject_NullBoundS = NiPoint3_ZERO;
    NiAVObject_NullBoundS_m_kCenter_y = NiPoint3_ZERO_y;
    NiAVObject_NullBoundS_m_kCenter_z = NiPoint3_ZERO_z;
}

// @f4 0x142aeec60  gamebryo/corelibs/nimain/NiAVObject.cpp:29
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAVObject_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAVObject type by name.  src: STRING "NiAVObject"
void init_NiAVObject_ms_RTTI()
{
    NiRTTI_ctor(&NiAVObject_ms_RTTI, "NiAVObject", &NiObjectNET_ms_RTTI);
}
