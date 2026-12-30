#include "f4_common.h"

// Scaleform_GFx_AS3_TR_State_exec_opcode: per-opcode step of a bytecode pass (reasoned name kept as the address).
// One switch over the opcode; most cases read the operands and hand over to a per-opcode routine.

struct VM;
struct State;
struct StrNode { char pad[0x18]; int RefCount; };
struct ClassInfo { char pad[0x28]; VM* vm; };
struct CallFrame { char pad[0x28]; ClassInfo* cls; };
struct CodeOwner {
    char pad0[0x20];
    CallFrame* file;
    char pad1[0x20];
    const unsigned char* code;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(StrNode*);
struct Error {
    int id;
    StrNode* msg;
    ~Error() {
        StrNode* n = msg;
        if (--n->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(n);
    }
};
Error Scaleform_GFx_AS3_VM_Error_ctor(int, VM*);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM*, const Error&, void*);
extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

struct ScopeTimer;
void Scaleform_StringBuffer_ctor_SF_String_2(ScopeTimer*, void*);
void Scaleform_StringBuffer_dtor(ScopeTimer*);
extern void* Scaleform_Memory_pGlobalHeap;
struct ScopeTimer {
    char data[0x30];
    ScopeTimer(void* id) { Scaleform_StringBuffer_ctor_SF_String_2(this, id); }
    ~ScopeTimer() { Scaleform_StringBuffer_dtor(this); }
};

struct PlaceTag {};
inline void* operator new(size_t, void* p, PlaceTag) { return p; }
inline void operator delete(void*, void*, PlaceTag) {}

struct Value {
    unsigned Flags;
    void* Bonus;
    union VU {
        struct {
            union { bool VBool; int VInt; double VNumber; void* VObj; } _1;
            union { void* VObj; double VNum; } _2;
        } VS;
    } value;
    Value(bool v) : Flags(1), Bonus(0) { value.VS._1.VBool = v; }
    Value(double v) : Flags(4), Bonus(0) { value.VS._1.VNumber = v; }
    Value(const Value& o) : Flags(o.Flags), Bonus(o.Bonus), value(o.value) {}
    unsigned GetKind() const { return Flags & 0x1f; }
};

struct ValueArray;
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(ValueArray*, void*, size_t);
struct ValueArray {
    Value* Data;
    size_t Size;
    size_t Policy;
    void* pHeap;
    void PushBack(const Value& v) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(this, pHeap, Size + 1);
        new (&Data[Size - 1], PlaceTag()) Value(v);
    }
    Value& Back() { return Data[Size - 1]; }
};

struct OpInfo {
    signed char operands : 4;
    unsigned char rest;
};
extern const OpInfo Scaleform_GFx_AS3_Abc_Code_opcode_info[];

