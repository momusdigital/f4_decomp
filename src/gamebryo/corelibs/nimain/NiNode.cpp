// Functions of gamebryo/corelibs/nimain/NiNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <string.h>
#include <wchar.h>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <type_traits>
#include <new>
#include <cstdint>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/NiTNewInterface.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "shared/NiBinaryStream.h"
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
#include "types/NiObjectGroup.h"
#include "types/NiControllerManager.h"
#include "types/NiStream.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiCamera.h"
#include "types/NiCullingProcess.h"

// @f4 0x141b984c0  gamebryo/corelibs/nimain/NiNode.cpp:845
namespace ns_NiNode_CopyMembers {
// Reference: saved FNV nipsysmeshupdatemodifier.cpp child clone loop; target adds destination resize and indexed installation. Interface names remain placeholders.
struct Clone;
struct NiObject {
virtual void slot0();
virtual void DeleteThis();
virtual void GetRTTI();
virtual void slot3();
virtual void slot4();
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
virtual NiObject* CreateClone(Clone*);};
struct Array {void* vtable;NiObject** data;unsigned short capacity,size,occupied,growth;void NiTArray_SetSize_NiAVObject_NiTNewInterface(unsigned);};
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
struct NiNode:NiObject {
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
virtual void UpdateTransformAndBounds();
virtual void UpdateTransforms();
virtual void PreAttachUpdate();
virtual void PostAttachUpdate();
virtual void OnVisible();
virtual void AttachChild();
virtual void InsertChildAt();
virtual void slot60();
virtual void slot61();
virtual void slot62();
virtual void slot63();
virtual void slot64();
virtual void SetChild(unsigned,NiObject*);
void* field8;
void* m_kName;
NiTimeController* m_spControllers;
NiExtraDataContainer* pExtra;
NiNode* m_pkParent;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
NiCollisionObject* m_spCollisionObject;
void* m_uFlags;
void* uiUserData;
void* field118;
Array children;void NiAVObject_CopyMembers(NiNode*,Clone*);void NiNode_CopyMembers(NiNode*,Clone*);};
void NiNode::NiNode_CopyMembers(NiNode* pkDest,Clone* kCloning){NiAVObject_CopyMembers(pkDest,kCloning);pkDest->children.NiTArray_SetSize_NiAVObject_NiTNewInterface(children.size);for(unsigned i=0;i<children.size;++i){NiObject* child=children.data[i];if(child){NiObject* result=child->CreateClone(kCloning);pkDest->SetChild(i,result);}}}
}   // namespace ns_NiNode_CopyMembers

// @f4 0x141b98560  gamebryo/corelibs/nimain/NiNode.cpp:902
namespace ns_NiNode_LoadBinary {
// Loads the node as any object, skips its two link IDs (the second only in older streams) and clears flag bit 44.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// BSStreamHeader after CommonLibF4 NiStream.h.
struct BSStreamHeader
{
    uint32_t version;   // 000
};

// src: RTTI (NiStream); bsStreamHeader after CommonLibF4 NiStream.h
class NiStream
{
public:
    virtual ~NiStream();
    void NiStream_ReadMultipleLinkIDs();   // skips a link ID

    BSStreamHeader bsStreamHeader;   // 008
};

// src: RTTI (NiAVObject); flags after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();
    void NiAVObject_LoadBinary(NiStream& stream);   // NiAVObject's LoadBinary

    unsigned char unknown008[0x100];
    uint64_t flags;   // 108
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
public:
    void NiNode_LoadBinary(NiStream& stream);   // LoadBinary
};

void NiNode::NiNode_LoadBinary(NiStream& kStream)
{
    NiAVObject::NiAVObject_LoadBinary(kStream);
    kStream.NiStream_ReadMultipleLinkIDs();
    if (kStream.bsStreamHeader.version < 0x6B)
        kStream.NiStream_ReadMultipleLinkIDs();
    flags &= ~(1ull << 44);
}
}   // namespace ns_NiNode_LoadBinary

// @f4 0x141b985b0  gamebryo/corelibs/nimain/NiNode.cpp:918
namespace ns_NiNode_LinkObject {
// Links a node after loading: its base object's links, then its children (the array sized to the stream's count, each
// child set at its index through SetAt), then, for a stream older than version 0x6B, a second list of links that is
// read and dropped.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class NiAVObject;

class NiNode;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;


// src: CommonLibF4 NiStream.h (BSStreamHeader)
struct BSStreamHeader
{
    uint32_t version;   // 000
};

// src: RTTI (NiStream), bsStreamHeader after CommonLibF4 NiStream.h
class NiStream
{
public:
    virtual ~NiStream();

    uint32_t NiStream_GetNumberOfLinkIDs();      // reads a count of links
    NiObject* NiStream_GetObjectFromLinkID();     // reads one link

    BSStreamHeader bsStreamHeader;   // 008
};


// src: CommonLibF4 NiTArray.h (the node's array of children)
template <class T>
class NiTObjectArray
{
public:
    void NiTArray_SetSize_NiAVObject_NiTNewInterface(uint32_t size);   // sets the array's size

    unsigned char unknown000[0x18];
};


// src: RTTI (NiAVObject; NiObjectNET first); its own slots 28-39 are named by their offset
class NiAVObject : public NiObjectNET
{
public:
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
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();

    void NiAVObject_LinkObject(NiStream& stream);   // NiAVObject::LinkObject (src: CommonLibF4 NiObject.h, slot 1C)

    unsigned char unknown028[0xF8];
};

// src: RTTI (NiNode; NiAVObject first); slots 3A-40 named by their offset, SetAt (slot 41) and children after CommonLibF4 NiNode.h
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void SetAt(uint32_t index, NiAVObject* child);

    void LinkObject(NiStream& stream);   // src: CommonLibF4 NiObject.h (NiObject slot 1C; vtable from the f4decomp symbol map)

    NiTObjectArray<NiPointer<NiAVObject> > children;   // 120
};

void NiNode::LinkObject(NiStream& kStream)
{
    NiAVObject_LinkObject(kStream);
    uint32_t count = kStream.NiStream_GetNumberOfLinkIDs();
    if (count)
    {
        children.NiTArray_SetSize_NiAVObject_NiTNewInterface(count);
        for (uint32_t i = 0; i < count; ++i)
        {
            NiAVObject* child = static_cast<NiAVObject*>(kStream.NiStream_GetObjectFromLinkID());
            SetAt(i, child);
        }
    }
    if (kStream.bsStreamHeader.version < 0x6B)
    {
        for (uint32_t skipped = kStream.NiStream_GetNumberOfLinkIDs(); skipped; --skipped)
            kStream.NiStream_GetObjectFromLinkID();
    }
}
}   // namespace ns_NiNode_LinkObject

// @f4 0x141b98650  gamebryo/corelibs/nimain/NiNode.cpp:947
namespace ns_NiNode_RegisterStreamables {
// Registers a node and then each of its children with the stream.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiNode;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// The base class's own registration (NiAVObject::RegisterStreamables).
class NiAVObject : public NiObject
{
public:
    bool NiAVObject_RegisterStreamables(NiStream& stream);
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

// src: RTTI (NiNode); m_children after F4SE NiNodes.h.
class NiNode : public NiAVObject
{
public:
    bool NiNode_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x110];
    NiTArray<NiAVObject*> m_children;
};

bool NiNode::NiNode_RegisterStreamables(NiStream& kStream)
{
    if (!NiAVObject::NiAVObject_RegisterStreamables(kStream))
        return false;
    for (uint32_t i = 0; i < m_children.m_emptyRunStart; ++i)
    {
        NiAVObject* child = m_children.m_data[i];
        if (child)
            child->RegisterStreamables(kStream);
    }
    return true;
}
}   // namespace ns_NiNode_RegisterStreamables

// @f4 0x141b986e0  gamebryo/corelibs/nimain/NiNode.cpp:965
namespace ns_NiNode_SaveBinary {
// Writes a node: its base class's data, the number of child slots, then a link for each child.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiNode;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;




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

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

class NiAVObject : public NiObject
{
public:
    void NiAVObject_SaveBinary(NiStream& stream);   // NiAVObject::SaveBinary, the base class's own
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

// src: RTTI (NiNode); m_children after F4SE NiNodes.h.
class NiNode : public NiAVObject
{
public:
    void NiNode_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x110];
    NiTArray<NiAVObject*> m_children;
};

void NiNode::NiNode_SaveBinary(NiStream& kStream)
{
    NiAVObject::NiAVObject_SaveBinary(kStream);
    uint32_t uiChildrenSize = m_children.m_emptyRunStart;
    kStream.ostr->Write(&uiChildrenSize, sizeof(uiChildrenSize));
    for (uint32_t i = 0; i < uiChildrenSize; ++i)
        kStream.SaveLinkID(m_children.m_data[i]);
}
}   // namespace ns_NiNode_SaveBinary

