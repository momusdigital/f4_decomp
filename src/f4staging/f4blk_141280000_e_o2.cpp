// src/f4staging/f4blk_141280000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14128e120
namespace f4m_14128e120 {
class TESObjectREFR;
class NiAVObject;

namespace nsInventory3DManager {
    class WorkshopMenuItemLoadTask;
}

typedef nsInventory3DManager::WorkshopMenuItemLoadTask WorkshopLoadTask;

extern const void* const DAT_142d28d58[];
extern const void* const DAT_142d28e10[];

uint32_t* FUN_140411410(TESObjectREFR* reference, uint32_t* handle);
void FUN_140d241c0(const uint32_t* handle);
void FUN_140bff060(WorkshopLoadTask* task);

// src: RTTI (WorkshopMenuItemLoadTask) and the reference cleanup before base destruction.
void DestroyWorkshopMenuItemLoadTask(WorkshopLoadTask* task)
{
    unsigned char* storage = reinterpret_cast<unsigned char*>(task);
    *reinterpret_cast<const void* const**>(storage) = DAT_142d28d58;
    *reinterpret_cast<const void* const**>(storage + 0x60) = DAT_142d28e10;
    TESObjectREFR*& preview = *reinterpret_cast<TESObjectREFR**>(storage + 0xe0);

    if (preview) {
        typedef void (*Set3D)(TESObjectREFR*, NiAVObject*, bool);
        Set3D* dispatch = *reinterpret_cast<Set3D**>(preview);
        dispatch[136](preview, nullptr, true);

        uint32_t handle;
        FUN_140d241c0(FUN_140411410(preview, &handle));
    }
    FUN_140bff060(task);
}
}   // namespace f4m_14128e120

// @f4 0x14128e4a0
namespace f4m_14128e4a0 {
void FUN_141291210(char*, uint64_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14128e4a0(uint64_t p0, char* p1)
{
    uint64_t l30;
    l30 = p0;
    FUN_141291210((p1 + 0x28), &l30);
}
}   // namespace f4m_14128e4a0

// @f4 0x14128ec60
namespace f4m_14128ec60 {
// FUN_14128ec60: 317 bytes.
// Real name (PC_PDB_2019): <lambda_e8e2c18fc34949482e59d0caae4d60e5>::operator()
// Original source file: Game/Interface/Inventory3DManager.cpp
// Tag it: // src: PC_PDB_2019 0x14128ec60
// Read it with `python3 f4check.py --disasm 0x14128ec60` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

struct NiRTTI {
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

extern const NiRTTI DAT_145c0a1f8;

class NiNode;
class NiSwitchNode;
class NiFadeNode;
class BSFadeNode;
class BSTriShape;
class BSLightingShaderProperty;
class NiGeometry;
class NiParticleSystem;
class NiParticles;
class NiLight;
class BSLines;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() = 0;

    volatile long m_uiRefCount;
    unsigned int m_padding;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const = 0;
    virtual const NiNode* IsNode() const = 0;
    virtual NiNode* IsNode() = 0;
    virtual const NiSwitchNode* IsSwitchNode() const = 0;
    virtual NiSwitchNode* IsSwitchNode() = 0;
    virtual const NiFadeNode* IsFadeNode() const = 0;
    virtual NiFadeNode* IsFadeNode() = 0;
    virtual const BSFadeNode* IsBSFadeNode() const = 0;
    virtual BSFadeNode* IsBSFadeNode() = 0;
    virtual const BSTriShape* IsBSTriShape() const = 0;
    virtual BSTriShape* IsBSTriShape() = 0;
    virtual const BSLightingShaderProperty* IsLightingShaderProperty() const = 0;
    virtual BSLightingShaderProperty* IsLightingShaderProperty() = 0;
    virtual const NiGeometry* IsGeometry() const = 0;
    virtual NiGeometry* IsGeometry() = 0;
    virtual NiParticles* IsParticlesGeom() = 0;
    virtual NiParticleSystem* IsParticleSystem() = 0;
    virtual BSLines* IsLinesGeom() = 0;
    virtual NiLight* IsLight() = 0;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

struct NiTransform {
    float rotation[12];
    float scale;
    float translation[3];
};

struct NiBound {
    float center[3];
    float radius;
};

template <class T, class Owner>
struct NiTFlags {
    unsigned __int64 m_flags;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

const char* BSstristr(const char* apString1, const char* apString2);

enum BSVisitControl {
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};

struct CalcWorldBoundVisitor;
BSVisitControl FUN_14128ec60(CalcWorldBoundVisitor* visitor, NiAVObject* apObj);

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
public:
    Key key;
    Value value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    void* pHeap;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key, class Value, template <class, class> class Storage,
          class HashPolicy, class Allocator, unsigned int BucketCount>
struct BSTScatterTableTraits {
public:
    typedef Key key_type;
    typedef Value value_type;
    typedef Storage<Key, Value> storage_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value> {
public:
    BSTScatterTableEntry* pNext;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::storage_type storage_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
    };

