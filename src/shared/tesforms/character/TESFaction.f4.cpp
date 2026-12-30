// Functions of shared/tesforms/character/TESFaction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <float.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"
#include "shared/TESMagicTargetForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSPropertySheet.h"

// @f4 0x1405a4520  shared/tesforms/character/TESFaction.cpp:60
namespace ns_TESFaction_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class DestructibleObjectData;
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A form's reactions to other factions and races.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESReactionForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESReactionForm();
    virtual ~TESReactionForm();
    uint8_t pad08[0x18];
};

class TESNPC;
// One rank of a faction.  src: PC_PDB_2019 (struct name)
struct RANK_DATA;
// A game time used by the AI.  src: PC_PDB_2019 (class name); layout src: reasoned
class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}
    float fTime;
};

// A group actors belong to, with ranks, crimes and vendors.  src: PC_PDB_2019 (class name, field names)
class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESFaction();
    virtual ~TESFaction();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    // A BSTHashMap<const TESNPC*, unsigned int>.  src: PC_PDB_2019 (field name)
    void* pCrimeGoldMap;
    // FACTION_DATA, FACTION_CRIME_DATA and FACTION_VENDOR_DATA (set by InitializeData).  src: PC_PDB_2019 (field names);
    // layout src: reasoned
    uint8_t data[0x8];
    uint8_t CrimeData[0x48];
    uint8_t VendorData[0x38];
    BSSimpleList<RANK_DATA*> m_rankDataList;
    int iMajorCrime;
    int iMinorCrime;
    AITimeStamp fResistArrestTimeStamp;
    float fPCEnemyFlagTimeStamp;
};

TESFaction::TESFaction()
{
    m_rankDataList.m_item = 0;
    m_rankDataList.m_pkNext = 0;
    // The reduced class declaration omits virtual slots before InitializeData.
    TESFaction::InitializeData();
    formType = 0xe;
}
}   // namespace ns_TESFaction_ctor

// @f4 0x1405a5790  shared/tesforms/character/TESFaction.cpp:606
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void* AllocateFromHeap(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct EntryName {
    void BGSLocalizedString_ctor();

    void* text;
};

struct EntryData {
    void TESTexture_ctor();

    void* unk00;
    void* unk08;
};

// Entry kept in the owner's list: two names and a data block.
struct Entry {
    static void* operator new(size_t size) { return AllocateFromHeap(size); }
    static void operator delete(void* memory);

    Entry()
    {
        name.BGSLocalizedString_ctor();
        label.BGSLocalizedString_ctor();
        data.TESTexture_ctor();
    }

    EntryName name;
    EntryName label;
    EntryData data;
};

template <class T> struct SimpleList {
    struct Node {
        static void* operator new(size_t size) { return AllocateFromHeap(size); }
        static void operator delete(void* memory);

        Node(T* value) : item(value), next(0) {}

        T* item;
        Node* next;
    };

    Node head;
};

struct EntryOwner {
    uint8_t unk00[0xe0];
    SimpleList<Entry> entries;

    uint32_t TESFaction_AddRankData();
};

// Creates a new entry, appends it to the list and returns its index.
uint32_t EntryOwner::TESFaction_AddRankData()
{
    uint32_t index = 0;
    Entry* entry = new Entry();
    SimpleList<Entry>::Node* last = 0;
    SimpleList<Entry>::Node* node = &entries.head;
    while (node) {
        SimpleList<Entry>::Node* next = node->next;
        if (!next && !node->item)
            break;
        ++index;
        last = node;
        node = next;
    }
    if (last) {
        if (entry) {
            SimpleList<Entry>::Node* tail = last;
            while (tail->next)
                tail = tail->next;
            if (tail->item)
                tail->next = new SimpleList<Entry>::Node(entry);
            else
                tail->item = entry;
        }
    } else if (entry) {
        SimpleList<Entry>::Node& head = entries.head;
        if (head.item) {
            SimpleList<Entry>::Node* moved = new SimpleList<Entry>::Node(head.item);
            moved->next = head.next;
            head.next = moved;
        }
        head.item = entry;
    }
    return index;
}

// @f4 0x1405a6ad0  shared/fileio/TESFile.h:638
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void GROUP_REACTION_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_GROUP_REACTION(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        GROUP_REACTION_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x1405a7050  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_ctor {
// The constructor of ConcreteObjectFormFactory<TESFaction, 14, 53, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 14 (0xe); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESFaction;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_ctor

// @f4 0x1405a72e0
namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_dtor {
// The destructor of ConcreteFormFactory<TESFaction, 14>: clears the factory slot of form type 14 (0xe), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESFaction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESFaction_14_53_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESFaction_14_53_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESFaction, 14>::ConcreteObjectFormFactory_TESFaction_14_53_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_dtor

// @f4 0x1429d5b00  shared/tesforms/character/TESFaction.cpp:56
namespace ns_init_iDaysToRespawnVendor {
// src: PC_PDB_2019 0x1429d5b00: iDaysToRespawnVendor. One definition, two functions: its dynamic initializer 0x1429d5b00 and its atexit
// destructor 0x142b6e310.
SettingT<GameSettingCollection> iDaysToRespawnVendor("iDaysToRespawnVendor", 1);
}   // namespace ns_init_iDaysToRespawnVendor

// @f4 0x142b6e310
// src: PC_PDB_2019 0x1429d5b00: iDaysToRespawnVendor. One definition, two functions: its dynamic initializer 0x1429d5b00 and its atexit
// destructor 0x142b6e310.
SettingT<GameSettingCollection> iDaysToRespawnVendor("iDaysToRespawnVendor", 1);

// @f4 0x142b6e350
namespace ns_atexit_sFactionFactory {
// Destroys the global ConcreteFormFactory<TESFaction, 14>: clears the factory slot of form type 14 (0xe), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESFaction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESFaction (form type 14).
extern ConcreteFormFactory<TESFaction, 14> sFactionFactory;

// Destroys the global factory at shutdown.
void atexit_sFactionFactory()
{
    sFactionFactory.ConcreteFormFactory<TESFaction, 14>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sFactionFactory
