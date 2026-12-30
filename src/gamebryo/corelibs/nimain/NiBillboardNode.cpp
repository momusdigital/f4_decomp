// Functions of gamebryo/corelibs/nimain/NiBillboardNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/NiBinaryStream.h"
#include "shared/VirtualObject.h"
#include "BSFixedString.h"
#include "NiPoint4.h"
#include "shared/NiTFlags.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiBillboardNode.h"
#include "types/NiCamera.h"

// @f4 0x141bb78a0  gamebryo/corelibs/nimain/NiBillboardNode.cpp:275
namespace ns_NiBillboardNode_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141bb78a0
{
    explicit ScopedMemoryContext_141bb78a0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141bb78a0() throw() { etMemContextS = saved; }

    uint32_t saved;
};


// base class NiNode (ctor at 0x141b98920, CopyMembers at 0x141b984c0)
class __declspec(align(16)) NiNode_ctor_
{
public:
    explicit NiNode_ctor_(uint32_t childCount) throw();
    virtual ~NiNode_ctor_() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0x10, true);
    }

    void NiNode_CopyMembers(NiNode_ctor_* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data08[0x140 - 0x8];
};

// src: RTTI
class NiBillboardNode : public NiNode_ctor_
{
public:
    NiBillboardNode() throw() : NiNode_ctor_(0), flags(1) {}
    virtual ~NiBillboardNode() throw();

    NiBillboardNode* NiBillboardNode_CreateClone(NiCloningProcess& cloning);   // CreateClone

    uint16_t flags;     // 0x140
};

NiBillboardNode* NiBillboardNode::NiBillboardNode_CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141bb78a0 context(0x3b);
    NiBillboardNode* clone = new NiBillboardNode;
    NiNode_CopyMembers(clone, kCloning);
    clone->flags = flags;
    return clone;
}
}   // namespace ns_NiBillboardNode_CreateClone

// @f4 0x141bb7990  gamebryo/corelibs/nimain/NiBillboardNode.cpp:279
namespace ns_NiBillboardNode_CopyMembers {
struct NiBillboardNode;
struct Arg1;

struct NiBillboardNode
{
	char pad00[0x140];
	unsigned short m_uFlags;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x140];
	unsigned short u140;
};

void NiNode_CopyMembers();

void NiBillboardNode::CopyMembers(Arg1* pkDest)
{
	NiNode_CopyMembers();
	unsigned short u1402 = m_uFlags;
	pkDest->u140 = (unsigned short)u1402;
}
}   // namespace ns_NiBillboardNode_CopyMembers

// @f4 0x141bb79d0  gamebryo/corelibs/nimain/NiBillboardNode.cpp:291
namespace ns_NiBillboardNode_LoadBinary {
// Reads a billboard node: the node's own data, then its billboard mode.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    void NiNode_LoadBinary(NiStream& stream);   // NiNode::LoadBinary, the base class's own
    void NiNode_SaveBinary(NiStream& stream);   // NiNode::SaveBinary, the base class's own
    bool NiNode_IsEqual(NiObject* object);   // NiNode::IsEqual, the base class's own

    unsigned char unknown010[0x130];
};

// src: RTTI (NiBillboardNode); the mode as the NIF format names it (NifTools nif.xml), its low three bits the
// billboard mode itself.
class NiBillboardNode : public NiNode
{
public:
    void NiBillboardNode_LoadBinary(NiStream& stream);

    uint16_t billboardMode;
};

void NiBillboardNode::NiBillboardNode_LoadBinary(NiStream& kStream)
{
    NiNode::NiNode_LoadBinary(kStream);
    kStream.istr->Read(&billboardMode, sizeof(billboardMode));
}
}   // namespace ns_NiBillboardNode_LoadBinary

// @f4 0x141bb7a20  gamebryo/corelibs/nimain/NiBillboardNode.cpp:297
void NiNode_LinkObject();

void NiBillboardNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}

// @f4 0x141bb7a30  gamebryo/corelibs/nimain/NiBillboardNode.cpp:302
void NiNode_RegisterStreamables();

void NiBillboardNode_RegisterStreamables(void)
{
    NiNode_RegisterStreamables();
    return;
}

// @f4 0x141bb7a40  gamebryo/corelibs/nimain/NiBillboardNode.cpp:307
namespace ns_NiBillboardNode_SaveBinary {
// Writes a billboard node: the node's own data, then its billboard mode.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    void NiNode_LoadBinary(NiStream& stream);   // NiNode::LoadBinary, the base class's own
    void NiNode_SaveBinary(NiStream& stream);   // NiNode::SaveBinary, the base class's own
    bool NiNode_IsEqual(NiObject* object);   // NiNode::IsEqual, the base class's own

    unsigned char unknown010[0x130];
};

// src: RTTI (NiBillboardNode); the mode as the NIF format names it (NifTools nif.xml), its low three bits the
// billboard mode itself.
class NiBillboardNode : public NiNode
{
public:
    void NiBillboardNode_SaveBinary(NiStream& stream);

    uint16_t billboardMode;
};

void NiBillboardNode::NiBillboardNode_SaveBinary(NiStream& kStream)
{
    NiNode::NiNode_SaveBinary(kStream);
    kStream.ostr->Write(&billboardMode, sizeof(billboardMode));
}
}   // namespace ns_NiBillboardNode_SaveBinary

