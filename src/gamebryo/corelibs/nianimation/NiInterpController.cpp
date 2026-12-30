// Functions of gamebryo/corelibs/nianimation/NiInterpController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "types/NiExtraDataContainer.h"

// @f4 0x141c1b5f0  gamebryo/corelibs/nianimation/NiInterpController.cpp:126
void NiTimeController_CopyMembers();

void NiInterpController_CopyMembers(void)
{
    NiTimeController_CopyMembers();
    return;
}

// @f4 0x141c1b600  gamebryo/corelibs/nianimation/NiInterpController.cpp:135
void NiTimeController_LoadBinary();

void NiInterpController_LoadBinary(void)
{
    NiTimeController_LoadBinary();
    return;
}

// @f4 0x141c1b610  gamebryo/corelibs/nianimation/NiInterpController.cpp:140
void NiTimeController_LinkObject();

void NiInterpController_LinkObject(void)
{
    NiTimeController_LinkObject();
    return;
}

// @f4 0x141c1b620  gamebryo/corelibs/nianimation/NiInterpController.cpp:145
void NiTimeController_RegisterStreamables();

void NiInterpController_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}

// @f4 0x141c1b630  gamebryo/corelibs/nianimation/NiInterpController.cpp:150
void NiTimeController_SaveBinary();

void NiInterpController_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}

// @f4 0x141c1b640  gamebryo/corelibs/nianimation/NiInterpController.cpp:155
void NiTimeController_IsEqual();

void NiInterpController_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}

// @f4 0x141c1b650  gamebryo/corelibs/nianimation/NiInterpController.cpp:41
namespace ns_NiInterpController_ResetTimeExtrema {
// Resets the controller's key time range to zero, unless a controller manager controls it.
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


// CommonLibF4 NiFlags.h's flag holder, with a bit test of our own.
template <class Integral, class Owner>
class NiTFlags
{
public:
    bool IsSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    Integral flags;
};


// src: RTTI (NiTimeController); fields after CommonLibF4 NiTimeController.h and NiFlags.h; the flag bit as the NIF format
// names it (src: nif.xml (NifTools), TimeControllerFlags: Manager Controlled, bit 5)
class NiTimeController : public NiObject
{
public:
    enum
    {
        kManagerControlled = 5
    };

    NiTFlags<uint16_t, NiTimeController> flags;   // 010
    unsigned char unknown012[0xA];
    float loKeyTime;    // 01C
    float hiKeyTime;    // 020
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiTimeController
{
public:
    void ResetTimeExtrema();
};

void NiInterpController::ResetTimeExtrema()
{
    if (!flags.IsSet(kManagerControlled))
    {
        loKeyTime = 0.0f;
        hiKeyTime = 0.0f;
    }
}
}   // namespace ns_NiInterpController_ResetTimeExtrema

// @f4 0x141c1b670  gamebryo/corelibs/nianimation/NiInterpController.cpp:36
// NiMultiTargetTransformController is not in the shared headers yet;
// declare only what virtual slot 57 needs.
class NiMultiTargetTransformController {
public:
    virtual int NiInterpController_GetCtlrID();
};

// Virtual slot 57: unconditionally reports zero.
int NiMultiTargetTransformController::NiInterpController_GetCtlrID()
{
    return 0;
}

// @f4 0x141c1b680  gamebryo/corelibs/nianimation/NiInterpController.cpp:54
namespace ns_NiInterpController_GuaranteeTimeRange {
class NiNode;
class BSGeometry;
class NiTimeController;

// Run-time type information: a name and the base class's record.  src: PC_PDB_2019 (class and member names)
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PC_PDB_2019 (class name).  Reasoned: GetRTTI slot 2, the node and geometry casts at slots 4 and 8.
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class and member names)
inline bool NiIsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
{
    if (!pkObject) {
        return false;
    }
    const NiRTTI* pkObjRTTI = pkObject->GetRTTI();
    while (pkObjRTTI) {
        if (pkObjRTTI == pkRTTI) {
            return true;
        }
        pkObjRTTI = pkObjRTTI->GetBaseRTTI();
    }
    return false;
}


// src: PC_PDB_2019 (class and member names)
class NiObjectNET : public NiObject {
public:
    NiTimeController* GetControllers() const { return m_spControllers; }

    void* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiObjectNET {
};

// src: PC_PDB_2019 (class name)
class NiProperty : public NiObjectNET {
};

// src: PC_PDB_2019 (class and member names)
class NiTimeController : public NiObject {
public:
    NiTimeController* GetNext() const { return m_spNext; }