// @f4 0x141b98770  gamebryo/corelibs/nimain/NiNode.cpp:979
namespace ns_NiNode_IsEqual {
// Reference: FNV nipsysmeshemitter.cpp optional-child comparison loop; no unrelated tail comparisons in target.
struct NiAVObject {
virtual void slot0();
virtual void DeleteThis();
virtual void GetRTTI();
virtual void slot3();
virtual void slot4();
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
virtual bool Compare(NiAVObject*);
};
struct Node {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
NiAVObject** children;unsigned short capacity,size;bool NiAVObject_IsEqual(Node*);bool NiNode_IsEqual(Node*);};
bool Node::NiNode_IsEqual(Node* pkObject){if(!NiAVObject_IsEqual(pkObject))return false;unsigned int otherCount=pkObject->size;unsigned int count=size;if(count!=otherCount)return false;for(unsigned int i=0;i<count;++i){NiAVObject* a=children[i];NiAVObject* b=pkObject->children[i];if(a&& !b)return false;if(!a&&b)return false;if(a&&!a->Compare(b))return false;}return true;}
}   // namespace ns_NiNode_IsEqual

// @f4 0x141b98920  gamebryo/corelibs/nimain/NiNode.cpp:37
namespace ns_NiNode_ctor {
// src: RTTI NiNode/NiTObjectArray<NiPointer<NiAVObject>>; FNV capacity-array constructor reference.
void* NiTNewInterface_NiPointer_NiAVObject_Allocate(unsigned);
template<class T>class NiTNewInterface{public:static T* Allocate(unsigned count){return (T*)NiTNewInterface_NiPointer_NiAVObject_Allocate(count);}};
template<class T,class Allocator>class NiTArray{public:virtual ~NiTArray();T* data;unsigned short capacity,size,occupied,growth;NiTArray(unsigned cap,unsigned grow){capacity=(unsigned short)cap;growth=(unsigned short)grow;size=0;occupied=0;if(capacity)data=Allocator::Allocate(capacity);else data=0;}};
template<class T>class NiTObjectArray:public NiTArray<T,NiTNewInterface<T>>{public:NiTObjectArray(unsigned cap,unsigned grow):NiTArray<T,NiTNewInterface<T>>(cap,grow){}virtual ~NiTObjectArray();};
struct __declspec(novtable) Base_NiAVObject_ctor{virtual void slot0();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;Base_NiAVObject_ctor();};
struct NiNode:Base_NiAVObject_ctor{NiTObjectArray<NiPointer<NiAVObject>> children;void* field138;NiNode(unsigned cap);};
NiNode::NiNode(unsigned uiNumChildren):children(uiNumChildren,1),field138(0){}
}   // namespace ns_NiNode_ctor

// @f4 0x141b989c0  gamebryo/corelibs/nimain/NiNode.cpp:41
namespace ns_NiNode_dtor {
struct NiNode;

struct NiNode
{
	void** pVtable;
	char pad08[0x118];
	void** pVtable120;
	unsigned __int64 m_kChildren_m_pBase;
};

extern void* NiNode_vftable[];
extern void* NiTArray_vftable_NiAVObject_NiTNewInterface[];
void NiNode_DetachAllChildren();
void NiTNewInterface_NiPointer_NiAVObject_Deallocate(unsigned __int64);
void NiAVObject_dtor(NiNode*);

void NiNode_dtor(NiNode* apThis)
{
	apThis->pVtable = NiNode_vftable;
	NiNode_DetachAllChildren();
	unsigned __int64 u1282 = apThis->m_kChildren_m_pBase;
	apThis->pVtable120 = NiTArray_vftable_NiAVObject_NiTNewInterface;
	NiTNewInterface_NiPointer_NiAVObject_Deallocate(u1282);
	NiAVObject_dtor(apThis);
}
}   // namespace ns_NiNode_dtor

// @f4 0x141b98ae0  gamebryo/corelibs/nimain/NiNode.cpp:87
namespace ns_NiNode_InsertChildAt {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t NiAVObject_AttachParent(uint64_t, uint64_t);
uint64_t NiTArray_InsertAt(uint64_t, uint32_t, uint64_t);
class DispatchInterface141b98ae0_63 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void NiNode_InsertChildAt(uint64_t self, uint32_t i, uint64_t pkChild)
{
    uint64_t outputValue1;
    if (!(pkChild == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(pkChild)->value);
        NiAVObject_AttachParent(pkChild, self);
        outputValue1 = pkChild;
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(pkChild)->value);
        NiTArray_InsertAt(self + 0x120, i, reinterpret_cast<uintptr_t>(&outputValue1));
        const uint32_t atomicValue721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(pkChild)->value));
        if (!(atomicValue721 != 0)) {
            const uint64_t value781 = *reinterpret_cast<const uint64_t*>(pkChild);
            reinterpret_cast<NiRefObject*>(pkChild)->DeleteThis();
        }
        const uint32_t atomicValue871 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(pkChild)->value));
        if (!(atomicValue871 != 0)) {
            const uint64_t value931 = *reinterpret_cast<const uint64_t*>(pkChild);
            reinterpret_cast<DispatchInterface141b98ae0_63*>(pkChild)->DeleteThis();
        }
    }
}
}   // namespace ns_NiNode_InsertChildAt

// @f4 0x141b98b60  gamebryo/corelibs/nimain/NiNode.cpp:154
namespace ns_NiNode_DetachChild {
typedef uint64_t (*MemberCallback141b98b60_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t NiNode_DetachChild(uint64_t self, uint64_t pkChild)
{
    uint64_t spobject;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self);
    spobject = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141b98b60_15*>(value41 + 0x1e0))(self, pkChild, reinterpret_cast<uintptr_t>(&spobject));
    const uint64_t value271 = spobject;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<NiRefObject*>(value271)->DeleteThis();
            return callResult461;
        }
    }
}
}   // namespace ns_NiNode_DetachChild

// @f4 0x141b98ba0  gamebryo/corelibs/nimain/NiNode.cpp:160
namespace ns_NiNode_DetachChild_NiPointer {
struct NiAVObject {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct NiNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};


struct NiPointerConv_141b98ba0 {
    NiAVObject* m_pObject;
    operator NiAVObject*() const throw() { return m_pObject; }
    NiAVObject* operator->() const throw() { return m_pObject; }
};

extern "C" void NiAVObject_DetachParent(NiAVObject* object);
extern "C" void NiTArray_RemoveAt_NiAVObject_NiTNewInterface(void* context, NiAVObject** result, uint32_t index);
extern "C" void NiAVObject_SetScenegraphChange(NiNode* self);

// src: PC_PDB_2019 0x141b98ba0
void DetachChild_141b98ba0(NiNode* self, NiAVObject* pkChild, NiAVObject** aspAVObject)
{
    for (uint32_t index = 0; index < self->m_kChildren_m_usSize; ++index)
    {
        NiAVObject* child = self->m_kChildren_m_pBase[index];
        if (child == nullptr)
            continue;

        _InterlockedIncrement(&child->m_uiRefCount);
        if (child == pkChild)
        {
            NiAVObject_DetachParent(child);

            NiPointerConv_141b98ba0 removed;
            NiTArray_RemoveAt_NiAVObject_NiTNewInterface(&self->unk120, &removed.m_pObject, index);
            if (removed && _InterlockedDecrement(&removed->m_uiRefCount) == 0)
                removed->DeleteThis();

            NiAVObject* previous = *aspAVObject;
            if (previous != child)
            {
                _InterlockedIncrement(&child->m_uiRefCount);
                *aspAVObject = child;
                if (previous != nullptr && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
                    previous->DeleteThis();
            }

            NiAVObject_SetScenegraphChange(self);
            long count0 = _InterlockedDecrement(&child->m_uiRefCount);
            if (count0 != 0)
                return;
            child->DeleteThis();
            return;
        }

        if (_InterlockedDecrement(&child->m_uiRefCount) == 0)
            child->DeleteThis();
    }

    NiAVObject* old = *aspAVObject;
    if (old != nullptr)
    {
        *aspAVObject = nullptr;
        if (_InterlockedDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_NiNode_DetachChild_NiPointer

// @f4 0x141b98cb0  gamebryo/corelibs/nimain/NiNode.cpp:119
namespace ns_NiNode_DetachChildAt {
typedef uint64_t (*MemberCallback141b98cb0_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t NiNode_DetachChildAt(uint64_t self, uint64_t i)
{
    uint64_t spobject;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self);
    spobject = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141b98cb0_15*>(value41 + 0x1f0))(self, i, reinterpret_cast<uintptr_t>(&spobject));
    const uint64_t value271 = spobject;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<NiRefObject*>(value271)->DeleteThis();
            return callResult461;
        }
    }
}
}   // namespace ns_NiNode_DetachChildAt

// @f4 0x141b98df0  gamebryo/corelibs/nimain/NiNode.cpp:189
namespace ns_NiNode_DetachAllChildren {


template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void RemoveAll() {
        for (unsigned short i = 0; i < m_usSize; i++) {
            m_pBase[i] = 0;
        }
        m_usSize = 0;
        m_usESize = 0;
    }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

class NiNode;

class NiAVObject : public NiRefObject {
    friend class NiNode;

public:
    void SetScenegraphChange();

protected:
    void DetachParent();

    void* pUnknown010;
    NiTimeController* pUnknown018;
    NiExtraDataContainer* pUnknown020;
    NiNode* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    NiCollisionObject* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
};

class NiNode : public NiAVObject {
public:
    void DetachAllChildren();

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x141b98df0
void NiNode::DetachAllChildren() {
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++) {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild) {
            pkChild->DetachParent();
        }
    }
    SetScenegraphChange();
    m_kChildren.RemoveAll();
}
}   // namespace ns_NiNode_DetachAllChildren

// @f4 0x141b98ea0  gamebryo/corelibs/nimain/NiNode.cpp:211
namespace ns_NiNode_SetAt {
typedef uint64_t (*MemberCallback141b98ea0_15)(uint64_t, uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t NiNode_SetAt(uint64_t self, uint64_t i, uint64_t pkChild)
{
    uint64_t spobject;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self);
    spobject = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141b98ea0_15*>(value41 + 0x200))(self, i, pkChild, reinterpret_cast<uintptr_t>(&spobject));
    const uint64_t value271 = spobject;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<NiRefObject*>(value271)->DeleteThis();
            return callResult461;
        }
    }
}
}   // namespace ns_NiNode_SetAt

