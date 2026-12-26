// src/f4staging/f4blk_141d60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include <stdint.h>

// @f4 0x141d660b0
namespace f4m_141d660b0 {
namespace DirectX {

struct LDRColorA {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    LDRColorA() {}
};

template <class T>
inline const T& MinVal(const T& a, const T& b) {
    return (a < b) ? a : b;
}

class D3DX_BC7 {
public:
    static LDRColorA Quantize(const LDRColorA& c, const LDRColorA& prec);
};

LDRColorA D3DX_BC7::Quantize(const LDRColorA& c, const LDRColorA& prec) {
    LDRColorA q;

    q.r = static_cast<uint8_t>(MinVal<uint16_t>(static_cast<uint16_t>(1 << (7 - prec.r)) + c.r, 0xFF)) >> (8 - prec.r);
    q.g = static_cast<uint8_t>(MinVal<uint16_t>(static_cast<uint16_t>(1 << (7 - prec.g)) + c.g, 0xFF)) >> (8 - prec.g);
    q.b = static_cast<uint8_t>(MinVal<uint16_t>(static_cast<uint16_t>(1 << (7 - prec.b)) + c.b, 0xFF)) >> (8 - prec.b);

    if (prec.a) {
        q.a = static_cast<uint8_t>(MinVal<uint16_t>(static_cast<uint16_t>(1 << (7 - prec.a)) + c.a, 0xFF)) >> (8 - prec.a);
    } else {
        q.a = 0xFF;
    }

    return q;
}

}  // namespace DirectX
}   // namespace f4m_141d660b0

// @f4 0x141d663e0
namespace f4m_141d663e0 {
void FUN_141d663e0(uint8_t* dst, uint64_t* bitOffset, uint64_t numBits, uint8_t val) {
    if (numBits == 0) {
        return;
    }
    uint64_t pos = *bitOffset;
    uint64_t byteIdx = pos >> 3;
    uint64_t bitIdx = pos - (byteIdx * 8);
    if (bitIdx + numBits > 8) {
        uint64_t rem = 8 - bitIdx;
        uint8_t mask1 = (uint8_t)(((1 << rem) - 1) << bitIdx);
        dst[byteIdx] = (uint8_t)((dst[byteIdx] & ~mask1) | (val << bitIdx));
        uint8_t remBits = (uint8_t)numBits - (uint8_t)rem;
        uint8_t mask2 = (uint8_t)((1 << remBits) - 1);
        dst[byteIdx + 1] = (uint8_t)((dst[byteIdx + 1] & ~mask2) | (val >> (uint8_t)rem));
    } else {
        uint8_t mask = (uint8_t)(((1 << numBits) - 1) << bitIdx);
        dst[byteIdx] = (uint8_t)((dst[byteIdx] & ~mask) | (val << bitIdx));
    }
    *bitOffset += numBits;
}
}   // namespace f4m_141d663e0

// @f4 0x141d664b0
#pragma push_macro("SIGN_EXTEND")
namespace f4m_141d664b0 {
extern "C" const int DAT_142e3c3e0[4];
extern "C" const int DAT_142e3c3f0[8];
extern "C" const int DAT_142e3c410[16];
namespace DirectX {
static const uint32_t BC67_WEIGHT_MAX = 64;
static const uint32_t BC67_WEIGHT_SHIFT = 6;
static const uint32_t BC67_WEIGHT_ROUND = 32;
class LDRColorA {
public:
    uint8_t r, g, b, a;
    static void InterpolateRGB(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wcprec, LDRColorA& out);
    static void InterpolateA(const LDRColorA& c0, const LDRColorA& c1, size_t wa, size_t waprec, LDRColorA& out);
    static void Interpolate(const LDRColorA& c0, const LDRColorA& c1, size_t wc, size_t wa, size_t wcprec, size_t waprec, LDRColorA& out);
};
}
namespace DirectX {
#define SIGN_EXTEND(x,nb) ((((x)&(1<<((nb)-1)))?((~0)<<(nb)):0)|(x))
class INTColor {
public:
    int r, g, b;
    int pad;
    INTColor& SignExtend(const LDRColorA& Prec);
};
// src: PC_PDB_2019 0x141d664b0
INTColor& INTColor::SignExtend(const LDRColorA& Prec)
{
    r = SIGN_EXTEND(r, Prec.r);
    g = SIGN_EXTEND(g, Prec.g);
    b = SIGN_EXTEND(b, Prec.b);
    return *this;
}
}
}   // namespace f4m_141d664b0
#pragma pop_macro("SIGN_EXTEND")

