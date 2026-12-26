// src/f4staging/f4blk_141450000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1414520a0
namespace f4m_1414520a0 {
typedef uint64_t vfunc_t(...);

int BSsprintf(char *, unsigned __int64, char const *, ...);
void FUN_1414520a0(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, float a5);

extern uint8_t DAT_142d8dfc8;
extern uint8_t * DAT_145b5be58;
extern uint8_t * DAT_145edb528;
void FUN_140024120();

void FUN_14010a0a0();
uint8_t * FUN_140516d70(uint8_t *, char *);
uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);

void FUN_141c91e10(uint8_t *);
uint32_t FUN_141c92180(char *);
uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);

void FUN_1414520a0(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, float a5)
{
    uint32_t SVar1;
    char *v2;
    uint8_t *v3;
    char *v4;
    struct { uint8_t **f0; char *f1; } m_s428;
    uint8_t s418[16];
    char s408 [1024];

    v2 = ((char *)(((BSFixedString *)(a4))->QString()));
    FUN_140024120();
    v3 = FUN_140516d70((uint8_t *)DAT_145edb528,v2);
    if (v3 == (uint8_t *)0x0) {
        v2 = ((char *)(((BSFixedString *)(a4))->QString()));
        FUN_14010a0a0();
        v3 = FUN_140516d70((uint8_t *)DAT_145b5be58,v2);
        if (v3 == (uint8_t *)0x0) {
            v2 = ((char *)(((BSFixedString *)(a4))->QString()));
            v4 = "INI setting \"%s\" does not exist";
            goto LAB_141452153;
        }
    }
    SVar1 = FUN_141c92180(*(char **)(v3 + 0x10));
    if (SVar1 == 5) {
        *(float *)(v3 + 8) = a5;
        FUN_141c91e10(v3);
        return;
    }
    v2 = ((char *)(((BSFixedString *)(a4))->QString()));
    v4 = "INI setting \"%s\" is not a float";
LAB_141452153:
    BSsprintf(s408, 0x400, (char const *)(v4), v2);
    FUN_14270a120((uint8_t *)&m_s428.f0);
    m_s428.f0 = (uint8_t **)(&DAT_142d8dfc8);
    m_s428.f1 = s408;
    FUN_141b41ca0(s418);
    (*(vfunc_t *)(*(vfunc_t **)(*a1 + 0x1e0)))(a1,&m_s428.f0,a2,2);
    FUN_141b41e60(s418);
    FUN_14270a140((uint8_t *)&m_s428.f0);
    return;
}
}   // namespace f4m_1414520a0

// @f4 0x1414521e0
namespace f4m_1414521e0 {
// GameScript::`anonymous namespace'::st_Utility_SetINIInt  // src: PDB 1.10.155
// Sets an int-valued INI setting, or posts a cached error to the VM's logger.

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl<char *>  // src: PDB 1.10.155
//   +0x00 vftable
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

// Setting holds its union value at +8 and its name key at +0x10.  // src: PDB 1.10.155
struct Setting
{
    char reserved[8];
    int value;
    int reserved2;
    const char* pKey;
};

extern const unsigned char DAT_142d8dfc8[];  // CachedErrorMessageImpl<char *> vftable
extern const char DAT_142db2e58[];            // "INI setting \"%s\" does not exist"
extern const char DAT_142db2e98[];            // "INI setting \"%s\" is not an int"
extern void* DAT_145b5be58;                   // INIPrefSettingCollection::pCollection
extern void* DAT_145edb528;                   // INISettingCollection::pCollection

extern "C" {
const char* FUN_141b41fe0(BSFixedString* self);                       // BSFixedString::QString
void FUN_140024120();                                                 // SettingT<INISettingCollection>::InitCollection
void FUN_14010a0a0();                                                 // SettingT<INIPrefSettingCollection>::InitCollection
Setting* FUN_140516d70(void* collection, const char* name);            // SettingCollectionList<Setting>::GetPtr
int FUN_141c92180(const char* key);                                   // Setting::DataType
void FUN_141c91e10(Setting* setting);                                 // SettingHandlerMap::SettingUpdated
int FUN_1400431d0(char* buffer, unsigned int size, const char* format, const char* value); // BSsprintf
void FUN_14270a120(CachedErrorMessage* self);                         // ICachedErrorMessage ctor
void FUN_14270a140(CachedErrorMessage* self);                         // ICachedErrorMessage dtor
void FUN_141b41ca0(BSFixedString* self);                              // BSFixedString ctor
void FUN_141b41e60(BSFixedString* self);                              // BSFixedString dtor
}

void FUN_1414521e0(IVirtualMachine* apVM, unsigned int auiStackID, void*, BSFixedString* arg1, int arg2)
{
    CachedErrorMessage msg;
    char sbuffer[1024];

    const char* name = FUN_141b41fe0(arg1);
    FUN_140024120();
    Setting* setting = FUN_140516d70(DAT_145edb528, name);
    if (setting == nullptr)
    {
        name = FUN_141b41fe0(arg1);
        FUN_14010a0a0();
        setting = FUN_140516d70(DAT_145b5be58, name);
        if (setting == nullptr)
        {
            name = FUN_141b41fe0(arg1);
            FUN_1400431d0(sbuffer, 0x400, DAT_142db2e58, name);
            goto post_error;
        }
    }

    if (FUN_141c92180(setting->pKey) == 3)
    {
        setting->value = arg2;
        FUN_141c91e10(setting);
        return;
    }

    name = FUN_141b41fe0(arg1);
    FUN_1400431d0(sbuffer, 0x400, DAT_142db2e98, name);

post_error:
    FUN_14270a120(&msg);
    msg.vftable = DAT_142d8dfc8;
    msg.Message = sbuffer;
    FUN_141b41ca0(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
        apVM, &msg, auiStackID, 2);

    FUN_141b41e60(&msg.sCachedValue);
    FUN_14270a140(&msg);
}
}   // namespace f4m_1414521e0

