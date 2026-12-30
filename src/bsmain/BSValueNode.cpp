// Functions of bsmain/BSValueNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include "NiTransform.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>
#include <stdlib.h>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/ManagedObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/NiNode.h"
#include "types/BSNiNode.h"
#include "types/NiUpdateData.h"

// @f4 0x141cadff0  bsmain/BSValueNode.cpp:76
namespace ns_BSValueNode_CreateClone {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiCloningProcess;

class BSValueNodeBase_BSNiNode_ctor
{
public:
    BSValueNodeBase_BSNiNode_ctor() throw();
    virtual ~BSValueNodeBase_BSNiNode_ctor() throw();

    char pad08[0x140 - 0x8];
};

struct ValueData
{
    ValueData() : type(0), ptr(0) {}
    uint8_t type;
    uint32_t value;
    void* ptr;
};

// src: RTTI (vtable ??_7BSValueNode@@6B@)
class BSValueNode : public BSValueNodeBase_BSNiNode_ctor
{
public:
    BSValueNode() throw()
    {
        data.value = 0;
        data.type = 0;
    }
    virtual ~BSValueNode() throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0x10, true);
    }

    void v1(); void v2(); void v3(); void v4(); void v5(); void v6(); void v7(); void v8(); void v9();
    void v10(); void v11(); void v12(); void v13(); void v14(); void v15(); void v16(); void v17();
    void v18(); void v19(); void v20(); void v21(); void v22(); void v23(); void v24(); void v25();

    void CopyMembers(BSValueNode* clone, NiCloningProcess* process) throw();
    BSValueNode* CreateClone(NiCloningProcess& process);

    ValueData data;
};

BSValueNode* BSValueNode::CreateClone(NiCloningProcess& arCloneData)
{
    BSValueNode* clone = new BSValueNode();
    CopyMembers(clone, &arCloneData);
    return clone;
}
}   // namespace ns_BSValueNode_CreateClone

// @f4 0x141cae0b0  bsmain/BSValueNode.cpp:88
namespace ns_BSValueNode_CopyMembers {
class BSNiNode;
class NiCloningProcess;



class BSValueNode;

class BSNiNode
{
public:
    // src: PC_PDB_2019 0x141cd4700
    void CopyMembers(BSNiNode*, NiCloningProcess&);

    uint8_t unknown000[0x140];
};

class BSValueNode : public BSNiNode
{
public:
    void CopyMembers(BSValueNode*, NiCloningProcess&);

    uint8_t m_uFlags_Flags;
    uint8_t unknown141[0x3];
    uint32_t iValue;
    NiPointer<NiObject> spReservedObject;
};

// src: PC_PDB_2019 0x141cae0b0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void BSValueNode::CopyMembers(BSValueNode* pDest, NiCloningProcess& arCloneData)
{
    BSNiNode::CopyMembers(pDest, arCloneData);
    pDest->iValue = this->iValue;
    pDest->m_uFlags_Flags = this->m_uFlags_Flags;
    pDest->spReservedObject = this->spReservedObject;
}
}   // namespace ns_BSValueNode_CopyMembers

// @f4 0x141cae130  bsmain/BSValueNode.cpp:105
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSValueNode@@, a NiNode); the fields this function loads (modding community: the value and its flags)
struct ValueNodeStreamView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    uint8_t valueFlags;  // 140
    uint8_t unk141[3];
    int value;           // 144
};

void NiNode_LoadBinary(ValueNodeStreamView* node, PairStream& stream);  // NiNode::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSValueNode) and RTTI. Loads the node, then
// the value (through a local) and its flags byte.
void LoadBinary(ValueNodeStreamView* node, PairStream& stream)
{
    NiNode_LoadBinary(node, stream);
    int value;
    PairLoadBinary(stream, value);
    node->value = value;
    PairLoadBinary(stream, node->valueFlags);
}

