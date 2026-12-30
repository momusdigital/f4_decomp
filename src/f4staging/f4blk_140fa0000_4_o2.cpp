// src/f4staging/f4blk_140fa0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiAVObject.h"
#include <stdint.h>

// @f4 0x140fa4000
namespace f4m_140fa4000 {
void FUN_140fa4000(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140fa4000

// @f4 0x140fa4060
namespace f4m_140fa4060 {
void FUN_140fc8320(uint64_t);

void FUN_140fa4060(int64_t argument1)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x110);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0x120) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x120);

      do {

        FUN_140fc8320((uint64_t)(value1));

        value1 = value1 + 0x60;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    *(uint32_t *)(argument1 + 0x120) = 0;

  }

  *(uint64_t *)(argument1 + 0x260) = *(uint64_t *)(argument1 + 0x260) & 0xffffff7fffbfffff;

  return;

}
}   // namespace f4m_140fa4060

// @f4 0x140fa4180
namespace f4m_140fa4180 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa4180(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa4180

// @f4 0x140fa41d0
namespace f4m_140fa41d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa41d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fa41d0

// @f4 0x140fa4e60
namespace f4m_140fa4e60 {
bool FUN_140fa4e60(const void* self)
{
    return *reinterpret_cast<const uint64_t*>(static_cast<const unsigned char*>(self) + 0x370) != 0xffffffffffffffffULL;
}
}   // namespace f4m_140fa4e60

// @f4 0x140fa4e80
namespace f4m_140fa4e80 {
extern "C" float FUN_140fa5860(void* self, void* arg);
extern "C" void FUN_140fa5a80(void* self, float value);

struct Cls_140fa4e80 {
    uint8_t unk00[0x220];
    float f220;
};

extern "C" int FUN_140fa4e80(Cls_140fa4e80* self)
{
    Cls_140fa4e80* obj = reinterpret_cast<Cls_140fa4e80*>(reinterpret_cast<uint8_t*>(self) - 0x270);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn460)(void*);
    void* result = reinterpret_cast<Fn460>(vtable[0x460 / 8])(obj);
    float f = FUN_140fa5860(obj, result);
    if (f > 0.0f && result != nullptr) {
        float value = obj->f220 / f;
        FUN_140fa5a80(result, value);
    }
    return 0;
}
}   // namespace f4m_140fa4e80

// @f4 0x140fa4ee0
namespace f4m_140fa4ee0 {
class BeamProjectile;

bool FUN_140fa4ee0(const BeamProjectile*)
{
    return true;
}
}   // namespace f4m_140fa4ee0

// @f4 0x140fa4ef0
namespace f4m_140fa4ef0 {
// Stand-in for the projectile base returned by GetProjectileBase.
struct ProjectileBase
{
    char unk00[0xc0];
    unsigned int iFlags; // Data.iFlags // src: PDB 1.10.155
};

// Stand-in for BeamProjectile; only the flag field this function touches.
struct BeamProjectile
{
    char unk00[0x260];
    unsigned __int64 uiFlags; // src: PDB 1.10.155

    char InitializeImpl(); // src: PDB 1.10.155
};

ProjectileBase* FUN_140fce280(BeamProjectile* projectile);

char BeamProjectile::InitializeImpl()
{
    this->uiFlags |= 0x2009u;

    ProjectileBase* base = FUN_140fce280(this);
    unsigned char invertedFlag = (unsigned char)~(base->iFlags >> 12);
    if ((invertedFlag & 1) != 0)
        this->uiFlags |= 0x20u;
    else
        this->uiFlags &= ~0x20uLL;

    unsigned __int64 uiFlags = this->uiFlags;
    char result = (char)((unsigned char)uiFlags >> 4);
    if ((result & 1) == 0)
        this->uiFlags = uiFlags | 2;
    return result;
}
}   // namespace f4m_140fa4ef0

// @f4 0x140fa4f60
namespace f4m_140fa4f60 {
// An object with a byte flag at +0x37e.  src: reasoned name
struct Object {
    char unknown000[0x37e];
    uint8_t flag;

    void FUN_140fa4f60();
};

void FUN_140fd3a10(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::FUN_140fa4f60()
{
    FUN_140fd3a10(this);
    flag = 0;
}
}   // namespace f4m_140fa4f60

// @f4 0x140fa4f90
namespace f4m_140fa4f90 {
// src: RTTI (BeamProjectile vtable, slot 206)
class BeamProjectile
{
public:
    void CullModel(NiAVObject* model);
};

// src: reasoned name. Hides the given 3D model by app-culling it.
void BeamProjectile::CullModel(NiAVObject* model)
{
    if (model)
        model->SetAppCulled(true);
}
}   // namespace f4m_140fa4f90

// @f4 0x140fa4fb0
namespace f4m_140fa4fb0 {
class Object;
struct Local8;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};

struct Local8
{
	Object* p0;
};

void FUN_140fa62b0(unsigned __int64, void*);

void FUN_140fa4fb0(Object* apThis)
{
	Local8 kLocal8;
	unsigned __int64 r0 = apThis->V140();
	kLocal8.p0 = apThis;
	FUN_140fa62b0(r0, &kLocal8);
}
}   // namespace f4m_140fa4fb0
