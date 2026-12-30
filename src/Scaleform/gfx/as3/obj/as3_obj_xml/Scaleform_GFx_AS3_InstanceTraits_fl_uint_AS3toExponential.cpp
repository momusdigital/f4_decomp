#include "f4_common.h"
#include "shared/ASStringNode.h"

struct CheckResult {
    bool Result;
};


struct ASString {
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* n) : pNode(n) {
        pNode->RefCount++;
    }
    __forceinline ~ASString();
};

struct Error {
    int32_t ID;
    uint32_t pad04;
    ASStringNode* Message;
    __forceinline ~Error();
};

struct StringDataPtr {
    const char* pStr;
    size_t Size;
};

struct Value {
    uint8_t pad00[0x10];
    union {
        int32_t VInt;
        uint32_t value_VS__1_VInt;
        double value_VNumber;
    };
};

struct StringManager {
    uint8_t pad00[0x208];
    void* pStringManager;
};

struct VM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;
};

struct DoubleFormatter {
    void** vtable;
    uint8_t pad08[0x10];
    void* numericVtable;
    uint32_t Precision : 5;
    uint32_t padFlags : 27;
    uint8_t pad24[0x0c];
    uint32_t Type;
    uint32_t pad34;
    double Value;
    uint64_t Len;
    char buf[0x15c];

    __forceinline DoubleFormatter(double v);
    __forceinline ~DoubleFormatter();
};

extern "C" {
extern void* Scaleform_String_InitStruct_vftable[];
CheckResult* __fastcall Scaleform_GFx_AS3_Value_Convert2UInt32(const Value* self, CheckResult* ret, uint32_t* out);
void __fastcall Scaleform_DoubleFormatter_ctor(DoubleFormatter* self, double v);
StringDataPtr* __fastcall Scaleform_DoubleFormatter_GetResult(const DoubleFormatter* self, StringDataPtr* ret);
size_t __fastcall Scaleform_DoubleFormatter_GetSize(const DoubleFormatter* self);
ASStringNode* __fastcall Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* mgr, const char* str, size_t len);
void __fastcall Scaleform_GFx_AS3_Value_Assign_ASString(Value* dst, const ASString* str);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
void __fastcall Scaleform_Formatter_dtor(DoubleFormatter* self);
Error* __fastcall Scaleform_GFx_AS3_VM_Error_ctor(Error* err, int32_t id, VM* vm);
void __fastcall Scaleform_GFx_AS3_VM_ThrowRangeError(VM* vm, const Error* err);
}

__forceinline ASString::~ASString() {
    ASStringNode* n = pNode;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline Error::~Error() {
    ASStringNode* n = Message;
    if (--n->RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
}

__forceinline DoubleFormatter::DoubleFormatter(double v) {
    Scaleform_DoubleFormatter_ctor(this, v);
}

__forceinline DoubleFormatter::~DoubleFormatter() {
    numericVtable = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(this);
}

// Formats a unsigned 32-bit integer AS3 value using DoubleFormatter for toExponential and assigns the resulting string.
// src: PC_PDB_2019 0x142158ed0
void AS3toExponential_uint(const void* ti, VM* vm, const Value* _this, Value* result, uint32_t argc, const Value* argv) {
    (void)ti;
    uint32_t fractionDigits = 0;
    if (argc > 0) {
        CheckResult cr;
        if (!Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[0], &cr, &fractionDigits)->Result) {
            return;
        }
    }
    if (fractionDigits <= 20) {
        DoubleFormatter f((double)_this->value_VS__1_VInt);
        f.Type = 1;
        f.Precision = fractionDigits;
        typedef void (__fastcall *ConvertFn)(void*);
        ((ConvertFn)f.vtable[3])(&f);
        StringDataPtr res;
        StringDataPtr* r = Scaleform_DoubleFormatter_GetResult(&f, &res);
        StringManager* holder = vm->StringManagerRef;
        const char* pStr = r->pStr;
        size_t len = Scaleform_DoubleFormatter_GetSize(&f);
        void* mgr = holder->pStringManager;
        ASStringNode* node = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(mgr, pStr, len);
        ASString str(node);
        Scaleform_GFx_AS3_Value_Assign_ASString(result, &str);
    } else {
        Error err;
        Scaleform_GFx_AS3_VM_ThrowRangeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&err, 0x3ea, vm));
    }
}