// @f4 0x141b98ee0  gamebryo/corelibs/nimain/NiNode.cpp:217
namespace ns_NiNode_SetAt_NiPointer {
struct NiNode;

struct NiAVObject {
    virtual void Unk_00();
    virtual void DeleteThis();
    long m_uiRefCount;
    uint8_t pad[0x114];

    inline void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }
    inline void DecRefCount() {
        long n = _InterlockedDecrement(&m_uiRefCount);
        if (n == 0) {
            DeleteThis();
        }
    }
};


void NiTArray_SetSize_NiAVObject_NiTNewInterface(void*, unsigned int);
void NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(void*, unsigned int, void*);
void NiAVObject_AttachParent(NiAVObject*, const NiNode*);
void NiAVObject_SetScenegraphChange(const NiNode*);
void NiAVObject_DetachParent(NiAVObject*);

struct NiTArray {
    void* vftbl;
    NiAVObject** m_pBase;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
    uint16_t m_usPad;

    inline void SetAtGrow(unsigned int index, NiAVObject** elem) {
        if (index >= m_usSize) {
            NiTArray_SetSize_NiAVObject_NiTNewInterface(this, m_usPad + index);
        }
        NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(this, index, elem);
    }
};

struct NiNode : public NiAVObject {
    NiTArray m_kChildren;

    virtual void NiNode_SetAt_NiPointer(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject) const;
};

static inline void IncRef(NiAVObject* p)
{
    if (p != 0) {
        _InterlockedIncrement(&p->m_uiRefCount);
    }
}

static inline void DecRef(NiAVObject* p)
{
    if (p != 0) {
        long n = _InterlockedDecrement(&p->m_uiRefCount);
        if (n == 0) {
            p->DeleteThis();
        }
    }
}

void NiNode::NiNode_SetAt_NiPointer(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject) const
{
    if (m_kChildren.m_usESize <= i) {
        if (pkChild != 0) {
            NiAVObject_AttachParent(pkChild, this);
        }
        {
            NiAVObject* value2 = pkChild;
            IncRef(pkChild);
            ((NiTArray*)&m_kChildren)->SetAtGrow(i, &value2);
            DecRef(pkChild);
        }
        aspAVObject = (NiAVObject*)0;
    } else {
        NiAVObject* ptr2 = m_kChildren.m_pBase[i];
        if (ptr2 != 0) {
            _InterlockedIncrement(&ptr2->m_uiRefCount);
            NiAVObject_DetachParent(ptr2);
            NiAVObject_SetScenegraphChange(this);
        }
        if (pkChild != 0) {
            NiAVObject_AttachParent(pkChild, this);
        }
        {
            NiAVObject* locals = pkChild;
            IncRef(pkChild);
            NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt((void*)&m_kChildren, i, &locals);
            DecRef(pkChild);
        }
        aspAVObject = ptr2;
        DecRef(ptr2);
    }
}
}   // namespace ns_NiNode_SetAt_NiPointer

// @f4 0x141b99060  gamebryo/corelibs/nimain/NiNode.cpp:1025
namespace ns_NiNode_PerformOp {
struct PerformOpFunc {
    virtual bool unk00();
    virtual bool unk08(void* arg);
};

struct NiAVObject {
    virtual void unk000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk018();
    virtual void unk020();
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
    virtual void PerformOp(PerformOpFunc* visitor);
};

struct NiNode {
    uint8_t unk000[0x128];
    NiAVObject** m_kChildren_m_pBase;
    uint8_t SetGroup[0x2];
    uint16_t m_kChildren_m_usSize;
};

void NiNode_PerformOp(NiNode* table, PerformOpFunc& arOperation)
{
    if (!arOperation.unk08(table))
        return;

    uint16_t count = table->m_kChildren_m_usSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        NiAVObject* entry = table->m_kChildren_m_pBase[i];
        if (entry != 0)
            entry->PerformOp(&arOperation);
    }
}
}   // namespace ns_NiNode_PerformOp

// @f4 0x141b990f0  gamebryo/corelibs/nimain/NiNode.cpp:818
// One object searched by the fallback loop.  src: reasoned name
class Searchable {
public:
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
    virtual void* Find(void* arg);  // slot 0x170

    uint8_t m_pad08[0x168];
};

// The owner of the searchable array.  src: reasoned name
struct SearchOwner {
    uint8_t m_pad000[0x128];
    Searchable** m_pItems;  // +0x128
    uint8_t m_pad130[2];
    uint16_t m_uiCount;     // +0x132
};

// Tries the primary lookup path.  src: reasoned name
extern "C" void* NiAVObject_GetObjectByName(void* self, void* arg);

// Returns the first lookup hit, or NULL when nothing matches.
// src: reasoned name
void* FindFirst(SearchOwner* self, void* arg)
{
    void* found = NiAVObject_GetObjectByName(self, arg);
    if (found != NULL)
        return found;

    for (uint32_t i = 0; i < self->m_uiCount; ++i) {
        Searchable* item = self->m_pItems[i];
        if (item != NULL) {
            void* result = item->Find(arg);
            if (result != NULL)
                return result;
        }
    }

    return NULL;
}

// @f4 0x141b99170  gamebryo/corelibs/nimain/NiNode.cpp:640
namespace ns_NiNode_UpdateControllers {
struct NiUpdateData
{
    char pad00[0x10];
    uint8_t flags;                    // 0x10
};

struct NiTimeController
{
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Start(); virtual void Stop();
    virtual void Accept(NiUpdateData* v);
    char pad08[0x38];
    NiTimeController* m_spNext;        // 0x40
};

struct NiAVObject
{
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Accept(NiUpdateData* v);
};

struct Node
{
    char pad00[0x18];
    NiTimeController* children;    // 0x18
    char pad20[0x108];
    NiAVObject** items;           // 0x128
    uint16_t itemCount;               // 0x130 (+0x132 in original layout)
};

struct NiNode
{
    char pad00[0x18];
    NiTimeController* m_spControllers;    // 0x18
    char pad20[0x108];
    NiAVObject** m_kChildren_m_pBase;           // 0x128
    char pad130[2];
    uint16_t m_kChildren_m_usSize;               // 0x132
};

void NiNode_UpdateControllers(NiNode* self, NiUpdateData& arData)
{
    if (arData.flags & 1)
    {
        for (NiTimeController* child = self->m_spControllers; child; child = child->m_spNext)
            child->Accept(&arData);
    }
    uint32_t count = self->m_kChildren_m_usSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        NiAVObject* item = self->m_kChildren_m_pBase[i];
        if (item)
            item->Accept(&arData);
    }
}
}   // namespace ns_NiNode_UpdateControllers