// @f4 0x141cae1b0  bsmain/BSValueNode.cpp:126
void NiNode_LinkObject();

void BSValueNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}

// @f4 0x141cae1c0  bsmain/BSValueNode.cpp:138
unsigned char NiNode_RegisterStreamables();

bool BSValueNode_RegisterStreamables()
{
    unsigned char result = NiNode_RegisterStreamables();
    return result != 0;
}

// @f4 0x141cae1e0  bsmain/BSValueNode.cpp:152
namespace ns_BSValueNode_SaveBinary {
class NiBinaryStream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual size_t Write(const void* data, uint32_t size);

    size_t m_uiAbsoluteCurrentPos;                // 0x08
};

struct NiStream
{
    char pad000[0x3a0];
    NiBinaryStream* m_pkOstr; // 0x3a0
};

class BSValueNode
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void BSValueNode_SaveBinary(NiStream& stream);

    void NiNode_SaveBinary(NiStream* stream);

    char pad08[0x140 - 0x8];
    uint8_t flag;                   // 0x140
    char pad141[3];
    uint32_t value;                 // 0x144
};

void BSValueNode::BSValueNode_SaveBinary(NiStream& arStream)
{
    NiNode_SaveBinary(&arStream);
    uint32_t ival = value;
    NiBinaryStream* out = arStream.m_pkOstr;
    out->m_uiAbsoluteCurrentPos += out->Write(&ival, 4);
    out = arStream.m_pkOstr;
    out->m_uiAbsoluteCurrentPos += out->Write(&flag, 1);
}
}   // namespace ns_BSValueNode_SaveBinary

// @f4 0x141cae260  bsmain/BSValueNode.cpp:167



// src: PC_PDB_2019 0x141cae260
class BSValueNode : public BSNiNode {
public:
    uint8_t m_uFlags;       // src: PC_PDB_2019 0x141cae260
    uint8_t pad141[3];      // src: reasoned
    int32_t iValue;         // src: PC_PDB_2019 0x141cae260
    virtual bool IsEqual(NiObject* apObject);
};

// src: PC_PDB_2019 0x141cae260
bool BSValueNode::IsEqual(NiObject* apObject) {
    bool bEqual = NiNode::IsEqual(apObject);
    if (bEqual) {
        BSValueNode* pOther = (BSValueNode*)apObject;
        if (iValue == pOther->iValue && m_uFlags == pOther->m_uFlags) {
            return true;
        }
        bEqual = false;
    }
    return bEqual;
}

// @f4 0x141cae2c0  bsmain/BSValueNode.cpp:184
namespace ns_BSValueNode_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
class NiCloningProcess;

class BSValueNodeBase_BSNiNode_ctor
{
public:
    BSValueNodeBase_BSNiNode_ctor() throw();
    virtual ~BSValueNodeBase_BSNiNode_ctor() throw();

    char pad08[0x140 - 0x8];
};

struct ValueData
{
    ValueData() : type(0), ptr(0) {}
    uint8_t type;
    uint32_t value;
    void* ptr;
};

// src: RTTI (vtable ??_7BSValueNode@@6B@)
class BSValueNode : public BSValueNodeBase_BSNiNode_ctor
{
public:
    BSValueNode() throw()
    {
        data.value = 0;
        uint8_t* t = &data.type; *t = 0;
    }
    virtual ~BSValueNode() throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0x10, true);
    }

    void v1(); void v2(); void v3(); void v4(); void v5(); void v6(); void v7(); void v8(); void v9();
    void v10(); void v11(); void v12(); void v13(); void v14(); void v15(); void v16(); void v17();
    void v18(); void v19(); void v20(); void v21(); void v22(); void v23(); void v24(); void v25();

    void BSValueNode_CopyMembers(BSValueNode* clone, NiCloningProcess* process) throw();

    ValueData data;
};

