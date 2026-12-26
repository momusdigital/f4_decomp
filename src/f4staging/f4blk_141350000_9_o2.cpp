// src/f4staging/f4blk_141350000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x141359110
namespace f4m_141359110 {
// BGSBaseAlias: polymorphic alias reference.  // src: PDB 1.10.155
struct BGSBaseAlias;

// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ErrorLogger::Severity: error severity level.  // src: PDB 1.10.155
enum class Severity : int
{
    kWarning = 0,
    kError = 1,
    kFatal = 2,
};

// BSScript::ICachedErrorMessage: cached error message for lambda-based formatting.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const void* Functor;         // +0x08 the formatting lambda capture
    BSFixedString sCachedValue;  // +0x10 cached text
};

// Stack locals matching the original layout (0x38 bytes, plus 0x28 shadow = 0x60).
struct LogAliasErrorLocals
{
    const BGSBaseAlias* captureAlias;   // +0x00
    IVirtualMachine* captureVM;         // +0x08
    const void* capturePtr;             // +0x10
    const char* captureError;           // +0x18
    CachedErrorMessage msg;             // +0x20 (vftable at +0x28, Functor at +0x30, sCachedValue at +0x38)
};

// The lambda vtable for CachedErrorMessageImpl.  // src: PDB 1.10.155
extern const void* DAT_142d91a08;

extern "C"
{
void FUN_14270a120(CachedErrorMessage* apThis);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void FUN_14270a140(CachedErrorMessage* apThis);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void FUN_141b41ca0(BSFixedString* apThis);       // BSFixedString ctor  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* apThis);       // BSFixedString dtor  // src: PDB 1.10.155
}

// GameScript::LogAliasError  // src: PC_PDB_2019 0x141359110
// Logs an alias resolution error through the script VM's cached error mechanism.
extern "C" void FUN_141359110(
    const BGSBaseAlias* apAlias,
    const char* apError,
    IVirtualMachine* apVM,
    unsigned int aStackID,
    Severity aSeverity)
{
    LogAliasErrorLocals locals;
    locals.captureAlias = apAlias;
    locals.captureVM = apVM;
    locals.capturePtr = &locals.captureAlias;
    locals.captureError = apError;

    FUN_14270a120(&locals.msg);
    locals.msg.vftable = &DAT_142d91a08;
    locals.msg.Functor = &locals.capturePtr;
    FUN_141b41ca0(&locals.msg.sCachedValue);

    // PostCachedErrorToLogger at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, Severity))apVM->__vftable[60])(
        apVM, &locals.msg, aStackID, aSeverity);

    FUN_141b41e60(&locals.msg.sCachedValue);
    FUN_14270a140(&locals.msg);
}
}   // namespace f4m_141359110

// @f4 0x1413591a0
namespace f4m_1413591a0 {
struct Object_1413591a0;

struct Vtable_1413591a0 {
    uint8_t unk00[0x1e0];                                                            
    void (*unk1e0)(void* self, void* message, uint32_t stackId, uint32_t severity);   
};

struct Object2_1413591a0 {
    Vtable_1413591a0* vtable;    
};

struct LambdaState_1413591a0 {
    const Object_1413591a0* form;    
    uint16_t uniqueId;                
    LambdaState_1413591a0* self;      
    const char* error;                
};

struct Object3_1413591a0 {
    uint64_t unk00;    
};

struct Object4_1413591a0 {
    void* vtablePtr;                
    void* callback;                 
    Object3_1413591a0 text;   
};

struct CombinedFrame_1413591a0 {
    LambdaState_1413591a0 state;             
    Object4_1413591a0 message;    
};

extern "C" {
    extern void* DAT_142d91a20;
    void FUN_141359110(const Object_1413591a0* form, const char* error, Object2_1413591a0* vm, uint32_t stackId, uint32_t severity);
    void FUN_14270a120(Object4_1413591a0* message);
    void FUN_141b41ca0(Object3_1413591a0* text);
    void FUN_141b41e60(Object3_1413591a0* text);
    void FUN_14270a140(Object4_1413591a0* message);
}

void FUN_1413591a0(const Object_1413591a0* form, uint16_t uniqueId, const char* error, Object2_1413591a0* vm, uint32_t stackId, uint32_t severity)
{
    if (uniqueId == 0)
        FUN_141359110(form, error, vm, stackId, severity);
    else {
        CombinedFrame_1413591a0 frame;
        frame.state.form = form;
        frame.state.uniqueId = uniqueId;
        frame.state.self = &frame.state;
        frame.state.error = error;

        FUN_14270a120(&frame.message);
        frame.message.vtablePtr = &DAT_142d91a20;
        frame.message.callback = &frame.state.self;
        FUN_141b41ca0(&frame.message.text);

        vm->vtable->unk1e0(vm, &frame.message, stackId, severity);

        FUN_141b41e60(&frame.message.text);
        FUN_14270a140(&frame.message);
    }
}
}   // namespace f4m_1413591a0

