// Functions of gamebryo/corelibs/nianimation/NiVisController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <float.h>

// @f4 0x141c25d40  gamebryo/corelibs/nianimation/NiVisController.cpp:70
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiVisController_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBoolInterpController_ctor(void* mem);
void NiBoolInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~Tls() {
        etMemContextS = prev;
    }
};

struct Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (obj) {
        NiBoolInterpController_ctor(obj);
        obj->vtbl = NiVisController_vftable;
    } else {
        obj = 0;
    }
    NiBoolInterpController_CopyMembers(self, obj, arg);
    return obj;
}

// @f4 0x141c25e20  gamebryo/corelibs/nianimation/NiVisController.cpp:85
void NiBoolInterpController_LoadBinary();

void NiVisController_LoadBinary(void)
{
    NiBoolInterpController_LoadBinary();
    return;
}

// @f4 0x141c25e30  gamebryo/corelibs/nianimation/NiVisController.cpp:90
void NiBoolInterpController_LinkObject();

void NiVisController_LinkObject(void)
{
    NiBoolInterpController_LinkObject();
    return;
}

// @f4 0x141c25e40  gamebryo/corelibs/nianimation/NiVisController.cpp:95
void NiBoolInterpController_RegisterStreamables();

void NiVisController_RegisterStreamables(void)
{
    NiBoolInterpController_RegisterStreamables();
    return;
}

// @f4 0x141c25e50  gamebryo/corelibs/nianimation/NiVisController.cpp:100
void NiBoolInterpController_SaveBinary();

void NiVisController_SaveBinary(void)
{
    NiBoolInterpController_SaveBinary();
    return;
}

// @f4 0x141c25e60  gamebryo/corelibs/nianimation/NiVisController.cpp:105
void NiBoolInterpController_IsEqual();

void NiVisController_IsEqual(void)
{
    NiBoolInterpController_IsEqual();
    return;
}

// @f4 0x141c25e70  gamebryo/corelibs/nianimation/NiVisController.cpp:82
namespace ns_NiVisController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* NiVisController_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiBoolInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct CreatedObj {
    void* vtbl;
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and initializes a NiVisController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiVisController()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiBoolInterpController_ctor(obj);
        obj->vtbl = NiVisController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_NiVisController_CreateObject

// @f4 0x141c25f20  gamebryo/corelibs/nianimation/NiVisController.cpp:27
namespace ns_NiVisController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiVisController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiVisController_ctor();
};
// Base class constructor.
void NiBoolInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiVisController_ctor()
{
    NiBoolInterpController_ctor(this);
    vftable = NiVisController_vftable;
    return this;
}
}   // namespace ns_NiVisController_ctor

// @f4 0x141c25f50  gamebryo/corelibs/nianimation/NiVisController.cpp:41
// src: Gamebryo (NiAVObject: slot 45 SetAppCulled; the flags word at +0x108, bit 0 app-culled)
class NiVisTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45(bool culled);

    uint8_t unk008[0x100];
    uint64_t flags;   // 108
};

// src: Gamebryo (NiInterpolator: slot 45 Update for a bool, slot 57 IsBoolValueSupported)
class NiVisInterpolator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual bool v45(float time, NiVisTarget* target, bool* value);
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual bool v57();
};

// src: reasoned layout from this function: the update data (the time first, flags at +0x10)
struct NiVisUpdateData {
    float time;          // 00
    uint8_t unk04[0xc];
    uint32_t flags;      // 10 (bit 18: something became visible)
};

// src: RTTI (.?AVNiVisController@@, an NiTimeController); the fields this function uses
struct NiVisControllerView {
    uint8_t unk00[0x10];
    uint16_t flags;                   // 10 (bit 5: use the fixed time)
    uint8_t unk12[0x1e];
    float lastTime;                   // 30
    uint8_t unk34[4];
    NiVisTarget* target;              // 38
    uint8_t unk40[8];
    NiVisInterpolator* interpolator;  // 48

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

extern float NiInterpController_INVALID_TIME;   // the fixed time
bool NiTimeController_DontDoUpdate(NiVisControllerView* controller, float time);   // NiTimeController::DontDoUpdate

// src: RTTI (slot 42 of NiVisController's vtable) and Gamebryo (Update): shows or hides the target from the
// interpolator's value and flags the update data when a hidden target became visible.
void Update(NiVisControllerView* controller, NiVisUpdateData& data)
{
    if (controller->TestFlag(5)) {
        controller->lastTime = NiInterpController_INVALID_TIME;
    } else if (NiTimeController_DontDoUpdate(controller, data.time)) {
        if (!controller->interpolator || !controller->interpolator->v57()) {
            return;
        }
    }
    if (controller->interpolator) {
        bool visible;
        if (controller->interpolator->v45(controller->lastTime, controller->target, &visible)) {
            NiVisTarget* target = controller->target;
            bool wasCulled = target->flags & 1;
            target->v45(!visible);
            if (wasCulled && visible) {
                data.flags |= 0x40000;
            }
        }
    }
}

// @f4 0x141c26010  gamebryo/corelibs/nianimation/NiVisController.cpp:31
// addr: 0x141c26010
// src: reasoned from listing: virtual slot-2 getter, linked-list walk to a static sentinel

struct ChainNode
{
    void*                field0;   // +0x00
    ChainNode*  next;     // +0x08
};

extern ChainNode NiAVObject_ms_RTTI;

struct QueryObj
{
    virtual void vf0();
    virtual void vf1();
    virtual ChainNode* getNode();
};

bool NiVisController_InterpTargetIsCorrectType(void* unused, QueryObj* p)
{
    if (!p)
        return false;
    ChainNode* cur = p->getNode();
    if (!cur)
        return false;
    do
    {
        if (cur == &NiAVObject_ms_RTTI)
            return true;
        cur = cur->next;
    } while (cur);
    return false;
}

// @f4 0x141c26060  gamebryo/corelibs/nianimation/NiVisController.cpp:36
struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint8_t flag;
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Target* target;
};

void NiVisController_GetTargetBoolValue(const Node* node, uint8_t* out)
{
    *out = ~node->target->flag & 1;
}

// @f4 0x141c26080  gamebryo/corelibs/nianimation/NiVisController.cpp:82
void NiVisController_CreateObject();

void CreateNS_NiVisController_Create(void)
{
    NiVisController_CreateObject();
    return;
}

// @f4 0x141c26090
namespace ns_NiBoolInterpController_dtor {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void NiTimeController_dtor(void* apThis);

void NiBoolInterpController_dtor(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	NiTimeController_dtor(apThis);
}
}   // namespace ns_NiBoolInterpController_dtor

// @f4 0x141c260c0
namespace ns_NiVisController_dtor {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void NiTimeController_dtor(void* apThis);

void NiVisController_dtor(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	NiTimeController_dtor(apThis);
}
}   // namespace ns_NiVisController_dtor

// @f4 0x141c260f0
namespace ns_NiVisController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiVisController@@); the reference it holds at +0x48
struct NiVisControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiRefObject* member;  // 48
};

// src: RTTI (slot 0 of NiVisController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiVisControllerDtorView* object, unsigned int flags)
{
    NiRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiTimeController_dtor(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiVisController_scalar_deleting_dtor

// @f4 0x141c26160  gamebryo/corelibs/nianimation/NiVisController.h:22
namespace ns_NiVisController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiVisController_ms_RTTI;

class NiVisController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiVisController::GetRTTI() const
{
    return &NiVisController_ms_RTTI;
}
}   // namespace ns_NiVisController_GetRTTI

// @f4 0x142af0c50  gamebryo/corelibs/nianimation/NiVisController.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiVisController_ms_RTTI;
extern TypeInfo NiBoolInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiVisController type by name.  src: STRING "NiVisController"
void init_NiVisController_ms_RTTI()
{
    NiRTTI_ctor(&NiVisController_ms_RTTI, "NiVisController", &NiBoolInterpController_ms_RTTI);
}
