// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include <atomic>
#include <float.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "shared/Shared.h"
#include "TESForm.h"
#include "shared/RefObject.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatInventoryItemMagicT.h"

// @f4 0x1410679c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterLight[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight_TESForm

// @f4 0x1410679f0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight_CombatMagicCaster_2 {
// Default constructor of a CombatInventoryItemMagicT specialization (its RTTI
// vtable binds CombatInventoryItemScroll to CombatMagicCasterLight).  Only the
// offsets this constructor writes are modelled.  src: RTTI
#pragma pack(push, 4)
struct CombatInventoryItemMagic_ScrollLight
{
    void* volatile vtable;  // 0x00
    uint32_t refCount;      // 0x08
    unsigned char pad0c[4];
    void* field10;          // 0x10
    void* field18;          // 0x18
    uint32_t field20;       // 0x20
    uint32_t field24;       // 0x24
    void* field28;          // 0x28
    uint32_t field30;       // 0x30
    unsigned char pad34[0x18];
    void* volatile field4c; // 0x4c
};
#pragma pack(pop)

extern "C" void* NiRefObject_vftable[];  // src: RTTI - NiRefObject vtable
extern "C" void* CombatInventoryItem_vftable[];  // src: RTTI - CombatInventoryItem vtable
extern "C" void* CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterLight[];  // src: RTTI - CombatInventoryItemMagicT<Scroll, Light> vtable
extern long NiRefObject_ms_uiObjects;         // live reference-counted object counter
extern "C" void BGSObjectInstance_ctor_TESForm(void* object, void* first, void* second);

extern "C" void* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight(CombatInventoryItemMagic_ScrollLight* self)
{
    self->vtable = NiRefObject_vftable;
    self->refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm(&self->field10, 0, 0);
    self->field24 = 0;
    self->field28 = 0;
    self->field30 = 0;
    self->field4c = 0;
    self->vtable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterLight;
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterLight_CombatMagicCaster_2

// @f4 0x141067a60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_39 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterOffensive;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_39

// @f4 0x141067ac0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterOffensive;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterOffensive_TESForm

// @f4 0x141067b60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_41 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterParalyze;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_41

// @f4 0x141067bc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterParalyze;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterParalyze_TESForm

// @f4 0x141067c60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_43 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterReanimate;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_43

// @f4 0x141067cc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterReanimate;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterReanimate_TESForm

// @f4 0x141067d60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_45 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterRestore;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_45

// @f4 0x141067dc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterRestore[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterRestore;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterRestore_TESForm

// @f4 0x141067e60
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterScript;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript_CombatMagicCaster

// @f4 0x141067ec0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterScript[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterScript;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterScript_TESForm

// @f4 0x141067f60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_47 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterStagger;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_47

// @f4 0x141067fc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterStagger[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterStagger;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterStagger_TESForm

// @f4 0x141068060
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterSummon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon_CombatMagicCaster

// @f4 0x1410680c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterSummon;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterSummon_TESForm

// @f4 0x141068160
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_49 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemScroll();
};

class CombatMagicCasterTargetEffect;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_49

// @f4 0x1410681c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect_TESForm