// @f4 0x141b99210  gamebryo/corelibs/nimain/NiNode.cpp:293
namespace ns_NiNode_UpdateDownwardPass {
class NiNode;
class NiTimeController;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiRTTI;
class NiSwitchNode;

class NiUpdateData
{
public:
    float fTime;
    class NiCamera* pCamera;
    unsigned int Flags;
};

class NiObjectNET;

class NiTimeController : public NiObject
{
public:
    virtual void Start(float);
    virtual void Stop();
    virtual void Update(NiUpdateData&);
    uint16_t m_usFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
    void SetCenterAndRadius(const NiPoint3& center, float radius) {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound*);
    bool HasRadius() const
    {
        unsigned int bits;
        memcpy(&bits, &m_fRadius, sizeof(bits));
        return bits != 0;
    }
};

template<class T, class Owner>
class NiTFlags
{
public:
    T m_uFlags;
    bool IsSet(unsigned int index) const { return ((m_uFlags >> index) & 1) != 0; }
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void SetAppCulled(bool);

    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T& operator[](unsigned int i) { return m_pBase[i]; }
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

class NiNode : public NiAVObject
{
public:
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

// src: PC_PDB_2019 0x141b99210
void NiNode::UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags)
{
    if (arData.Flags & 1)
    {
        for (NiTimeController* pkController = m_spControllers; pkController;
             pkController = pkController->m_spNext)
            pkController->Update(arData);
    }
    UpdateWorldData(&arData);
    if (m_uFlags.IsSet(0))
        uFlags |= 1;

    unsigned int uiCount = m_kChildren.m_usSize;
    unsigned int i = 0;
    NiAVObject* pkChild;
    if (!m_uFlags.IsSet(13))
    {
        m_kWorldBound.m_fRadius = 0.0f;
        for (; i < uiCount; ++i)
        {
            pkChild = m_kChildren[i];
            if (pkChild)
            {
                pkChild->UpdateDownwardPass(arData, uFlags);
                if (pkChild->m_kWorldBound.HasRadius())
                {
                    m_kWorldBound.SetCenterAndRadius(pkChild->m_kWorldBound.m_kCenter, pkChild->m_kWorldBound.m_fRadius);
                    ++i;
                    break;
                }
            }
        }
    }
    for (; i < uiCount; ++i)
    {
        pkChild = m_kChildren[i];
        if (pkChild)
        {
            pkChild->UpdateDownwardPass(arData, uFlags);
            if (!m_uFlags.IsSet(13) && pkChild->m_kWorldBound.HasRadius())
                m_kWorldBound.Merge(&pkChild->m_kWorldBound);
        }
    }
    if (!uiCount && !m_uFlags.IsSet(13))
        m_kWorldBound.m_kCenter = m_kWorld.m_Translate;
}
}   // namespace ns_NiNode_UpdateDownwardPass

// @f4 0x141b99400  gamebryo/corelibs/nimain/NiNode.cpp:412
namespace ns_NiNode_UpdateSelectedDownwardPass {
// NiNode::UpdateSelectedDownwardPass  // src: PDB 1.10.155

struct NiUpdateData;
struct NiTimeController;
struct NiAVObject;

struct NiBound {
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};


struct NiUpdateData {
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

struct NiTimeController {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void Start() = 0;
    virtual void Stop() = 0;
    virtual void Update(NiUpdateData* arData) = 0;

    char pad_08[0x38];
    struct {
        NiTimeController* m_pObject;
    } m_spNext;
};

struct NiPointerAVObject {
    NiAVObject* m_pObject;
};

struct NiTObjectArrayAVObject {
    void* __vftable;
    NiPointerAVObject* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

struct NiAVObject {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void SetAppCulled() = 0;
    virtual void GetObjectByName() = 0;
    virtual void SetSelectiveUpdateFlags() = 0;
    virtual void UpdateDownwardPass(NiUpdateData* arData, unsigned int uFlags) = 0;
    virtual void UpdateSelectedDownwardPass(NiUpdateData* arData, unsigned int uFlags) = 0;
    virtual void UpdateRigidDownwardPass(NiUpdateData* arData, unsigned int uFlags) = 0;
    virtual void UpdateWorldBound() = 0;
    virtual void UpdateWorldData(NiUpdateData* arData) = 0;

    char pad_08[0x10];
    struct {
        NiTimeController* m_pObject;
    } m_spControllers;
    char pad_20[0x90];
    NiBound m_kWorldBound;
    char pad_C0[0x48];
    struct {
        unsigned __int64 Flags;
    } m_uFlags;
};

struct NiNode : NiAVObject {
    char pad_110[0x10];
    NiTObjectArrayAVObject m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;

    void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
};

void NiBound_Merge(NiBound* self, const NiBound* other);

void NiNode::UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags)
{
    char savedControllersFlag = (char)(arData.Flags & 1);
    if ((unsigned char)(m_uFlags.Flags >> 3) & 1)
        arData.Flags |= 1;
    else
        arData.Flags &= ~1;

    if ((arData.Flags & 1) != 0)
    {
        for (NiTimeController* controller = m_spControllers.m_pObject; controller != nullptr; controller = controller->m_spNext.m_pObject)
            controller->Update(&arData);
    }

    if (savedControllersFlag != 0)
        arData.Flags |= 1;
    else
        arData.Flags &= ~1;

    bool updateTransforms = (arData.Flags & 2) == 0;
    if (updateTransforms && ((unsigned char)(m_uFlags.Flags >> 2) & 1))
        UpdateWorldData(&arData);

    if ((unsigned char)m_uFlags.Flags & 1)
        uFlags |= 1;

    unsigned int numChildren = m_kChildren.m_usSize;
    unsigned int childIndex = 0;
    if (((unsigned char)(m_uFlags.Flags >> 13) & 1) == 0)
    {
        if (updateTransforms)
            m_kWorldBound.m_iRadiusAsInt = 0;
        for (; childIndex < numChildren; ++childIndex)
        {
            NiAVObject* child = m_kChildren.m_pBase[childIndex].m_pObject;
            if (child != nullptr)
            {
                unsigned __int64 childFlags = child->m_uFlags.Flags;
                if ((unsigned char)(childFlags >> 1) & 1)
                {
                    if ((unsigned char)(childFlags >> 4) & 1)
                        child->UpdateRigidDownwardPass(&arData, uFlags);
                    else
                        child->UpdateSelectedDownwardPass(&arData, uFlags);
                }
                if (child->m_kWorldBound.m_iRadiusAsInt != 0 && updateTransforms)
                {
                    float radius = child->m_kWorldBound.m_fRadius;
                    ++childIndex;
                    m_kWorldBound.m_kCenter.x = child->m_kWorldBound.m_kCenter.x;
                    m_kWorldBound.m_kCenter.y = child->m_kWorldBound.m_kCenter.y;
                    m_kWorldBound.m_kCenter.z = child->m_kWorldBound.m_kCenter.z;
                    m_kWorldBound.m_fRadius = radius;
                    break;
                }
            }
        }
    }

    for (; childIndex < numChildren; ++childIndex)
    {
        NiAVObject* child = m_kChildren.m_pBase[childIndex].m_pObject;
        if (child != nullptr)
        {
            unsigned __int64 childFlags = child->m_uFlags.Flags;
            if ((unsigned char)(childFlags >> 1) & 1)
            {
                if ((unsigned char)(childFlags >> 4) & 1)
                    child->UpdateRigidDownwardPass(&arData, uFlags);
                else
                    child->UpdateSelectedDownwardPass(&arData, uFlags);
            }
            if (((unsigned char)(m_uFlags.Flags >> 13) & 1) == 0 && child->m_kWorldBound.m_iRadiusAsInt != 0)
                NiBound_Merge(&m_kWorldBound, &child->m_kWorldBound);
        }
    }
}
}   // namespace ns_NiNode_UpdateSelectedDownwardPass

// @f4 0x141b99660  gamebryo/corelibs/nimain/NiNode.cpp:654
struct Vtbl {
    uint8_t unk00[0x198];
    void (*func198)(void* self, void* arg);
};

struct Obj {
    Vtbl* vtable;
    uint8_t unk08[0x20];
    void* field28;
};

struct Vtbl2 {
    uint8_t unk00[0x210];
    void (*func210)(void* self, void* arg);
};

extern "C" void NiNode_UpdateUpwardPass(Obj* self, void* arg)
{
    Vtbl* vt = self->vtable;
    void* field28 = self->field28;
    vt->func198(self, arg);
    if (field28 != nullptr) {
        Vtbl2* vt2 = *reinterpret_cast<Vtbl2**>(field28);
        vt2->func210(field28, arg);
    }
}

// @f4 0x141b996a0  gamebryo/corelibs/nimain/NiNode.cpp:667
namespace ns_NiNode_UpdateWorldBound {
struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;

