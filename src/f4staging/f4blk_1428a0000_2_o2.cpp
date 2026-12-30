// src/f4staging/f4blk_1428a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1428a2020
namespace f4m_1428a2020 {
struct Payload;

void FUN_14287d350(Payload* payload);
void FUN_14287d600(void* memory, size_t size);

// Owner of a 0x58-byte payload at 0x08.
struct PayloadOwner
{
    void* current;
    Payload* payload;  // 0x08
};

// Destroys and frees the payload, then clears the current pointer.
void FUN_1428a2020(PayloadOwner* owner)
{
    Payload* payload = owner->payload;
    if (payload) {
        FUN_14287d350(payload);
        FUN_14287d600(payload, 0x58);
    }
    owner->current = 0;
}
}   // namespace f4m_1428a2020

// @f4 0x1428a2080
namespace f4m_1428a2080 {
extern "C" void FUN_141d11b00(void* a, void* b, uint32_t c);
extern "C" void FUN_14287f9f0(void* a, uint32_t b);
extern "C" char DAT_1461e0900;

struct Cls_1428a2080 {
    uint8_t unk00[0x8];
    void* ptr08;
    uint32_t count10;
    uint8_t unk14[0xc];
    uint8_t data20[1];
};

extern "C" void FUN_1428a2080(Cls_1428a2080* self, uint32_t arg2, uint32_t arg3)
{
    void* p = self->ptr08;
    if (p == nullptr) {
        return;
    }
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x4c) != arg3) {
        return;
    }
    uint32_t count = self->count10;
    if (count == 0) {
        return;
    }
    FUN_141d11b00(&DAT_1461e0900, self->data20, count * 0x90);
    FUN_14287f9f0(self->ptr08, self->count10);
}
}   // namespace f4m_1428a2080