BSValueNode* BSValueNode_CreateObject()
{
    return new BSValueNode();
}
}   // namespace ns_BSValueNode_CreateObject

// @f4 0x141cae350  bsmain/BSValueNode.cpp:32
namespace ns_BSValueNode_ctor {
struct BSValueNode
{
	void** pVtable;
	char pad08[0x138];
	volatile unsigned char u140;
	char pad141[0x3];
	volatile unsigned int u144;
	volatile unsigned __int64 u148;
};
extern void* BSValueNode_vftable[];
void BSNiNode_ctor(BSValueNode* apThis);

BSValueNode* BSValueNode_ctor(BSValueNode* apThis)
{
	BSNiNode_ctor(apThis);
	apThis->pVtable = BSValueNode_vftable;
	apThis->u140 = 0;
	apThis->u148 = 0;
	apThis->u144 = 0;
	apThis->u140 = 0;
	return apThis;
}
}   // namespace ns_BSValueNode_ctor

// @f4 0x141cae3a0  bsmain/BSValueNode.cpp:41
namespace ns_BSValueNode_ctor_NiNode {
// The vtable of BSValueNode.  src: symbol (??_7BSValueNode@@6B@)
extern "C" char BSValueNode_vftable[];

// The type descriptor the node looks for in the value's base chain.
// src: reasoned name
extern "C" char NiBillboardNode_ms_RTTI[];

// The value object: the base-type virtual at slot 0x10, the flag byte at
// +0x140.  src: reasoned name
class ValueObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void DeleteThis();   // +0x08
    virtual ValueObject* GetBase();  // +0x10

    char pad08[0x138];          // +0x08
    uint8_t m_ucFlags140;       // +0x140
};

// The value node being built: the flag byte at +0x140, the count at +0x144 and
// the pointer at +0x148.  src: reasoned name
class NiObject;
struct BSValueNode {
    void* m_pVtable;        // +0x00
    char pad08[0x138];      // +0x08
    union {
        uint8_t m_uFlags;          // +0x140
        volatile uint8_t m_ucVolatile; // +0x140
    };
    char pad141[3];         // +0x141
    uint32_t iValue;  // +0x144
    NiObject* spReservedObject;      // +0x148
};

// Initialises the common value part.  src: reasoned name
extern "C" void BSNiNode_ctor_NiNode(void* pNode, ValueObject* pValue, uint32_t uiFlags);

// Builds a value node and copies the "is special" flag from the source value.
// src: reasoned name
BSValueNode* BSValueNode_ctor_NiNode(BSValueNode* pNode, ValueObject* apNode)
{
    BSNiNode_ctor_NiNode(pNode, apNode, 0);
    pNode->m_pVtable = BSValueNode_vftable;

    pNode->m_ucVolatile = 0;
    pNode->spReservedObject = NULL;
    pNode->m_uFlags = 0;
    pNode->iValue = 0;

    if (apNode != NULL)
    {
        ValueObject* pInfo = apNode->GetBase();
        if (pInfo != NULL)
        {
            while (pInfo != NULL)
            {
                if (pInfo == (ValueObject*)NiBillboardNode_ms_RTTI)
                {
                    if ((apNode->m_ucFlags140 & 7) == 5)
                        pNode->m_uFlags |= 1;
                    break;
                }
                pInfo = (ValueObject*)*(void**)((char*)pInfo + 8);
            }
        }
    }
    return pNode;
}
}   // namespace ns_BSValueNode_ctor_NiNode

// @f4 0x141cae440  bsmain/BSValueNode.cpp:250
// src: modding community (BSFixedString: one pooled string)
struct ValueNodeName {
    const char* data;
};

const char* BSFixedString_QString(const ValueNodeName* name);  // BSFixedString::c_str (modding-community name)

// src: RTTI (.?AVBSValueNode@@, a NiNode); fields from this function, names from the modding community
struct ValueNodeView {
    void* vtable;
    void* unk08;
    ValueNodeName name;  // 10
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    uint32_t unk140;
    int value;           // 144
};