// @f4 0x141d66700
namespace f4m_141d66700 {
void* FUN_141d66700(void* value)
{
    return value;
}
}   // namespace f4m_141d66700

// @f4 0x141d66710
namespace f4m_141d66710 {
// Does nothing (an empty override or callback).
void FUN_141d66710()
{
}
}   // namespace f4m_141d66710

// @f4 0x141d66840
namespace f4m_141d66840 {
extern "C" void FUN_141b96440(void* self, void* arg);
extern "C" void FUN_141bba1a0(void* self);

struct Cls_141d66840 {
    uint8_t unk00[0x28];
    uint32_t count;
};

struct Arg_141d66840 {
    uint8_t unk00[8];
    uint32_t type;
};

extern "C" void FUN_141d66840(Cls_141d66840* self, Arg_141d66840* arg)
{
    FUN_141b96440(self, arg);
    uint32_t v = arg->type - 0x6a;
    if (v <= 8) {
        for (uint32_t i = 0; i < self->count; ++i) {
            FUN_141bba1a0(arg);
        }
    }
}
}   // namespace f4m_141d66840

// @f4 0x141d668a0
namespace f4m_141d668a0 {
void FUN_141b96450();

void FUN_141d668a0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141d668a0

// @f4 0x141d668b0
namespace f4m_141d668b0 {
// Saves a BSConnectPoint::Children extra-data block: the base data, a flag, the child count and each child name.

// A reference-counted engine string.  src: modding community
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    void* data;  // 00
};

// A byte stream the NIF writer saves into.  src: RTTI (class key)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    // Writes raw bytes and returns how many were written.  src: reasoned name
    virtual size_t DoWrite(const void* buffer, size_t bytes);

    size_t absoluteCurrentPos;  // 08
};

// The NIF reader/writer.  src: RTTI (class key)
class NiStream {
public:
    virtual ~NiStream();

    // src: PC_PDB_2019 0x141bb99c0
    void SaveCString(const char* string);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;

    NiBinaryStream* ostr;  // 3A0
};

// src: PC_PDB_2019 0x141ba80a0 (one instance of this template)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.absoluteCurrentPos += stream.DoWrite(values, count * sizeof(T));
}

// src: PC_PDB_2019 0x141bbcaa0 (one instance of this template)
template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.ostr, &value, 1);
}

// The engine's dynamic array.  src: modding community
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
};

class NiExtraData {
public:
    virtual ~NiExtraData();
    // src: PC_PDB_2019 0x141b964a0
    virtual void SaveBinary(NiStream& stream);

    uint32_t refCount;   // 08
    BSFixedString name;  // 10
};

namespace BSConnectPoint {

// The names of the connect points a model's children attach to.  src: RTTI
class Children : public NiExtraData {
public:
    virtual void SaveBinary(NiStream& stream);

    BSTArray<BSFixedString, BSTArrayHeapAllocator> childNames;  // 18
    bool skinned;                 // 30
};

// src: PC_PDB_2019 0x141d668b0
void Children::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);

    bool isSkinned = skinned;
    NiStreamSaveBinary(stream, isSkinned);
    uint32_t count = childNames.size;
    NiStreamSaveBinary(stream, count);

    for (BSFixedString* it = childNames.begin(), *last = childNames.end(); it != last; ++it) {
        stream.SaveCString(it->QString());
    }
}

}  // namespace BSConnectPoint
}   // namespace f4m_141d668b0