// @f4 0x141068260
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_CombatMagicCaster {
struct MagicItem;

extern const void* CombatInventoryItemMagic_vftable;
extern const void* CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;

struct MagicItemParameters
{
    uint32_t targetFlags;
    uint32_t castFlags;
};

struct MagicItem
{
    const void* dispatch;
    unsigned char inventoryState[0x30];
    void* spell;
    uint32_t castingType;
    uint32_t deliveryType;
    uint32_t cost;
    MagicItemParameters parameters;
};

void CombatInventoryItem_ctor(MagicItem* item, const MagicItem* source);

MagicItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_CombatMagicCaster(MagicItem* item, const MagicItem* source)
{
    CombatInventoryItem_ctor(item, source);
    item->dispatch = &CombatInventoryItemMagic_vftable;
    item->spell = source->spell;
    item->castingType = source->castingType;
    item->deliveryType = source->deliveryType;
    item->cost = source->cost;
    item->parameters = source->parameters;
    item->dispatch = &CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;
    return item;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_CombatMagicCaster

// @f4 0x1410682c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterWard[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemScroll_CombatMagicCasterWard;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemScroll_CombatMagicCasterWard_TESForm

// @f4 0x141068360
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterArmor;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor_CombatMagicCaster

// @f4 0x1410683c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterArmor;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterArmor_TESForm

// @f4 0x141068460
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_51 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterBoundItem;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_51

// @f4 0x1410684c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterBoundItem;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterBoundItem_TESForm

// @f4 0x141068560
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_53 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterChameleon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_53

// @f4 0x1410685c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterChameleon;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterChameleon_TESForm

// @f4 0x141068660
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterCloak;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak_CombatMagicCaster

// @f4 0x1410686c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterCloak;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterCloak_TESForm

// @f4 0x141068760
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm_CombatMagicCaster

// @f4 0x1410687c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterDisarm;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterDisarm_TESForm

// @f4 0x141068860
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_55 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterInvisibility;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_55

// @f4 0x1410688c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility_TESForm {
struct StaffForm;
struct InvisibilityStaffItem
{
    const void* const* dispatch;

    InvisibilityStaffItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility_TESForm(StaffForm* form, float score);
};

extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility[];
InvisibilityStaffItem* CombatInventoryItemMagic_ctor_TESForm(InvisibilityStaffItem* item, StaffForm* form, float score);

InvisibilityStaffItem* InvisibilityStaffItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility_TESForm(StaffForm* apItem, float afScore)
{
    CombatInventoryItemMagic_ctor_TESForm(this, apItem, afScore);
    dispatch = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterInvisibility;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterInvisibility_TESForm

// @f4 0x141068960
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterLight;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight_CombatMagicCaster

// @f4 0x1410689c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterLight[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterLight;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterLight_TESForm

// @f4 0x141068a60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_57 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterOffensive;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_57

// @f4 0x141068ac0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive_TESForm {
// The constructor of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>:
// builds the staff base, then sets this class's vtable.  src: RTTI (the vtable it stores)

// A staff in an actor's combat inventory.  src: RTTI
// Its out-of-line default constructor (0x14104ffe0, which also sets the staff vtable) has no bound name yet,
// so the constructor here only forwards to it.
class __declspec(novtable) CombatInventoryItemStaff {
public:
    CombatInventoryItemStaff() { CombatInventoryItemMagic_ctor_TESForm(); }
    virtual ~CombatInventoryItemStaff();

    void CombatInventoryItemMagic_ctor_TESForm();  // the staff's default constructor body
};

class CombatMagicCasterOffensive;  // src: RTTI

// A magic combat item that casts through Caster.  src: RTTI
template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item {
public:
    CombatInventoryItemMagicT();
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT()
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>::CombatInventoryItemMagicT();
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive_TESForm

// @f4 0x141068af0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_58 {
struct ItemForm;
struct ItemInstanceData;

struct BGSObjectInstance
{
    ItemForm* pObject;
    ItemInstanceData* spInstanceData;
};

struct CastTiming
{
    float elapsed;
    float remaining;

    CastTiming() : elapsed(0.0f), remaining(0.0f) {}
};

struct InventorySelection
{
    uint32_t flags;
    float score;
    void* selectedTarget;
    uint32_t state;

    InventorySelection() : score(0.0f), selectedTarget(nullptr), state(0) {}
};

struct OffensiveStaffItem
{
    const void* dispatch;
    uint32_t references;
    BGSObjectInstance instance;
    InventorySelection selection;

    CastTiming& GetCastTiming()
    {
        const size_t castTimingOffset = 0x4c;
        return *reinterpret_cast<CastTiming*>(reinterpret_cast<char*>(this) + castTimingOffset);
    }

    OffensiveStaffItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive();
};

extern const void* NiRefObject_vftable[];
extern const void* CombatInventoryItem_vftable[];
extern const void* CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive[];
extern long NiRefObject_ms_uiObjects;
BGSObjectInstance* BGSObjectInstance_ctor_TESForm(BGSObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

OffensiveStaffItem* OffensiveStaffItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterOffensive()
{
    dispatch = NiRefObject_vftable;
    references = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    dispatch = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    GetCastTiming().CastTiming::CastTiming();
    dispatch = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterOffensive;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_58

// @f4 0x141068b60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_59 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterParalyze;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_59

// @f4 0x141068bc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterParalyze;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterParalyze_TESForm

// @f4 0x141068c60
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_61 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterReanimate;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_61

// @f4 0x141068cc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterReanimate[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterReanimate;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterReanimate_TESForm

// @f4 0x141068d60
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_CombatMagicCaster {
struct MagicEffect;
struct CombatRange
{
    float fMinRange;
    float fMaxRange;
};

struct MagicInventoryItem
{
    const void* dispatchTable;
    uint8_t inventoryState[0x30];
    MagicEffect* effect;
    uint32_t castingFlags;
    float castingCost;
    float charge;
    CombatRange chargeRange;
};

extern const void* const CombatInventoryItemMagic_vftable[];
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore[];

void CombatInventoryItem_ctor(MagicInventoryItem* destination, const MagicInventoryItem* source);

MagicInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_CombatMagicCaster(MagicInventoryItem* destination, const MagicInventoryItem* source)
{
    CombatInventoryItem_ctor(destination, source);
    destination->dispatchTable = CombatInventoryItemMagic_vftable;
    destination->effect = source->effect;
    destination->castingFlags = source->castingFlags;
    destination->castingCost = source->castingCost;
    destination->charge = source->charge;
    destination->chargeRange = source->chargeRange;
    destination->dispatchTable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;
    return destination;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_CombatMagicCaster

// @f4 0x141068dc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterRestore;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterRestore_TESForm

// @f4 0x141068e60
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterScript_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterScript;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterScript_CombatMagicCaster

// @f4 0x141068ec0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterScript_TESForm {
// The constructor of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>:
// builds its base part, then sets its own vtable.  src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x14104ffe0, which also sets the base's vtable) has no bound name
// yet, so this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { CombatInventoryItemMagic_ctor_TESForm(); }
    virtual ~Base();

    void CombatInventoryItemMagic_ctor_TESForm();  // the base part's constructor body
};

class CombatInventoryItemStaff;    // src: RTTI
class CombatMagicCasterScript;  // src: RTTI

// src: RTTI (class and template arguments from the vtable's name)
template <class A, class B>
class CombatInventoryItemMagicT : public Base {
public:
    CombatInventoryItemMagicT();
    virtual ~CombatInventoryItemMagicT();
};

template <class A, class B>
CombatInventoryItemMagicT<A, B>::CombatInventoryItemMagicT()
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>::CombatInventoryItemMagicT();
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterScript_TESForm

// @f4 0x141068ef0  game/ai/combat/CombatInventoryItem.h:440
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterScript_CombatMagicCaster_2 {
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, uint32_t a, uint32_t b);
extern "C" uint8_t NiRefObject_vftable[];
extern "C" uint8_t CombatInventoryItem_vftable[];
extern "C" uint8_t CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterScript[];
extern "C" volatile long NiRefObject_ms_uiObjects;

struct Cls {
    void* vtable;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint8_t unk10[0x14];
    uint32_t unk24;
    uint8_t unk28[8];
    uint32_t unk30;
    uint8_t unk34[0x18];
    uint8_t unk4c[8];
};

extern "C" Cls* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterScript(Cls* self)
{
    self->vtable = NiRefObject_vftable;
    self->unk08 = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm(&self->unk10, 0, 0);
    self->unk24 = 0;
    *reinterpret_cast<void**>(&self->unk28[0]) = nullptr;
    self->unk30 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<void**>(&self->unk4c[0]) = nullptr;
    self->vtable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterScript;
    return self;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterScript_CombatMagicCaster_2

// @f4 0x141068f60
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterStagger;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger_CombatMagicCaster

// @f4 0x141068fc0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterStagger;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterStagger_TESForm

// @f4 0x141069060
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterSummon;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon_CombatMagicCaster

// @f4 0x1410690c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterSummon;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterSummon_TESForm

// @f4 0x141069160
namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_63 {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterTargetEffect;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatMagicCaster_63

// @f4 0x1410691c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect_TESForm

// @f4 0x141069260
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

class __declspec(novtable) CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemStaff();
};

class CombatMagicCasterWard;

template <class Item, class Caster>
class CombatInventoryItemMagicT : public Item
{
public:
    CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other);
    virtual ~CombatInventoryItemMagicT();
};

template <class Item, class Caster>
CombatInventoryItemMagicT<Item, Caster>::CombatInventoryItemMagicT(const CombatInventoryItemMagicT& other) :
    Item(other)
{
}

template CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>::CombatInventoryItemMagicT(
    const CombatInventoryItemMagicT&);
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard_CombatMagicCaster

// @f4 0x1410692c0  game/ai/combat/CombatInventoryItem.h:441
namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterWard[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemMagicT_vftable_CombatInventoryItemStaff_CombatMagicCasterWard;
    return this;
}
}   // namespace ns_CombatInventoryItemMagicT_ctor_CombatInventoryItemStaff_CombatMagicCasterWard_TESForm

// @f4 0x1410693d0
namespace ns_CombatInventoryItemMagic_ctor_CombatMagicCaster {
struct CombatInventoryItemMagic;
struct Arg1;

#pragma pack(push, 1)
struct CombatInventoryItemMagic
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 pEffect;
	unsigned int fDuration;
	unsigned int fMagnitude;
	unsigned int fCost;
	unsigned __int64 Range;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
};
#pragma pack(pop)

extern void* CombatInventoryItemMagic_vftable[];
void CombatInventoryItem_ctor();

CombatInventoryItemMagic* CombatInventoryItemMagic_ctor_CombatMagicCaster(CombatInventoryItemMagic* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor();
	apThis->pVtable = CombatInventoryItemMagic_vftable;
	apThis->pEffect = apArg1->u38;
	apThis->fDuration = apArg1->u40;
	apThis->fMagnitude = apArg1->u44;
	apThis->fCost = apArg1->u48;
	apThis->Range = apArg1->u4c;
	return apThis;
}
}   // namespace ns_CombatInventoryItemMagic_ctor_CombatMagicCaster

// @f4 0x141069490
namespace ns_CombatInventoryItemPotion_ctor_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

// src: RTTI (??_7CombatInventoryItemPotion@@6B@)
class CombatInventoryItemPotion : public CombatInventoryItemMagic
{
public:
    CombatInventoryItemPotion(const CombatInventoryItemPotion& other);
    virtual ~CombatInventoryItemPotion();
};

CombatInventoryItemPotion::CombatInventoryItemPotion(const CombatInventoryItemPotion& other) :
    CombatInventoryItemMagic(other)
{
}
}   // namespace ns_CombatInventoryItemPotion_ctor_CombatMagicCaster

// @f4 0x1410694f0  game/ai/combat/CombatInventoryItem.h:414
namespace ns_CombatInventoryItemPotion_ctor_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemPotion_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemPotion_ctor_TESForm();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemPotion_ctor_TESForm()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemPotion_vftable;
    return this;
}
}   // namespace ns_CombatInventoryItemPotion_ctor_TESForm

// @f4 0x141069520  game/ai/combat/CombatInventoryItem.h:413
namespace ns_CombatInventoryItemPotion_ctor_CombatMagicCaster_2 {
struct ItemForm;
struct ItemInstanceData;

struct BGSObjectInstance
{
    ItemForm* pObject;
    ItemInstanceData* spInstanceData;
};

struct PotionTiming
{
    float elapsed;
    float remaining;

    PotionTiming() : elapsed(0.0f), remaining(0.0f) {}
};

struct InventorySelection
{
    uint32_t flags;
    float score;
    void* selectedTarget;
    uint32_t state;

    InventorySelection() : score(0.0f), selectedTarget(nullptr), state(0) {}
};

struct CombatInventoryItemPotion
{
    const void* dispatch;
    uint32_t references;
    BGSObjectInstance instance;
    InventorySelection selection;

    PotionTiming& GetPotionTiming()
    {
        const size_t potionTimingOffset = 0x4c;
        return *reinterpret_cast<PotionTiming*>(reinterpret_cast<char*>(this) + potionTimingOffset);
    }

    CombatInventoryItemPotion* CombatInventoryItemPotion_ctor_CombatMagicCaster();
};

extern const void* NiRefObject_vftable[];
extern const void* CombatInventoryItem_vftable[];
extern const void* CombatInventoryItemPotion_vftable[];
extern long NiRefObject_ms_uiObjects;
BGSObjectInstance* BGSObjectInstance_ctor_TESForm(BGSObjectInstance* instance, ItemForm* form, ItemInstanceData* data);

CombatInventoryItemPotion* CombatInventoryItemPotion::CombatInventoryItemPotion_ctor_CombatMagicCaster()
{
    dispatch = NiRefObject_vftable;
    references = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    dispatch = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm(&instance, 0, 0);
    selection.InventorySelection::InventorySelection();
    GetPotionTiming().PotionTiming::PotionTiming();
    dispatch = CombatInventoryItemPotion_vftable;
    return this;
}
}   // namespace ns_CombatInventoryItemPotion_ctor_CombatMagicCaster_2

// @f4 0x141069590
namespace ns_CombatInventoryItemScroll_ctor_CombatMagicCaster {
// CombatInventoryItem::CombatInventoryItem(const CombatInventoryItem&)
void CombatInventoryItem_ctor(void* item, const void* other) throw();

class MagicItem;
class TESForm;

// src: RTTI (vtables of CombatInventoryItem and its subclasses)
class TBO_InstanceData;
class BGSEquipSlot;
class __declspec(novtable) CombatInventoryItem
{
public:
    CombatInventoryItem(const CombatInventoryItem& other) { CombatInventoryItem_ctor(this, &other); }
    virtual ~CombatInventoryItem();

    unsigned int refCount;  // 08
    TESForm* object;        // 10 (BGSObjectInstance)
    TBO_InstanceData* instanceData;     // 18
    float itemScore;        // 20
    unsigned int slot;      // 24
    BGSEquipSlot* owner;            // 28
    unsigned int flags;     // 30
    float range;            // 34
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual ~CombatInventoryItemMagic();

    MagicItem* magicItem;     // 38
    float chargeTime;         // 40
    float castTime;           // 44
    float cost;               // 48
    struct TargetRange
    {
        unsigned int count;
        unsigned int index;
    } targets;                // 4C
};

// src: RTTI (??_7CombatInventoryItemScroll@@6B@)
class CombatInventoryItemScroll : public CombatInventoryItemMagic
{
public:
    CombatInventoryItemScroll(const CombatInventoryItemScroll& other);
    virtual ~CombatInventoryItemScroll();
};

CombatInventoryItemScroll::CombatInventoryItemScroll(const CombatInventoryItemScroll& other) :
    CombatInventoryItemMagic(other)
{
}
}   // namespace ns_CombatInventoryItemScroll_ctor_CombatMagicCaster

// @f4 0x1410695f0  game/ai/combat/CombatInventoryItem.h:428
namespace ns_CombatInventoryItemScroll_ctor_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemScroll_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemScroll_ctor();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemScroll_ctor()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemScroll_vftable;
    return this;
}
}   // namespace ns_CombatInventoryItemScroll_ctor_TESForm