    template <class PreviousValueHandler>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue,
               const key_type& aKey, const value_type& aValue,
               PreviousValueHandler& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
struct BSTScatterTableBase
    : public BSTScatterTableKernel<Traits>,
      public BSTScatterTableScrapAllocator<typename Traits::entry_type> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::storage_type storage_type;
    typedef typename Traits::entry_type entry_type;

    entry_type* pTable;

private:
    friend BSVisitControl FUN_14128ec60(CalcWorldBoundVisitor* visitor, NiAVObject* apObj);
    void Rehash();
};

typedef NiPointer<NiAVObject> InventoryKey;
typedef NiNode* InventoryValue;
typedef BSTScatterTableDefaultHashPolicy<InventoryKey> InventoryHashPolicy;
typedef BSTScatterTableEntry<InventoryKey, InventoryValue, BSTScatterTableDefaultKVStorage> InventoryEntry;
typedef BSTScatterTableScrapAllocator<InventoryEntry> InventoryAllocator;
typedef BSTScatterTableTraits<InventoryKey, InventoryValue, BSTScatterTableDefaultKVStorage,
                              InventoryHashPolicy, InventoryAllocator, 8> InventoryTraits;
typedef BSTScatterTableKernel<InventoryTraits> InventoryTableKernel;
typedef BSTScatterTableBase<InventoryTraits> InventoryTable;
typedef InventoryTableKernel::NoOpPreviousValueFunctor InventoryPreviousValueHandler;

struct InventoryTableCapture {
    void* m_context;
    InventoryTable m_table;
};

struct CalcWorldBoundVisitor {
    InventoryTableCapture* m_data;
};

// src: PC_PDB_2019 0x14128ec60
BSVisitControl FUN_14128ec60(CalcWorldBoundVisitor* visitor, NiAVObject* apObj)
{
    if (!apObj->IsLight() && !apObj->IsParticleSystem()) {
        const NiRTTI* rtti = apObj->GetRTTI();
        while (rtti) {
            if (rtti == &DAT_145c0a1f8)
                goto addToTable;
            rtti = rtti->m_pkBaseRTTI;
        }
        if (!BSstristr(apObj->m_kName.QString(), "TritiumDot") &&
            !BSstristr(apObj->m_kName.QString(), "ScreenGlowEffect"))
            return kContinue;
    }

addToTable:
    NiNode* parent = apObj->m_pkParent;
    NiPointer<NiAVObject> key;
    key.m_pObject = apObj;
    _InterlockedIncrement(&apObj->m_uiRefCount);
    InventoryTable* table = &visitor->m_data->m_table;
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(apObj), 0);
    const unsigned int hash = crc;
    BSTScatterTableKernel<InventoryTraits>::NoOpPreviousValueFunctor handler;
    while (!table->SetAt(table->pTable, hash, key, parent, handler))
        table->Rehash();
    if (_InterlockedDecrement(&apObj->m_uiRefCount) == 0)
        apObj->DeleteThis();
    return kContinue;
}
}   // namespace f4m_14128ec60

// @f4 0x14128edb0
namespace f4m_14128edb0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14128edb0(void* p0, char* p1, char* p2)
{
    char* v1 = *reinterpret_cast<char**>(p2);
    char* v2 = *reinterpret_cast<char**>(p1);
    (*reinterpret_cast<void (***)(char*, char*)>(p2))[61](p2, v2);
    return 1;
}
}   // namespace f4m_14128edb0

// @f4 0x14128ede0
namespace f4m_14128ede0 {
struct ApplyArgument;

// Object receiving the argument through virtual slot 61.
class ApplyTarget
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Apply(ApplyArgument* argument);
};

// Visitor that applies its stored argument to every target.
struct ApplyVisitor
{
    ApplyArgument* argument;

    int FUN_14128ede0(ApplyTarget* target);
};

// Applies the argument to the target and continues the visit.
int ApplyVisitor::FUN_14128ede0(ApplyTarget* target)
{
    target->Apply(argument);
    return 1;
}
}   // namespace f4m_14128ede0

// @f4 0x14128ee20
namespace f4m_14128ee20 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0(void* value, bool flag);
};

int FUN_14128ee20(void* context, void* const& value, Object* object)
{
    object->unknown1d0(value, true);
    return 1;
}
}   // namespace f4m_14128ee20

// @f4 0x14128ee50
namespace f4m_14128ee50 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0(uint64_t value, bool flag);
};

int FUN_14128ee50(const uint64_t& value, Object* object)
{
    object->unknown1d0(value, true);
    return 1;
}
}   // namespace f4m_14128ee50
