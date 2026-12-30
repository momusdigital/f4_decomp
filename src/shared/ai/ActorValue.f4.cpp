// Functions of shared/ai/ActorValue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <functional>
#include <stdarg.h>
#include <string.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/FormFactoryBase.h"
#include "shared/TESMagicTargetForm.h"
#include "ActorValueOwner.h"
#include "Actor.h"
#include "types/TESFullName.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/TESDescription.h"
#include "types/DestructibleObjectData.h"
#include "enums/BSContainer.h"

// @f4 0x14069b100  shared/ai/ActorValue.cpp:412
namespace ns_ActorValue_dtor {
// src: reasoned - destructor: drops the two dynamic arrays and the shared state.


void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

extern "C" int ActorValue_iFullCacheIndexCounter;
extern "C" int ActorValue_iPermanentCacheIndexCounter;
extern "C" char bActorValuesRegistered;

struct Array
{
    BSTArrayHeapAllocator m_alloc;
    BSTArrayBase m_base;

    void Release()
    {
        if (m_alloc.data)
        {
            m_alloc.Deallocate();
            m_base.size = 0;
        }
    }

    ~Array()
    {
        Release();
        BSTArrayBase_dtor(&m_base);
        BSTArrayHeapAllocator_dtor(&m_alloc);
    }
};

struct Obj
{
    char m_pad[0x420];
    Array m_first;
    Array m_second;

    ~Obj();
};

Obj::~Obj()
{
    m_first.Release();

    ActorValue_iFullCacheIndexCounter = 0;
    ActorValue_iPermanentCacheIndexCounter = 0;
    bActorValuesRegistered = 0;
}
}   // namespace ns_ActorValue_dtor

// @f4 0x14069f050  shared/ai/ActorValue.cpp:442
namespace ns_ActorValue_RegisterActorValue {
struct ActorValueInfo;

// Callback that derives one actor value from another.  src: PDB 1.10.155
typedef std::function<float(const ActorValueOwner*, const ActorValueInfo&)> DerivationFunction;

// One registered actor value.  src: PDB 1.10.155
struct ActorValueInfo
{
    char pad00[0x78];                                      // vtable, status flags, caches
    const ActorValueInfo* pDependentActorValues[15];       // +0x78
    DerivationFunction pDerivationFunction;                // +0xf0
    char pad110[0x64];
    uint32_t uiNumDependentActorValues;                    // +0x174
    uint32_t pad178;
    uint32_t iFullCacheIndex;                              // +0x17c
    uint32_t iPermanentCacheIndex;                         // +0x180
    char pad184[4];
    uint32_t uiSortIndex;                                  // +0x188
};

// The array of hard-coded actor values held by the actor value table.
struct ActorValueArray
{
    BSTArrayHeapAllocator allocator;                       // +0x00: data, capacity
    BSTArrayBase base;                                     // +0x10: size
};

// The actor value table singleton.  src: PDB 1.10.155
struct ActorValue
{
    char pad00[0x420];
    ActorValueArray kHardcodedActorValuesA;                // +0x420
    char pad438[0x18];
    int32_t uiAVTypeCounts[1];                             // +0x450

    ActorValueInfo* RegisterActorValue(int aiOldActorValue, const char* apEditorID, int aeAVType, uint32_t auiSortIndex,
                                       uint32_t auFlags, DerivationFunction aDerivationFunction,
                                       uint32_t auiNumDependentActorValues, ...);   // src: PDB 1.10.155
};

extern uint32_t MemoryManager_Instance_uiinitFence;                             // MemoryManager init state
extern uint8_t MemoryManager_Instance_cbuffer[];                            // MemoryManager buffer
extern uint32_t ActorValue_iFullCacheIndexCounter;                             // full cache index counter
extern uint32_t ActorValue_iPermanentCacheIndexCounter;                             // permanent cache index counter
extern const uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];                      // allocator functor vtable