// @f4 0x141069690
namespace ns_CombatInventoryItemStaff_ctor_CombatMagicCaster {
// Stand-in for CombatInventoryItem (src: RTTI); its copy constructor is CombatInventoryItem_ctor.
class CombatInventoryItem_ctor_
{
public:
    CombatInventoryItem_ctor_(const CombatInventoryItem_ctor_& other);
    virtual ~CombatInventoryItem_ctor_();

    char pad08[0x38 - 0x8];
};

struct CombatRange
{
    uint32_t fMinRange;
    uint32_t fMaxRange;
};

// src: RTTI (vtable ??_7CombatInventoryItemMagic@@6B@)
class EffectItem;
class CombatInventoryItemMagic : public CombatInventoryItem_ctor_
{
public:
    virtual ~CombatInventoryItemMagic();

    EffectItem* spell;                    // 0x38
    uint32_t value40;               // 0x40
    uint32_t value44;               // 0x44
    uint32_t value48;               // 0x48
    CombatRange pair; // 0x4C
};

// src: RTTI (vtable ??_7CombatInventoryItemStaff@@6B@)
class CombatInventoryItemStaff : public CombatInventoryItemMagic
{
public:
    CombatInventoryItemStaff(const CombatInventoryItemStaff& other);
    virtual ~CombatInventoryItemStaff();
};

CombatInventoryItemStaff::CombatInventoryItemStaff(const CombatInventoryItemStaff& other) : CombatInventoryItemMagic(other)
{
}
}   // namespace ns_CombatInventoryItemStaff_ctor_CombatMagicCaster

// @f4 0x1410696f0  game/ai/combat/CombatInventoryItem.h:399
namespace ns_CombatInventoryItemStaff_ctor_TESForm {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatInventoryItemStaff_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatInventoryItemStaff_ctor();
};
// Base class constructor.
void CombatInventoryItemMagic_ctor_TESForm(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatInventoryItemStaff_ctor()
{
    CombatInventoryItemMagic_ctor_TESForm(this);
    vftable = CombatInventoryItemStaff_vftable;
    return this;
}
}   // namespace ns_CombatInventoryItemStaff_ctor_TESForm

// @f4 0x141069a00  game/ai/combat/CombatMagicCaster.h:281
namespace ns_CombatMagicCasterDisarm_ctor {
struct CombatInventoryItem;
struct CombatInventoryItemDispatch
{
    void (*itemMethods[22])();
    const void* (*getMagicItem)(CombatInventoryItem*);
};

struct CombatInventoryItem
{
    const CombatInventoryItemDispatch* dispatch;
    volatile long references;
};

struct InventoryItemReference
{
    CombatInventoryItem* item;

    explicit InventoryItemReference(CombatInventoryItem* value) : item(value)
    {
        if (value)
            _InterlockedIncrement(&value->references);
    }
};

class MagicItem;
struct CombatMagicCasterDisarm
{
    const void* dispatch;
    long references;
    InventoryItemReference inventoryItem;
    const void* magicItem;
};

extern long NiRefObject_ms_uiObjects;
extern const void* NiRefObject_vftable[];
extern const void* CombatMagicCaster_vftable[];
extern const void* CombatMagicCasterDisarm_vftable[];

CombatMagicCasterDisarm* CombatMagicCasterDisarm_ctor(CombatMagicCasterDisarm* caster, CombatInventoryItem* apMagicItem)
{
    caster->dispatch = NiRefObject_vftable;
    caster->references = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    caster->dispatch = CombatMagicCaster_vftable;
    caster->inventoryItem.InventoryItemReference::InventoryItemReference(apMagicItem);
    CombatInventoryItem* inventoryItem = caster->inventoryItem.item;
    caster->magicItem = inventoryItem->dispatch->getMagicItem(inventoryItem);
    caster->dispatch = CombatMagicCasterDisarm_vftable;
    return caster;
}
}   // namespace ns_CombatMagicCasterDisarm_ctor