    NiBound& operator=(const NiBound& arOther)
    {
        float fR = arOther.m_fRadius;
        m_kCenter = arOther.m_kCenter;
        m_fRadius = fR;
        return *this;
    }

    int32_t GetRadiusAsInt() const { return *reinterpret_cast<const int32_t*>(&m_fRadius); }
    void SetRadiusAsInt(int32_t aiRadius) { *&m_fRadius = aiRadius; }
    void Merge(const NiBound* apkBound);
};

extern "C" void NiBound_Merge(NiBound* apThis, const NiBound* apkBound);

inline void NiBound::Merge(const NiBound* apkBound)
{
    NiBound_Merge(this, apkBound);
}

class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint8_t pad08[0xA8];
    NiBound m_kWorldBound;
    uint8_t padC0[0x48];
    uint64_t m_uiFlags;

    bool GetFixedBound() const
    {
        return ((m_uiFlags >> 13) & 1) != 0;
    }
};

template <typename T>
class NiTArray
{
public:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    uint32_t GetSize() const { return m_usSize; }
    T GetAt(uint32_t auiIndex) const { return m_pBase[auiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    virtual void UpdateWorldBound();

    uint8_t pad110[0x18];
    NiTArray<NiAVObject*> m_kChildren;
};

// src: PC_PDB_2019 0x141b996a0
void NiNode::UpdateWorldBound()
{
    if (GetFixedBound())
    {
        return;
    }

    uint32_t uiCount = m_kChildren.GetSize();
    uint32_t uiIndex = 0;
    m_kWorldBound.m_fRadius = 0.0f;

    for (; uiIndex < uiCount; ++uiIndex)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(uiIndex);
        if (pkChild && pkChild->m_kWorldBound.GetRadiusAsInt() != 0)
        {
            m_kWorldBound = pkChild->m_kWorldBound;
            ++uiIndex;
            break;
        }
    }

    for (; uiIndex < uiCount; ++uiIndex)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(uiIndex);
        if (pkChild && pkChild->m_kWorldBound.GetRadiusAsInt() != 0)
        {
            m_kWorldBound.Merge(&pkChild->m_kWorldBound);
        }
    }
}
}   // namespace ns_NiNode_UpdateWorldBound

// @f4 0x141b997a0  gamebryo/corelibs/nimain/NiNode.cpp:595
namespace ns_NiNode_UpdateRigidDownwardPass {
class NiNode;
class NiAVObject;
class NiTimeController;
class NiObjectNET;
class NiStream;
class NiCloningProcess;
struct NiRTTI;

class NiUpdateData
{
public:
    bool GetUpdateControllers() const { return m_flags & UPDATE_CONTROLLERS; }
    void SetUpdateControllers(bool update)
    {
        if (update)
            m_flags |= UPDATE_CONTROLLERS;
        else
            m_flags &= ~UPDATE_CONTROLLERS;
    }

private:
    enum { UPDATE_CONTROLLERS = 1 };
    unsigned char m_updateContext[0x10];
    unsigned int m_flags;
};

class NiTimeController : public NiObject
{
public:
    virtual void Start(float time);
    virtual void Stop();
    virtual void Update(NiUpdateData& data);

    NiTimeController* GetNext() const { return m_next; }

private:
    unsigned char m_timingState[0x30];
    NiTimeController* m_next;
};

class NiExtraDataContainer;
class NiObjectNET : public NiObject
{
protected:
    const char* m_name;
    NiTimeController* m_controllers;
    NiExtraDataContainer* m_extraData;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool transform, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    bool GetSelectiveUpdate() const { return m_selectiveUpdate; }
    bool GetSelectiveUpdateTransforms() const { return m_selectiveUpdateTransforms; }

protected:
    unsigned char m_transformState[0xe0];
    uint64_t m_applicationCulled : 1;
    uint64_t m_selectiveUpdate : 1;
    uint64_t m_selectiveUpdateTransforms : 1;
    uint64_t m_selectiveUpdateControllers : 1;
    uint64_t m_otherFlags : 60;
    unsigned char m_visibilityState[0x10];
};

template <class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    unsigned short GetSize() const { return m_size; }
    T GetAt(unsigned int index) const { return m_data[index]; }

private:
    T* m_data;
    unsigned short m_capacity;
    unsigned short m_size;
    unsigned short m_nonEmptyCount;
    unsigned short m_growth;
};

class NiNode : public NiAVObject
{
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);

private:
    NiTObjectArray<NiAVObject*> m_children;
};

// src: PC_PDB_2019 0x141b997a0
void NiNode::UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags)
{
    const bool updateControllers = arData.GetUpdateControllers();
    arData.SetUpdateControllers(m_selectiveUpdateControllers);
    if (arData.GetUpdateControllers()) {
        for (NiTimeController* controller = m_controllers; controller; controller = controller->GetNext())
            controller->Update(arData);
    }
    arData.SetUpdateControllers(updateControllers);

    if (GetSelectiveUpdateTransforms())
        UpdateWorldData(&arData);
    if (m_applicationCulled)
        uFlags |= 1;

    const unsigned int childCount = m_children.GetSize();
    for (unsigned int index = 0; index < childCount; ++index) {
        NiAVObject* child = m_children.GetAt(index);
        if (child && child->GetSelectiveUpdate())
            child->UpdateRigidDownwardPass(arData, uFlags);
    }
}
}   // namespace ns_NiNode_UpdateRigidDownwardPass

// @f4 0x141b998d0  gamebryo/corelibs/nimain/NiNode.cpp:523
namespace ns_NiNode_UpdateTransformAndBounds {
class NiUpdateData;
struct NiBound {
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  void NiBound_Merge(const NiBound *pBound);
};
class NiAVObject {
public:
  virtual void SceneMethod0();
  virtual void SceneMethod1();
  virtual void SceneMethod2();
  virtual void SceneMethod3();
  virtual void SceneMethod4();
  virtual void SceneMethod5();
  virtual void SceneMethod6();
  virtual void SceneMethod7();
  virtual void SceneMethod8();
  virtual void SceneMethod9();
  virtual void SceneMethod10();
  virtual void SceneMethod11();
  virtual void SceneMethod12();
  virtual void SceneMethod13();
  virtual void SceneMethod14();
  virtual void SceneMethod15();
  virtual void SceneMethod16();
  virtual void SceneMethod17();
  virtual void SceneMethod18();
  virtual void SceneMethod19();
  virtual void SceneMethod20();
  virtual void SceneMethod21();
  virtual void SceneMethod22();
  virtual void SceneMethod23();
  virtual void SceneMethod24();
  virtual void SceneMethod25();
  virtual void SceneMethod26();
  virtual void SceneMethod27();
  virtual void SceneMethod28();
  virtual void SceneMethod29();
  virtual void SceneMethod30();
  virtual void SceneMethod31();
  virtual void SceneMethod32();
  virtual void SceneMethod33();
  virtual void SceneMethod34();
  virtual void SceneMethod35();
  virtual void SceneMethod36();
  virtual void SceneMethod37();
  virtual void SceneMethod38();
  virtual void SceneMethod39();
  virtual void SceneMethod40();
  virtual void SceneMethod41();
  virtual void SceneMethod42();
  virtual void SceneMethod43();
  virtual void SceneMethod44();
  virtual void SceneMethod45();
  virtual void SceneMethod46();
  virtual void SceneMethod47();
  virtual void SceneMethod48();
  virtual void SceneMethod49();
  virtual void SceneMethod50();
  virtual void SceneMethod51();
  virtual void UpdateWorldData(NiUpdateData &);
  virtual void UpdateTransformAndBounds(NiUpdateData &);
  char transformState[0xa8];
  NiBound m_kWorldBound;
  char previousState[0x48];
  unsigned __int64 m_uFlags;
  char otherState[0x10];
  bool TransformFlag() const { return ((m_uFlags >> 2) & 1) != 0; }
  bool BoundFlag13() const { return ((m_uFlags >> 13) & 1) != 0; }
};
class NiNode : public NiAVObject {
  struct Children {
    void *methods;
    NiAVObject **m_pBase;
    unsigned short capacity, m_usSize;
    unsigned short effectiveSize, growBy;
  } m_kChildren;

public:
  void UpdateTransformAndBounds(NiUpdateData &arData);
};

// src: PC_PDB_2019 0x141b998d0
void NiNode::UpdateTransformAndBounds(NiUpdateData &arData) {
  if (TransformFlag())
    UpdateWorldData(arData);
  unsigned count = m_kChildren.m_usSize;
  unsigned i = 0;
  if (!BoundFlag13()) {
    m_kWorldBound.m_iRadiusAsInt = 0;
    for (; i < count; ++i) {
      NiAVObject *child = m_kChildren.m_pBase[i];
      if (child) {
        child->UpdateTransformAndBounds(arData);
        if (child->m_kWorldBound.m_iRadiusAsInt) {
          const NiBound &bound = child->m_kWorldBound;
          float radius = bound.m_fRadius;
          m_kWorldBound.m_kCenter.x = bound.m_kCenter.x;
          m_kWorldBound.m_kCenter.y = bound.m_kCenter.y;
          m_kWorldBound.m_kCenter.z = bound.m_kCenter.z;
          m_kWorldBound.m_fRadius = radius;
          ++i;
          break;
        }
      }
    }
  }
  for (; i < count; ++i) {
    NiAVObject *child = m_kChildren.m_pBase[i];
    if (child) {
      child->UpdateTransformAndBounds(arData);
      if (!BoundFlag13() && child->m_kWorldBound.m_iRadiusAsInt)
        m_kWorldBound.NiBound_Merge(&child->m_kWorldBound);
    }
  }
}
}   // namespace ns_NiNode_UpdateTransformAndBounds