// @f4 0x1428a20e0
namespace f4m_1428a20e0 {
extern "C" void FUN_141d11b00(void* self, void* src, uint32_t size);
extern "C" void FUN_14287f9f0(void* data, uint32_t count);
extern "C" void* DAT_1461e0900;

struct FUN_1428a20e0_Struct {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void FUN_1428a20e0(FUN_1428a20e0_Struct* self)
{
    if (self->unk08 != nullptr && self->unk10 != 0) {
        uint32_t size = self->unk10 * 0x90;
        FUN_141d11b00(&DAT_1461e0900, &self->unk20, size);
        FUN_14287f9f0(self->unk08, self->unk10);
    }
}
}   // namespace f4m_1428a20e0

// @f4 0x1428a2140
namespace f4m_1428a2140 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428a2140(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428a2140

// @f4 0x1428a21d0
namespace f4m_1428a21d0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428a21d0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428a21d0

// @f4 0x1428a21f0
namespace f4m_1428a21f0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428a21f0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428a21f0

// @f4 0x1428a2220
namespace f4m_1428a2220 {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSGeometry*, BSGeometry*>: tells whether two items are the same.
struct BSGeometryEqualFunctor {
    bool operator()(const BSGeometry* a, const BSGeometry* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find(BSGeometryPtrArray& array, BSGeometry*& key, uint32_t start, BSGeometryEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSGeometry**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1428a2220

// @f4 0x1428a2270
namespace f4m_1428a2270 {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSGeometryPtrArray& array, BSGeometry*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSGeometry**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1428a2270

// @f4 0x1428a22c0
namespace f4m_1428a22c0 {
struct Object_1428a22c0 {
    void* owner;      // 00
    void* pointer;    // 08
    uint32_t count;   // 10
    uint32_t kind;    // 14
    char pad18[8];
    char data[0x5460];  // 20
};

// Constructs the object for owner and kind, clearing its 0x5460-byte data block.
Object_1428a22c0* FUN_1428a22c0(Object_1428a22c0* object, void* owner, uint32_t kind)
{
    object->owner = owner;
    object->kind = kind;
    object->pointer = 0;
    object->count = 0;
    memset(object->data, 0, sizeof(object->data));
    return object;
}
}   // namespace f4m_1428a22c0

// @f4 0x1428a2300
namespace f4m_1428a2300 {
// The instance group's element array: the heap allocator first, the element count
// behind it.  src: reasoned name
struct InstanceArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// A group of instances drawn with one transform.  src: RTTI (??_7BSInstanceGroup@@6B@)
struct BSInstanceGroup
{
    void* vtable;                   // 0x000
    unsigned char unknown08[0x158]; // 0x008
    InstanceArray array;            // 0x160

    ~BSInstanceGroup();
};

extern "C" unsigned char DAT_14309ac68[];  // src: RTTI - BSInstanceGroup vtable
extern "C" void FUN_1428a1d50(void* object);
extern "C" void FUN_141b10fc0(void* base);
extern "C" void FUN_141b11250(void* allocator);
extern "C" void FUN_141bb0ca0(void* object);

// Destroys the group: restores the vtable, tears down the element array and then
// the base object.
// src: RTTI (??_7BSInstanceGroup@@6B@)
BSInstanceGroup::~BSInstanceGroup()
{
    InstanceArray* array = &this->array;
    this->vtable = DAT_14309ac68;
    FUN_1428a1d50(this);

    if (array->allocator.data != 0)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
    FUN_141bb0ca0(this);
}
}   // namespace f4m_1428a2300

// @f4 0x1428a23a0
namespace f4m_1428a23a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_1428a2300(void*, int);

void* FUN_1428a23a0(void* apArg1, int apArg2)
{
    FUN_1428a2300(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1428a23a0

// @f4 0x1428a2400
namespace f4m_1428a2400 {
class NiRTTI;
class BSInstanceGroup;
extern const NiRTTI DAT_146733118;

// src: RTTI identifies the receiver of FUN_1428a2400. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSInstanceGroup_GetRTTI(const BSInstanceGroup*)
{
    return &DAT_146733118;
}
}   // namespace f4m_1428a2400

// @f4 0x1428a2410
namespace f4m_1428a2410 {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSGeometryPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSGeometry*));
}
}   // namespace f4m_1428a2410

// @f4 0x1428a2440
namespace f4m_1428a2440 {
void FUN_1428a2440(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1428a2440

// @f4 0x1428a24b0
namespace f4m_1428a24b0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_14309ae98[];
void FUN_141b98920(Object*, unsigned int);

Object* FUN_1428a24b0(Object* apThis)
{
	FUN_141b98920(apThis, 0);
	apThis->pVtable = DAT_14309ae98;
	return apThis;
}
}   // namespace f4m_1428a24b0

// @f4 0x1428a2500
namespace f4m_1428a2500 {
struct Scratch_1428a2500 {
    void* value;
};
void* FUN_1428a2710(void* object, Scratch_1428a2500* scratch, void* argument);

// Calls FUN_1428a2710 with a scratch output it does not read back.
void* FUN_1428a2500(void* object, void* unused, void* argument)
{
    Scratch_1428a2500 scratch;
    return FUN_1428a2710(object, &scratch, argument);
}
}   // namespace f4m_1428a2500

// @f4 0x1428a2520
namespace f4m_1428a2520 {
struct Scratch_1428a2500 {
    void* value;
};
void* FUN_1428a2650(void* object, Scratch_1428a2500* scratch, void* argument);

// Calls FUN_1428a2650 with a scratch output it does not read back.
void* FUN_1428a2520(void* object, void* unused, void* argument)
{
    Scratch_1428a2500 scratch;
    return FUN_1428a2650(object, &scratch, argument);
}
}   // namespace f4m_1428a2520

// @f4 0x1428a2540
namespace f4m_1428a2540 {
struct Scratch_1428a2500 {
    void* value;
};
void* FUN_1428a27d0(void* object, Scratch_1428a2500* scratch, void* argument);

// Calls FUN_1428a27d0 with a scratch output it does not read back.
void* FUN_1428a2540(void* object, void* unused, void* argument)
{
    Scratch_1428a2500 scratch;
    return FUN_1428a27d0(object, &scratch, argument);
}
}   // namespace f4m_1428a2540

// @f4 0x1428a2560
namespace f4m_1428a2560 {
class Object_1428a2560 {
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
    virtual void Run();  // slot 51
};

// Calls slot 51 of the second argument and returns 0.
uint32_t FUN_1428a2560(void* context, Object_1428a2560* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a2560

// @f4 0x1428a2580
namespace f4m_1428a2580 {
class Object_1428a2580 {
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
    virtual void Run();  // slot 51
};

// Calls slot 51 and returns 0.
uint32_t FUN_1428a2580(Object_1428a2580* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a2580

// @f4 0x1428a25b0
namespace f4m_1428a25b0 {
class Object_1428a2560 {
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
    virtual void Run();  // slot 51
};

// Calls slot 51 of the second argument and returns 0.
uint32_t FUN_1428a25b0(void* context, Object_1428a2560* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a25b0

// @f4 0x1428a25d0
namespace f4m_1428a25d0 {
// Forwards to the handler in the fifty-second virtual slot of the object's table.
typedef void (*NotifyHandler)(void* self);

unsigned int FUN_1428a25d0(void* self)
{
	(*reinterpret_cast<NotifyHandler*>(*reinterpret_cast<char**>(self) + 0x198))(self);
	return 0;
}
}   // namespace f4m_1428a25d0

// @f4 0x1428a2600
namespace f4m_1428a2600 {
class Object_1428a2560 {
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
    virtual void Run();  // slot 51
};

// Calls slot 51 of the second argument and returns 0.
uint32_t FUN_1428a2600(void* context, Object_1428a2560* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a2600

// @f4 0x1428a2620
namespace f4m_1428a2620 {
class Object_1428a2580 {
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
    virtual void Run();  // slot 51
};

// Calls slot 51 and returns 0.
uint32_t FUN_1428a2620(Object_1428a2580* object)
{
    object->Run();
    return 0;
}
}   // namespace f4m_1428a2620

// @f4 0x1428a2650
namespace f4m_1428a2650 {
struct NiNode_1428a2650;
struct BSGeom_1428a2650 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void VisitAction();
};
struct NiAVObject_1428a2650 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1428a2650* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1428a2650* IsGeometry();
};
struct NiNode_1428a2650 : public NiAVObject_1428a2650 {
    uint8_t pad08[0x120];
    NiAVObject_1428a2650** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1428a2650 {

    uint32_t operator()(BSGeom_1428a2650* g) const {
        g->VisitAction();
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1428a2650
uint32_t Traverse_1428a2650(NiAVObject_1428a2650* obj, Functor_1428a2650& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1428a2650* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1428a2650* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1428a2650* child = node->children[i];
                    res = Traverse_1428a2650(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1428a2650

// @f4 0x1428a2710
namespace f4m_1428a2710 {
struct NiNode_1428a2710;
struct BSGeom_1428a2710 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void VisitAction();
};
struct NiAVObject_1428a2710 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1428a2710* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1428a2710* IsGeometry();
};
struct NiNode_1428a2710 : public NiAVObject_1428a2710 {
    uint8_t pad08[0x120];
    NiAVObject_1428a2710** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1428a2710 {

    uint32_t operator()(BSGeom_1428a2710* g) const {
        g->VisitAction();
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1428a2710
uint32_t Traverse_1428a2710(NiAVObject_1428a2710* obj, Functor_1428a2710& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1428a2710* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1428a2710* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1428a2710* child = node->children[i];
                    res = Traverse_1428a2710(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1428a2710

// @f4 0x1428a27d0
namespace f4m_1428a27d0 {
struct NiNode_1428a27d0;
struct BSGeom_1428a27d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void VisitAction();
};
struct NiAVObject_1428a27d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_1428a27d0* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_1428a27d0* IsGeometry();
};
struct NiNode_1428a27d0 : public NiAVObject_1428a27d0 {
    uint8_t pad08[0x120];
    NiAVObject_1428a27d0** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_1428a27d0 {

    uint32_t operator()(BSGeom_1428a27d0* g) const {
        g->VisitAction();
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1428a27d0
uint32_t Traverse_1428a27d0(NiAVObject_1428a27d0* obj, Functor_1428a27d0& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_1428a27d0* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_1428a27d0* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_1428a27d0* child = node->children[i];
                    res = Traverse_1428a27d0(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_1428a27d0

// @f4 0x1428a2890
namespace f4m_1428a2890 {
extern const void* const DAT_14309ae98[];
void FUN_141b989c0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSCombinedNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSCombinedNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_14309ae98;
    FUN_141b989c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_1428a2890

// @f4 0x1428a28f0
namespace f4m_1428a28f0 {
class BSEyeCenterExtraData;

BSEyeCenterExtraData* FUN_1428a28f0(BSEyeCenterExtraData* self)
{
    return self;
}
}   // namespace f4m_1428a28f0

// @f4 0x1428a2900
namespace f4m_1428a2900 {
void FUN_141bd16b0();

void FUN_1428a2900(void)
{
    FUN_141bd16b0();
    return;
}
}   // namespace f4m_1428a2900

// @f4 0x1428a2910
namespace f4m_1428a2910 {
void FUN_141bd1740();

void FUN_1428a2910(void)
{
    FUN_141bd1740();
    return;
}
}   // namespace f4m_1428a2910

// @f4 0x1428a2920
namespace f4m_1428a2920 {
void FUN_141bd17e0();

void FUN_1428a2920(void)
{
    FUN_141bd17e0();
    return;
}
}   // namespace f4m_1428a2920

// @f4 0x1428a2930
namespace f4m_1428a2930 {
void FUN_141bd17f0();

void FUN_1428a2930(void)
{
    FUN_141bd17f0();
    return;
}
}   // namespace f4m_1428a2930

// @f4 0x1428a2940
namespace f4m_1428a2940 {
void FUN_141bd1800();

void FUN_1428a2940(void)
{
    FUN_141bd1800();
    return;
}
}   // namespace f4m_1428a2940

// @f4 0x1428a2950
namespace f4m_1428a2950 {
// src: PC_PDB_2019 0x1428a2950
class NiObject;

class NiFloatsExtraData
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class BSEyeCenterExtraData : public NiFloatsExtraData
{
public:
    virtual bool IsEqual(NiObject* pkObject) override;
};

// src: PC_PDB_2019 0x1428a2950
bool BSEyeCenterExtraData::IsEqual(NiObject* pkObject)
{
    return NiFloatsExtraData::IsEqual(pkObject);
}
}   // namespace f4m_1428a2950

// @f4 0x1428a2960
namespace f4m_1428a2960 {
struct MemoryManager;
struct EyeCenterExtraData;
struct ExtraDataHeader
{
    const void* vtable;
    uint64_t referenceState;
    const char* name;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern const void* const DAT_14309b0b8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b965e0(ExtraDataHeader* extra) throw();

struct EyeCenterExtraData : ExtraDataHeader
{
    uint32_t centerIndex;
    void* centerNode;

    EyeCenterExtraData() throw()
    {
        FUN_141b965e0(this);
        centerNode = 0;

        vtable = DAT_14309b0b8;
        centerIndex = 0;
    }
};

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

EyeCenterExtraData* FUN_1428a2960()
{
    AllocationContext context;
    context.Enter(0x3b);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(EyeCenterExtraData), 0, false);
    EyeCenterExtraData* extra = storage ? new (storage) EyeCenterExtraData : 0;
    context.Leave();
    return extra;
}
}   // namespace f4m_1428a2960

// @f4 0x1428a2a20
namespace f4m_1428a2a20 {
// src: RTTI NiFloatsExtraData
class NiFloatsExtraData : public NiExtraData {
public:
    NiFloatsExtraData() { values = nullptr; size = 0; }

    uint32_t size;
    float* values;
};

// src: RTTI BSEyeCenterExtraData (a float-array extra data holding two eye centers)
class BSEyeCenterExtraData : public NiFloatsExtraData {
public:
    virtual ~BSEyeCenterExtraData();
};

void FUN_141b965e0(BSEyeCenterExtraData* data);                                // NiExtraData constructor
void FUN_141bd1a10(BSEyeCenterExtraData* data, uint32_t size, float* values);  // copies the float array

// src: RTTI (BSEyeCenterExtraData constructor from the left and right eye centers)
BSEyeCenterExtraData* BSEyeCenterExtraData_Construct(BSEyeCenterExtraData* data, const NiPoint3& left, const NiPoint3& right)
{
    FUN_141b965e0(data);
    data->BSEyeCenterExtraData::BSEyeCenterExtraData();
    float values[6] = {left.x, left.y, left.z, right.x, right.y, right.z};
    FUN_141bd1a10(data, 6, values);
    return data;
}
}   // namespace f4m_1428a2a20

// @f4 0x1428a2ac0
namespace f4m_1428a2ac0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1428a2960();

void FUN_1428a2ac0(void)
{
    FUN_1428a2960();
    return;
}
}   // namespace f4m_1428a2ac0

// @f4 0x1428a2ad0
namespace f4m_1428a2ad0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};
void FUN_141b965e0(Object* apThis);
extern void* DAT_14309b0b8[];

Object* FUN_1428a2ad0(Object* apThis)
{
	FUN_141b965e0(apThis);
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->pVtable = DAT_14309b0b8;
	return apThis;
}
}   // namespace f4m_1428a2ad0

// @f4 0x1428a2b00
namespace f4m_1428a2b00 {
uint64_t FUN_141b3d920(uint64_t);
uint64_t FUN_141b96670(uint64_t);

extern unsigned char DAT_142e1a008[];

uint64_t FUN_1428a2b00(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e1a008);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    FUN_141b3d920(value2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    return FUN_141b96670(arg1);
}
}   // namespace f4m_1428a2b00

// @f4 0x1428a2b40
namespace f4m_1428a2b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e1a008[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*, int);
void* FUN_141b96670(void*);

void* FUN_1428a2b40(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e1a008;
    FUN_141b3d920(apArg1->m20, apArg2);
    apArg1->m20 = 0;
    FUN_141b96670(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428a2b40

// @f4 0x1428a2bc0
namespace f4m_1428a2bc0 {
class NiRTTI;
class BSEyeCenterExtraData;
extern const NiRTTI DAT_146733128;

// src: RTTI identifies the receiver of FUN_1428a2bc0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEyeCenterExtraData_GetRTTI(const BSEyeCenterExtraData*)
{
    return &DAT_146733128;
}
}   // namespace f4m_1428a2bc0

// @f4 0x1428a2bd0
namespace f4m_1428a2bd0 {
class BSEyeCenterExtraData;

bool FUN_1428a2bd0(const BSEyeCenterExtraData*)
{
    return true;
}
}   // namespace f4m_1428a2bd0

// @f4 0x1428a2be0
namespace f4m_1428a2be0 {
// Rounds the pointer up to 8 bytes; null stays null.
void* FUN_1428a2be0(char* pointer)
{
    if (!pointer) {
        return 0;
    }
    return reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
}
}   // namespace f4m_1428a2be0

// @f4 0x1428a2c00
namespace f4m_1428a2c00 {
extern "C" uintptr_t FUN_1428a2c00(void* self)
{
    if (self == nullptr)
    {
        return 0;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(self) + 7;
    addr &= ~0x7;

    return addr;
}
}   // namespace f4m_1428a2c00

// @f4 0x1428a2c20
namespace f4m_1428a2c20 {
struct TargetObject {
    void* vtable;
    uint32_t unk08;
};

void FUN_1428a2c20(TargetObject* self, void* out_ptr, int32_t index) {
    uint32_t base_val = self->unk08;
    void* vtable_ptr = self->vtable;
    void* target_array = (void*)((uintptr_t)base_val + ((uintptr_t)index * 8));
    void* final_ptr = *(void**)((uint8_t*)target_array + (uintptr_t)vtable_ptr);
    *(void**)out_ptr = final_ptr;
}
}   // namespace f4m_1428a2c20

// @f4 0x1428a2c40
namespace f4m_1428a2c40 {
struct Record_1428a2c40 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};
struct Object_1428a2c40 {
    char* base;       // 00
    uint32_t offset;  // 08
};

// Copies record index of the table at base+offset.
void FUN_1428a2c40(Object_1428a2c40* object, Record_1428a2c40* out, int index)
{
    const Record_1428a2c40* records = reinterpret_cast<const Record_1428a2c40*>(object->base + object->offset);
    out->a = records[index].a;
    out->b = records[index].b;
    out->c = records[index].c;
    out->d = records[index].d;
}
}   // namespace f4m_1428a2c40

// @f4 0x1428a2c70
namespace f4m_1428a2c70 {
struct Record_1428a2c70 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
    uint32_t f;
};
struct Object_1428a2c70 {
    char* base;       // 00
    uint32_t offset;  // 08
};

// Copies the 24-byte record index of the table at base+offset.
void FUN_1428a2c70(Object_1428a2c70* object, Record_1428a2c70* out, int index)
{
    const Record_1428a2c70* records = reinterpret_cast<const Record_1428a2c70*>(object->base + object->offset);
    out->a = records[index].a;
    out->b = records[index].b;
    out->c = records[index].c;
    out->d = records[index].d;
    out->e = records[index].e;
    out->f = records[index].f;
}
}   // namespace f4m_1428a2c70

// @f4 0x1428a2cb0
namespace f4m_1428a2cb0 {
struct Element_1428a2cb0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
    uint32_t unk10;   
};

struct Container_1428a2cb0
{
    Element_1428a2cb0* data;   
    uint32_t unk08;            
};

void FUN_1428a2cb0(Container_1428a2cb0* container, Element_1428a2cb0* out, int index)
{
    Element_1428a2cb0* base = (Element_1428a2cb0*)((uint8_t*)container->data + container->unk08);
    *out = base[index];
}
}   // namespace f4m_1428a2cb0

// @f4 0x1428a2cf0
namespace f4m_1428a2cf0 {
struct Element_1428a2cf0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
    uint32_t unk10;   
};

struct Container_1428a2cf0
{
    Element_1428a2cf0* data;   
    uint32_t unk08;            
};

void FUN_1428a2cf0(Container_1428a2cf0* container, Element_1428a2cf0* out, int index)
{
    Element_1428a2cf0* base = (Element_1428a2cf0*)((uint8_t*)container->data + container->unk08);
    *out = base[index];
}
}   // namespace f4m_1428a2cf0

// @f4 0x1428a2d30
namespace f4m_1428a2d30 {
// Reasoned: a buffer of 32-bit values starting at an offset (0x08) into the data (0x00); reads value i.
struct FUN_1428a2d30_Buffer
{
    void FUN_1428a2d30(uint32_t* out, int32_t index) const;

    uint8_t* data;   // 0x00
    uint32_t offset; // 0x08
};

void FUN_1428a2d30_Buffer::FUN_1428a2d30(uint32_t* out, int32_t index) const
{
    *out = *reinterpret_cast<const uint32_t*>(data + (offset + (int64_t)index * 4));
}
}   // namespace f4m_1428a2d30

// @f4 0x1428a2d50
namespace f4m_1428a2d50 {
// Returns the one of the two with the smaller value (the first on a tie).
const int32_t* FUN_1428a2d50(const int32_t* a, const int32_t* b)
{
    return *a <= *b ? a : b;
}
}   // namespace f4m_1428a2d50

// @f4 0x1428a2d60
namespace f4m_1428a2d60 {
void FUN_1428a2d60(unsigned __int64* destination, const unsigned __int64* source)
{
    *destination = *source;
}
}   // namespace f4m_1428a2d60

// @f4 0x1428a2d70
namespace f4m_1428a2d70 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8AndCToC(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}
}   // namespace f4m_1428a2d70

// @f4 0x1428a2d90
namespace f4m_1428a2d90 {
struct Record_1428a2d90 {
    uint32_t values[6];
};

// Copies a 24-byte record.
void FUN_1428a2d90(Record_1428a2d90* to, const Record_1428a2d90* from)
{
    *to = *from;
}
}   // namespace f4m_1428a2d90

// @f4 0x1428a2dc0
namespace f4m_1428a2dc0 {
struct Value
{
    uint32_t elements[5];
};

void FUN_1428a2dc0(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_1428a2dc0

// @f4 0x1428a2de0
namespace f4m_1428a2de0 {
struct Value
{
    uint32_t elements[5];
};

void FUN_1428a2de0(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_1428a2de0

// @f4 0x1428a2e00
namespace f4m_1428a2e00 {
void FUN_1428a2e00(uint32_t *destination, const uint32_t *source)
{
    *destination = *source;
}
}   // namespace f4m_1428a2e00

// @f4 0x1428a2e10
namespace f4m_1428a2e10 {
void* FUN_1428a2e10(void** self) { *self = NULL; return self; }
}   // namespace f4m_1428a2e10

// @f4 0x1428a2e20
namespace f4m_1428a2e20 {
struct Point3_1428a2e20
{
    float x;
    float y;
    float z;
};

struct Segment_1428a2e20
{
    Point3_1428a2e20 start;
    Point3_1428a2e20 end;
};

Segment_1428a2e20* FUN_1428a2e20(Segment_1428a2e20* segment, const Point3_1428a2e20* start, const Point3_1428a2e20* end)
{
    segment->start.x = 0.0f;
    segment->start.y = 0.0f;
    segment->start.z = 0.0f;
    segment->end.x = 0.0f;
    segment->end.y = 0.0f;
    segment->end.z = 0.0f;

    segment->start.x = start->x;
    segment->start.y = start->y;
    segment->start.z = start->z;

    segment->end.x = end->x;
    segment->end.y = end->y;
    segment->end.z = end->z;

    return segment;
}
}   // namespace f4m_1428a2e20

// @f4 0x1428a2e60
namespace f4m_1428a2e60 {
struct Bounds_1428a2e60 {
    float min[3];
    float max[3];
};

// Resets to an empty box (min at +FLT_MAX, max at -FLT_MAX).
Bounds_1428a2e60* FUN_1428a2e60(Bounds_1428a2e60* bounds)
{
    bounds->min[0] = 3.402823466e+38f;
    bounds->min[1] = 3.402823466e+38f;
    bounds->min[2] = 3.402823466e+38f;
    bounds->max[0] = -3.402823466e+38f;
    bounds->max[1] = -3.402823466e+38f;
    bounds->max[2] = -3.402823466e+38f;
    return bounds;
}
}   // namespace f4m_1428a2e60

// @f4 0x1428a2e90
namespace f4m_1428a2e90 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_14309b3c0;
Obj* FUN_1428a2e90(Obj* self) { self->m_value = &DAT_14309b3c0; return self; }
}   // namespace f4m_1428a2e90

// @f4 0x1428a2ea0
namespace f4m_1428a2ea0 {
// Layout of the record written by this function: a 64-bit key at offset 0 and three 32-bit values after it.
struct Record20 {
    uint64_t key;
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

// Fills the record and returns it.
Record20* FUN_1428a2ea0(Record20* out, uint64_t key, uint32_t first, uint32_t second, uint32_t third) {
    out->key = key;
    out->first = first;
    out->third = third;
    out->second = second;
    return out;
}
}   // namespace f4m_1428a2ea0

// @f4 0x1428a2ec0
namespace f4m_1428a2ec0 {
struct Self1428a2ec0 {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self1428a2ec0* FUN_1428a2ec0(Self1428a2ec0* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_1428a2ec0

// @f4 0x1428a2ed0
namespace f4m_1428a2ed0 {
struct Integer {
    int value;
};

Integer* FUN_1428a2ed0(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1428a2ed0

// @f4 0x1428a2ee0
namespace f4m_1428a2ee0 {
// The Umbra runtime tome generator's result object; the shared headers do not carry it yet.
namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        Result();
    };
};
}

// A base whose leading member is its table pointer.

// The global tables the two parts of the object point at.
extern "C" char DAT_14309b3e8;
extern "C" char DAT_14309b400;

// Forwards to the allocator it was given.
class ForwardingAllocator
{
public:
    ForwardingAllocator(void* parent) : m_table(&DAT_14309b3e8), m_parent(parent) {}
    ~ForwardingAllocator();

    void* m_table;    // +0x00
    void* m_parent;   // +0x08
};

// Hands out memory from one buffer.
class FixedBufferAllocator
{
public:
    FixedBufferAllocator() : m_table(&DAT_14309b400), m_buffer(0), m_size(0), m_used(0) {}
    ~FixedBufferAllocator();

    void* m_table;    // +0x00
    void* m_buffer;   // +0x08
    void* m_size;     // +0x10
    uint8_t m_used;   // +0x18
};

class UmbraObject
{
public:
    UmbraObject(void* arg);

    ForwardingAllocator m_first;     // +0x00
    FixedBufferAllocator m_second;   // +0x10
    uint8_t m_30;         // 0x30
    uint8_t m_unused31[7];
    Umbra::RuntimeTomeGenerator::Result m_result;   // 0x38
};

// src: PC_PDB_2019 0x1428a2ee0
UmbraObject::UmbraObject(void* arg)
    : m_first(arg),
      m_second(),
      m_30(0),
      m_result()
{
}
}   // namespace f4m_1428a2ee0

// @f4 0x1428a2f40
namespace f4m_1428a2f40 {
extern const void* const DAT_14309b3c0[];
extern const void* const DAT_14309b3e8[];
extern const void* const DAT_14309b400[];

namespace Umbra
{
class Allocator;

class AllocatorBase
{
public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(DAT_14309b3e8), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(DAT_14309b400), m_buffer(buffer), m_size(size), m_initialized(false)
    {
    }

    void* m_buffer;
    size_t m_size;
    bool m_initialized;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            FUN_1428e7690(this, false);
        }

        static void FUN_1428e7690(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ImpTomeCollection(void* buffer, size_t size);

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// src: PDB 1.10.155 0x1428a2f40 (Umbra::ImpTomeCollection::ImpTomeCollection(void*, size_t))
ImpTomeCollection::ImpTomeCollection(void* buffer, size_t size)
    : m_allocator(0), m_bufferAllocator(buffer, size), m_ownsResult(false)
{
}
}
}   // namespace f4m_1428a2f40