// @f4 0x141452460
namespace f4m_141452460 {
extern void* DAT_1459da230;

void FUN_14146d670(void* manager, float amount, int kind, void* target);

// src: reasoned; FUN_14146d670 on the global manager with the amount, kind and target; returns true. Name unknown.
bool FUN_141452460(void* target, int kind, void* unused, float amount)
{
    FUN_14146d670(DAT_1459da230, amount, kind, target);
    return true;
}
}   // namespace f4m_141452460

// @f4 0x141452490
namespace f4m_141452490 {
extern void* DAT_1459da230;

void FUN_14146d9d0(void* manager, float amount, int kind, void* target);

// src: reasoned; FUN_14146d9d0 on the global manager with the amount, kind and target; returns true. Name unknown.
bool FUN_141452490(void* target, int kind, void* unused, float amount)
{
    FUN_14146d9d0(DAT_1459da230, amount, kind, target);
    return true;
}
}   // namespace f4m_141452490

// @f4 0x1414524c0
namespace f4m_1414524c0 {
extern void* DAT_1459da230;

void FUN_14146d820(void* manager, float amount, int kind, void* target);

// src: reasoned; FUN_14146d820 on the global manager with the amount, kind and target; returns true. Name unknown.
bool FUN_1414524c0(void* target, int kind, void* unused, float amount)
{
    FUN_14146d820(DAT_1459da230, amount, kind, target);
    return true;
}
}   // namespace f4m_1414524c0