// @f4 0x141b99a20  gamebryo/corelibs/nimain/NiNode.cpp:503
namespace ns_NiNode_UpdateTransforms {
void NiAVObject_UpdateTransforms(void* self);

struct NiAVObject {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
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
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms(void* arg);
};

struct NiNode {
    uint8_t unk00[0x128];
    NiAVObject** m_kChildren_m_pBase;
    uint8_t SetGroup[0x2];
    uint16_t m_kChildren_m_usSize;
};

void NiNode_UpdateTransforms(NiNode* table, void* arData)
{
    NiAVObject_UpdateTransforms(table);

    uint32_t i = 0;
    while (i < table->m_kChildren_m_usSize) {
        NiAVObject* item = table->m_kChildren_m_pBase[i];
        if (item != 0)
            item->UpdateTransforms(arData);
        i++;
    }
}
}   // namespace ns_NiNode_UpdateTransforms

// @f4 0x141b99a90  gamebryo/corelibs/nimain/NiNode.cpp:789
namespace ns_NiNode_OnVisible {
// Culls a node's children when it becomes visible: when its world bound has a radius or flag bit 11 is set, each
// child present is culled with the same process.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Layout after CommonLibF4 NiBound.h.
class NiBound
{
public:
    float center[3];
    union
    {
        float fRadius;
        int32_t iRadius;
    };
};

class NiAVObject
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    void Cull(NiCullingProcess& process);

    unsigned char unknown000[0xB0];
    NiBound worldBound;                  // src: CommonLibF4 NiAVObject.h
    unsigned char unknown0C0[0x48];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

// src: RTTI (NiNode); m_children after F4SE NiNodes.h.
class NiNode : public NiAVObject
{
public:
    void OnVisible(NiCullingProcess& process);

    unsigned char unknown110[0x10];
    NiTArray<NiAVObject*> m_children;
};

void NiNode::OnVisible(NiCullingProcess& kCuller)
{
    if (worldBound.iRadius != 0 || TestFlag(11))
    {
        uint32_t count = m_children.m_emptyRunStart;
        for (uint32_t i = 0; i < count; ++i)
        {
            NiAVObject* child = m_children.m_data[i];
            if (child)
                child->Cull(kCuller);
        }
    }
}
}   // namespace ns_NiNode_OnVisible

// @f4 0x141b99b10  gamebryo/corelibs/nimain/NiNode.cpp:256
namespace ns_NiNode_SameTopology {
struct SceneNode;
struct SceneType;

struct SceneDispatch
{
    void* destroy;
    void* release;
    const SceneType* (*getType)(const SceneNode*);
    void* castToObject;
    const SceneNode* (*asNode)(const SceneNode*);
};

struct SceneNode
{
    const SceneDispatch* dispatch;
    unsigned char objectState[0x120];
    SceneNode** children;
    uint16_t childCapacity;
    uint16_t childCount;

    bool NiNode_SameTopology(const SceneNode* other) const;
};

bool SceneNode::NiNode_SameTopology(const SceneNode* pkObj1) const
{
    if (this == pkObj1)
        return true;

    const SceneType* otherType = pkObj1->dispatch->getType(pkObj1);
    if (dispatch->getType(this) != otherType)
        return false;

    const SceneNode* node = dispatch->asNode(this);
    if (node)
    {
        const uint32_t count = node->childCount;
        if (count != pkObj1->childCount)
            return false;

        for (uint32_t index = 0; index < count; ++index)
        {
            const SceneNode* child = node->children[index];
            const SceneNode* otherChild = pkObj1->children[index];
            if (child)
            {
                if (!otherChild || !child->NiNode_SameTopology(otherChild))
                    return false;
            }
            else if (otherChild)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_NiNode_SameTopology

// @f4 0x141b99c00  gamebryo/corelibs/nimain/NiNode.cpp:722
namespace ns_NiNode_SetSelectiveUpdateFlags {
class NiTimeController;


// src: PC_PDB_2019 (class name)
template <class T, class OWNER>
class NiTFlags {
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal) {
            m_uFlags |= uMask;
        } else {
            m_uFlags &= ~uMask;
        }
    }

    T m_uFlags;
};

// src: PC_PDB_2019 (class name).  Reasoned: SetSelectiveUpdateFlags is virtual slot 47.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);

    enum {
        SELECTIVE_UPDATE_MASK = 0x02,
        SELECTIVE_XFORMS_MASK = 0x04,
        SELECTIVE_RIGID_MASK = 0x10,
        SELECTIVE_PROP_CONTROLLER_MASK = 0x80
    };

    bool GetSelectivePropertyController() const { return (m_uFlags.m_uFlags >> 7) & 1; }
    void SetSelectiveUpdate(bool bUpdate) { m_uFlags.SetBit(bUpdate, SELECTIVE_UPDATE_MASK); }
    void SetSelectiveUpdateTransforms(bool bUpdate) { m_uFlags.SetBit(bUpdate, SELECTIVE_XFORMS_MASK); }
    void SetSelectiveUpdateRigid(bool bRigid) { m_uFlags.SetBit(bRigid, SELECTIVE_RIGID_MASK); }

    uint8_t unk08[0x18 - 0x08];
    NiPointer<NiTimeController> m_spControllers;
    uint8_t unk20[0x108 - 0x20];
    NiTFlags<uint64_t, NiAVObject> m_uFlags;

protected:
    bool HasTransformController() const;
};


// src: PC_PDB_2019 (class and member names)
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (class and member names)
class NiNode : public NiAVObject {
public:
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);

    uint8_t unk110[0x120 - 0x110];
    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > m_kChildren;
};

// src: PC_PDB_2019 0x141b99c00
void NiNode::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    const bool bTransformController = HasTransformController();
    if (!bSelectiveUpdateTransforms && (bTransformController || GetSelectivePropertyController())) {
        bSelectiveUpdateTransforms = true;
    }
    bSelectiveUpdate = bSelectiveUpdateTransforms;

    bool bSelUpdate = bSelectiveUpdateTransforms;
    bool bRigidChildren = false;
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++) {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild) {
            bool bSelectiveUpdateTemp = false;
            bool bRigidTemp = true;
            pkChild->SetSelectiveUpdateFlags(bSelectiveUpdateTemp, bSelectiveUpdateTransforms, bRigidTemp);
            bSelUpdate |= bSelectiveUpdateTemp;
            bRigidChildren &= bRigidTemp;
        }
    }

    const bool bUpdate = bSelUpdate || m_spControllers;
    SetSelectiveUpdate(bUpdate);
    SetSelectiveUpdateTransforms(bSelectiveUpdateTransforms);
    SetSelectiveUpdateRigid(bRigidChildren);
    if (bTransformController) {
        bRigidChildren = false;
    }
    bSelectiveUpdate = bUpdate;
    bRigid = bRigidChildren;
}
}   // namespace ns_NiNode_SetSelectiveUpdateFlags