// @f4 0x141069bb0  game/ai/combat/CombatMagicCaster.h:154
namespace ns_CombatMagicCasterOffensive_ctor {
struct CombatInventoryItemMagic;
struct MagicEffect;
typedef MagicEffect* (*GetEffectMethod)(CombatInventoryItemMagic* item);

struct CombatInventoryItemMagic
{
    const GetEffectMethod* dispatch;
    long m_uiRefCount;

    MagicEffect* GetEffect() { return dispatch[22](this); }
};

struct CombatMagicCasterOffensive
{
    const void* dispatch;
    long references;

    struct CasterInput {
        CombatInventoryItemMagic* item;
        MagicEffect* effect;

        void Initialize(CombatInventoryItemMagic* source)
        {
            item = source;
            if (source) {
                _InterlockedIncrement(&source->m_uiRefCount);
            }
            effect = item->GetEffect();
        }
    } input;

    struct CastTimes {
        float lastEvaluationTime;
        float lastCastTime;
        float lastTargetTime;
        float lastUpdateTime;

        void Reset()
        {
            lastEvaluationTime = -FLT_MAX;
            lastCastTime = -FLT_MAX;
            lastTargetTime = -FLT_MAX;
            lastUpdateTime = -FLT_MAX;
        }
    } times;
};

extern const void* NiRefObject_vftable[];
extern const void* CombatMagicCaster_vftable[];
extern const void* CombatMagicCasterOffensive_vftable[];
extern long NiRefObject_ms_uiObjects;

CombatMagicCasterOffensive* CombatMagicCasterOffensive_ctor(CombatMagicCasterOffensive* caster, CombatInventoryItemMagic* apMagicItem)
{
    caster->references = 0;
    caster->dispatch = NiRefObject_vftable;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    caster->dispatch = CombatMagicCaster_vftable;
    caster->input.Initialize(apMagicItem);
    caster->dispatch = CombatMagicCasterOffensive_vftable;
    caster->times.Reset();
    return caster;
}
}   // namespace ns_CombatMagicCasterOffensive_ctor

