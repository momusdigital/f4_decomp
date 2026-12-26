// src/f4staging/f4blk_141400000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <functional>

// @f4 0x14140fdb0
namespace f4m_14140fdb0 {
class Actor;
class ActorValueInfo;
class TESFile;

// src: modding community (localized string storage)
class BGSLocalizedString
{
    BSFixedString text;
};

// src: PC_PDB_2019 (form components)
class TESFullName
{
public:
    virtual ~TESFullName();

private:
    BGSLocalizedString fullName;
};

class TESDescription
{
public:
    virtual ~TESDescription();

private:
    unsigned int fileOffset;
    unsigned int chunkOffset;
    BGSLocalizedString description;
};

// src: PC_PDB_2019 (memory manager members)
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (string types in the formatting symbols)
class DynamicMemoryManagementPol
{
public:
    static void Deallocate(char* string)
    {
        if (string)
            MemoryManager::GetSingleton()->Deallocate(string, false);
    }
};

template <class Char, int MaxLength, class MemoryPolicy>
class BSStringT
{
public:
    BSStringT() : pString(nullptr), usLength(0), usMaxLength(0) {}

    Char* GetBuffer() const { return pString; }


private:
    Char* pString;
    unsigned short usLength;
    unsigned short usMaxLength;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol>
{};

int FormatBSString(BSString* string, const char* format, ...);

// src: PC_PDB_2019 (actor value form layout)
namespace ActorValue
{
enum AVType : int;
}

class ActorValueOwner;
class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
public:
    bool IsEnumerated() const
    {
        return (uFlags / 4u) % 2u != 0;
    }

    std::function<void(Actor*, const ActorValueInfo&, float, float, Actor*)> pModifiedCallback;
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    const ActorValueInfo* pDependentActorValues[15];
    std::function<float(const ActorValueOwner*, const ActorValueInfo&)> pDerivationFunction;
    const char* sEnumNames[10];
    BGSLocalizedString strAbbreviation;
    int iOldActorValue;
    unsigned int uFlags;
    ActorValue::AVType eAVType;
    unsigned int uiNumDependentActorValues;
    unsigned int uiEnumCount;
};

// src: PC_PDB_2019 (actor value accessor symbols)
enum ACTOR_VALUE_MODIFIER : int;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& info) const;
    virtual float GetBaseActorValue(const ActorValueInfo& info) const;
    virtual void SetBaseActorValue(const ActorValueInfo& info, float value);
    virtual void ModBaseActorValue(const ActorValueInfo& info, float amount);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info, float amount);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info) const;
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);
    virtual void SetActorValue(const ActorValueInfo& info, float value);
};

// src: RTTI (reference object, event sinks, animation and keyword interfaces)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

private:
    unsigned int refCount;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 (base classes through ActorValueOwner)
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner
{};

namespace BSScript
{
// src: PC_PDB_2019 (cached error message interface)
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();

    virtual const BSFixedString& GetErrorMessage() const = 0;
};

namespace Internal
{
// src: RTTI (cached message template)
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(Message message) : message(message) {}

    virtual const BSFixedString& GetErrorMessage() const;

private:
    Message message;
    BSFixedString cachedText;
};
}

class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2 // src: reasoned name (severity for invalid native calls)
    };
};

// src: PC_PDB_2019 (virtual machine logger signature)
class IVirtualMachine
{
private:
    // Unmapped interface entries before the stack-aware logger.
    virtual ~IVirtualMachine();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();

public:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message, unsigned int stackID,
                                        ErrorLogger::Severity severity) const;
};
}

void FUN_1413fbad0(const ActorValueInfo* info, const char* message,
                   BSScript::IVirtualMachine* vm, unsigned int stackID);

// src: reasoned name (storage for a deferred string diagnostic)
struct LiteralErrorMessage
{
    const void* dispatchTable;
    const char* message;
    const char* cachedText;
};

extern const char DAT_142d8dce0[];
extern const char DAT_142c4bb83[];
extern "C" void FUN_14270a120(LiteralErrorMessage* error);
extern "C" void FUN_14270a140(LiteralErrorMessage* error);
extern "C" void FUN_141b41ca0(const char** text);
extern "C" void FUN_141b41e60(const char** text);

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x14140fdb0
void mem_ObjectReference_SetValue(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                  TESObjectREFR* apSelf, const ActorValueInfo* arg1, float arg2)
{
    if (arg1)
    {
        if (arg1->IsEnumerated() &&
            (arg2 != static_cast<float>(static_cast<int>(arg2)) ||
             arg2 >= static_cast<float>(arg1->uiEnumCount)))
        {
            BSString strerror;
            FormatBSString(&strerror, "- attempt made to set illegal value (%.2f).", arg2);
            char* message = strerror.GetBuffer();
            FUN_1413fbad0(arg1, message ? message : DAT_142c4bb83, apVM, auiStackID);
            DynamicMemoryManagementPol::Deallocate(message);
            return;
        }

        return apSelf->SetActorValue(*arg1, arg2);
    }
    else
    {
        LiteralErrorMessage error;
        FUN_14270a120(&error);
        error.dispatchTable = DAT_142d8dce0;
        error.message = "Cannot SetValue with None ActorValue";
        FUN_141b41ca0(&error.cachedText);
        apVM->PostCachedErrorToLogger(reinterpret_cast<const BSScript::ICachedErrorMessage&>(error), auiStackID,
                                     BSScript::ErrorLogger::kError);
        FUN_141b41e60(&error.cachedText);
        FUN_14270a140(&error);
    }
}
}
}
}   // namespace f4m_14140fdb0