// @f4 0x141b99d30  gamebryo/corelibs/nimain/NiNode.cpp:869
namespace ns_NiNode_ProcessClone {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint64_t key;       // 0x00
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct NiCloningProcess
{
    uint8_t unk00[0xc];
    uint32_t m_kCloneMap_uiSize;         // 0x0c
    uint8_t unk10[0x8];
    TableBucket* m_kCloneMap_pTerminator;      // 0x18
    uint8_t unk20[0x8];
    TableBucket* m_kCloneMap_pTable;  // 0x28
};

class Child
{
public:
    virtual void unk00();
};

// A node that visits its children after a table lookup.
struct NiNode
{
    uint8_t unk00[0x128];
    Child** m_kChildren_m_pBase;   // 0x128
    uint8_t unk130[2];
    uint16_t m_kChildren_m_usSize;          // 0x132
};

void NiAVObject_ProcessClone(NiNode* parent, NiCloningProcess* table);
void BSCRC32_GenerateCRC_uint64(uint32_t*,const void*,uint32_t);

void NiNode_ProcessClone(NiNode* parent, NiCloningProcess* kCloning)
{
    NiAVObject_ProcessClone(parent, kCloning);

    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, (const void*)((uint64_t)parent), 0);

    TableBucket* found = nullptr;
    if (kCloning->m_kCloneMap_pTable != nullptr)
    {
        TableBucket* bucket = &kCloning->m_kCloneMap_pTable[hash & (kCloning->m_kCloneMap_uiSize - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == (uint64_t)parent)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != kCloning->m_kCloneMap_pTerminator);
        }
    }

    for (uint32_t i = 0; i < parent->m_kChildren_m_usSize; i++)
    {
        Child* child = parent->m_kChildren_m_pBase[i];
        if (child)
            ((void (*)(Child*, NiCloningProcess*))(*(void***)child)[0x100 / 8])(child, kCloning);
    }
}
}   // namespace ns_NiNode_ProcessClone

// @f4 0x141b99df0  gamebryo/corelibs/nimain/NiNode.cpp:1046
namespace ns_NiNode_AttachProperty {
struct SceneObject;
struct SceneVisitContext;

struct SceneDispatch
{
    void (*otherOperations[42])();
    void (*visit)(SceneObject* object, SceneVisitContext* context);
};

struct SceneObject
{
    const SceneDispatch* dispatch;
};

struct BGSDecalNode
{
    std::aligned_storage<0x128, 8>::type nodeState;
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childSlots;
};

void NiNode_AttachProperty(BGSDecalNode* node, SceneVisitContext* apProp)
{
    const uint32_t childSlots = node->childSlots;
    if (childSlots)
    {
        size_t remaining = childSlots;
        size_t index = 0;
        do
        {
            SceneObject* child = node->children[index];
            if (child)
            {
                child->dispatch->visit(child, apProp);
            }
            ++index;
        } while (--remaining);
    }
}
}   // namespace ns_NiNode_AttachProperty

// @f4 0x141b99e70  gamebryo/corelibs/nimain/NiTArray.inl:19

NiPointer<NiAVObject>* NiTNewInterface_NiPointer_NiAVObject_Allocate(unsigned int count);

template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned int capacity, unsigned int growth);
    virtual ~NiTArray();

private:
    T* data;
    unsigned short capacity;
    unsigned short size;
    unsigned short occupied;
    unsigned short growth;
};

// src: RTTI vtable and New Vegas array constructor.
template <class T, class Allocator>
NiTArray<T, Allocator>::NiTArray(unsigned int initialCapacity, unsigned int growBy)
{
    capacity = static_cast<unsigned short>(initialCapacity);
    growth = static_cast<unsigned short>(growBy);
    size = 0;
    occupied = 0;
    if (capacity)
        data = NiTNewInterface_NiPointer_NiAVObject_Allocate(capacity);
    else
        data = 0;
}

template NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::NiTArray(unsigned int, unsigned int);

// @f4 0x141b99ec0  gamebryo/corelibs/nimain/NiTArray.inl:464
namespace ns_NiTObjectArray_NiPointer_NiAVObject_ctor {
// src: New Vegas reference; FO4 target uses its address-specific name.
extern void* NiTArray_vftable_NiAVObject_NiTNewInterface[];
extern void* NiTObjectArray_NiPointer_NiAVObject_vftable[];
extern void** NiTNewInterface_NiPointer_NiAVObject_Allocate(unsigned int);
struct ObjectArray {
 void* vtable; void** data; unsigned short capacity, size, count, growth;
 ObjectArray* NiTObjectArray_NiPointer_NiAVObject_ctor(unsigned int maxSize, unsigned int growBy);
};
ObjectArray* ObjectArray::NiTObjectArray_NiPointer_NiAVObject_ctor(unsigned int uiMaxSize, unsigned int uiGrowBy) {
 vtable=NiTArray_vftable_NiAVObject_NiTNewInterface;
 capacity=(unsigned short)uiMaxSize; growth=(unsigned short)uiGrowBy; size=0; count=0;
 if(capacity>0) data=NiTNewInterface_NiPointer_NiAVObject_Allocate(capacity); else data=0;
 vtable=NiTObjectArray_NiPointer_NiAVObject_vftable;
 return this;
}
}   // namespace ns_NiTObjectArray_NiPointer_NiAVObject_ctor