// @f4 0x141d66960
namespace f4m_141d66960 {
void FUN_141b964e0();

void FUN_141d66960(void)
{
    FUN_141b964e0();
    return;
}
}   // namespace f4m_141d66960

// @f4 0x141d66970
namespace f4m_141d66970 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);   // 0x141b0efd0
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return (MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);                 // 0x141b0f450
};

class NiObject {
public:
    const void* const* vtable;
    uint64_t unk08;
};

class NiExtraData : public NiObject {
public:
    uint64_t unk10;
};

struct ChildArray_141d66970 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BSFixedString DAT_146542ba8;
extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const void* const DAT_142e3cdf8[];
extern void FUN_142b57d10();

void FUN_141b96610(void* object, const BSFixedString* name);
void FUN_141b41d40(BSFixedString* self, const char* text);
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* base);
void FUN_141b966c0(NiObject* object, const BSFixedString* name);

class BSConnectPoint {
public:
    class Children : public NiExtraData {
    public:
        static NiObject* CreateObject();

        ChildArray_141d66970 ChildA;
        bool bSkinned;
    };
};

// src: PC_PDB_2019 0x141d66970
NiObject* BSConnectPoint::Children::CreateObject()
{
    Children* node = (Children*)MemoryManager::GetInstance()->Allocate(sizeof(Children), 0, false);
    if (node) {
        FUN_141b96610(node, &DAT_146542ba8);
        node->vtable = DAT_142e3cdf8;
        ChildArray_141d66970* children = &node->ChildA;
        FUN_141b10fd0(&children->allocator);
        FUN_141b10d00(&children->base);
        node->bSkinned = false;
    } else {
        node = 0;
    }
    unsigned int flags = DAT_1458d4178;
    if (!(flags & 1)) {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        atexit(FUN_142b57d10);
    }
    FUN_141b966c0(node, &DAT_1458d4170);
    return node;
}
}   // namespace f4m_141d66970

// @f4 0x141d66a40
namespace f4m_141d66a40 {
// FUN_141d66a40: constructs a BSConnectPoint::Children record (src: RTTI — the
// vftable of BSConnectPoint::Children installed at +0x00).  It builds an array
// of referenced NiExtraData children and copy-assigns each supplied element
// with the engine's refcounting store.
// NiExtraData-like referenced object: refcount at +8 (src: FUN_141b41d70).
struct NiRefObject {
    void* vftable;
    uint32_t refCount;
};

extern "C" {
extern char DAT_146542ba8;                 // src: data reference at +0x18
extern char DAT_142e3cdf8[];               // vftable of BSConnectPoint::Children (src: RTTI)
extern char DAT_142c4a948[];               // vftable of the heap allocator functor (src: RTTI)
extern char DAT_142c496c8[];               // base vftable of BSTArrayBase::IAllocatorFunctor (src: RTTI)

void FUN_141b96610(void* self, void* name, void* arg);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void FUN_141b41d70(NiRefObject** dest, NiRefObject** source);
}

// Polymorphic allocator functor: the vftable is reinstalled for each use and
// reset to the base vftable once the array has grown.
struct FunctorStorage {
    void* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The heap block and the element count of one child array.
struct ChildArray {
    BSTArrayHeapAllocator allocator;       // +0x00
    BSTArrayBase children;                 // +0x10
    uint32_t pad;                          // +0x14
};

struct Children {
    void* vftable;                          // +0x00
    unsigned char basePad[0x10];            // +0x08
    ChildArray array;                       // +0x18
    uint8_t initialized;                    // +0x30
};

extern "C" Children* FUN_141d66a40(Children* self, uint32_t count, NiRefObject** sources)
{
    NiRefObject** src = sources;
    FUN_141b96610(self, &DAT_146542ba8, src);
    self->vftable = &DAT_142e3cdf8;
    ChildArray* arr = &self->array;
    FUN_141b10fd0(&arr->allocator);
    FUN_141b10d00(&arr->children);

    FunctorStorage functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = &arr->allocator;
    FUN_141b10d50(&arr->children, reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), count, sizeof(void*));
    self->initialized = 0;