// @f4 0x1414524f0
namespace f4m_1414524f0 {
extern "C" void FUN_14270a120(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_14270a140(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" const char DAT_142db2ee0[];

struct Cls_1414524f0 {
    uint8_t unk00[0x1e0];
};

struct CachedErrorMessage_1414524f0 {
    void* vftable;
    const char* message;
};

extern "C" bool FUN_1414524f0(Cls_1414524f0* self, uint32_t a)
{
    CachedErrorMessage_1414524f0 msg;
    FUN_14270a120(&msg);
    msg.vftable = &DAT_142d8dce0;
    msg.message = DAT_142db2ee0;
    uint8_t buf[0x10];
    FUN_141b41ca0(buf);
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, CachedErrorMessage_1414524f0*, uint32_t, int)>(vtbl[0x3c])(self, &msg, a, 2);
    FUN_141b41e60(buf);
    FUN_14270a140(&msg);
    return true;
}
}   // namespace f4m_1414524f0

// @f4 0x141452570
namespace f4m_141452570 {
extern "C" void FUN_14270a120(void* self);
extern "C" void FUN_14270a140(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db2f20;

struct CachedErrorMessage_141452570 {
    void* vtable;
    void* unk08;
};

extern "C" void FUN_141452570(void* self, uint32_t code)
{
    CachedErrorMessage_141452570 msg;
    FUN_14270a120(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db2f20;

    uint8_t buffer[0x10];
    FUN_141b41ca0(buffer);

    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(self, &msg, code, 2);

    FUN_141b41e60(buffer);
    FUN_14270a140(&msg);
}
}   // namespace f4m_141452570

// @f4 0x1414525f0
namespace f4m_1414525f0 {
extern "C" void FUN_14270a120(void* self);
extern "C" void FUN_14270a140(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db2f60;

struct CachedErrorMessage_141452570 {
    void* vtable;
    void* unk08;
};

extern "C" void FUN_1414525f0(void* self, uint32_t code)
{
    CachedErrorMessage_141452570 msg;
    FUN_14270a120(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db2f60;

    uint8_t buffer[0x10];
    FUN_141b41ca0(buffer);

    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(self, &msg, code, 2);

    FUN_141b41e60(buffer);
    FUN_14270a140(&msg);
}
}   // namespace f4m_1414525f0

// @f4 0x141452670
namespace f4m_141452670 {
// GameScript::`anonymous namespace'::st_Utility_GetAverageFrameRate  // src: PDB 1.10.155
// Frame-rate capture is not available in this build, so the function posts a cached
// error to the VM's logger and returns zero.

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
//   +0x00 vftable
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

extern const unsigned char DAT_142d8dce0[];  // CachedErrorMessageImpl<const char *> vftable
extern const char DAT_142db2fa0[];           // "GetAverageFrameRate not supported on non-betaversion builds."

extern "C" {
void FUN_14270a120(CachedErrorMessage* self);  // ICachedErrorMessage ctor
void FUN_14270a140(CachedErrorMessage* self);  // ICachedErrorMessage dtor
void FUN_141b41ca0(BSFixedString* self);       // BSFixedString ctor
void FUN_141b41e60(BSFixedString* self);       // BSFixedString dtor
}

// FUN_141452670  // src: PDB 1.10.155
float FUN_141452670(IVirtualMachine* apVM, unsigned int auiStackID, void*)
{
    CachedErrorMessage msg;

    FUN_14270a120(&msg);
    msg.vftable = DAT_142d8dce0;
    msg.Message = DAT_142db2fa0;
    FUN_141b41ca0(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
        apVM, &msg, auiStackID, 2);

    FUN_141b41e60(&msg.sCachedValue);
    FUN_14270a140(&msg);
    return 0.0f;
}
}   // namespace f4m_141452670

// @f4 0x1414526f0
namespace f4m_1414526f0 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dce0;
extern char DAT_142db2fe0;

void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);

// Papyrus native: returns zero after reporting the error message.
float FUN_1414526f0(VirtualMachine* virtualMachine, unsigned int stackId)
{
    CachedErrorMessageImpl errorMessage;
    FUN_14270a120(&errorMessage);
    errorMessage.vtable = &DAT_142d8dce0;
    errorMessage.message = &DAT_142db2fe0;
    FUN_141b41ca0(&errorMessage.name);
    virtualMachine->LogError(&errorMessage, stackId, 2);
    FUN_141b41e60(&errorMessage.name);
    FUN_14270a140(&errorMessage);
    return 0.0f;
}
}   // namespace f4m_1414526f0

// @f4 0x141452770
namespace f4m_141452770 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dce0;
extern char DAT_142db3020;

void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);

// Papyrus native: returns zero after reporting the error message.
float FUN_141452770(VirtualMachine* virtualMachine, unsigned int stackId)
{
    CachedErrorMessageImpl errorMessage;
    FUN_14270a120(&errorMessage);
    errorMessage.vtable = &DAT_142d8dce0;
    errorMessage.message = &DAT_142db3020;
    FUN_141b41ca0(&errorMessage.name);
    virtualMachine->LogError(&errorMessage, stackId, 2);
    FUN_141b41e60(&errorMessage.name);
    FUN_14270a140(&errorMessage);
    return 0.0f;
}
}   // namespace f4m_141452770

// @f4 0x1414527f0
namespace f4m_1414527f0 {
extern "C" void FUN_14270a120(void* self);
extern "C" void FUN_14270a140(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db3060;

struct CachedErrorMessage_141452570 {
    void* vtable;
    void* unk08;
};

extern "C" void FUN_1414527f0(void* self, uint32_t code)
{
    CachedErrorMessage_141452570 msg;
    FUN_14270a120(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db3060;

    uint8_t buffer[0x10];
    FUN_141b41ca0(buffer);

    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(self, &msg, code, 2);

    FUN_141b41e60(buffer);
    FUN_14270a140(&msg);
}
}   // namespace f4m_1414527f0

// @f4 0x141452870
namespace f4m_141452870 {
extern "C" void FUN_14270a120(void* self);
extern "C" void FUN_14270a140(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db30b0;

struct CachedErrorMessage_141452570 {
    void* vtable;
    void* unk08;
};

extern "C" void FUN_141452870(void* self, uint32_t code)
{
    CachedErrorMessage_141452570 msg;
    FUN_14270a120(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db30b0;

    uint8_t buffer[0x10];
    FUN_141b41ca0(buffer);

    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(self, &msg, code, 2);

    FUN_141b41e60(buffer);
    FUN_14270a140(&msg);
}
}   // namespace f4m_141452870

// @f4 0x1414528f0
namespace f4m_1414528f0 {
// GameScript::`anonymous namespace'::st_Utility_GetCurrentMemory  // src: PDB 1.10.155
// Leaves the result empty and posts a cached error to the VM's logger.

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
//   +0x00 vftable
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

extern const unsigned char DAT_142d8dce0[];  // CachedErrorMessageImpl<const char *> vftable
extern const char DAT_142db30f0[];           // "GetCurrentMemory not supported when memory tracking is disabled."

extern "C" {
void FUN_14270a120(CachedErrorMessage* self);  // ICachedErrorMessage ctor
void FUN_14270a140(CachedErrorMessage* self);  // ICachedErrorMessage dtor
void FUN_141b41ca0(BSFixedString* self);       // BSFixedString ctor
void FUN_141b41e60(BSFixedString* self);       // BSFixedString dtor
}

// FUN_1414528f0  // src: PDB 1.10.155
BSFixedString* FUN_1414528f0(BSFixedString* result, IVirtualMachine* apVM, unsigned int auiStackID, void*)
{
    CachedErrorMessage msg;

    FUN_141b41ca0(result);
    FUN_14270a120(&msg);
    msg.vftable = DAT_142d8dce0;
    msg.Message = DAT_142db30f0;
    FUN_141b41ca0(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
        apVM, &msg, auiStackID, 2);

    FUN_141b41e60(&msg.sCachedValue);
    FUN_14270a140(&msg);
    return result;
}
}   // namespace f4m_1414528f0

// @f4 0x141452980
namespace f4m_141452980 {
extern "C" void FUN_14270a120(void* self);
extern "C" void FUN_14270a140(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db3138;

struct CachedErrorMessageImpl_141452980 {
    void* vtable;
    void* unk08;
};

extern "C" int FUN_141452980(void* self, uint32_t id)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    CachedErrorMessageImpl_141452980 msg;
    FUN_14270a120(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db3138;
    uint8_t buf[0x10];
    FUN_141b41ca0(buf);
    void** vtable = *reinterpret_cast<void***>(p);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(p, &msg, id, 2);
    FUN_141b41e60(buf);
    FUN_14270a140(&msg);
    return 0;
}
}   // namespace f4m_141452980

// @f4 0x141452a90
namespace f4m_141452a90 {
extern char DAT_142d8dce0;
extern char DAT_142db31c8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void* FUN_141452a90(void* result, void* vm, uint32_t budgetNumber)
{
    FUN_141b41ca0(result);

    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = &DAT_142db31c8;
    FUN_141b41ca0(&message.cachedMessage);

    void** vmVtable = *(void***)vm;
    typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
    ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
    report(vm, &message, budgetNumber, 2);

    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
    return result;
}
}   // namespace f4m_141452a90

// @f4 0x141452b20
namespace f4m_141452b20 {
// src: reasoned name (from its error string). Script native stub used when memory tracking is disabled: reports
// "OverBudget not supported when memory tracking is disabled." as an error on the calling stack and returns false.

extern const char DAT_142db3208[];   // "OverBudget not supported when memory tracking is disabled."

void FUN_141b41ca0(void* string) throw();   // BSFixedString default constructor

class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(this); }
    ~BSFixedString() throw();

    const char* data;
};

namespace BSScript
{
    namespace Internal
    {
        class CachedErrorMessage;
        void FUN_14270a120(CachedErrorMessage* message) throw();   // CachedErrorMessage()
        void FUN_14270a140(CachedErrorMessage* message) throw();   // ~CachedErrorMessage

        // src: RTTI (BSScript::Internal::CachedErrorMessage)
        class __declspec(novtable) CachedErrorMessage
        {
        public:
            CachedErrorMessage() { FUN_14270a120(this); }
            virtual ~CachedErrorMessage() throw() { FUN_14270a140(this); }
        };

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<const char*>)
        template <class T>
        class CachedErrorMessageImpl : public CachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T value) : value(value) {}

            T value;                  // 08
            BSFixedString message;    // 10
        };
    }

    enum ErrorSeverity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2
    };

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk40();
        virtual void Unk41();
        virtual void Unk42();
        virtual void Unk43();
        virtual void Unk44();
        virtual void Unk45();
        virtual void Unk46();
        virtual void Unk47();
        virtual void Unk48();
        virtual void Unk49();
        virtual void Unk50();
        virtual void Unk51();
        virtual void Unk52();
        virtual void Unk53();
        virtual void Unk54();
        virtual void Unk55();
        virtual void Unk56();
        virtual void Unk57();
        virtual void Unk58();
        virtual void Unk59();
        virtual void TraceStack(const Internal::CachedErrorMessage& message, uint32_t stackID, ErrorSeverity severity);
        void Trace(const Internal::CachedErrorMessage& message, uint32_t stackID, ErrorSeverity severity) throw()
        {
            TraceStack(message, stackID, severity);
        }
    };
}