// @f4 0x141b99f60
namespace ns_NiTArray_scalar_deleting_dtor_NiAVObject_NiTNewInterface {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_vftable_NiAVObject_NiTNewInterface[];
void NiTNewInterface_NiPointer_NiAVObject_Deallocate(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTArray_scalar_deleting_dtor_NiAVObject_NiTNewInterface(void** self, uint32_t flags) {
    self[0] = NiTArray_vftable_NiAVObject_NiTNewInterface;
    NiTNewInterface_NiPointer_NiAVObject_Deallocate(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiAVObject_NiTNewInterface

// @f4 0x141b99fd0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_vftable_NiAVObject_NiTNewInterface[];
void NiTNewInterface_NiPointer_NiAVObject_Deallocate(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTObjectArray_NiPointer_NiAVObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_vftable_NiAVObject_NiTNewInterface;
    NiTNewInterface_NiPointer_NiAVObject_Deallocate(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141b9a040
namespace ns_NiNode_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


// src: RTTI

// src: RTTI

// src: RTTI
template <class T, class Allocator>
class NiTArray
{
public:
    // Only installs the vtable.
    NiTArray() {}
    virtual void unk00();

    void* data; // 0x08
    uint64_t unk10;
};

void NiTNewInterface_NiPointer_NiAVObject_Deallocate(void* block); // frees array storage

// src: RTTI
class NiNode
{
public:
    // Only installs the vtable: the base class is constructed and destroyed by address.
    NiNode() {}
    virtual void unk00();

    void  DetachAllChildren();
    void  NiAVObject_dtor(); // base class destructor
    uint8_t unk08[0x118];
};

// NiNode with its child array, kept apart so that each vtable can be installed separately.
struct NiNodeLayout : NiNode
{
    void* NiNode_scalar_deleting_dtor(uint32_t flags);

    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > children; // 0x120
};

// The deleting destructor, written out by hand.
void* NiNodeLayout::NiNode_scalar_deleting_dtor(uint32_t flags)
{
    this->NiNode::NiNode();
    DetachAllChildren();
    void* storage = children.data;
    children.NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::NiTArray();
    NiTNewInterface_NiPointer_NiAVObject_Deallocate(storage);
    NiAVObject_dtor();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, true);
    }
    return this;
}
}   // namespace ns_NiNode_scalar_deleting_dtor

// @f4 0x141b9a0d0  gamebryo/corelibs/nimain/NiTArray.inl:203
namespace ns_NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_Add {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_SetSize_NiAVObject_NiTNewInterface(unsigned int capacity);
    void NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(unsigned int index, char*& element);
    unsigned int NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_Add(char*& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_Add(char*& element)
{
    unsigned int index = size;
    if (index >= capacity)
        NiTArray_SetSize_NiAVObject_NiTNewInterface(index + growth);
    NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(index, element);
    return index;
}
}   // namespace ns_NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_Add

// @f4 0x141b9a120  gamebryo/corelibs/nimain/NiTArray.inl:209
namespace ns_NiTArray_AddFirstEmpty_NiAVObject {




// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x141b9a120
template <>
unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::AddFirstEmpty(const NiPointer<NiAVObject>& element)
{
    if (element == NiPointer<NiAVObject>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiAVObject>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace ns_NiTArray_AddFirstEmpty_NiAVObject

// @f4 0x141b9a200  gamebryo/corelibs/nimain/NiNode.h:37
namespace ns_NiNode_GetRTTI {
class NiRTTI;
extern char NiNode_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NiNode_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NiNode_GetRTTI() const
{
    return &NiNode_ms_RTTI;
}
}   // namespace ns_NiNode_GetRTTI

// @f4 0x141b9a210  gamebryo/corelibs/nimain/NiAVObject.inl:74
namespace ns_NiAVObject_GetSelectiveUpdateTransformsOverride {
// An object with packed flags at +0x108.  src: reasoned name
struct NiAVObject {
    char unknown000[0x108];
    uint64_t m_uFlags;

    uint32_t NiAVObject_GetSelectiveUpdateTransformsOverride() const;
};

// The 1-bit field at bit 7.
uint32_t NiAVObject::NiAVObject_GetSelectiveUpdateTransformsOverride() const
{
    return (m_uFlags >> 7) & 1;
}
}   // namespace ns_NiAVObject_GetSelectiveUpdateTransformsOverride

// @f4 0x141b9a220  gamebryo/corelibs/nimain/NiTArray.inl:274
namespace ns_NiTArray_InsertAt {

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }

    T* m_pObject;
};


template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int uiMaxSize);
    void SetAt(unsigned int uiIndex, const T& element);
    unsigned int InsertAt(unsigned int uiIndex, const T& element);

    T* m_pBase;                  // 0x08
    unsigned short m_usMaxSize;  // 0x10
    unsigned short m_usSize;     // 0x12
    unsigned short m_usESize;    // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

typedef NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > NiAVObjectArray;

// src: PC_PDB_2019 0x141b9a220
template <>
unsigned int NiAVObjectArray::InsertAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element)
{
    if (element == NiPointer<NiAVObject>(0))
        return 0xffffffff;

    unsigned int uiSize = m_usSize;
    for (unsigned int t = uiSize; t > uiIndex; t--) {
        // Q14: the moved element is held through a raw pointer and an uncounted holder, so the release does not reload it.
        NiAVObject* pObject = m_pBase[t - 1].m_pObject;
        if (pObject)
            pObject->IncRefCount();
        NiAVObject* pHeld = pObject;
        if (t == uiSize && t >= m_usMaxSize)
            SetSize(t + m_usGrowBy);
        SetAt(t, reinterpret_cast<const NiPointer<NiAVObject>&>(pHeld));
        if (pObject)
            pObject->DecRefCount();
    }

    if (uiIndex >= m_usMaxSize)
        SetSize(uiIndex + m_usGrowBy);
    SetAt(uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_InsertAt

// @f4 0x141b9a330  gamebryo/corelibs/nimain/NiTArray.inl:362
// Reference-counted base object; slot 1 of its vtable is the self-delete entry.
struct UnkRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;      // 0x08

    bool DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count == 0;
    }
};

// Pointer array with a 16-bit element count.
struct UnkPointerArray {
    uint64_t unk00;         // 0x00
    UnkRefObject** data;    // 0x08
    uint16_t capacity;      // 0x10
    uint16_t size;          // 0x12
    uint16_t growBy;        // 0x14
};

// NiTArray_RemoveAll_NiAVObject_NiTNewInterface: releases every element, then marks the array empty.
void NiTArray_RemoveAll_NiAVObject_NiTNewInterface(UnkPointerArray* self) {
    for (uint16_t i = 0; i < self->size; ++i) {
        UnkRefObject* item = self->data[i];
        if (item) {
            self->data[i] = 0;
            if (item->DecRefCount())
                item->DeleteThis();
        }
    }
    self->size = 0;
    self->growBy = 0;
}

// @f4 0x141b9a390  gamebryo/corelibs/nimain/NiTArray.inl:298
namespace ns_NiTArray_RemoveAt_NiAVObject_NiTNewInterface {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long refCount; // 0x08
};

class NiAVObject : public NiRefObject
{
};

class NiPointer
{
public:
    NiPointer() throw() : object(0) {}

    NiPointer(NiAVObject* p) throw() : object(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    NiPointer(const NiPointer& other) throw()
    {
        object = other.object;
        NiAVObject* p = other.object;
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
    }

    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        object = other.object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        return *this;
    }

    void Reset() throw()
    {
        NiAVObject* p = object;
        if (p)
        {
            object = 0;
            p->DecRefCount();
        }
    }

    NiAVObject* object;
};

class NiTArrayAV
{
public:
    NiPointer NiTArray_RemoveAt_NiAVObject_NiTNewInterface(uint32_t index) throw();

    void* vtable;        // 0x00
    NiPointer* base;     // 0x08
    uint16_t maxSize;    // 0x10
    uint16_t size;       // 0x12
    uint16_t usedSize;   // 0x14
    uint16_t growBy;     // 0x16
};

NiPointer NiTArrayAV::NiTArray_RemoveAt_NiAVObject_NiTNewInterface(uint32_t uiIndex) throw()
{
    if (uiIndex >= size)
        return NiPointer();

    NiPointer element = base[uiIndex];
    base[uiIndex].Reset();
    if (element.object)
        --usedSize;

    uint32_t last = (uint16_t)(size - 1);
    if (uiIndex == last)
        size = (uint16_t)last;

    return element;
}
}   // namespace ns_NiTArray_RemoveAt_NiAVObject_NiTNewInterface

// @f4 0x141b9a460  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt {


template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int NiTArray_local_static_guard_NiAVObject_NiTNewInterface;
    extern NiPointer<NiAVObject> NiTArray_tcmp_NiAVObject_NiTNewInterface;
    void atexit_NiTArray_tcmp_NiAVObject_NiTNewInterface();
    int atexit_atonexit(void (*)());
}

template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiAVObject>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element);
};

// src: PC_PDB_2019 0x141b9a460
void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::SetAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element)
{
    if (!(NiTArray_local_static_guard_NiAVObject_NiTNewInterface & 1)) {
        NiTArray_local_static_guard_NiAVObject_NiTNewInterface |= 1;
        NiTArray_tcmp_NiAVObject_NiTNewInterface.m_pObject = 0;
        atexit_atonexit(atexit_NiTArray_tcmp_NiAVObject_NiTNewInterface);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != NiTArray_tcmp_NiAVObject_NiTNewInterface)
            ++m_usESize;
    } else if (element != NiTArray_tcmp_NiAVObject_NiTNewInterface) {
        if (m_pBase[uiIndex] == NiTArray_tcmp_NiAVObject_NiTNewInterface)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != NiTArray_tcmp_NiAVObject_NiTNewInterface) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace ns_NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt

// @f4 0x141b9a530  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_SetAtGrow_NiAVObject_NiTNewInterface {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_SetSize_NiAVObject_NiTNewInterface(unsigned int capacity);
    void NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(unsigned int index, char* const& element);
    unsigned int NiTArray_SetAtGrow_NiAVObject_NiTNewInterface(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_SetAtGrow_NiAVObject_NiTNewInterface(unsigned int uiIndex, char* const& element)
{
    if (uiIndex >= capacity)
        NiTArray_SetSize_NiAVObject_NiTNewInterface(uiIndex + growth);
    NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_SetAtGrow_NiAVObject_NiTNewInterface

// @f4 0x141b9a580  gamebryo/corelibs/nimain/NiAVObject.inl:407
// NiAVObject_UpdateObjectControllers: when the update context has bit 0 set, passes it to every controller in the
// object's controller chain (slot 42).

struct UpdateContext
{
    unsigned char pad00[0x10];
    unsigned char flags;
};

class ChainedController
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Update(UpdateContext* a_context);

    unsigned char pad08[0x38];
    ChainedController* next;
};

struct ControlledObject
{
    void NiAVObject_UpdateObjectControllers(UpdateContext* a_context);

    unsigned char pad00[0x18];
    ChainedController* controllers;
};

void ControlledObject::NiAVObject_UpdateObjectControllers(UpdateContext* a_context)
{
    if (a_context->flags & 1) {
        for (ChainedController* controller = controllers; controller; controller = controller->next) {
            controller->Update(a_context);
        }
    }
}

// @f4 0x142aeea10  gamebryo/corelibs/nimain/NiNode.cpp:31
namespace ns_init_NiNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiNode_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiNode type by name.  src: STRING "NiNode"
void init_NiNode_ms_RTTI()
{
    NiRTTI_ctor(&NiNode_ms_RTTI, "NiNode", &NiAVObject_ms_RTTI);
}
}   // namespace ns_init_NiNode_ms_RTTI

// @f4 0x142bfdfb0
namespace ns_atexit_NiTArray_tcmp_NiAVObject_NiTNewInterface {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* NiTArray_tcmp_NiAVObject_NiTNewInterface;

void atexit_NiTArray_tcmp_NiAVObject_NiTNewInterface()
{
    NiRefObject* object = NiTArray_tcmp_NiAVObject_NiTNewInterface;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiTArray_tcmp_NiAVObject_NiTNewInterface
