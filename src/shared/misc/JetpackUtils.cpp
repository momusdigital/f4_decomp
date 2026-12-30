// Functions of shared/misc/JetpackUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "types/BGSAction.h"

// @f4 0x1401d4fe0  bsmain/Setting.h:704
namespace ns_JetpackUtils_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int JetpackUtils_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_JetpackUtils_lambda_b4f61d57_operator_call

// @f4 0x1401d5040  bsmain/Setting.h:728
// JetpackUtils_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t JetpackUtils_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::JetpackUtils_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x1401d5080  shared/misc/JetpackUtils.cpp:30
class BGSSoundDescriptorForm;
extern void* JetpackThrustSoundDO_SC_pForm;

void* JetpackUtils_GetJetpackThrustSound()
{
    return JetpackThrustSoundDO_SC_pForm;
}

// @f4 0x1401d5090  shared/misc/JetpackUtils.cpp:34
struct UnknownData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

extern UnknownData* ActionJetpackDO_SC_pForm;

UnknownData* JetpackUtils_GetActionJetpack()
{
    UnknownData* object = ActionJetpackDO_SC_pForm;
    if (object != NULL && object->unknown01a == 6)
        return object;
    return NULL;
}

// @f4 0x1401d50b0  shared/misc/JetpackUtils.cpp:38
namespace ns_JetpackUtils_GetActionPostJetpack {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 6)

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* ActionPostJetpackDO_SC_pForm;

namespace JetpackUtils {

// The default object's form when it is a BGSAction, else null.  src: modding community (Buffout 4 PDB)
BGSAction* GetActionPostJetpack()
{
    TESForm* form = ActionPostJetpackDO_SC_pForm;
    if (form && form->formType == 6) {
        return reinterpret_cast<BGSAction*>(form);
    }
    return 0;
}
}
}   // namespace ns_JetpackUtils_GetActionPostJetpack

// @f4 0x1429b2400  shared/misc/JetpackUtils.cpp:25
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t count, void* data);
int atexit_atonexit(void* destructor);

extern unsigned char ActionJetpackDO_SC[];
extern unsigned char str_The_action_to_get_called_when_an_actor_s[];
extern unsigned char atexit_ActionJetpackDO_SC[];

void init_ActionJetpackDO_SC()
{
    BGSDefaultObject_ctor(ActionJetpackDO_SC, "ActionJetpack_DO", 6, str_The_action_to_get_called_when_an_actor_s);
    atexit_atonexit(atexit_ActionJetpackDO_SC);
}

// @f4 0x1429b2440  shared/misc/JetpackUtils.cpp:26
namespace ns_init_ActionPostJetpackDO_SC {
extern unsigned char ActionPostJetpackDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionPostJetpackDO_SC();

void init_ActionPostJetpackDO_SC()
{
    BGSDefaultObject_ctor(ActionPostJetpackDO_SC, "ActionPostJetpack_DO", 6, "The action to get called after the actor's jumpjets cut out but they are still rising upwards");
    atexit_atonexit(atexit_ActionPostJetpackDO_SC);
}
}   // namespace ns_init_ActionPostJetpackDO_SC

// @f4 0x1429b2480  shared/misc/JetpackUtils.cpp:24
extern unsigned char JetpackThrustSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_JetpackThrustSoundDO_SC();

void init_JetpackThrustSoundDO_SC()
{
    BGSDefaultObject_ctor(JetpackThrustSoundDO_SC, "JetpackThrustSound_DO", 0x84, "Sound played when the power armor jetpack is being fired");
    atexit_atonexit(atexit_JetpackThrustSoundDO_SC);
}

// @f4 0x142b5aab0
namespace ns_atexit_ActionJetpackDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionJetpackDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionJetpackDO_SC() { BGSDefaultObject_dtor(&ActionJetpackDO_SC); }
}   // namespace ns_atexit_ActionJetpackDO_SC

// @f4 0x142b5aac0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionPostJetpackDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionPostJetpackDO_SC() { BGSDefaultObject_dtor(&ActionPostJetpackDO_SC); }

// @f4 0x142b5aad0
namespace ns_atexit_JetpackThrustSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JetpackThrustSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_JetpackThrustSoundDO_SC() { BGSDefaultObject_dtor(&JetpackThrustSoundDO_SC); }
}   // namespace ns_atexit_JetpackThrustSoundDO_SC