// @f4 0x141bb7a90  gamebryo/corelibs/nimain/NiBillboardNode.cpp:313
namespace ns_NiBillboardNode_IsEqual {
// Equal when the base comparison holds and the low three bits of the field at +0x140 match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).





// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    void NiNode_LoadBinary(NiStream& stream);   // NiNode::LoadBinary, the base class's own
    void NiNode_SaveBinary(NiStream& stream);   // NiNode::SaveBinary, the base class's own
    bool NiNode_IsEqual(NiObject* object);   // NiNode::IsEqual, the base class's own

    unsigned char unknown010[0x130];
};

// src: RTTI (NiBillboardNode)
class NiBillboardNode : public NiNode
{
public:
    bool NiBillboardNode_IsEqual(NiObject* object);

    uint16_t m_uFlags_Flags;
};

bool NiBillboardNode::NiBillboardNode_IsEqual(NiObject* pkObject)
{
    if (!NiNode::NiNode_IsEqual(pkObject))
        return false;
    NiBillboardNode* other = static_cast<NiBillboardNode*>(pkObject);
    if ((m_uFlags_Flags & 7) != (other->m_uFlags_Flags & 7))
        return false;
    return true;
}
}   // namespace ns_NiBillboardNode_IsEqual

// @f4 0x141bb7ae0  gamebryo/corelibs/nimain/NiBillboardNode.cpp:288
namespace ns_NiBillboardNode_CreateObject {

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char NiBillboardNode_vftable[];
extern __declspec(thread) int etMemContextS;
void NiNode_ctor(void*, uint32_t) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* NiBillboardNode_CreateObject()
{
    ContextGuard guard(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiBillboardNode* obj = (NiBillboardNode*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x150, 0x10, true);
    if (obj)
    {
        NiNode_ctor(obj, 0);
        ((void**)obj)[0] = NiBillboardNode_vftable;
        *(uint16_t*)((uint8_t*)obj + 0x140) = 1;
        return obj;
    }
    return obj;
}
}   // namespace ns_NiBillboardNode_CreateObject

// @f4 0x141bb7c30  gamebryo/corelibs/nimain/NiBillboardNode.cpp:238
namespace ns_NiBillboardNode_UpdateWorldData {
// src: PC_PDB_2019 0x141bb7c30 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiTransform::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator*, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};


// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator*)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const { return m_Rotate * pt * m_fScale + NiPoint3A(m_Translate); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;

// src: PDB 1.10.155 (members)
class NiUpdateData
{
public:
    float fTime;         // 00
    NiCamera* pCamera;   // 08
    uint8_t unknown010[0x10];
};

// src: PDB 1.10.155 (members; the destructor in slot 0)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint8_t unknown008[0x20];
    NiNode* m_pkParent;     // 28
    NiTransform m_kLocal;   // 30
    NiTransform m_kWorld;   // 70
};

// src: PDB 1.10.155 (base)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (UpdateWorldData, RotateToCamera)
class NiBillboardNode : public NiNode
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);

protected:
    void RotateToCamera(const NiCamera* apCamera);
};

// The world translation and scale from the parent's world transform (the local ones at the root); the rotation is
// the camera's, when the update has one.
void NiBillboardNode::UpdateWorldData(NiUpdateData* apData)
{
    if (m_pkParent)
    {
        m_kWorld.m_Translate = m_pkParent->m_kWorld * m_kLocal.m_Translate;
        m_kWorld.m_fScale = m_pkParent->m_kWorld.m_fScale * m_kLocal.m_fScale;
    }
    else
    {
        m_kWorld.m_Translate = m_kLocal.m_Translate;
        m_kWorld.m_fScale = m_kLocal.m_fScale;
    }

    if (apData && apData->pCamera)
        RotateToCamera(apData->pCamera);
}
}   // namespace ns_NiBillboardNode_UpdateWorldData

// @f4 0x141bb8e20  gamebryo/corelibs/nimain/NiBillboardNode.cpp:219
struct NiCullingProcess;

struct NiCullingProcess
{
	char pad00[0x18];
	unsigned __int64 m_pkCamera;
	char pad20[0xfc];
	unsigned char m_bCameraRelatedUpdates;
};

void NiBillboardNode_RotateToCamera(unsigned __int64, unsigned __int64);
void NiNode_OnVisible(unsigned __int64, NiCullingProcess*);

void NiBillboardNode_OnVisible(unsigned __int64 auiArg0, NiCullingProcess& apArg1)
{
	if (apArg1.m_bCameraRelatedUpdates)
	{
	NiBillboardNode_RotateToCamera(auiArg0, apArg1.m_pkCamera);
	}
	NiNode_OnVisible(auiArg0, &apArg1);
}

// @f4 0x141bb8e70  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiBillboardNode(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}

// @f4 0x141bb8e90  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92

// src: RTTI (class key)


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiBillboardNode>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiBillboardNode>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiBillboardNode>);
    stream.Write(values, count * elementSize);
}

// @f4 0x141bb8eb0  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiBillboardNode {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

void NiStreamLoadBinary_NiTFlags_unsigned_short_NiBillboardNode(NiStream* kStream, uint64_t value)
{
    NiBinaryStream* subObject = kStream->m_pkIstr;
    uint64_t result = subObject->DoRead(value, 2);
    subObject->m_uiAbsoluteCurrentPos += result;
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiBillboardNode

// @f4 0x141bb8ee0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiBillboardNode {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_NiTFlags_unsigned_short_NiBillboardNode(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiBillboardNode

// @f4 0x142aef3b0  gamebryo/corelibs/nimain/NiBillboardNode.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBillboardNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBillboardNode type by name.  src: STRING "NiBillboardNode"
void init_NiBillboardNode_ms_RTTI()
{
    NiRTTI_ctor(&NiBillboardNode_ms_RTTI, "NiBillboardNode", &NiNode_ms_RTTI);
}