// src: reasoned name: the characters a value suffix is made of ('#', '@' and the digits)
inline bool IsValueCharacter(char c)
{
    switch (c) {
    case '#':
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
    case '@':
        return true;
    default:
        return false;
    }
}

// src: modding community (BSValueNode: its value comes from the number at the end of its name) and RTTI (slot 67).
// Reads the value suffix of the node's name into +0x144 and reports whether there was one.
bool ParseValue(ValueNodeView* node)
{
    bool found = false;
    const char* name = BSFixedString_QString(&node->name);
    unsigned int length = (unsigned int)strlen(name);
    unsigned int i = 1;
    while (IsValueCharacter(name[length - i]) && i <= length) {
        ++i;
    }
    name += length - i + 1;
    if (*name) {
        found = true;
    }
    node->value = atoi(name);
    return found;
}

// @f4 0x141cae4e0  bsmain/BSValueNode.cpp:279
namespace ns_BSValueNode_SetAppCulled {
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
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
    virtual void* GetObject();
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
    virtual void SetFlag(bool flag);
};

struct Manager;
extern Manager* BSParticleSystemManager_spInstance;

struct BSValueNode {
    char pad[0x128];
    NiAVObject** m_kChildren_m_pBase;
    char pad2[2];
    uint16_t m_kChildren_m_usSize;
    char pad3[0x144 - 0x134];
    uint32_t iValue;

    void BSValueNode_SetAppCulled(bool flag);
};

void NiAVObject_SetAppCulled(BSValueNode* node);
void BSParticleSystemManager_AddEmitter(Manager* mgr, uint32_t id, BSValueNode* node);

void BSValueNode::BSValueNode_SetAppCulled(bool bAppCulled)
{
    NiAVObject_SetAppCulled(this);
    if (!bAppCulled)
        BSParticleSystemManager_AddEmitter(BSParticleSystemManager_spInstance, iValue, this);
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= m_kChildren_m_usSize) {
            done = true;
        } else {
            NiAVObject* child = m_kChildren_m_pBase[i];
            if (child && child->GetObject())
                child->SetFlag(bAppCulled);
            i++;
        }
    }
}
}   // namespace ns_BSValueNode_SetAppCulled

// @f4 0x141cae580  bsmain/BSValueNode.cpp:61
namespace ns_BSValueNode_ReserveAssociatedObject {
// A reference-counted object that frees itself.  src: reasoned name
struct NiObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x148.  src: reasoned name
struct BSValueNode {
    char unknown000[0x148];
    NiObject* spReservedObject;