bool OverBudgetNotSupported(BSScript::IVirtualMachine* vm, uint32_t stackID)
{
    vm->Trace(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142db3208), stackID, BSScript::kError);
    return false;
}
}   // namespace f4m_141452b20

// @f4 0x141452c30
namespace f4m_141452c30 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5,
        kVariable = 6
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void FUN_141451930();
NativeFunction* FUN_141455050(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
extern const void* const DAT_142db3358[];
void FUN_141451a80();
NativeFunction* FUN_141454f70(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141451d10();
extern const void* const DAT_142db3508[];
void DAT_1414540d0();
extern const void* const DAT_142d9df48[];
void DAT_141451e80();
void DAT_141451eb0();
extern const void* const DAT_142db2c68[];
void DAT_1414540f0();
extern const void* const DAT_142d9e2b8[];
void DAT_141454110();
extern const void* const DAT_142db3638[];
void DAT_141454130();
extern const void* const DAT_142da05b8[];
void FUN_141451f60();
extern const void* const DAT_142db3718[];
void FUN_1414520a0();
extern const void* const DAT_142d9d1b8[];
void FUN_1414521e0();
extern const void* const DAT_142d9e1c8[];
void FUN_141452320();
extern const void* const DAT_142db3808[];
void FUN_141452460();
extern const void* const DAT_142d9e4c8[];
extern const void* const DAT_142db38d8[];
void FUN_141452490();
void FUN_1414524c0();
void FUN_1414524f0();
extern const void* const DAT_142db39b8[];
extern const void* const DAT_142db3a78[];
void FUN_141452570();
extern const void* const DAT_142d9a5f8[];
void FUN_1414525f0();
void FUN_141452670();
void FUN_1414526f0();
void FUN_141452770();
void FUN_1414527f0();
NativeFunction* FUN_141455130(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_141452870();
void FUN_1414528f0();
extern const void* const DAT_142d9c548[];
void FUN_141452980();
void FUN_141452a00();
extern const void* const DAT_142db3cc8[];
void FUN_141452a90();
void FUN_141452b20();
void FUN_141452ba0();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, true, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, true, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    FUN_14270da50(function, name, scriptClass, true, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}


inline NativeFunction* ConstructLatentObjectFunction(NativeFunction *function, ObjectFunctionConstructor construct, const char* name,
    const char* scriptClass, NativeCallback callback, VirtualMachine*& machine, const void *dispatch, ScriptType::Kind result)
{
    construct(function, name, scriptClass, callback, machine);
        function->dispatch = dispatch;
        function->returnType = ScriptType(result);
        function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentObjectFunction(ObjectFunctionConstructor construct, const char *name, const char *scriptClass,
    NativeCallback callback, VirtualMachine*& machine, const void *dispatch, ScriptType::Kind result)
{
    NativeFunction *function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructLatentObjectFunction(function, construct, name, scriptClass, callback, machine, dispatch, result) : 0;
}

void FUN_141452c30(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    machine->BindNativeMethod(NewLatentObjectFunction(FUN_141455050, "CallGlobalFunction", "Utility", FUN_141451930, machine, DAT_142db3358, ScriptType::kVariable));
    machine->SetCallableFromTasklets("Utility", "CallGlobalFunction", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_141454f70, "CallGlobalFunctionNoWait", "Utility", FUN_141451a80, machine));
    machine->SetCallableFromTasklets("Utility", "CallGlobalFunctionNoWait", true);
    machine->BindNativeMethod(NewFunction1("GameTimeToString", "Utility", FUN_141451d10, DAT_142db3508, ScriptType::kString, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetCurrentGameTime", "Utility", DAT_1414540d0, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetCurrentRealTime", "Utility", DAT_141451e80, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetCurrentStackID", "Utility", DAT_141451eb0, DAT_142db2c68, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("IsInMenuMode", "Utility", DAT_1414540f0, DAT_142d9e2b8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("RandomInt", "Utility", DAT_141454110, DAT_142db3638, ScriptType::kInteger, ScriptType::kInteger, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction2("RandomFloat", "Utility", DAT_141454130, DAT_142da05b8, ScriptType::kFloat, ScriptType::kFloat, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction2("SetINIBool", "Utility", FUN_141451f60, DAT_142db3718, ScriptType::kNone, ScriptType::kString, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("SetINIFloat", "Utility", FUN_1414520a0, DAT_142d9d1b8, ScriptType::kNone, ScriptType::kString, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction2("SetINIInt", "Utility", FUN_1414521e0, DAT_142d9e1c8, ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction2("SetINIString", "Utility", FUN_141452320, DAT_142db3808, ScriptType::kNone, ScriptType::kString, ScriptType::kString));
    machine->BindNativeMethod(NewLatentFunction1("Wait", "Utility", FUN_141452460, DAT_142d9e4c8, DAT_142db38d8, ScriptType::kNone, ScriptType::kFloat));
    machine->BindNativeMethod(NewLatentFunction1("WaitGameTime", "Utility", FUN_141452490, DAT_142d9e4c8, DAT_142db38d8, ScriptType::kNone, ScriptType::kFloat));
    machine->BindNativeMethod(NewLatentFunction1("WaitMenuMode", "Utility", FUN_1414524c0, DAT_142d9e4c8, DAT_142db38d8, ScriptType::kNone, ScriptType::kFloat));
    machine->BindNativeMethod(NewLatentFunction1("CaptureFrameRate", "Utility", FUN_1414524f0, DAT_142db39b8, DAT_142db3a78, ScriptType::kString, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("StartFrameRateCapture", "Utility", FUN_141452570, DAT_142d9a5f8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("EndFrameRateCapture", "Utility", FUN_1414525f0, DAT_142d9a5f8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("GetAverageFrameRate", "Utility", FUN_141452670, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetMinFrameRate", "Utility", FUN_1414526f0, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetMaxFrameRate", "Utility", FUN_141452770, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewObjectFunction(FUN_141455130, "EnterTestData", "Utility", FUN_1414527f0, machine));
    machine->BindNativeMethod(NewFunction0("PostStartUpTimes", "Utility", FUN_141452870, DAT_142d9a5f8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("GetCurrentMemory", "Utility", FUN_1414528f0, DAT_142d9c548, ScriptType::kString));
    machine->BindNativeMethod(NewFunction0("GetBudgetCount", "Utility", FUN_141452980, DAT_142db2c68, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("GetCurrentBudget", "Utility", FUN_141452a00, DAT_142db3cc8, ScriptType::kString, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("GetBudgetLimit", "Utility", FUN_141452a90, DAT_142db3cc8, ScriptType::kString, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("OverBudget", "Utility", FUN_141452b20, DAT_142db39b8, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("GetBudgetName", "Utility", FUN_141452ba0, DAT_142db3cc8, ScriptType::kString, ScriptType::kInteger));
    context.Leave();
}
}   // namespace f4m_141452c30