    uint8_t unk10[0x40 - 0x10];
    NiPointer<NiTimeController> m_spNext;
};

// NiInterpController::ms_RTTI (unnamed data)
extern const NiRTTI NiInterpController_ms_RTTI;

// src: PC_PDB_2019 (class and member names)
class NiInterpController : public NiTimeController {
public:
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
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction60();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);   // slot 61

    static void GuaranteeTimeRange(NiAVObject* pkObject, float fStartTime, float fEndTime);
};

// src: PC_PDB_2019 (class name).  Reasoned: the two property pointers at +0x130.
class BSGeometry : public NiAVObject {
public:
    uint8_t unk28[0x130 - 0x28];
    NiPointer<NiProperty> m_spProperties[2];
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

// src: PC_PDB_2019 (class and member names)
class NiNode : public NiAVObject {
public:
    uint8_t unk28[0x120 - 0x28];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

// src: PC_PDB_2019 0x141c1b680
void NiInterpController::GuaranteeTimeRange(NiAVObject* pkObject, float fStartTime, float fEndTime)
{
    for (NiTimeController* pkControl = pkObject->GetControllers(); pkControl; pkControl = pkControl->GetNext()) {
        NiInterpController* pkInterpCtlr =
            NiIsKindOf(&NiInterpController_ms_RTTI, pkControl) ? static_cast<NiInterpController*>(pkControl) : nullptr;
        if (pkInterpCtlr) {
            pkInterpCtlr->GuaranteeTimeRange(fStartTime, fEndTime);
        }
    }

    BSGeometry* pkGeometry = pkObject->IsGeometry();
    if (pkGeometry) {
        for (int i = 0; i < 2; ++i) {
            NiProperty* pkProperty = pkGeometry->m_spProperties[i];
            if (pkProperty) {
                for (NiTimeController* pkControl = pkProperty->GetControllers(); pkControl;
                     pkControl = pkControl->GetNext()) {
                    NiInterpController* pkInterpCtlr =
                        NiIsKindOf(&NiInterpController_ms_RTTI, pkControl) ? static_cast<NiInterpController*>(pkControl) : nullptr;
                    if (pkInterpCtlr) {
                        pkInterpCtlr->GuaranteeTimeRange(fStartTime, fEndTime);
                    }
                }
            }
        }
    }

    NiNode* pkNode = pkObject->IsNode();
    if (pkNode) {
        for (unsigned int i = 0; i < pkNode->m_kChildren.GetSize(); i++) {
            NiAVObject* pkChild = pkNode->m_kChildren.GetAt(i);
            if (pkChild) {
                GuaranteeTimeRange(pkChild, fStartTime, fEndTime);
            }
        }
    }
}
}   // namespace ns_NiInterpController_GuaranteeTimeRange

// @f4 0x141c1b820  gamebryo/corelibs/nianimation/NiInterpController.cpp:31
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned short u10;
};

extern void* NiInterpController_vftable[];
void NiTimeController_ctor();

Object* NiInterpController_ctor(Object* apThis)
{
	NiTimeController_ctor();
	apThis->pVtable = NiInterpController_vftable;
	apThis->u10 = apThis->u10 & 0xffdf;
	return apThis;
}

// @f4 0x141c1b850
// NiInterpController::`scalar deleting destructor'  // src: RTTI (NiInterpController vtable slot 0)
// Destroys the controller and, when the low flag bit is set, returns its
// memory to the shared memory manager pool.

struct NiInterpController;

void NiTimeController_dtor(NiInterpController* self);
void MemoryManager_UpdateInitState(void* manager, unsigned int* initFence);
void MemoryManager_Deallocate(void* manager, void* block, bool freeMemory);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void* NiInterpController_scalar_deleting_dtor(NiInterpController* self, unsigned int flags)
{
    NiTimeController_dtor(self);

    if ((flags & 1) != 0)
    {
        // The pool must be fully initialized before it can take a block back.
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}

// @f4 0x141c1b8c0  gamebryo/corelibs/nianimation/NiInterpController.h:30
namespace ns_NiInterpController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiInterpController_ms_RTTI;

class NiInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiInterpController::GetRTTI() const
{
    return &NiInterpController_ms_RTTI;
}
}   // namespace ns_NiInterpController_GetRTTI

// @f4 0x141c1b8d0  gamebryo/corelibs/nimain/BSGeometry.h:119
unsigned __int64 BSGeometry_QProperty(const unsigned __int64* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 38];
}

// @f4 0x142af08c0  gamebryo/corelibs/nianimation/NiInterpController.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiInterpController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiInterpController type by name.  src: STRING "NiInterpController"
void init_NiInterpController_ms_RTTI()
{
    NiRTTI_ctor(&NiInterpController_ms_RTTI, "NiInterpController", &NiTimeController_ms_RTTI);
}