    void BSValueNode_ReserveAssociatedObject(NiObject* other);
};

// Takes a reference to the new object and releases the old one.
void BSValueNode::BSValueNode_ReserveAssociatedObject(NiObject* apObject)
{
    NiObject* old = spReservedObject;
    if (old != apObject) {
        if (apObject)
            _InterlockedIncrement(&apObject->refCount);
        spReservedObject = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSValueNode_ReserveAssociatedObject

// @f4 0x141cae5c0  bsmain/BSValueNode.cpp:222
namespace ns_BSValueNode_UpdateWorldData {

class NiPoint4
{
public:
    float x, y, z, w;

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    NiPoint4& operator=(const NiPoint4& pt)
    {
        Set(pt.x, pt.y, pt.z, pt.w);
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

extern const NiMatrix3 NiMatrix3_IDENTITY; // identity matrix

class NiAVObject
{
public:
    virtual ~NiAVObject();
    void UpdateWorldData(NiUpdateData* apData);

    char pad08[0x70 - 0x8];
    NiMatrix3 m_kWorldRotate;   // 70 (m_kWorld.m_Rotate)
};

class BSValueNode : public NiAVObject
{
protected:
    virtual void UpdateWorldData(NiUpdateData* apData);  // vtable slot 52
public:

    char padA0[0x140 - 0xa0];
    unsigned char m_uFlags;     // 140
};

// src: PC_PDB_2019 0x141cae5c0
void BSValueNode::UpdateWorldData(NiUpdateData* apData)
{
    NiAVObject::UpdateWorldData(apData);
    if (m_uFlags & 1)
        m_kWorldRotate = NiMatrix3_IDENTITY;
}
}   // namespace ns_BSValueNode_UpdateWorldData

// @f4 0x141cae700  bsmain/BSValueNode.cpp:187
namespace ns_CreateNS_BSValueNode_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSValueNode_CreateObject();

void CreateNS_BSValueNode_Create(void)
{
    BSValueNode_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSValueNode_Create

// @f4 0x141cae720  bsmain/BSValueNode.cpp:290
extern "C" void* BSValueNode_lambda_314b56da_operator_call(void* self, void* obj)
{
    uint8_t* vtable = *reinterpret_cast<uint8_t**>(obj);
    void* result = reinterpret_cast<void*(*)(void*)>(*reinterpret_cast<void**>(vtable + 0xA0))(obj);
    if (result != nullptr) {
        uint8_t* selfVtable = *reinterpret_cast<uint8_t**>(self);
        uint8_t* objVtable = *reinterpret_cast<uint8_t**>(obj);
        uint8_t value = *selfVtable;
        reinterpret_cast<void(*)(void*, uint8_t)>(*reinterpret_cast<void**>(objVtable + 0x168))(obj, value);
    }
    return reinterpret_cast<void*>(1);
}

// @f4 0x141cae780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSValueNode_lambda_b90ae9b8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BSValueNode_lambda_b90ae9b8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSValueNode_lambda_b90ae9b8_operator_call

// @f4 0x141cae810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSValueNode_lambda_bdb518c9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSValueNode_lambda_bdb518c9_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSValueNode_lambda_bdb518c9_operator_call

// @f4 0x141cae860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSValueNode_lambda_bdb518c9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSValueNode_lambda_bdb518c9_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSValueNode_lambda_bdb518c9_helper_func_cdecl

// @f4 0x141cae8c0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_314b56da {
namespace BSContainer
{
    enum ForEachResult : uint32_t
    {
        CONTINUE = 1
    };
}

struct NiAVObject;

struct NiAVObjectVtbl
{
    uint8_t pad00[0xA0];
    NiAVObject* (*IsLight)(NiAVObject* obj);
    uint8_t padA8[0xC0];
    void (*SetAppCulled)(NiAVObject* obj, uint8_t value);
};

struct NiAVObject
{
    NiAVObjectVtbl* vtable;
};

// m_kChildren has its storage at +0x128 and its element count at +0x132.
struct NiTObjectArray
{
    uint8_t pad00[0x128];
    NiAVObject** items;
    uint8_t pad130[2];
    uint16_t count;
};

struct NiNode
{
    NiTObjectArray m_kChildren;
};

struct lambda_314b56da7c7a3f16916a0c129823dea9
{
    uint8_t* bAppCulled;
};

static bool HasNext(NiNode const* self, uint32_t index)
{
    return index < self->m_kChildren.count && self != nullptr;
}

// Real name (symbols of the 2019-10-20 PC development build):
// NiNode::ForEachChild<<lambda_314b56da7c7a3f16916a0c129823dea9> >
// src: PC_PDB_2019 0x141cae8c0
BSContainer::ForEachResult NiNode_ForEachChild_lambda_314b56da(NiNode* self,
                                         lambda_314b56da7c7a3f16916a0c129823dea9 const& aFunctor)
{
    uint32_t index = 0;
    while (HasNext(self, index))
    {
        NiAVObject* child = self->m_kChildren.items[index];
        if (child != nullptr && child->vtable->IsLight(child) != nullptr)
            child->vtable->SetAppCulled(child, *aFunctor.bAppCulled);
        ++index;
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_NiNode_ForEachChild_lambda_314b56da

// @f4 0x141cae940  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_char_BSValueNode {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_char_BSValueNode(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, auiNumEls);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_char_BSValueNode

// @f4 0x141cae960  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_char_BSValueNode {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual void DoRead();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamSave_NiTFlags_unsigned_char_BSValueNode(NiBinaryStream* os, const void* pValue, unsigned int uiNumEls)
{
	os->m_uiAbsoluteCurrentPos += os->Op(pValue, uiNumEls);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_char_BSValueNode

// @f4 0x141cae980  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_char_BSValueNode {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    NiBinaryStream* stream;

    void NiStreamLoadBinary_NiTFlags_unsigned_char_BSValueNode(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_NiTFlags_unsigned_char_BSValueNode(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 1);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_char_BSValueNode

// @f4 0x141cae9b0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_char_BSValueNode {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    NiBinaryStream* stream;

    void NiStreamSaveBinary_NiTFlags_unsigned_char_BSValueNode(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_NiTFlags_unsigned_char_BSValueNode(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 1);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_char_BSValueNode

// @f4 0x141cae9f0
namespace ns_BSValueNode_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct BSValueNode
{
	char pad00[0x148];
	NiRefObject* spReservedObject;
};
void BSNiNode_dtor(BSValueNode* apThis);

void BSValueNode_dtor(BSValueNode* apThis)
{
	if (NiRefObject* p148 = apThis->spReservedObject)
	{
		if (_InterlockedDecrement(&p148->m_uiRefCount) == 0)
			p148->DeleteThis();
	}
	BSNiNode_dtor(apThis);
}
}   // namespace ns_BSValueNode_dtor

// @f4 0x141caea40
namespace ns_BSValueNode_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;      // 0x08
};

class Handle
{
public:
    ~Handle() throw()
    {
        NiObject* p = object;
        if (p && _InterlockedDecrement((long*)&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }

    NiObject* object;
};

class Base_BSNiNode_dtor
{
public:
    virtual void v0();
    ~Base_BSNiNode_dtor() throw();

    char pad08[0x148 - 0x8];
};

class BSValueNode : public Base_BSNiNode_dtor
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, true);
    }

    void* BSValueNode_scalar_deleting_dtor(uint32_t flags);

    Handle object;    // 0x148
};

void* BSValueNode::BSValueNode_scalar_deleting_dtor(uint32_t flags)
{
    this->BSValueNode::~BSValueNode();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSValueNode_scalar_deleting_dtor

// @f4 0x141caeaf0  bsmain/BSValueNode.h:38
namespace ns_BSValueNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSValueNode_ms_RTTI;

class BSValueNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSValueNode::GetRTTI() const
{
    return &BSValueNode_ms_RTTI;
}
}   // namespace ns_BSValueNode_GetRTTI

// @f4 0x141caeb00  bsmain/BSValueNode.h:61
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt140Mask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[320] |= 0x1;
    } else {
        fields[320] &= ~0x1;
    }
}

// @f4 0x141caeb20  bsmain/BSValueNode.h:52
struct Obj {
    char m_pad[0x144];
    int m_value;
};

void BSValueNode_SetValue(Obj* self, int v) { self->m_value = v; }

// @f4 0x142af46b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSValueNode {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSValueNode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSValueNode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSValueNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSValueNode

// @f4 0x142af46c0  bsmain/BSValueNode.cpp:26
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSValueNode_ms_RTTI;
extern TypeInfo BSNiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSValueNode type by name.  src: STRING "BSValueNode"
void init_BSValueNode_ms_RTTI()
{
    NiRTTI_ctor(&BSValueNode_ms_RTTI, "BSValueNode", &BSNiNode_ms_RTTI);
}

// @f4 0x142bfe4f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSValueNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSValueNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSValueNode
