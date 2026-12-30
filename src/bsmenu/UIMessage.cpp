// Functions of bsmenu/UIMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "shared/Member8_Object.h"
#include "BSFixedString.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x142050220  bsmenu/UIMessage.cpp:32
namespace ns_UIMessage_ctor_BSFixedString {
extern "C" void* UIMessage_vftable;
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct UIMessage {
    void* vtable;
    void* Menu_pData;
    uint32_t eType;
};

extern "C" UIMessage* UIMessage_ctor_BSFixedString(UIMessage* self, const void* arMenu, uint32_t aeType)
{
    self->vtable = &UIMessage_vftable;
    BSFixedString_ctor_2(&self->Menu_pData, arMenu);
    self->eType = aeType;
    return self;
}
}   // namespace ns_UIMessage_ctor_BSFixedString

// @f4 0x142050260  bsmenu/UIMessage.cpp:37
namespace ns_UIMessage_dtor {
extern void* UIMessage_vftable[]; // ??_7UIMessage@@6B@

// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

// src: RTTI
class UIMessage
{
public:
    void UIMessage_dtor(); // destructor

    void**        vtable; // 0x00
    BSFixedString menu;   // 0x08
};

void UIMessage::UIMessage_dtor()
{
    vtable = UIMessage_vftable;
    menu.~BSFixedString();
}
}   // namespace ns_UIMessage_dtor

// @f4 0x142050280  bsmenu/UIMessage.cpp:47
struct Object;

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u10;
};

unsigned __int64 BSFixedString_operator_assign(void*);

void UIMessage_SetMenuAndType(Object* apThis, void*, unsigned int auiArg2)
{
	unsigned __int64 r0 = BSFixedString_operator_assign(&apThis->k8);
	unsigned __int64 v0 = r0;
	apThis->u10 = (unsigned int)auiArg2;
}

// @f4 0x1420502b0  bsmenu/UIMessage.cpp:27
namespace ns_UIMessage_ctor {

struct UIMessage
{
	void** pVtable;
	BSFixedString Menu;
	unsigned int eType;
};
extern void* UIMessage_vftable[];
void BSFixedString_ctor(void* apThis);

UIMessage* UIMessage_ctor(UIMessage* apThis)
{
	apThis->pVtable = UIMessage_vftable;
	BSFixedString_ctor(&apThis->Menu);
	apThis->eType = UIMT_COUNT;
	return apThis;
}
}   // namespace ns_UIMessage_ctor

// @f4 0x1420502e0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t UIMessage_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* UIMessage_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = UIMessage_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x142050350  bsmenu/UIMessage.h:47
class UIMessage;

int UIMessage_QData(const UIMessage*)
{
    return 0;
}

// @f4 0x142050360  bsmenu/UIMessage.h:48
class UIMessage;

int UIMessage_QData_2(const UIMessage*)
{
    return 0;
}