int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(const unsigned char*, size_t*);
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(CodeOwner*, int);
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All(CodeOwner*, int, size_t, size_t);
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(CodeOwner*, int, size_t);
void Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(CodeOwner*, size_t);
void Scaleform_GFx_AS3_Tracer_AddBlock(CodeOwner*, State*, size_t, int, bool);
void Scaleform_GFx_AS3_TR_State_PopOp(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_pushbyte(State*, unsigned);
void Scaleform_GFx_AS3_TR_State_exec_throw(State*, size_t);
void* Scaleform_GFx_AS3_Value_GetNull();
void Scaleform_GFx_AS3_TR_State_PushOp(State*, void*);
void Scaleform_GFx_AS3_TR_State_exec_hasnext2(State*, int, int);
double Scaleform_GFx_NumberUtil_NaN();
void Scaleform_GFx_AS3_TR_State_SwapOp(State*);
void Scaleform_GFx_AS3_TR_State_exec_1OpNumber(State*);
void Scaleform_GFx_AS3_TR_State_exec_1OpSInt(State*);
void Scaleform_GFx_AS3_TR_State_exec_1OpString(State*);
void Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(State*);
void Scaleform_GFx_AS3_TR_State_exec_2OpNumber(State*);
void Scaleform_GFx_AS3_TR_State_exec_2OpSInt(State*);
void Scaleform_GFx_AS3_TR_State_exec_2OpUInt(State*);
void Scaleform_GFx_AS3_TR_State_exec_add_d(State*);
void Scaleform_GFx_AS3_TR_State_exec_add_i(State*);
void Scaleform_GFx_AS3_TR_State_exec_applytype(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_astype(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_call(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_construct(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_constructsuper(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_convert_b(State*);
void Scaleform_GFx_AS3_TR_State_exec_convert_d(State*);
void Scaleform_GFx_AS3_TR_State_exec_convert_i(State*);
void Scaleform_GFx_AS3_TR_State_exec_convert_u(State*);
void Scaleform_GFx_AS3_TR_State_exec_declocal(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_declocal_i(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_decrement_i(State*);
void Scaleform_GFx_AS3_TR_State_exec_deleteproperty(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_divide(State*);
void Scaleform_GFx_AS3_TR_State_exec_dup(State*);
void Scaleform_GFx_AS3_TR_State_exec_dxns(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_dxnslate(State*);
void Scaleform_GFx_AS3_TR_State_exec_esc_xattr(State*);
void Scaleform_GFx_AS3_TR_State_exec_esc_xelem(State*);
void Scaleform_GFx_AS3_TR_State_exec_findproperty(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_findpropstrict(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_getdescendants(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_getglobalscope(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_getglobalslot(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_getlex(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_getlocal0(State*);
void Scaleform_GFx_AS3_TR_State_exec_getlocal1(State*);
void Scaleform_GFx_AS3_TR_State_exec_getlocal2(State*);
void Scaleform_GFx_AS3_TR_State_exec_getlocal3(State*);
void Scaleform_GFx_AS3_TR_State_exec_getlocal(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_getscopeobject(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_getslot(State*, int, int);
void Scaleform_GFx_AS3_TR_State_exec_hasnext(State*);
void Scaleform_GFx_AS3_TR_State_exec_if(State*, size_t*, int);
void Scaleform_GFx_AS3_TR_State_exec_if_boolean(State*, size_t*, int);
void Scaleform_GFx_AS3_TR_State_exec_inclocal(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_inclocal_i(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_increment_i(State*);
void Scaleform_GFx_AS3_TR_State_exec_istype(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_jump(State*, size_t*);
void Scaleform_GFx_AS3_TR_State_exec_lf32(State*);
void Scaleform_GFx_AS3_TR_State_exec_lf64(State*);
void Scaleform_GFx_AS3_TR_State_exec_li16(State*);
void Scaleform_GFx_AS3_TR_State_exec_li32(State*);
void Scaleform_GFx_AS3_TR_State_exec_li8(State*);
void Scaleform_GFx_AS3_TR_State_exec_multiply(State*);
void Scaleform_GFx_AS3_TR_State_exec_multiply_i(State*);
void Scaleform_GFx_AS3_TR_State_exec_negate(State*);
void Scaleform_GFx_AS3_TR_State_exec_negate_i(State*);
void Scaleform_GFx_AS3_TR_State_exec_newactivation(State*);
void Scaleform_GFx_AS3_TR_State_exec_newarray(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_newcatch(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_newclass(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_newfunction(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_newobject(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_nextname(State*);
void Scaleform_GFx_AS3_TR_State_exec_nextvalue(State*);
void Scaleform_GFx_AS3_TR_State_exec_not(State*);
void Scaleform_GFx_AS3_TR_State_exec_pop(State*);
void Scaleform_GFx_AS3_TR_State_exec_popscope(State*);
void Scaleform_GFx_AS3_TR_State_exec_pushdouble(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_pushint(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_pushnamespace(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_pushscope(State*);
void Scaleform_GFx_AS3_TR_State_exec_pushshort(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_pushstring(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_pushuint(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_pushundefined(State*);
void Scaleform_GFx_AS3_TR_State_exec_pushwith(State*);
void Scaleform_GFx_AS3_TR_State_exec_setglobalslot(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_setlocal0(State*);
void Scaleform_GFx_AS3_TR_State_exec_setlocal1(State*);
void Scaleform_GFx_AS3_TR_State_exec_setlocal2(State*);
void Scaleform_GFx_AS3_TR_State_exec_setlocal3(State*);
void Scaleform_GFx_AS3_TR_State_exec_setlocal(State*, int);
void Scaleform_GFx_AS3_TR_State_exec_setslot(State*, int, int);
void Scaleform_GFx_AS3_TR_State_exec_sf32(State*);
void Scaleform_GFx_AS3_TR_State_exec_sf64(State*);
void Scaleform_GFx_AS3_TR_State_exec_si16(State*);
void Scaleform_GFx_AS3_TR_State_exec_si32(State*);
void Scaleform_GFx_AS3_TR_State_exec_si8(State*);
void Scaleform_GFx_AS3_TR_State_exec_subtract(State*);
void Scaleform_GFx_AS3_TR_State_exec_subtract_i(State*);
void Scaleform_GFx_AS3_TR_State_exec_switch(State*, size_t*);
void Scaleform_GFx_AS3_TR_State_exec_sxi16(State*);
void Scaleform_GFx_AS3_TR_State_exec_sxi1(State*);
void Scaleform_GFx_AS3_TR_State_exec_sxi8(State*);

struct State {
    CodeOwner* pTracer;
    void* BCP;
    size_t OpcodeCP;
    char pad18[0x20];
    ValueArray opStack;

    void Scaleform_GFx_AS3_TR_State_exec_opcode(int op, unsigned __int64& cp);
};

void State::Scaleform_GFx_AS3_TR_State_exec_opcode(int opcode, unsigned __int64& bcp)
{
    ScopeTimer sb(Scaleform_Memory_pGlobalHeap);
    CodeOwner* tr = pTracer;
    const unsigned char* code = tr->code;
    OpcodeCP = bcp - 1;

    switch (opcode) {
    case 0x03:
        Scaleform_GFx_AS3_TR_State_exec_throw(this, bcp);
        break;
    case 0x06:
        Scaleform_GFx_AS3_TR_State_exec_dxns(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x07:
        Scaleform_GFx_AS3_TR_State_exec_dxnslate(this);
        break;
    case 0x09:
        Scaleform_GFx_AS3_Tracer_AddBlock(tr, this, bcp - 1, 0, true);
        break;
    case 0x0c:
    case 0x0d:
    case 0x0e:
    case 0x0f:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
        Scaleform_GFx_AS3_TR_State_exec_if(this, &bcp, opcode);
        break;
    case 0x11:
    case 0x12:
        Scaleform_GFx_AS3_TR_State_exec_if_boolean(this, &bcp, opcode);
        break;
    case 0x10:
        Scaleform_GFx_AS3_TR_State_exec_jump(this, &bcp);
        break;
    case 0x1b:
        Scaleform_GFx_AS3_TR_State_exec_switch(this, &bcp);
        break;
    case 0x1c:
        Scaleform_GFx_AS3_TR_State_exec_pushwith(this);
        break;
    case 0x1d:
        Scaleform_GFx_AS3_TR_State_exec_popscope(this);
        break;
    case 0x1e:
        Scaleform_GFx_AS3_TR_State_exec_nextname(this);
        break;
    case 0x1f:
        Scaleform_GFx_AS3_TR_State_exec_hasnext(this);
        break;
    case 0x20:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x20);
        Scaleform_GFx_AS3_TR_State_PushOp(this, Scaleform_GFx_AS3_Value_GetNull());
        break;
    case 0x21:
        Scaleform_GFx_AS3_TR_State_exec_pushundefined(this);
        break;
    case 0x23:
        Scaleform_GFx_AS3_TR_State_exec_nextvalue(this);
        break;
    case 0x24:
        Scaleform_GFx_AS3_TR_State_exec_pushbyte(this, code[(bcp)++]);
        break;
    case 0x25:
        Scaleform_GFx_AS3_TR_State_exec_pushshort(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x26:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x26);
        opStack.PushBack(Value(true));
        break;
    case 0x27:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x27);
        opStack.PushBack(Value(false));
        break;
    case 0x28:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x28);
        opStack.PushBack(Value(Scaleform_GFx_NumberUtil_NaN()));
        break;
    case 0x29:
        Scaleform_GFx_AS3_TR_State_exec_pop(this);
        break;
    case 0x2a:
        Scaleform_GFx_AS3_TR_State_exec_dup(this);
        break;
    case 0x2b:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x2b);
        Scaleform_GFx_AS3_TR_State_SwapOp(this);
        break;
    case 0x2c:
        Scaleform_GFx_AS3_TR_State_exec_pushstring(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x2d:
        Scaleform_GFx_AS3_TR_State_exec_pushint(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x2e:
        Scaleform_GFx_AS3_TR_State_exec_pushuint(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x2f:
        Scaleform_GFx_AS3_TR_State_exec_pushdouble(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x30:
        Scaleform_GFx_AS3_TR_State_exec_pushscope(this);
        break;
    case 0x31:
        Scaleform_GFx_AS3_TR_State_exec_pushnamespace(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x32:
        {
            int a = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp);
            int b = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp);
            Scaleform_GFx_AS3_TR_State_exec_hasnext2(this, a, b);
        }
        break;
    case 0x35:
        Scaleform_GFx_AS3_TR_State_exec_li8(this);
        break;
    case 0x36:
        Scaleform_GFx_AS3_TR_State_exec_li16(this);
        break;
    case 0x37:
        Scaleform_GFx_AS3_TR_State_exec_li32(this);
        break;
    case 0x38:
        Scaleform_GFx_AS3_TR_State_exec_lf32(this);
        break;
    case 0x39:
        Scaleform_GFx_AS3_TR_State_exec_lf64(this);
        break;
    case 0x3a:
        Scaleform_GFx_AS3_TR_State_exec_si8(this);
        break;
    case 0x3b:
        Scaleform_GFx_AS3_TR_State_exec_si16(this);
        break;
    case 0x3c:
        Scaleform_GFx_AS3_TR_State_exec_si32(this);
        break;
    case 0x3d:
        Scaleform_GFx_AS3_TR_State_exec_sf32(this);
        break;
    case 0x3e:
        Scaleform_GFx_AS3_TR_State_exec_sf64(this);
        break;
    case 0x40:
        Scaleform_GFx_AS3_TR_State_exec_newfunction(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x41:
        Scaleform_GFx_AS3_TR_State_exec_call(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x42:
        Scaleform_GFx_AS3_TR_State_exec_construct(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x43:
    case 0x44:
        {
            VM* vm = tr->file->cls->vm;
            Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(1001, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
        }
        break;
    case 0x48:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x48);
        Scaleform_GFx_AS3_TR_State_PopOp(this, 1);
        Scaleform_GFx_AS3_Tracer_AddBlock(tr, this, bcp, 1, true);
        break;
    case 0x47:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x47);
        Scaleform_GFx_AS3_Tracer_AddBlock(tr, this, bcp, 1, true);
        break;
    case 0x49:
        Scaleform_GFx_AS3_TR_State_exec_constructsuper(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x50:
        Scaleform_GFx_AS3_TR_State_exec_sxi1(this);
        break;
    case 0x51:
        Scaleform_GFx_AS3_TR_State_exec_sxi8(this);
        break;
    case 0x52:
        Scaleform_GFx_AS3_TR_State_exec_sxi16(this);
        break;
    case 0x53:
        Scaleform_GFx_AS3_TR_State_exec_applytype(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x55:
        Scaleform_GFx_AS3_TR_State_exec_newobject(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x56:
        Scaleform_GFx_AS3_TR_State_exec_newarray(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x57:
        Scaleform_GFx_AS3_TR_State_exec_newactivation(this);
        break;
    case 0x58:
        Scaleform_GFx_AS3_TR_State_exec_newclass(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x59:
        Scaleform_GFx_AS3_TR_State_exec_getdescendants(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x5a:
        Scaleform_GFx_AS3_TR_State_exec_newcatch(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x5d:
        Scaleform_GFx_AS3_TR_State_exec_findpropstrict(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x5e:
        Scaleform_GFx_AS3_TR_State_exec_findproperty(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x60:
        Scaleform_GFx_AS3_TR_State_exec_getlex(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x63:
        Scaleform_GFx_AS3_TR_State_exec_setlocal(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x64:
        Scaleform_GFx_AS3_TR_State_exec_getglobalscope(this, 0);
        break;
    case 0x65:
        Scaleform_GFx_AS3_TR_State_exec_getscopeobject(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x6a:
        Scaleform_GFx_AS3_TR_State_exec_deleteproperty(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x6c:
        Scaleform_GFx_AS3_TR_State_exec_getslot(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp), 0);
        break;
    case 0x6d:
        Scaleform_GFx_AS3_TR_State_exec_setslot(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp), 0);
        break;
    case 0x6e:
        Scaleform_GFx_AS3_TR_State_exec_getglobalslot(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x6f:
        Scaleform_GFx_AS3_TR_State_exec_setglobalslot(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x70:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x70);
        Scaleform_GFx_AS3_TR_State_exec_1OpString(this);
        break;
    case 0x71:
        Scaleform_GFx_AS3_TR_State_exec_esc_xelem(this);
        break;
    case 0x72:
        Scaleform_GFx_AS3_TR_State_exec_esc_xattr(this);
        break;
    case 0x73:
        Scaleform_GFx_AS3_TR_State_exec_convert_i(this);
        break;
    case 0x74:
        Scaleform_GFx_AS3_TR_State_exec_convert_u(this);
        break;
    case 0x75:
        Scaleform_GFx_AS3_TR_State_exec_convert_d(this);
        break;
    case 0x76:
        Scaleform_GFx_AS3_TR_State_exec_convert_b(this);
        break;
    case 0x77:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x77);
        break;
    case 0x78:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x78);
        break;
    case 0x85:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x85);
        if (opStack.Back().GetKind() != 10)
            Scaleform_GFx_AS3_TR_State_exec_1OpString(this);
        break;
    case 0x86:
        Scaleform_GFx_AS3_TR_State_exec_astype(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x90:
        Scaleform_GFx_AS3_TR_State_exec_negate(this);
        break;
    case 0x91:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x91);
        Scaleform_GFx_AS3_TR_State_exec_1OpNumber(this);
        break;
    case 0x92:
        Scaleform_GFx_AS3_TR_State_exec_inclocal(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x93:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x93);
        Scaleform_GFx_AS3_TR_State_exec_1OpNumber(this);
        break;
    case 0x94:
        Scaleform_GFx_AS3_TR_State_exec_declocal(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x95:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x95);
        Scaleform_GFx_AS3_TR_State_exec_1OpString(this);
        break;
    case 0x96:
        Scaleform_GFx_AS3_TR_State_exec_not(this);
        break;
    case 0x97:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0x97);
        Scaleform_GFx_AS3_TR_State_exec_1OpSInt(this);
        break;
    case 0x9b:
        Scaleform_GFx_AS3_TR_State_exec_add_d(this);
        break;
    case 0xa1:
        Scaleform_GFx_AS3_TR_State_exec_subtract(this);
        break;
    case 0xa2:
        Scaleform_GFx_AS3_TR_State_exec_multiply(this);
        break;
    case 0xa3:
        Scaleform_GFx_AS3_TR_State_exec_divide(this);
        break;
    case 0xa4:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xa4);
        Scaleform_GFx_AS3_TR_State_exec_2OpNumber(this);
        break;
    case 0xa5:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xa5);
        Scaleform_GFx_AS3_TR_State_exec_2OpSInt(this);
        break;
    case 0xa6:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xa6);
        Scaleform_GFx_AS3_TR_State_exec_2OpSInt(this);
        break;
    case 0xa7:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xa7);
        Scaleform_GFx_AS3_TR_State_exec_2OpUInt(this);
        break;
    case 0xa8:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xa8);
        Scaleform_GFx_AS3_TR_State_exec_2OpSInt(this);
        break;
    case 0xa9:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xa9);
        Scaleform_GFx_AS3_TR_State_exec_2OpSInt(this);
        break;
    case 0xaa:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xaa);
        Scaleform_GFx_AS3_TR_State_exec_2OpSInt(this);
        break;
    case 0xab:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xab);
        Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(this);
        break;
    case 0xac:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xac);
        Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(this);
        break;
    case 0xad:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xad);
        Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(this);
        break;
    case 0xae:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xae);
        Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(this);
        break;
    case 0xaf:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xaf);
        Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(this);
        break;
    case 0xb0:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xb0);
        Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(this);
        break;
    case 0xb3:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xb3);
        Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(this);
        break;
    case 0xb1:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xb1);
        Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(this);
        break;
    case 0xb2:
        Scaleform_GFx_AS3_TR_State_exec_istype(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0xb4:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xb4);
        Scaleform_GFx_AS3_TR_State_exec_2OpBoolean(this);
        break;
    case 0xc0:
        Scaleform_GFx_AS3_TR_State_exec_increment_i(this);
        break;
    case 0xc1:
        Scaleform_GFx_AS3_TR_State_exec_decrement_i(this);
        break;
    case 0xc4:
        Scaleform_GFx_AS3_TR_State_exec_negate_i(this);
        break;
    case 0xc5:
        Scaleform_GFx_AS3_TR_State_exec_add_i(this);
        break;
    case 0xc6:
        Scaleform_GFx_AS3_TR_State_exec_subtract_i(this);
        break;
    case 0xc7:
        Scaleform_GFx_AS3_TR_State_exec_multiply_i(this);
        break;
    case 0xc2:
        Scaleform_GFx_AS3_TR_State_exec_inclocal_i(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0xc3:
        Scaleform_GFx_AS3_TR_State_exec_declocal_i(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0x62:
        Scaleform_GFx_AS3_TR_State_exec_getlocal(this, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0xd0:
        Scaleform_GFx_AS3_TR_State_exec_getlocal0(this);
        break;
    case 0xd1:
        Scaleform_GFx_AS3_TR_State_exec_getlocal1(this);
        break;
    case 0xd2:
        Scaleform_GFx_AS3_TR_State_exec_getlocal2(this);
        break;
    case 0xd3:
        Scaleform_GFx_AS3_TR_State_exec_getlocal3(this);
        break;
    case 0xd4:
        Scaleform_GFx_AS3_TR_State_exec_setlocal0(this);
        break;
    case 0xd5:
        Scaleform_GFx_AS3_TR_State_exec_setlocal1(this);
        break;
    case 0xd6:
        Scaleform_GFx_AS3_TR_State_exec_setlocal2(this);
        break;
    case 0xd7:
        Scaleform_GFx_AS3_TR_State_exec_setlocal3(this);
        break;
    case 0xef:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xef);
        Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(tr, code[(bcp)++]);
        Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(tr, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(tr, code[(bcp)++]);
        Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(tr, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0xf0:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xf0);
        Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(tr, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0xf1:
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, 0xf1);
        Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(tr, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
        break;
    case 0xf2:
        Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp);
        break;
    case 0x04:
    case 0x05:
    case 0x08:
    case 0x45:
    case 0x46:
    case 0x4a:
    case 0x4c:
    case 0x4e:
    case 0x4f:
    case 0x61:
    case 0x66:
    case 0x68:
    case 0x80:
    case 0x82:
    case 0x87:
    case 0xa0:

        break;

    default:
        switch (Scaleform_GFx_AS3_Abc_Code_opcode_info[opcode].operands) {
        case 0:
            Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(tr, opcode);
            break;
        case 1:
            Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(tr, opcode, Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp));
            break;
        case 2: {
            int a = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp);
            int b = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(code, &bcp);
            Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All(tr, opcode, a, b);
            break;
        }
        default: {
            VM* vm = tr->file->cls->vm;
            Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(1001, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
            break;
        }
        }
        break;
    }
}