// @f4 0x141359260
namespace f4m_141359260 {
extern "C" void FUN_141359110(void* self, void* a, void* b, uint32_t c, uint32_t d);
extern "C" void FUN_1413591a0(void* a, uint16_t b, void* c, void* d, uint32_t e, uint32_t f);

struct Obj_141359260 {
    void* unk00;
    void* unk08;
    uint16_t unk10;
};

extern "C" void FUN_141359260(Obj_141359260* self, void* a, void* b, uint32_t c, uint32_t d)
{
    void* p = self->unk00;
    if (p != nullptr) {
        FUN_141359110(p, a, b, c, d);
        return;
    }
    FUN_1413591a0(self->unk08, self->unk10, a, b, c, d);
}
}   // namespace f4m_141359260

// @f4 0x1413592b0
namespace f4m_1413592b0 {
class TESForm;
class TESObjectREFR;

namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError, kFatal };
}
}

namespace GameScript {

class FormOrInventoryObj
{
public:
    TESForm* GetForm() const;
    TESObjectREFR* GetContainer() const;
    uint16_t GetUniqueID() const;

    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

void LogFormError(const TESForm* aForm, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
void LogFormError(const TESForm* aForm, uint16_t aUniqueID, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x1413592b0
void LogFormError(const FormOrInventoryObj& aObj, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity)
{
    TESForm* form = aObj.GetForm();
    if (form)
        LogFormError(form, asError, apVM, auiStackID, aeSeverity);
    else
        LogFormError((const TESForm*)aObj.GetContainer(), aObj.GetUniqueID(), asError, apVM, auiStackID, aeSeverity);
}

}
}   // namespace f4m_1413592b0

// @f4 0x141359350
namespace f4m_141359350 {
// BGSBaseAlias: polymorphic alias reference.  // src: PDB 1.10.155
struct BGSBaseAlias;

// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ErrorLogger::Severity: error severity level.  // src: PDB 1.10.155
enum class Severity : int
{
    kWarning = 0,
    kError = 1,
    kFatal = 2,
};

// BSScript::ICachedErrorMessage: cached error message for lambda-based formatting.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const void* Functor;         // +0x08 the formatting lambda capture
    BSFixedString sCachedValue;  // +0x10 cached text
};

// Stack locals matching the original layout (0x38 bytes, plus 0x28 shadow = 0x60).
struct LogAliasErrorLocals
{
    const BGSBaseAlias* captureAlias;   // +0x00
    IVirtualMachine* captureVM;         // +0x08
    const void* capturePtr;             // +0x10
    const char* captureError;           // +0x18
    CachedErrorMessage msg;             // +0x20 (vftable at +0x28, Functor at +0x30, sCachedValue at +0x38)
};

// The lambda vtable for CachedErrorMessageImpl.  // src: PDB 1.10.155
extern const void* DAT_142d91a38;

extern "C"
{
void FUN_14270a120(CachedErrorMessage* apThis);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void FUN_14270a140(CachedErrorMessage* apThis);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void FUN_141b41ca0(BSFixedString* apThis);       // BSFixedString ctor  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* apThis);       // BSFixedString dtor  // src: PDB 1.10.155
}

// GameScript::LogAliasError  // src: PC_PDB_2019 0x141359350
// Logs an alias resolution error through the script VM's cached error mechanism.
extern "C" void FUN_141359350(
    const BGSBaseAlias* apAlias,
    const char* apError,
    IVirtualMachine* apVM,
    unsigned int aStackID,
    Severity aSeverity)
{
    LogAliasErrorLocals locals;
    locals.captureAlias = apAlias;
    locals.captureVM = apVM;
    locals.capturePtr = &locals.captureAlias;
    locals.captureError = apError;

    FUN_14270a120(&locals.msg);
    locals.msg.vftable = &DAT_142d91a38;
    locals.msg.Functor = &locals.capturePtr;
    FUN_141b41ca0(&locals.msg.sCachedValue);

    // PostCachedErrorToLogger at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, Severity))apVM->__vftable[60])(
        apVM, &locals.msg, aStackID, aSeverity);