extern void MemoryManager_UpdateInitState(void* buffer, void* initState);
extern void* MemoryManager_Allocate(void* buffer, uint32_t size, uint32_t alignment, bool zeroed);
extern ActorValueInfo* ActorValueInfo_ctor_int(void* memory, int aiOldActorValue, const char* apEditorID, int aeAVType, uint32_t auFlags);
extern void std_function_float_cdecl_ActorValueOwner_ActorValueInfo_operator_assign(void* destination, const void* source);

// ActorValue::RegisterActorValue  src: PDB 1.10.155
ActorValueInfo* ActorValue::RegisterActorValue(int aiOldActorValue, const char* apEditorID, int aeAVType,
                                               uint32_t auiSortIndex, uint32_t auFlags, DerivationFunction apDerivationFunction,
                                               uint32_t auiNumDependentActorValues, ...)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ActorValueInfo* pMemory = reinterpret_cast<ActorValueInfo*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x190, 0, false));
    ActorValueInfo* info;
    if (pMemory != nullptr)
        info = ActorValueInfo_ctor_int(pMemory, aiOldActorValue, apEditorID, aeAVType, auFlags);
    else
        info = nullptr;

    info->uiSortIndex = auiSortIndex;
    std_function_float_cdecl_ActorValueOwner_ActorValueInfo_operator_assign(&info->pDerivationFunction, &apDerivationFunction);

    uint32_t uiDependentCount = auiNumDependentActorValues < 15 ? auiNumDependentActorValues : 15;
    info->uiNumDependentActorValues = uiDependentCount;

    if (auiNumDependentActorValues > 0)
    {
        va_list ap;
        va_start(ap, auiNumDependentActorValues);
        for (uint32_t i = 0; i < info->uiNumDependentActorValues; ++i)
            info->pDependentActorValues[i] = va_arg(ap, const ActorValueInfo*);
        va_end(ap);
    }

    if ((auFlags & 0x10) != 0)
    {
        info->iFullCacheIndex = ActorValue_iFullCacheIndexCounter;
        ++ActorValue_iFullCacheIndexCounter;
    }
    if ((auFlags & 0x20) != 0)
    {
        info->iPermanentCacheIndex = ActorValue_iPermanentCacheIndexCounter;
        ++ActorValue_iPermanentCacheIndexCounter;
    }

    ActorValueArray& array = this->kHardcodedActorValuesA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(&array.allocator);
    uint32_t uiIndex = array.base.AddUninitialized(allocatorFunctor, array.allocator.capacity, sizeof(ActorValueInfo*));
    if (uiIndex != 0xFFFFFFFF)
    {
        ActorValueInfo** entry = reinterpret_cast<ActorValueInfo**>(array.allocator.data) + uiIndex;
        if (entry != nullptr)
            *entry = info;
    }

    ++this->uiAVTypeCounts[aeAVType];

    return info;
}
}   // namespace ns_ActorValue_RegisterActorValue

