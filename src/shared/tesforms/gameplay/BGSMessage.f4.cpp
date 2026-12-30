// Functions of shared/tesforms/gameplay/BGSMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "types/BGSMenuIcon.h"
#include "types/TESFullName.h"
#include "types/MESSAGEBOX_BUTTON.h"

// @f4 0x1404b59f0  shared/tesforms/gameplay/BGSMessage.cpp:440
namespace ns_BGSMessage_GetConvertedDescription {
class BSFixedStringCS;
class TESQuest;

namespace BSStringPool {
class Entry;
}

// src: PC_PDB_2019 0x141b42740
class BSFixedStringCS {
public:
    BSFixedStringCS(const char* text);
    ~BSFixedStringCS();

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x141b0ecc0
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* buffer;
    };

    static MemoryManager* GetSingleton();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern char MemoryManager_Instance_cbuffer; // src: PC_PDB_2019 cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // src: PC_PDB_2019 uiinitFence
extern const char str_empty; // src: reasoned empty string fallback

inline MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 0x140575430
class DynamicMemoryManagementPol {
public:
    static void Deallocate(void* memory) {
        MemoryManager::GetSingleton()->Deallocate(memory, false);
    }
};

template <class Char, int InlineCapacity, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() : data(nullptr), length(0), capacity(0) {}

    ~BSStringT() {
        if (data) {
            MemoryPolicy::Deallocate(data);
            data = nullptr;
        }
    }

    unsigned int GetLength() const {
        return length == 0xffff ? static_cast<unsigned int>(strlen(data)) : length;
    }

    const Char* c_str() const {
        return data ? data : &str_empty;
    }

    Char* data;
    unsigned short length;
    unsigned short capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;



// src: PC_PDB_2019 0x14014faf0
class TESDescription {
public:
    void GetDescription(BSString& text, const TESForm* parent) const;

private:
    void* vtable;
    unsigned int fileOffset;
    unsigned int chunkOffset;
    uintptr_t descriptionText;
};

// src: reasoned name for the quest text instance passed to ParseString
class TESQuest : public TESForm, public TESFullName {
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uintptr_t unk48;

public:
    unsigned int currentInstanceID;
};

// src: PC_PDB_2019 0x140575430
class BGSQuestInstanceText {
public:
    static void ParseString(BSString& text, const TESQuest* quest, unsigned int instanceID);
};

// src: PC_PDB_2019 0x1412bea10
namespace UIUtils {
bool GetButtonHTMLFromUserEvent(const BSFixedStringCS& event, BSString& html,
                               unsigned int gamepadType);
}

// src: PC_PDB_2019 0x1404b59f0
class BGSMessage : public TESForm, public TESFullName, public TESDescription {
public:
    unsigned int GetConvertedDescription(BSFixedString& arTextOUT) const;

private:
    BGSMenuIcon* pIcon;
    TESQuest* pOwnerQuest;
    BSSimpleList<MESSAGEBOX_BUTTON*> ButtonList;
    BSStringPool::Entry* SWFFile;
    BSStringPool::Entry* ShortName;
    unsigned int Flags;
    unsigned int DisplayTime;
};

// src: PC_PDB_2019 0x1404b59f0
unsigned int BGSMessage::GetConvertedDescription(BSFixedString& arTextOUT) const {
    unsigned int unconverted = 0;
    BSString messageText;
    GetDescription(messageText, nullptr);
    if (pOwnerQuest)
        BGSQuestInstanceText::ParseString(messageText, pOwnerQuest, pOwnerQuest->currentInstanceID);

    unsigned int required = (messageText.GetLength() + 1) * 2;
    unsigned int bufferSize = 4096;
    if (required > bufferSize)
        bufferSize = required;
    MemoryManager::AutoScrapBuffer buf(bufferSize, 8);
    memset(buf.buffer, 0, bufferSize);

    char* text = messageText.data;
    char* const buffer = static_cast<char*>(buf.buffer);
    char* output = buffer;
    if (text) {
        char* strcode = text;
        if (*strcode) {
            char* const outputEnd = buffer + bufferSize - 1;
            do {
                if (output >= outputEnd)
                    break;

                while (*strcode && *strcode != '[') {
                    if (*strcode == '\r')
                        *strcode = ' ';
                    ++strcode;
                }

                unsigned int remaining = bufferSize - static_cast<unsigned int>(output - buffer);
                unsigned int copyLength = static_cast<unsigned int>(strcode - text);
                if (copyLength < remaining)
                    remaining = copyLength;
                memcpy_s(output, remaining, text, remaining);
                output += remaining;

                if (*strcode) {
                    char* eventStart = ++strcode;
                    while (*strcode && *strcode != ']')
                        ++strcode;

                    char strcodeF[64] = "";
                    unsigned int eventLength = sizeof(strcodeF);
                    unsigned int codeLength = static_cast<unsigned int>(strcode - eventStart);
                    if (codeLength < eventLength)
                        eventLength = codeLength;
                    memcpy_s(strcodeF, eventLength, eventStart, eventLength);

                    text = ++strcode;
                    BSFixedStringCS event(strcodeF);
                    BSString strbutton;
                    if (!UIUtils::GetButtonHTMLFromUserEvent(event, strbutton, 0))
                        ++unconverted;
                    strcpy_s(output, static_cast<size_t>(strbutton.GetLength()) + 1, strbutton.c_str());
                    output += strbutton.GetLength();
                }
            } while (*strcode);
        }
    }
    arTextOUT << buffer;
    return unconverted;
}
}   // namespace ns_BGSMessage_GetConvertedDescription

// @f4 0x1404b5fc0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 108 (0x6c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMessage;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_ctor

// @f4 0x1404b60f0
namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_dtor {
// The destructor of ConcreteFormFactory<BGSMessage, 108>: clears the factory slot of form type 108 (0x6c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMessage;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSMessage_108_62_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSMessage_108_62_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMessage, 108>::ConcreteObjectFormFactory_BGSMessage_108_62_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSMessage_108_62_4_dtor

// @f4 0x1429cff40  shared/tesforms/gameplay/BGSMessage.cpp:44
namespace ns_init_iMessageBoxMaxItems {
// src: PC_PDB_2019 0x1429cff40: iMessageBoxMaxItems. One definition, two functions: its dynamic initializer 0x1429cff40 and its atexit
// destructor 0x142b6bbe0.
SettingT<GameSettingCollection> iMessageBoxMaxItems("iMessageBoxMaxItems", 10);
}   // namespace ns_init_iMessageBoxMaxItems

// @f4 0x142b6bbe0
// src: PC_PDB_2019 0x1429cff40: iMessageBoxMaxItems. One definition, two functions: its dynamic initializer 0x1429cff40 and its atexit
// destructor 0x142b6bbe0.
SettingT<GameSettingCollection> iMessageBoxMaxItems("iMessageBoxMaxItems", 10);

// @f4 0x142b6bc20
namespace ns_atexit_sMessageFactory {
// Destroys the global ConcreteFormFactory<BGSMessage, 108>: clears the factory slot of form type 108 (0x6c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMessage;  // src: RTTI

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

// The global factory for BGSMessage (form type 108).
extern ConcreteFormFactory<BGSMessage, 108> sMessageFactory;

// Destroys the global factory at shutdown.
void atexit_sMessageFactory()
{
    sMessageFactory.ConcreteFormFactory<BGSMessage, 108>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sMessageFactory
