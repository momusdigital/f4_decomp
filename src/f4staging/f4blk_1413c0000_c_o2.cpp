// src/f4staging/f4blk_1413c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <utility>

// @f4 0x1413cc010
namespace f4m_1413cc010 {
void FUN_1413c6040(void* apThis);

void* FUN_1413cc010(void* apThis)
{
	FUN_1413c6040(apThis);
	return apThis;
}
}   // namespace f4m_1413cc010

// @f4 0x1413cc030
namespace f4m_1413cc030 {
void FUN_1413c64a0(void* apThis);

void* FUN_1413cc030(void* apThis)
{
	FUN_1413c64a0(apThis);
	return apThis;
}
}   // namespace f4m_1413cc030

// @f4 0x1413cc050
namespace f4m_1413cc050 {
struct ScriptObjectRef_1413cc050 {
    void* obj;
};

struct HandlePolicy_1413cc050 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413cc050* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413cc050* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413cc050(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x62)
void* UnpackScriptForm_1413cc050(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413cc050(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x62u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x62u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413cc050

// @f4 0x1413cc110
namespace f4m_1413cc110 {
namespace BSScript
{
    class Object
    {
    public:
        uint64_t FUN_1426ec110();  // reads the bound handle under the object's lock
    };

    struct ObjectPointer
    {
        Object* object;
    };

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t type, uint64_t handle);
        virtual bool Unk02();
        virtual bool IsHandleObjectAvailable(uint64_t handle);
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void* GetObjectForHandle(uint32_t type, uint64_t handle);
    };

    class Variable
    {
    public:
        uint32_t FUN_1404de1a0() const;              // raw type
        const ObjectPointer& FUN_1426ef0f0() const;  // bound object (empty pointer when not an object)

        bool IsObject() const { return FUN_1404de1a0() == 1; }
    };
}

extern BSScript::IObjectHandlePolicy* DAT_14671e578;  // the script object handle policy

// Returns the game object of handle type 0x63 bound to a script variable, or null when the variable holds
// no object, its handle is of another type, or the handle's object is not available.
void* FUN_1413cc110(const BSScript::Variable* variable)
{
    BSScript::Object* object = 0;
    bool valid = variable->IsObject();
    if (valid)
    {
        object = variable->FUN_1426ef0f0().object;
        if (!object)
            valid = false;
    }
    if (valid)
    {
        if (DAT_14671e578->HandleIsType(0x63, object->FUN_1426ec110()))
        {
            BSScript::Object* bound = variable->FUN_1426ef0f0().object;
            if (bound)
            {
                uint64_t handle = bound->FUN_1426ec110();
                if (DAT_14671e578->IsHandleObjectAvailable(handle))
                    return DAT_14671e578->GetObjectForHandle(0x63, handle);
            }
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1413cc110

// @f4 0x1413cc1d0
namespace f4m_1413cc1d0 {
struct ScriptObjectRef_1413cc1d0 {
    void* obj;
};

struct HandlePolicy_1413cc1d0 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413cc1d0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413cc1d0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413cc1d0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x5e)
void* UnpackScriptForm_1413cc1d0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413cc1d0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x5eu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x5eu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413cc1d0

// @f4 0x1413cc290
namespace f4m_1413cc290 {
struct ScriptObjectRef_1413cc290 {
    void* obj;
};

struct HandlePolicy_1413cc290 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413cc290* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413cc290* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413cc290(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x84)
void* UnpackScriptForm_1413cc290(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413cc290(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x84u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x84u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413cc290

// @f4 0x1413cc370
namespace f4m_1413cc370 {
void FUN_141b41d40(char**, char*);
void FUN_142936bcc(char*);
void FUN_141b41ed0(char*, char*);
extern char DAT_142b57d10[];
extern char DAT_142c4bb83[];
extern char* DAT_1458d4170;
extern uint32_t DAT_1458d4178;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413cc370(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1458d4178;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_1458d4178 = value2;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    char* value6 = DAT_1458d4170;
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value7 == value6) {
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value9 = *reinterpret_cast<char**>(value8);
        FUN_141b41ed0((arg0 + 0x10), value9);
    }
    FUN_141b41ed0(arg1, (arg0 + 0x10));
}
}   // namespace f4m_1413cc370

// @f4 0x1413cc3f0
namespace f4m_1413cc3f0 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_1413cc050(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413cc3f0(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_1413cc050(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413cc3f0

// @f4 0x1413cc430
namespace f4m_1413cc430 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_1413cc110(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413cc430(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_1413cc110(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413cc430

// @f4 0x1413cc470
namespace f4m_1413cc470 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_1413cc1d0(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413cc470(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_1413cc1d0(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413cc470

// @f4 0x1413cc4b0
namespace f4m_1413cc4b0 {
// FUN_1413cc4b0: reads element a_index (part a_part) of a script array into a_out when the
// index is in range; returns null otherwise.

struct ScriptVariable;
struct ScriptVM;

struct ScriptArrayRef
{
    void* FUN_1413cc4b0(unsigned int a_index, unsigned int a_part, void* a_out);

    ScriptVM* vm;
    unsigned char pad08[0x30];
    unsigned int count;
};

ScriptVariable* FUN_142704060(ScriptVM* a_vm, ScriptArrayRef* a_array, unsigned int a_index, unsigned int a_part);
void* FUN_1413cc290(ScriptVariable* a_variable, void* a_out);

void* ScriptArrayRef::FUN_1413cc4b0(unsigned int a_index, unsigned int a_part, void* a_out)
{
    if (a_index < count) {
        return FUN_1413cc290(FUN_142704060(vm, this, a_index, a_part), a_out);
    }
    return 0;
}
}   // namespace f4m_1413cc4b0

// @f4 0x1413cc4f0
namespace f4m_1413cc4f0 {
namespace GameScript {
namespace {
class PlayBinkFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kPlayBinkFunctorTypeID = 25;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<PlayBinkFunctor, kPlayBinkFunctorTypeID>*)
{
    return kPlayBinkFunctorTypeID;
}
}
}   // namespace f4m_1413cc4f0

// @f4 0x1413cc500
namespace f4m_1413cc500 {
namespace GameScript {
namespace {
class PlayBinkFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const PlayBinkFunctor*)
{
    return 25;
}
}
}   // namespace f4m_1413cc500

// @f4 0x1413cc510
namespace f4m_1413cc510 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc510(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc510

// @f4 0x1413cc520
namespace f4m_1413cc520 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc520(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc520

// @f4 0x1413cc530
namespace f4m_1413cc530 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc530(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc530

// @f4 0x1413cc540
namespace f4m_1413cc540 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc540(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc540

// @f4 0x1413cc550
namespace f4m_1413cc550 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc550(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc550

// @f4 0x1413cc560
namespace f4m_1413cc560 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc560(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc560

// @f4 0x1413cc570
namespace f4m_1413cc570 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc570(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc570

// @f4 0x1413cc580
namespace f4m_1413cc580 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc580(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc580

// @f4 0x1413cc590
namespace f4m_1413cc590 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc590(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc590

// @f4 0x1413cc5a0
namespace f4m_1413cc5a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc5a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5a0

// @f4 0x1413cc5b0
namespace f4m_1413cc5b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc5b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5b0

// @f4 0x1413cc5c0
namespace f4m_1413cc5c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc5c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5c0

// @f4 0x1413cc5d0
namespace f4m_1413cc5d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc5d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5d0

// @f4 0x1413cc5e0
namespace f4m_1413cc5e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc5e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5e0

// @f4 0x1413cc5f0
namespace f4m_1413cc5f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc5f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5f0

// @f4 0x1413cc600
namespace f4m_1413cc600 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc600(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc600

// @f4 0x1413cc610
namespace f4m_1413cc610 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc610(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc610

// @f4 0x1413cc620
namespace f4m_1413cc620 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc620(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc620

// @f4 0x1413cc630
namespace f4m_1413cc630 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc630(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc630

// @f4 0x1413cc640
namespace f4m_1413cc640 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc640(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc640

// @f4 0x1413cc650
namespace f4m_1413cc650 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc650(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc650

// @f4 0x1413cc660
namespace f4m_1413cc660 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc660(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc660

// @f4 0x1413cc670
namespace f4m_1413cc670 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc670(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc670

// @f4 0x1413cc680
namespace f4m_1413cc680 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc680(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc680

// @f4 0x1413cc690
namespace f4m_1413cc690 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc690(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc690

// @f4 0x1413cc6a0
namespace f4m_1413cc6a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc6a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6a0

// @f4 0x1413cc6b0
namespace f4m_1413cc6b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc6b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6b0

// @f4 0x1413cc6c0
namespace f4m_1413cc6c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc6c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6c0

// @f4 0x1413cc6d0
namespace f4m_1413cc6d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc6d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6d0

// @f4 0x1413cc6e0
namespace f4m_1413cc6e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc6e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6e0

// @f4 0x1413cc6f0
namespace f4m_1413cc6f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc6f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6f0

// @f4 0x1413cc700
namespace f4m_1413cc700 {
bool FUN_1413cc700(void* apThis)
{
	return *(void**)((unsigned char*)apThis + 0x50) != 0;
}
}   // namespace f4m_1413cc700

// @f4 0x1413cc710
namespace f4m_1413cc710 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc710(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc710

// @f4 0x1413cc720
namespace f4m_1413cc720 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413cc720(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc720

// @f4 0x1413cc730
namespace f4m_1413cc730 {
// Always true (a trivial override).
bool FUN_1413cc730()
{
    return true;
}
}   // namespace f4m_1413cc730

// @f4 0x1413cc740
namespace f4m_1413cc740 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413ca990(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413ca990(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cc740

// @f4 0x1413cc7a0
namespace f4m_1413cc7a0 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413cab30(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, float>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413cab30(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cc7a0

// @f4 0x1413cc800
namespace f4m_1413cc800 {
class Actor;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void FUN_1426f0960(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { FUN_1426f0960(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable FUN_1413c6270(Actor* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    Callback function = callback;
    R value = function(vm, stackID, 0);
    Variable packed = FUN_1413c6270(value, vm);
    std::swap(result.type, packed.type);
    std::swap(packed.value.raw, result.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cc800

// @f4 0x1413cc890
namespace f4m_1413cc890 {
struct ScriptVM;
struct ScriptStack;
struct TESForm;

struct ScriptValue
{
    uintptr_t type;
    uintptr_t payload;
};

struct StackFrame
{
    ScriptStack* stack;
};

typedef TESForm* (*NativeCallback)(ScriptVM* vm, uint32_t stackId, void* staticTag);

uint32_t FUN_142704000(ScriptStack* stack, const StackFrame* frame);
void FUN_1413c5e10(ScriptValue* value, TESForm* form, ScriptVM* vm);
void FUN_1426f0960(ScriptValue* value);

struct NativeFunction
{
    void* vtable;
    const char* functionName;
    const char* className;
    const char* stateName;
    uint64_t returnType;
    uint64_t parameterInfo[5];
    NativeCallback callback;

    bool FUN_1413cc890(const ScriptValue* self, ScriptVM* vm, uint32_t stackId,
                       ScriptValue& result, const StackFrame& frame);
};

bool NativeFunction::FUN_1413cc890(const ScriptValue*, ScriptVM* vm, uint32_t stackId,
                                  ScriptValue& result, const StackFrame& frame)
{
    FUN_142704000(frame.stack, &frame);

    const NativeCallback invoke = callback;
    ScriptValue value;
    FUN_1413c5e10(&value, invoke(vm, stackId, 0), vm);
    std::swap(result.type, value.type);
    std::swap(value.payload, result.payload);
    FUN_1426f0960(&value);
    return true;
}
}   // namespace f4m_1413cc890

// @f4 0x1413cc920
namespace f4m_1413cc920 {
class ActorValueInfo;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void FUN_1426f0960(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { FUN_1426f0960(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable FUN_1413c64a0(const ActorValueInfo* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    Callback function = callback;
    R value = function(vm, stackID, 0);
    Variable packed = FUN_1413c64a0(value, vm);
    std::swap(result.type, packed.type);
    std::swap(packed.value.raw, result.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, const ActorValueInfo*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cc920

// @f4 0x1413cc9b0
namespace f4m_1413cc9b0 {
struct ScriptStackFrameArgs
{
    void* first;
};

struct ScriptNativeCall
{
    char pad00[0x50];
    void* callback;

    bool Run_1413cc9b0(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args);
};

void FUN_142704000(void* first, ScriptStackFrameArgs* args);
bool FUN_1413cb050(void* vm, void* callback, void* stack, uint32_t stackId, void* policy);

// src: reasoned name (prepares the argument frame, then forwards to the callback dispatcher)
bool ScriptNativeCall::Run_1413cc9b0(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args)
{
    FUN_142704000(args->first, args);
    return FUN_1413cb050(vm, callback, stack, stackId, policy);
}
}   // namespace f4m_1413cc9b0

// @f4 0x1413cca10
namespace f4m_1413cca10 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413cbd40(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413cbd40(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cca10

// @f4 0x1413cca70
namespace f4m_1413cca70 {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void DAT_142b57d10();

void FUN_141b41d40(BSFixedString* name, const char* text);
void FUN_142936bcc(void (*function)());
int32_t FUN_142704000(void* object, ArgumentBlock* block);
void* FUN_142704060(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* FUN_1426ef030(void* object);
uint64_t FUN_1413caa10(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t FUN_1413cca70(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = FUN_142704000(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(FUN_1426ef030(FUN_142704060(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(DAT_142b57d10);
        }
        name = &DAT_1458d4170;
    }
    return FUN_1413caa10(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413cca70

// @f4 0x1413ccb40
namespace f4m_1413ccb40 {
// The table object the parameters come from; only the byte-typed count is read here.
// src: reasoned name
struct ParamTable
{
    void* m_pOwner;         // +0x00
    uint8_t m_unknown08[0x30];
    uint32_t m_uiCount;     // +0x38
};

// The object whose callback is invoked.  src: reasoned name
struct CallbackOwner
{
    uint8_t m_unknown00[0x50];
    void* m_pCallback;      // +0x50
};

extern "C" int FUN_142704000(void* owner, ParamTable* table);
extern "C" void* FUN_142704060(void* owner, ParamTable* table, uint32_t flags, int index);
extern "C" int FUN_1404de1a0(void* object);
extern "C" int FUN_1413caaa0(void* a, void* callback, int value, void* d, int e, void* f);

// Picks the value the callback should see from the table and forwards everything to
// the callback helper.  src: reasoned name
int FUN_1413ccb40(CallbackOwner* self, void* a, void* d, int e, void* f, ParamTable* table)
{
    int index = FUN_142704000(table->m_pOwner, table);
    int value;
    if (table->m_uiCount > 0)
    {
        void* object = FUN_142704060(table->m_pOwner, table, 0, index);
        if (FUN_1404de1a0(object) == 3)
        {
            value = *(int*)((char*)object + 8);
            value = value < 0 ? 0 : value;
        }
        else
            value = 0;
    }
    else
        value = 0;
    return FUN_1413caaa0(a, self->m_pCallback, value, d, e, f);
}
}   // namespace f4m_1413ccb40

// @f4 0x1413ccbf0
namespace f4m_1413ccbf0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

struct StackFrame;
struct VMState;
struct VMHandle;

// Script stack: only the argument count is read here.
struct ScriptStack
{
    StackFrame* frame;
    uint8_t headerData[0x30];
    uint32_t argumentCount;  // 0x38
};

// Native function binding taking one string argument; the native callback sits at 0x50.
struct NativeStringFunction
{
    uint8_t headerData[0x50];
    void* callback;  // 0x50
};

extern uint32_t DAT_1458d4178;
extern FixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

uint32_t FUN_142704000(StackFrame* frame, ScriptStack* stack);
void* FUN_142704060(StackFrame* frame, ScriptStack* stack, uint32_t index, uint32_t offset);
FixedString* FUN_1426ef030(void* variable);
void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142b57d10();
bool FUN_1413cabc0(VMState* vm, void* callback, FixedString* argument, VMHandle* handle, uint32_t stackID, void* result);

// Call: unpacks the string argument (or an empty string when none was passed) and invokes the callback.
bool FUN_1413ccbf0(NativeStringFunction* function, VMState* vm, VMHandle* handle, uint32_t stackID, void* result, ScriptStack* stack)
{
    uint32_t offset = FUN_142704000(stack->frame, stack);
    FixedString* argument;
    if (stack->argumentCount > 0)
    {
        argument = FUN_1426ef030(FUN_142704060(stack->frame, stack, 0, offset));
    }
    else
    {
        argument = &DAT_1458d4170;
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(DAT_142b57d10);
        }
    }
    return FUN_1413cabc0(vm, function->callback, argument, handle, stackID, result);
}
}   // namespace f4m_1413ccbf0

// @f4 0x1413cccc0
namespace f4m_1413cccc0 {
class TESForm;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void FUN_1426f0960(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { FUN_1426f0960(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline int UnpackInt(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 3 ? variable->value.i : 0;
}

BSScript::Variable FUN_1413c6040(TESForm* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Reads the arguments, calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackInt(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    Callback function = callback;
    R value = function(vm, stackID, 0, arg1);
    Variable packed = FUN_1413c6040(value, vm);
    std::swap(result.type, packed.type);
    std::swap(packed.value.raw, result.value.raw);
    return true;
}

template bool NativeFunction1<BSScript::StaticFunctionTag, TESForm*, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cccc0

// @f4 0x1413ccd90
namespace f4m_1413ccd90 {
class BSFixedString;
class Variable;
class Stack;
class VirtualMachine;

struct StackFrame {
    Stack* parent;
    uint8_t unk08[0x30];
    uint32_t argCount;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();
int FUN_142936bcc(void (*func)());
void FUN_141b41d40(BSFixedString* string, const char* text);

uint32_t FUN_142704000(Stack* stack, StackFrame* frame);
Variable* FUN_142704060(Stack* stack, StackFrame* frame, uint32_t index, uint32_t offset);
BSFixedString* FUN_1426ef030(Variable* variable);
bool FUN_1413cb100(VirtualMachine* vm, void* callback, BSFixedString* arg, void* registry, uint32_t stackID, void* result);

struct NativeFunction {
    uint8_t unk00[0x50];
    void* callback;
    bool FUN_1413ccd90(VirtualMachine* vm, void* registry, uint32_t stackID, void* result, StackFrame* frame);
};

// Unpacks the string argument (or an empty string when none was passed) and calls the native callback.
bool NativeFunction::FUN_1413ccd90(VirtualMachine* vm, void* registry, uint32_t stackID, void* result, StackFrame* frame)
{
    uint32_t offset = FUN_142704000(frame->parent, frame);
    BSFixedString* arg;
    if (frame->argCount > 0) {
        arg = FUN_1426ef030(FUN_142704060(frame->parent, frame, 0, offset));
    } else {
        arg = &DAT_1458d4170;
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(FUN_142b57d10);
        }
    }
    return FUN_1413cb100(vm, callback, arg, registry, stackID, result);
}
}   // namespace f4m_1413ccd90

// @f4 0x1413cce60
namespace f4m_1413cce60 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline int UnpackInt(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 3 ? variable->value.i : 0;
}

bool FUN_1413cb3b0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, int>::Callback callback, int arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackInt(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413cb3b0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cce60

// @f4 0x1413ccf00
namespace f4m_1413ccf00 {
struct Stack;
struct VM;
struct StaticFunctionTag;
struct NativeFunction;

struct ScriptValue
{
    uint64_t type;
    int32_t integer;
};

struct StackFrame
{
    Stack* stack;
    StackFrame* previous;
    NativeFunction* function;
    void* objectType;
    uint64_t instruction;
    uint64_t selfValue[2];
    uint32_t argumentCount;
};

typedef void (*NativeCallback)(VM* vm, uint32_t stackId, StaticFunctionTag* tag, uint32_t argument);

struct NativeFunction
{
    const void* dispatch;
    uint64_t functionMetadata[9];
    NativeCallback callback;

    bool FUN_1413ccf00(ScriptValue* self, VM* vm, uint32_t stackId, ScriptValue* result, StackFrame* frame);
};

uint32_t FUN_142704000(Stack* stack, StackFrame* frame);
ScriptValue* FUN_142704060(Stack* stack, StackFrame* frame, uint32_t argument, uint32_t page);
uint32_t FUN_1404de1a0(const ScriptValue* value);
bool FUN_1413cb460(ScriptValue* self, NativeCallback callback, uint32_t argument,
                   VM* vm, uint32_t stackId, ScriptValue* result);

inline uint32_t ReadUnsignedArgument(StackFrame* frame)
{
    const uint32_t page = FUN_142704000(frame->stack, frame);
    if (frame->argumentCount > 0)
    {
        const ScriptValue* argument = FUN_142704060(frame->stack, frame, 0, page);
        if (FUN_1404de1a0(argument) == 3)
        {
            const int32_t value = argument->integer;
            return value < 0 ? 0 : value;
        }
    }
    return 0;
}

bool NativeFunction::FUN_1413ccf00(ScriptValue* self, VM* vm, uint32_t stackId,
                                  ScriptValue* result, StackFrame* frame)
{
    const uint32_t argument = ReadUnsignedArgument(frame);
    return FUN_1413cb460(self, callback, argument, vm, stackId, result);
}
}   // namespace f4m_1413ccf00

// @f4 0x1413ccfb0
namespace f4m_1413ccfb0 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 4 ? variable->value.f : 0.0f;
}

bool FUN_1413cb5c0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413cb5c0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ccfb0