// @f4 0x14069f210  shared/ai/ActorValue.cpp:946
namespace ns_ActorValueInfo_ctor_int {
namespace ActorValue { enum AVType { Attribute }; }
class TESForm {
public:
    TESForm();
    virtual ~TESForm();
    char data[18];
    unsigned char formType;
};
class TESDescription { public: virtual ~TESDescription(); TESDescription(); char data[16]; };
struct EditorIDString {
    char *text;
    unsigned short length, capacity;
    EditorIDString() : text(0), length(0), capacity(0) {}
};
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription {
    std::function<void(Actor *, const ActorValueInfo &, float, float, Actor *)> pModifiedCallback;
    EditorIDString cFormEditorID;
    const ActorValueInfo *pDependentActorValues[15];
    std::function<float(const ActorValueOwner *, const ActorValueInfo &)> pDerivationFunction;
    const char *sEnumNames[10];
    BGSLocalizedString strAbbreviation;
    int iOldActorValue;
    unsigned uFlags;
    ActorValue::AVType eAVType;
    unsigned uiNumDependentActorValues, uiEnumCount;
    int iFullCacheIndex, iPermanentCacheIndex;
    float fDefaultValue;
    unsigned uiSortIndex;
public:
    virtual ~ActorValueInfo();
    ActorValueInfo(int, const char *, ActorValue::AVType, unsigned);
};
extern void TESForm_SetFormID(TESForm *, unsigned, bool);
extern bool ActorValueInfo_SetFormEditorID(ActorValueInfo *, const char *);

// src: PC_PDB_2019 0x14069f210
ActorValueInfo::ActorValueInfo(int aiOldActorValue, const char *apEditorID, ActorValue::AVType aeAVType, unsigned auFlags)
    : iOldActorValue(aiOldActorValue), uFlags(auFlags | 0x80000000u), eAVType(aeAVType),
      uiNumDependentActorValues(0), uiEnumCount(0), iFullCacheIndex(-1), iPermanentCacheIndex(-1),
      fDefaultValue(0), uiSortIndex(99) {
    formType = 0x62;
    TESForm_SetFormID(this, aiOldActorValue + 700, false);
    if (apEditorID)
        ActorValueInfo_SetFormEditorID(this, apEditorID);
    for (unsigned i = 0; i < 15; ++i)
        pDependentActorValues[i] = 0;
    for (unsigned i = 0; i < 10; ++i)
        sEnumNames[i] = 0;
}
}   // namespace ns_ActorValueInfo_ctor_int

// @f4 0x14069f380  shared/ai/ActorValue.cpp:918
namespace ns_ActorValueInfo_ctor {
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
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A form's description.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};

// A string with its own buffer.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class CharT, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    ~BSStringT();
    CharT* pString;
    uint16_t sLength;
    uint16_t sMaxLength;
};

namespace ActorValue {
    // The kind of an actor value.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum AVType {
        kAVType_8 = 8
    };
}
// An actor value: a statistic of an actor.  src: PC_PDB_2019 (class name, bases and layout)
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription {
public:
    // src: PC_PDB_2019 (bound name)
    ActorValueInfo();
    virtual ~ActorValueInfo();

    std::function<void(Actor*, const ActorValueInfo&, float, float, Actor*)> pModifiedCallback;  // +48
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;                           // +68
    const ActorValueInfo* pDependentActorValues[15];                                        // +78
    std::function<float(const ActorValueOwner*, const ActorValueInfo&)> pDerivationFunction;   // +F0
    const char* sEnumNames[10];                                                             // +110
    BGSLocalizedString strAbbreviation;                                                     // +160
    int32_t iOldActorValue;                                                                 // +168
    uint32_t uFlags;                                                                        // +16C
    ActorValue::AVType eAVType;                                                             // +170
    uint32_t uiNumDependentActorValues;                                                     // +174
    uint32_t uiEnumCount;                                                                   // +178
    int32_t iFullCacheIndex;                                                                // +17C
    int32_t iPermanentCacheIndex;                                                           // +180
    float fDefaultValue;                                                                    // +184
    uint32_t uiSortIndex;                                                                   // +188
};

// Builds an empty actor value.
// src: PC_PDB_2019 0x14069f380
ActorValueInfo::ActorValueInfo()
    : iOldActorValue(-1), uFlags(0), eAVType(ActorValue::kAVType_8), uiNumDependentActorValues(0), uiEnumCount(0),
      iFullCacheIndex(-1), iPermanentCacheIndex(-1), fDefaultValue(0.0f), uiSortIndex(0x63)
{
    formType = 0x62;
    for (int i = 0; i < 15; ++i)
        pDependentActorValues[i] = 0;
    for (int i = 0; i < 10; ++i)
        sEnumNames[i] = 0;
}
}   // namespace ns_ActorValueInfo_ctor