// @f4 0x141069f80  game/ai/combat/CombatMagicCaster.h:183
namespace ns_CombatMagicCasterWard_ctor {
struct CombatMagicCasterWard;
struct CombatInventoryItemMagic;
struct Object3;

class MagicItem;
struct CombatMagicCasterWard
{
    void* m0; // +0x0
    int m_uiRefCount; // +0x8
    uint8_t padc[0x4];
    Object3* spMagicItem; // +0x10
    void* pMagic; // +0x18
    unsigned int CooldownTimer_fStartTime; // +0x20
    unsigned int CooldownTimer_fTargetTime; // +0x24
};

struct CombatInventoryItemMagic
{
    uint8_t pad0[0x8];
    int m_uiRefCount; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void CreateCaster();
    virtual void* GetMagic(CombatInventoryItemMagic*);
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatMagicCaster_vftable[];
extern unsigned char CombatMagicCasterWard_vftable[];

void* CombatMagicCasterWard_ctor(CombatMagicCasterWard* apArg1, CombatInventoryItemMagic* apMagicItem)
{
    apArg1->m_uiRefCount = 0;
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatMagicCaster_vftable;
    (&apArg1->spMagicItem)[0] = (Object3*)apMagicItem;
    if (apMagicItem != 0)
    {
        _InterlockedIncrement((long*)&apMagicItem->m_uiRefCount);
    }
    apArg1->pMagic = apArg1->spMagicItem->GetMagic(apMagicItem);
    apArg1->m0 = CombatMagicCasterWard_vftable;
    (&apArg1->CooldownTimer_fStartTime)[0] = 0xff7fffff;
    apArg1->CooldownTimer_fTargetTime = 0xff7fffff;
    return apArg1;
}
}   // namespace ns_CombatMagicCasterWard_ctor

// @f4 0x14106b680  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatMagicEffectData {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_CombatMagicEffectData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_CombatMagicEffectData(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_CombatMagicEffectData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatMagicEffectData

// @f4 0x14106b7a0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x14106b7d0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x14106b800
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x14106b830
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x14106b860
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x14106b890
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x14106b8c0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterLight {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterLight: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterLight();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterLight()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x14106b8f0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x14106b920
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x14106b950
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x14106b980
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x14106b9b0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterScript {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterScript: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterScript();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterScript()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x14106b9e0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x14106ba10
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x14106ba40
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x14106ba70
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterWard {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterWard: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterWard();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterWard()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x14106baa0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x14106bad0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x14106bb00
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x14106bb30
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x14106bb60
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x14106bb90
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x14106bbc0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterLight {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterLight: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterLight();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterLight()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x14106bbf0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x14106bc20
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x14106bc50
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x14106bc80
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x14106bcb0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterScript {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterScript: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterScript();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterScript()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x14106bce0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x14106bd10
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x14106bd40
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x14106bd70
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterWard {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterWard: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterWard();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterWard()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x14106bda0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x14106bdd0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x14106be00
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x14106be30
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x14106be60
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x14106be90
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x14106bec0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterLight {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterLight: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterLight();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterLight()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x14106bef0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x14106bf20
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x14106bf50
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x14106bf80
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x14106bfb0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterScript {
class TBO_InstanceData
{
public:
    virtual void Destroy(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Object
{
    char pad00[0x18];
    TBO_InstanceData* held;      // 0x18
};

void CombatObjectBase_dtor(Object* object) throw();

void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterScript(Object* object)
{
    TBO_InstanceData* held = object->held;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->Destroy(1);
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x14106bfe0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x14106c010
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x14106c040
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x14106c070
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterWard {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterWard: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterWard();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterWard()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x14106c0a0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x14106c0d0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x14106c100
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x14106c130
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x14106c160
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x14106c190
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x14106c1c0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterLight {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterLight: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterLight();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterLight()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x14106c1f0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x14106c220
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x14106c250
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate {
// A reference-counted object: its first virtual method disposes of it and its
// thread-safe count lives just after the vtable pointer.
struct TBO_InstanceData {
    virtual void Release(int freeMemory) = 0;
    volatile long refCount;
};

// Its owner keeps a pointer to that object at offset 0x18.
struct RefCountOwner {
    unsigned char reserved[0x18];
    TBO_InstanceData* object;
};

void CombatObjectBase_dtor(RefCountOwner* owner);

void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate(RefCountOwner* owner)
{
    TBO_InstanceData* object = owner->object;
    if (object != nullptr) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->Release(1);
    }
    CombatObjectBase_dtor(owner);
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x14106c280
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x14106c2b0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterScript {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterScript: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterScript();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterScript()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x14106c2e0
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x14106c310
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon {
// Reference-counted object with a virtual deleting destructor.
class NiRefObject
{
public:
    virtual void DeleteThis(uint32_t flags);

    long refCount;  // 0x08
};

struct CountedHolder;
void CombatObjectBase_dtor(CountedHolder* holder);

// Object holding one counted reference at 0x18 on top of its base part.
struct CountedHolder
{
    uint8_t pad00[0x18];
    NiRefObject* reference;  // 0x18

    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon();
};

// Destructor: drops the reference, then destroys the base part.
void CountedHolder::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon()
{
    NiRefObject* held = reference;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis(1);
    CombatObjectBase_dtor(this);
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x14106c340
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x14106c370
namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterWard {
// CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterWard: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterWard();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterWard()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagicT_dtor_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x14106c3c0
namespace ns_CombatInventoryItemPotion_dtor {
// CombatInventoryItemPotion_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemPotion {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemPotion_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemPotion::CombatInventoryItemPotion_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemPotion_dtor

// @f4 0x14106c3f0
namespace ns_CombatInventoryItemScroll_dtor {

// Owner of a counted reference at 0x18.
struct CombatInventoryItemScroll
{
    uint8_t headerData[0x18];
    RefObject* Item_spInstanceData;  // 0x18
};

void CombatObjectBase_dtor(CombatInventoryItemScroll* holder);

// Drops the held reference, deleting the object on the last release, then finishes tearing the holder down.
void CombatInventoryItemScroll_dtor(CombatInventoryItemScroll* holder)
{
    RefObject* reference = holder->Item_spInstanceData;
    if (reference && _InterlockedDecrement(&reference->refCount) == 0)
        delete reference;
    CombatObjectBase_dtor(holder);
}
}   // namespace ns_CombatInventoryItemScroll_dtor

// @f4 0x14106c420
namespace ns_CombatInventoryItemStaff_dtor {
// CombatInventoryItemStaff_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

struct CombatInventoryItemStaff {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemStaff_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          Item_pObject;   // 10
    Shared* Item_spInstanceData;  // 18
};

void CombatInventoryItemStaff::CombatInventoryItemStaff_dtor()
{
    Shared* object = Item_spInstanceData;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemStaff_dtor

// @f4 0x14106c450
namespace ns_CombatMagicCasterArmor_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterArmor_dtor

// @f4 0x14106c490
namespace ns_CombatMagicCasterBoundItem_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterBoundItem_dtor

// @f4 0x14106c4d0
namespace ns_CombatMagicCasterChameleon_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterChameleon_dtor

// @f4 0x14106c510
namespace ns_CombatMagicCasterCloak_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterCloak_dtor

// @f4 0x14106c550
namespace ns_CombatMagicCasterDisarm_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterDisarm_dtor

// @f4 0x14106c590
namespace ns_CombatMagicCasterInvisibility_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterInvisibility_dtor

// @f4 0x14106c5d0
namespace ns_CombatMagicCasterLight_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterLight_dtor

// @f4 0x14106c610
namespace ns_CombatMagicCasterOffensive_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterOffensive_dtor

// @f4 0x14106c650
namespace ns_CombatMagicCasterParalyze_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterParalyze_dtor

// @f4 0x14106c690
namespace ns_CombatMagicCasterRestore_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterRestore_dtor

// @f4 0x14106c6d0
namespace ns_CombatMagicCasterScript_dtor {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

class CombatMagicCaster
{
public:
    const void* const* vtable;  // 00
    uint32_t refCount;          // 08
    uint32_t unk0C;             // 0C
    NiRefObject* held;          // 10

    void CombatMagicCasterScript_dtor();
};

extern const void* CombatMagicCaster_vftable[];

void CombatObjectBase_dtor(CombatMagicCaster* object);

// Destroys the caster: releases the held reference, then runs the NiRefObject base teardown.
void CombatMagicCaster::CombatMagicCasterScript_dtor()
{
    vtable = CombatMagicCaster_vftable;
    NiRefObject* object = held;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    CombatObjectBase_dtor(this);
}
}   // namespace ns_CombatMagicCasterScript_dtor

// @f4 0x14106c710
namespace ns_CombatMagicCasterStagger_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterStagger_dtor

// @f4 0x14106c750
namespace ns_CombatMagicCasterSummon_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterSummon_dtor

// @f4 0x14106c790
namespace ns_CombatMagicCasterTargetEffect_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterTargetEffect_dtor

// @f4 0x14106c7d0
namespace ns_CombatMagicCasterWard_dtor {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatInventoryItemMagic {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatInventoryItemMagic* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const CombatMagicCaster_vftable[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster(CombatMagicCaster* caster)
{
    caster->vtable = CombatMagicCaster_vftable;
    CombatInventoryItemMagic* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace ns_CombatMagicCasterWard_dtor

// @f4 0x14106c810
class Sub {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

struct Target {
    char pad[0x20];
    Sub sub;
};

struct Holder {
    Target* p;
    void* q;
};

Holder* CombatHandlePtr_Actor_operator_assign_CombatMagicCaster(Holder* self, Holder* other)
{
    Target* n = other->p;
    Target* old = self->p;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->sub.ref);
        self->p = n;
        if (old) {
            Sub* s = &old->sub;
            if (((_InterlockedExchangeAdd(&s->ref, -1) - 1) & 0x3ff) == 0) s->FUN_Destroy();
        }
    }
    self->q = other->q;
    return self;
}

// @f4 0x14106c870  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_CombatInventoryItemMagic_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x14106cc20
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterArmor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterArmor(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterArmor

// @f4 0x14106cc80
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterBoundItem {
// Deleting destructor of the bound-item combat magic caster auto-registration creator.
// Restores the base creator vtable on every subobject, then releases the instance
// through the memory manager when the destructor flags ask for it.
// src: PDB 1.10.155

extern void* IBSTCreator_CombatObjectBase_vftable[];          // IBSTCreator<CombatObjectBase>::vftable  src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];  // memory manager initialization buffer
extern unsigned MemoryManager_Instance_uiinitFence;         // memory manager initialization fence

void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);  // MemoryManager::Deallocate  src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                   // MemoryManager::UpdateInitState  src: PDB 1.10.155

// AutoRegisterCombatMagicCaster<CombatMagicCasterBoundItem>  src: PDB 1.10.155
struct CombatMagicCasterBoundItemCreator
{
    void** baseVftable0;  // +0x00
    void** baseVftable1;  // +0x08
    void** baseVftable2;  // +0x10
    void** baseVftable3;  // +0x18
    void** baseVftable4;  // +0x20
};

void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterBoundItem(CombatMagicCasterBoundItemCreator* self, int flags)
{
    void** baseVftable = IBSTCreator_CombatObjectBase_vftable;
    self->baseVftable4 = baseVftable;
    self->baseVftable3 = baseVftable;
    self->baseVftable2 = baseVftable;
    self->baseVftable1 = baseVftable;
    self->baseVftable0 = baseVftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterBoundItem

// @f4 0x14106cce0
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterChameleon {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterChameleon(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterChameleon

// @f4 0x14106cd40
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterCloak {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterCloak(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterCloak

// @f4 0x14106cda0
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterDisarm {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterDisarm(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterDisarm

// @f4 0x14106ce00
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterInvisibility {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct CombatMagicCasterObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterInvisibility(CombatMagicCasterObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterInvisibility

// @f4 0x14106ce60
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterLight {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterLight(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterLight

// @f4 0x14106cec0
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterOffensive {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterOffensive(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterOffensive

// @f4 0x14106cf20
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterParalyze {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);


template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct CombatCreatorRegistration
{
    IBSTCreator<CombatObjectBase> first;
    IBSTCreator<CombatObjectBase> second;
    IBSTCreator<CombatObjectBase> third;
    IBSTCreator<CombatObjectBase> fourth;
    IBSTCreator<CombatObjectBase> fifth;

    ~CombatCreatorRegistration() {}

    CombatCreatorRegistration* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterParalyze(uint32_t flags);
};

CombatCreatorRegistration* CombatCreatorRegistration::AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterParalyze(uint32_t flags)
{
    this->CombatCreatorRegistration::~CombatCreatorRegistration();

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterParalyze

// @f4 0x14106cf80
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterReanimate {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterReanimate(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterReanimate

// @f4 0x14106cfe0
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterRestore {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterRestore(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterRestore

// @f4 0x14106d040
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterScript {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterScript(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterScript

// @f4 0x14106d0a0
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterStagger {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterStagger(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterStagger

// @f4 0x14106d100
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterSummon {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterSummon(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterSummon

// @f4 0x14106d160
namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterTargetEffect {
template <class T> class IBSTCreator {
public:
    virtual void Create();
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, int c);

// src: RTTI -- ?$AutoRegisterCombatMagicCaster@VCombatMagicCasterTargetEffect@@@?A0x359f1483, virtual slot 0.
extern "C" void* AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterTargetEffect(char* self, int reg)
{
    IBSTCreator<CombatObjectBase> tmp;
    void* vt = *(void**)&tmp;
    *(void**)(self + 0x20) = vt;
    *(void**)(self + 0x18) = vt;
    *(void**)(self + 0x10) = vt;
    *(void**)(self + 8) = vt;
    *(void**)self = vt;
    if (reg & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_scalar_deleting_dtor_CombatMagicCasterTargetEffect

// @f4 0x14106d1c0
namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterWard_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_CombatMagicCasterWard_scalar_deleting_dtor(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_18 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_10 = &IBSTCreator_CombatObjectBase_vftable;
    object->field_08 = &IBSTCreator_CombatObjectBase_vftable;
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatMagicCaster_CombatMagicCasterWard_scalar_deleting_dtor

// @f4 0x14106d220
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x14106d270
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x14106d2c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x14106d310
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x14106d360
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterDisarm@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterDisarm@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x14106d3b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x14106d400
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x14106d450
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x14106d4a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x14106d4f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x14106d540
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x14106d590
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x14106d5e0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x14106d630
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x14106d680
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x14106d6d0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x14106d720
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x14106d770
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x14106d7c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x14106d810
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x14106d860
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x14106d8b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCaster {

template <class Object>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
};

template <class Object>
IBSTCreator<Object>::~IBSTCreator() {}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<CombatObjectBase>* AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemMagicT(IBSTCreator<CombatObjectBase>* creator,
                                           uint32_t deletionFlags) {
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (deletionFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCaster

// @f4 0x14106d900
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x14106d950
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x14106d9a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x14106d9f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x14106da40
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x14106da90
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x14106dae0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x14106db30
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;

    IBSTCreator* AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCasterSummon(uint32_t flags);
};

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Scalar deleting destructor: destroys the creator and frees it when bit 0 of the flags is set.
template <class T>
IBSTCreator<T>* IBSTCreator<T>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCasterSummon(uint32_t flags)
{
    this->IBSTCreator<T>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x14106db80
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCaster_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCaster_2

// @f4 0x14106dbd0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x14106dc20
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x14106dc70
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x14106dcc0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x14106dd10
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x14106dd60
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x14106ddb0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCaster_3 {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

template <class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll(uint8_t flags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (flags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCaster_3

// @f4 0x14106de00
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x14106de50
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x14106dea0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x14106def0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x14106df40
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterRestore@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterRestore@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x14106df90
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x14106dfe0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterStagger@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterStagger@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x14106e030
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterSummon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterSummon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x14106e080
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCaster_4 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterTargetEffect@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterTargetEffect@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCaster_4

// @f4 0x14106e0d0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterWard@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterWard@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x14106e120
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterArmor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x14106e170
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* IBSTCreator_CombatObjectBase_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct StaffCombatItemRegistration
{
    const void* dispatch;

    StaffCombatItemRegistration* AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff(uint32_t flags);
};

StaffCombatItemRegistration* StaffCombatItemRegistration::AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff(uint32_t flags)
{
    dispatch = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x14106e1c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterChameleon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x14106e210
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x14106e260
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterDisarm@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterDisarm@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x14106e2b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterInvisibility@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterInvisibility@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x14106e300
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterLight@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x14106e350
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterOffensive@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x14106e3a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterParalyze@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x14106e3f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterReanimate@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x14106e440
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterRestore@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterRestore@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x14106e490
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterScript@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterScript@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x14106e4e0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterStagger@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterStagger@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x14106e530
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterSummon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterSummon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x14106e580
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterTargetEffect@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterTargetEffect@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x14106e5d0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterWard@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterWard@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x14106e620
namespace ns_AutoRegisterCombatObject_CombatMagicCasterArmor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterArmor@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterArmor@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterArmor@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterArmor, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterArmor@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterArmor> : public AutoRegisterCreator<CombatMagicCasterArmor, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterArmor>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterArmor>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterArmor>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterArmor_scalar_deleting_dtor

// @f4 0x14106e670
namespace ns_AutoRegisterCombatObject_CombatMagicCasterBoundItem_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterBoundItem@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterBoundItem@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterBoundItem@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterBoundItem, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterBoundItem@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterBoundItem> : public AutoRegisterCreator<CombatMagicCasterBoundItem, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterBoundItem>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterBoundItem>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterBoundItem>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterBoundItem_scalar_deleting_dtor

// @f4 0x14106e6c0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterChameleon_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterChameleon@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterChameleon@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterChameleon@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterChameleon, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterChameleon@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterChameleon> : public AutoRegisterCreator<CombatMagicCasterChameleon, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterChameleon>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterChameleon>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterChameleon>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterChameleon_scalar_deleting_dtor

// @f4 0x14106e710
namespace ns_AutoRegisterCombatObject_CombatMagicCasterCloak_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterCloak@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterCloak@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterCloak@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterCloak, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterCloak@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterCloak> : public AutoRegisterCreator<CombatMagicCasterCloak, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterCloak>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterCloak>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterCloak>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterCloak_scalar_deleting_dtor

// @f4 0x14106e760
namespace ns_AutoRegisterCombatObject_CombatMagicCasterDisarm_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterDisarm@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterDisarm@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterDisarm@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterDisarm, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterDisarm@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterDisarm> : public AutoRegisterCreator<CombatMagicCasterDisarm, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterDisarm>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterDisarm>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterDisarm>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterDisarm_scalar_deleting_dtor

// @f4 0x14106e7b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCasterInvisibility {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterInvisibility@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterInvisibility@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterInvisibility@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterInvisibility, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterInvisibility@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterInvisibility> : public AutoRegisterCreator<CombatMagicCasterInvisibility, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterInvisibility>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterInvisibility>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterInvisibility>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCasterInvisibility

// @f4 0x14106e800
namespace ns_AutoRegisterCombatObject_CombatMagicCasterLight_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterLight@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterLight@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterLight@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterLight, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterLight@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterLight> : public AutoRegisterCreator<CombatMagicCasterLight, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterLight>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterLight>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterLight>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterLight_scalar_deleting_dtor

// @f4 0x14106e850
namespace ns_AutoRegisterCombatObject_CombatMagicCasterOffensive_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterOffensive@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterOffensive@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterOffensive@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterOffensive, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterOffensive@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterOffensive> : public AutoRegisterCreator<CombatMagicCasterOffensive, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterOffensive>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterOffensive>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterOffensive>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterOffensive_scalar_deleting_dtor

// @f4 0x14106e8a0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterParalyze_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterParalyze@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterParalyze@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterParalyze@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterParalyze, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterParalyze@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterParalyze> : public AutoRegisterCreator<CombatMagicCasterParalyze, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterParalyze>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterParalyze>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterParalyze>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterParalyze_scalar_deleting_dtor

// @f4 0x14106e8f0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterReanimate_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterReanimate@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterReanimate@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterReanimate@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterReanimate, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterReanimate@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterReanimate> : public AutoRegisterCreator<CombatMagicCasterReanimate, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterReanimate>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterReanimate>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterReanimate>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterReanimate_scalar_deleting_dtor

// @f4 0x14106e940
namespace ns_AutoRegisterCombatObject_CombatMagicCasterRestore_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterRestore@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterRestore@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterRestore@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterRestore, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterRestore@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterRestore> : public AutoRegisterCreator<CombatMagicCasterRestore, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterRestore>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterRestore>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterRestore>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterRestore_scalar_deleting_dtor

// @f4 0x14106e990
namespace ns_AutoRegisterCombatObject_CombatMagicCasterScript_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterScript@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterScript@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterScript@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterScript, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterScript@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterScript> : public AutoRegisterCreator<CombatMagicCasterScript, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterScript>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterScript>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterScript>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterScript_scalar_deleting_dtor

// @f4 0x14106e9e0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterStagger_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterStagger@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterStagger@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterStagger@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterStagger, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterStagger@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterStagger> : public AutoRegisterCreator<CombatMagicCasterStagger, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterStagger>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterStagger>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterStagger>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterStagger_scalar_deleting_dtor

// @f4 0x14106ea30
namespace ns_AutoRegisterCombatObject_CombatMagicCasterSummon_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterSummon@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterSummon@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterSummon@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterSummon, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterSummon@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterSummon> : public AutoRegisterCreator<CombatMagicCasterSummon, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterSummon>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterSummon>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterSummon>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterSummon_scalar_deleting_dtor

// @f4 0x14106ea80
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCasterTargetEffect {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterTargetEffect@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterTargetEffect@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterTargetEffect@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterTargetEffect, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterTargetEffect@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterTargetEffect> : public AutoRegisterCreator<CombatMagicCasterTargetEffect, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterTargetEffect>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterTargetEffect>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterTargetEffect>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMagicCasterTargetEffect

// @f4 0x14106ead0
namespace ns_AutoRegisterCombatObject_CombatMagicCasterWard_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterWard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMagicCasterWard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMagicCasterWard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMagicCasterWard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMagicCasterWard@@@@)
template <>
class AutoRegisterCombatObject<CombatMagicCasterWard> : public AutoRegisterCreator<CombatMagicCasterWard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMagicCasterWard>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMagicCasterWard>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMagicCasterWard>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMagicCasterWard_scalar_deleting_dtor

// @f4 0x14106eb20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x14106eb70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x14106ebc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x14106ec10
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x14106ec60
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm {
// Self-registration helper for the combat-object create factories: the object registers itself
// with its factory manager on construction and unregisters when it is released.
// src: RTTI (?$AutoRegisterCreator@... and its IBSTCreator<CombatObjectBase> base vtable).


template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

class CombatInventoryItemMagic;
class CombatMagicCasterDisarm;


template <class T, uint32_t N>
class BSTCreateFactoryManager;

// The manager's registration guard is a spin lock whose owning-thread state word lives at
// MemoryManager_Instance_uiinitFence; MemoryManager_Instance_cbuffer is the manager object itself.
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* owner, int32_t* lockState);
void MemoryManager_Deallocate(void* manager, void* creator, bool remove);

template <class T, class TManager>
class AutoRegisterCreator : public IBSTCreator<CombatObjectBase> {
public:
    void* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic(uint32_t a_flags);
};

typedef CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm> DisarmItemMagic;
typedef BSTCreateFactoryManager<CombatObjectBase, 0xCAA> CombatObjectFactoryManager;

void* AutoRegisterCreator<DisarmItemMagic, CombatObjectFactoryManager>::AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic(uint32_t a_flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x14106ecb0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x14106ed00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x14106ed50
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x14106eda0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x14106edf0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x14106ee40
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x14106ee90
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x14106eee0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x14106ef30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x14106ef80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x14106efd0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x14106f020
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x14106f070
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x14106f0c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x14106f110
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x14106f160
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x14106f1b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterInvisibility@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x14106f200
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x14106f250
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x14106f2a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x14106f2f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x14106f340
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x14106f390
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x14106f3e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x14106f430
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterSummon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x14106f480
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x14106f4d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x14106f520
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x14106f570
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x14106f5c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x14106f610
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x14106f660
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x14106f6b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterInvisibility@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x14106f700
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x14106f750
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x14106f7a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x14106f7f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x14106f840
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatInventoryItemMagicT_CombatInventoryItemScroll_CombatMagicCasterRestore_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x14106f890
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatInventoryItemMagicT_CombatInventoryItemScroll_CombatMagicCasterScript_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x14106f8e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterStagger(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterStagger(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x14106f930
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x14106f980
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {

template <class Object>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
};

template <class Object>
IBSTCreator<Object>::~IBSTCreator() {}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<CombatObjectBase>* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(IBSTCreator<CombatObjectBase>* creator,
                                           uint32_t deletionFlags) {
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (deletionFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x14106f9d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x14106fa20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterArmor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterArmor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x14106fa70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatInventoryItemMagicT_CombatInventoryItemStaff_CombatMagicCasterBoundItem_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x14106fac0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


// Factory interface for creating objects of type T.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// A registered creator of combat objects.
class CombatObjectCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatObjectCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
CombatObjectCreator* CombatObjectCreator::AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon(uint32_t flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x14106fb10
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterCloak(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterCloak(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x14106fb60
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatInventoryItemMagicT_CombatInventoryItemStaff_CombatMagicCasterDisarm_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x14106fbb0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterInvisibility(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterInvisibility(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x14106fc00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatInventoryItemMagicT_CombatInventoryItemStaff_CombatMagicCasterLight_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x14106fc50
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatInventoryItemMagicT_CombatInventoryItemStaff_CombatMagicCasterOffensive_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x14106fca0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x14106fcf0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x14106fd40
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x14106fd90
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for CombatObjectBase factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x14106fde0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatInventoryItemMagicT_CombatInventoryItemStaff_CombatMagicCasterStagger_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x14106fe30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatInventoryItemMagicT_CombatInventoryItemStaff_CombatMagicCasterSummon_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x14106fe80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x14106fed0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatInventoryItemMagicT_CombatInventoryItemStaff_CombatMagicCasterWard_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x14106ff20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterArmor_CombatObjectBase {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatMagicCasterArmor, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatMagicCasterArmor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterArmor_CombatObjectBase

// @f4 0x14106ff70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterBoundItem_CombatObjectBase {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatMagicCasterBoundItem, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatMagicCasterBoundItem_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterBoundItem_CombatObjectBase

// @f4 0x14106ffc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase

// @f4 0x141070010
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterCloak_CombatObjectBase {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatMagicCasterCloak, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatMagicCasterCloak_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterCloak_CombatObjectBase

// @f4 0x141070060
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase

// @f4 0x1410700b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterInvisibility_CombatObjectBase {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatMagicCasterInvisibility, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatMagicCasterInvisibility_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterInvisibility_CombatObjectBase

// @f4 0x141070100
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterLight_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterLight(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterLight(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterLight_CombatObjectBase

// @f4 0x141070150
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterOffensive_CombatObjectBase {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatMagicCasterOffensive, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatMagicCasterOffensive_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterOffensive_CombatObjectBase

// @f4 0x1410701a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase

// @f4 0x1410701f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase

// @f4 0x141070240
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterRestore_CombatObjectBase {
struct MemoryManager;
struct CombatObjectCreator
{
    const void* vtable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* IBSTCreator_CombatObjectBase_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

CombatObjectCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterRestore_CombatObjectBase(CombatObjectCreator* creator, uint32_t flags)
{
    creator->vtable = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterRestore_CombatObjectBase

// @f4 0x141070290
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterScript_CombatObjectBase

// @f4 0x1410702e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterStagger_CombatObjectBase {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatMagicCasterStagger, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatMagicCasterStagger_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterStagger_CombatObjectBase

// @f4 0x141070330
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase {
// AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase: deleting destructor of a creator for CombatObjectBase
// objects. Unwinds to IBSTCreator<CombatObjectBase>, then returns the object to its pool when
// bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);


template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class CombatObjectBaseDerivedCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatObjectBaseDerivedCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase(unsigned int a_flags);
};

CombatObjectBaseDerivedCreator* CombatObjectBaseDerivedCreator::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase(unsigned int a_flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterSummon_CombatObjectBase

// @f4 0x141070380
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterTargetEffect_CombatObjectBase {
extern const unsigned char IBSTCreator_CombatObjectBase_vftable[]; // IBSTCreator<CombatObjectBase> vftable // src: RTTI
extern unsigned char MemoryManager_Instance_cbuffer[];       // MemoryManager init buffer // src: PDB 1.10.155
extern unsigned int MemoryManager_Instance_uiinitFence;          // MemoryManager init fence // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* apBuffer, unsigned int* apFence);   // MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* apBuffer, void* apMemory, bool abFree); // MemoryManager::Deallocate // src: PDB 1.10.155

// Creator of CombatMagicCasterTargetEffect registered in the combat object factory.
// Only the base-class vftable is needed here, so declare just that slot. // src: RTTI
struct CombatMagicCasterTargetEffectCreator {
    void* vfptr;
};

// Scalar deleting destructor of AutoRegisterCreator<CombatMagicCasterTargetEffect,
// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>. // src: PDB 1.10.155
CombatMagicCasterTargetEffectCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterTargetEffect_CombatObjectBase(CombatMagicCasterTargetEffectCreator* apCreator, unsigned char aFlags)
{
    apCreator->vfptr = const_cast<void*>(static_cast<const void*>(IBSTCreator_CombatObjectBase_vftable));
    if (aFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apCreator, false);
    }
    return apCreator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterTargetEffect_CombatObjectBase

// @f4 0x1410703d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMagicCasterWard_CombatObjectBase

// @f4 0x141070420
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x141070470
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x1410704c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x141070510
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x141070560
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x1410705b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x141070600
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x141070650
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x1410706a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for combat object factories.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x1410706f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141070740
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141070790
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x1410707e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Registered creator of one combat object type (BSTDerivedCreator, RTTI).
class CombatObjectCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatObjectBase* Create();

    CombatObjectCreator* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
CombatObjectCreator* CombatObjectCreator::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger(uint32_t flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x141070830
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141070880
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x1410708d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x141070920
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x141070970
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x1410709c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x141070a10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x141070a60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x141070ab0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x141070b00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x141070b50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x141070ba0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<CombatObjectBase> vtable stored in the scalar deleting destructor)
IBSTCreator<CombatObjectBase>* CombatObjectBaseCreator_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x141070bf0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141070c40
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x141070c90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x141070ce0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

extern const void* IBSTCreator_CombatObjectBase_vftable[];

struct CombatObjectCreator
{
    const void* dispatch;

    CombatObjectCreator* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger(uint8_t deletionFlags);
};

CombatObjectCreator* CombatObjectCreator::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger(uint8_t deletionFlags)
{
    dispatch = IBSTCreator_CombatObjectBase_vftable;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x141070d30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: reasoned name (a combat-object creator scalar deleting destructor; the base IBSTCreator destructor is inline)
IBSTCreator<CombatObjectBase>* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141070d80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x141070dd0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141070e20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x141070e70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
// IBSTCreator<CombatObjectBase>'s scalar deleting destructor: frees the creator on the engine heap when asked.
// src: RTTI (??_7?$IBSTCreator@VCombatObjectBase@@@@6B@)

class CombatObjectBase;

extern uint8_t MemoryManager_Instance_cbuffer[];   // the engine heap
extern int32_t MemoryManager_Instance_uiinitFence;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
    virtual T* Create();   // pure in the original; Clang gives an abstract class no deleting destructor

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x141070ec0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x141070f10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x141070f60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x141070fb0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x141071000
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x141071050
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x1410710a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze {
// Deleting destructor of the auto-registering combat object factory for paralysis scrolls: resets the object to the
// creator interface and frees it when asked to.  src: RTTI (class names)

class CombatObjectBase;            // src: RTTI
class CombatInventoryItemScroll;   // src: RTTI
class CombatMagicCasterParalyze;   // src: RTTI

template <class Item, class Caster>
class CombatInventoryItemMagicT;   // src: RTTI

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

template <class Base>
class IBSTCreator  // src: RTTI
{
public:
	virtual ~IBSTCreator() {}
};

template <class Derived, class Base>
struct BSTDerivedCreator;  // src: RTTI

template <class Key, class Base, int SIZE>
class BSTCreateFactoryManager;  // src: RTTI

template <class Creator, class Manager>
class AutoRegisterFactory : public IBSTCreator<CombatObjectBase>  // src: RTTI
{
public:
	AutoRegisterFactory() {}

	static void operator delete(void* a_memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, false);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template AutoRegisterFactory<
	BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>,
	BSTCreateFactoryManager<uint32_t, CombatObjectBase, 0x200> >::AutoRegisterFactory();
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x1410710f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141071140
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x141071190
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x1410711e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141071230
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x141071280
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x1410712d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141071320
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x141071370
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x1410713c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon {
extern const void* IBSTCreator_CombatObjectBase_vftable[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
// src: RTTI IBSTCreator<CombatObjectBase> identifies the deleting destructor.
void* DeleteCombatObjectCreator(void* creator, unsigned int flags)
{
    *static_cast<const void**>(creator) = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141071410
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x141071460
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x1410714b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x141071500
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x141071550
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x1410715a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x1410715f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141071640
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x141071690
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x1410716e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x141071730
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x141071780
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x1410717d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);


template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard(uint32_t deletionFlags);
};

template <>
IBSTCreator<CombatObjectBase>* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard(uint32_t deletionFlags)
{
    this->IBSTCreator::~IBSTCreator();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x141071820
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterArmor_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterArmor_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterArmor_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterArmor_CombatObjectBase

// @f4 0x141071870
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterBoundItem_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterBoundItem_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterBoundItem_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterBoundItem_CombatObjectBase

// @f4 0x1410718c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterChameleon_CombatObjectBase

// @f4 0x141071910
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterCloak_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterCloak_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterCloak_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterCloak_CombatObjectBase

// @f4 0x141071960
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterDisarm_CombatObjectBase

// @f4 0x1410719b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterInvisibility_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterInvisibility_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterInvisibility_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterInvisibility_CombatObjectBase

// @f4 0x141071a00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterLight_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterLight_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterLight_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterLight_CombatObjectBase

// @f4 0x141071a50

extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Creator interface; its vftable lives in the game's rdata (external key function).
template<class T>
class IBSTCreator {
public:
    IBSTCreator(uint8_t flags) throw();

    virtual void Run();
};

template<class T>
IBSTCreator<T>::IBSTCreator(uint8_t flags) throw()
{
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

// Stand-in for the creator object (Q5 flagged until include/ has the class).
class LocalCreator {
public:
    void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterOffensive_CombatObjectBase(uint8_t flags);
};

void* LocalCreator::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterOffensive_CombatObjectBase(uint8_t flags)
{
    __assume(this != 0);
    new (this) IBSTCreator<CombatObjectBase>(flags);
    return this;
}

// @f4 0x141071aa0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterParalyze_CombatObjectBase

// @f4 0x141071af0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMagicCasterReanimate_CombatObjectBase