    FUN_141b41e60(&locals.msg.sCachedValue);
    FUN_14270a140(&locals.msg);
}
}   // namespace f4m_141359350

// @f4 0x1413593e0
namespace f4m_1413593e0 {
namespace BSScript
{
    class IVirtualMachine;

    class ErrorLogger
    {
    public:
        enum Severity : int;
    };
}

struct HandleCapture
{
    BSScript::IVirtualMachine* vm;
    uint64_t handle;
};

struct ErrorFormatter
{
    HandleCapture* object;
    const char* error;
};

struct CachedHandleError
{
    const void* vtable;
    ErrorFormatter* formatter;
    const void* cachedString;
};

struct VirtualMachineMethods
{
    void* precedingMethods[60];
    void (*reportError)(BSScript::IVirtualMachine*, CachedHandleError&, uint32_t,
                        BSScript::ErrorLogger::Severity);
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        const VirtualMachineMethods* methods;
    };
}

extern const unsigned char DAT_142d91a50[];
void FUN_14270a120(CachedHandleError* message);
void FUN_14270a140(CachedHandleError* message);
void FUN_141b41ca0(const void** string);
void FUN_141b41e60(const void** string);

namespace GameScript
{
    // src: PC_PDB_2019 0x1413593e0
    void LogHandleError(uint64_t aObjHandle, const char* apError, BSScript::IVirtualMachine* apVM,
                        uint32_t aStackID, BSScript::ErrorLogger::Severity aSeverity)
    {
        HandleCapture object;
        object.handle = aObjHandle;
        object.vm = apVM;
        ErrorFormatter formatter = { &object, apError };

        CachedHandleError message;
        FUN_14270a120(&message);
        message.vtable = DAT_142d91a50;
        message.formatter = &formatter;
        FUN_141b41ca0(&message.cachedString);
        apVM->methods->reportError(apVM, message, aStackID, aSeverity);
        FUN_141b41e60(&message.cachedString);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413593e0

// @f4 0x141359470
namespace f4m_141359470 {
struct Result
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int kind, Result* result);
};

void FUN_140cff4e0(Result* result);

bool FUN_141359470(Object* object)
{
    Result result = {0, 0, 0};
    FUN_140cff4e0(&result);
    return object->unknown028(3, &result) == 0;
}
}   // namespace f4m_141359470

// @f4 0x1413594c0
namespace f4m_1413594c0 {
class BSStorage
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Read(uint32_t auiSize, void* apBuffer) const;   // slot 4
};

class BGSNumericIDIndex
{
public:
    uint32_t GetNumericID();
    uint8_t ucData[3];
};

namespace GameScript
{
    class HandlePolicy
    {
    public:
        uint32_t GetSaveRemappedFormID(uint32_t auiFormID) const;
    };
}

class GameVM
{
public:
    char pad[0x1e0];
    GameScript::HandlePolicy HandlePolicyInst;
};

extern GameVM* DAT_1458d3308;

namespace GameScript
{
    bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID);
}

// src: PC_PDB_2019 0x1413594c0
bool GameScript::ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID)
{
    BGSNumericIDIndex index;
    index.ucData[0] = 0;
    index.ucData[1] = 0;
    index.ucData[2] = 0;
    bool bSuccess = aStorage.Read(3, &index) == 0;
    if (bSuccess)
        arFormID = DAT_1458d3308->HandlePolicyInst.GetSaveRemappedFormID(index.GetNumericID());
    return bSuccess;
}
}   // namespace f4m_1413594c0

// @f4 0x141359530
namespace f4m_141359530 {
// Reads a three-byte packed value from the load stream and, when the read succeeds, stores its decoded form in
// a_out. Returns whether the read succeeded.

struct Packed24
{
	uint8_t byte0;  // 00
	uint8_t byte1;  // 01
	uint8_t byte2;  // 02

	uint32_t FUN_140cff490() const;
};

struct LoadStream
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual int32_t Read(uint32_t a_size, void* a_buffer);

	bool FUN_141359530(uint32_t* a_out);
};

bool LoadStream::FUN_141359530(uint32_t* a_out)
{
	Packed24 packed;
	packed.byte0 = 0;
	packed.byte1 = 0;
	packed.byte2 = 0;
	bool ok = Read(3, &packed) == 0;
	if (ok)
		*a_out = packed.FUN_140cff490();
	return ok;
}
}   // namespace f4m_141359530