    for (uint32_t i = 0; i < count; ++i) {
        functor.vtable = &DAT_142c4a948;
        functor.allocator = &arr->allocator;
        uint32_t index = arr->children.AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
            arr->allocator.capacity, sizeof(void*));
        functor.vtable = &DAT_142c496c8;
        if (index == 0xFFFFFFFFu) continue;
        NiRefObject** slot = &((NiRefObject**)arr->allocator.data)[index];
        if (slot == nullptr) continue;
        FUN_141b41d70(slot, &src[i]);
    }
    return self;
}
}   // namespace f4m_141d66a40

// @f4 0x141d66bd0
namespace f4m_141d66bd0 {
struct Object;
struct Arg1;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	Member10_Object k10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
};

struct Member8_Arg1
{
	char data[0x8];
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	Member10_Arg1 k10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
};

void FUN_141b41ca0(void*);
void FUN_141b41ed0(void*, void*);

Object* FUN_141d66bd0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = 0;
	FUN_141b41ca0(&apThis->k8);
	FUN_141b41ca0(&apThis->k10);
	FUN_141b41ed0(&apThis->k8, &apArg1->k8);
	FUN_141b41ed0(&apThis->k10, &apArg1->k10);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	return apThis;
}
}   // namespace f4m_141d66bd0

// @f4 0x141d66c80
namespace f4m_141d66c80 {
uint64_t FUN_141b41fe0(uint64_t);
uint64_t FUN_141bb99c0(uint64_t, uint64_t);
uint64_t FUN_141ba9790(uint64_t, uint64_t);
uint64_t FUN_141b8f9f0(uint64_t, uint64_t);
class DispatchInterface141d66c80_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141d66c80(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141b41fe0((arg1 + 8));
    FUN_141bb99c0(arg2, callResult1);
    const uint64_t callResult3 = FUN_141b41fe0(arg1 + 0x10);
    FUN_141bb99c0(arg2, callResult3);
    FUN_141ba9790(arg1 + 0x18, arg2);
    FUN_141b8f9f0(arg1 + 0x28, arg2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface141d66c80_67*>(value7)->Invoke(arg1 + 0x34, 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult7);
    return callResult7;
}
}   // namespace f4m_141d66c80

// @f4 0x141d66d00
namespace f4m_141d66d00 {
struct BinaryStream {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual __int64 Read(void* dst, unsigned __int64 size);
    __int64 position;
};
struct NiStream {
    char pad[8]; unsigned int version; char pad2[0x398 - 0xc]; BinaryStream* input;
    void FUN_141bb9fe0();
    void FUN_141bb9b80(void*);
};
struct Part1 { void FUN_141ba96e0(NiStream*); };
struct Part2 { void FUN_141b8f960(NiStream*); };
struct Obj {
    char pad[8]; void* link1; void* link2; Part1 a; char pad2[0xf]; Part2 b; char pad3[0xb]; unsigned int value;
    void FUN_141d66d00(NiStream* s);
};
void Obj::FUN_141d66d00(NiStream* s) {
    if (s->version < 0x73) {
        if (s->version >= 0x6a) s->FUN_141bb9fe0();
        s->FUN_141bb9b80(&link2);
        a.FUN_141ba96e0(s);
        b.FUN_141b8f960(s);
        BinaryStream* in = s->input;
        in->position += in->Read(&value, 4);
        s->FUN_141bb9b80(&link1);
    } else {
        s->FUN_141bb9b80(&link1);
        s->FUN_141bb9b80(&link2);
        a.FUN_141ba96e0(s);
        b.FUN_141b8f960(s);
        BinaryStream* in = s->input;
        in->position += in->Read(&value, 4);
    }
}
}   // namespace f4m_141d66d00