// @f4 0x14069fc30  shared/ai/ActorValue.cpp:1114
namespace ns_ActorValueInfo_SetFormEditorID {
class ActorValueInfo;




// src: PC_PDB_2019, editor ID string specialization
template <class CharT, int MaxLength, class MemoryPolicy>
class BSStringT
{
public:
    bool Set(const CharT* text, uint64_t length = 0);  // src: PC_PDB_2019 0x140044040

    // src: PC_PDB_2019 0x1425b19a0
    bool operator!=(const CharT* other) const
    {
        const CharT* currentText = text ? text : "";
        if (other)
        {
            if (_stricmp(currentText, other) != 0)
                return true;
        }
        else if (text)
        {
            return true;
        }
        return false;
    }

private:
    CharT* text;  // src: reasoned from the string buffer load
};

// src: PC_PDB_2019 0x14069fc30
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
public:
    virtual bool SetFormEditorID(const char* apEditorID);

private:
    std::function<void(Actor*, const ActorValueInfo&, float, float, Actor*)> pModifiedCallback;
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
};

// src: PC_PDB_2019 0x14069fc30
bool ActorValueInfo::SetFormEditorID(const char* apEditorID)
{
    if (apEditorID)
    {
        const int length = static_cast<int>(strlen(apEditorID)) + 1;
        MemoryManager::AutoScrapBuffer kbuf(length, 8);
        char* const editorID = static_cast<char*>(kbuf.pPtr);
        strcpy_s(editorID, length, apEditorID);

        if (cFormEditorID != editorID)
        {
            cFormEditorID.Set(editorID);
        }
        else
        {
            return false;
        }
    }
    else
    {
        cFormEditorID.Set(nullptr);
    }

    return true;
}
}   // namespace ns_ActorValueInfo_SetFormEditorID

// @f4 0x14069ff20  shared/ai/ActorValue.cpp:841
namespace ns_ActorValue_lambda_c07e0742_operator_call {
class Actor;
class ActorValueInfo;

void Actor_ConditionModifiedCallback(Actor* actor, const ActorValueInfo& info, float a, float b, Actor* other);

struct Sub
{
    char data[8];
};

typedef std::function<void (Actor*, const ActorValueInfo&, float, float, Actor*)> Callback;

void std_function_operator_assign_Actor(Sub* sub, const Callback& cb);

struct Obj
{
    char pad00[0x48];
    Sub sub;          // 0x48
    char pad50[0x170 - 0x50];
    int type;                   // 0x170
};

int ActorValue_lambda_c07e0742_operator_call(void* unused, Obj* apInfo)
{
    if (apInfo && apInfo->type == 5)
        std_function_operator_assign_Actor(&apInfo->sub, Callback(Actor_ConditionModifiedCallback));
    return BSContainer::Continue;
}
}   // namespace ns_ActorValue_lambda_c07e0742_operator_call

// @f4 0x1406a0f80  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_ctor {
// The constructor of ConcreteObjectFormFactory<ActorValueInfo, 98, 119, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 98 (0x62); then it sets its own vtable.  src: RTTI (the vtables it stores)

class ActorValueInfo;  // src: RTTI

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

template ConcreteObjectFormFactory<ActorValueInfo, 98, 119, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_ctor

// @f4 0x142bb8120
namespace ns_atexit_sActorValueFormFactory {
// Destroys the global ConcreteFormFactory<ActorValueInfo, 98>: clears the factory slot of form type 98 (0x62), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class ActorValueInfo;  // src: RTTI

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

// The global factory for ActorValueInfo (form type 98).
extern ConcreteFormFactory<ActorValueInfo, 98> sActorValueFormFactory;

// Destroys the global factory at shutdown.
void atexit_sActorValueFormFactory()
{
    sActorValueFormFactory.ConcreteFormFactory<ActorValueInfo, 98>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sActorValueFormFactory
