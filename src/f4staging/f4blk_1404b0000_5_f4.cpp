// src/f4staging/f4blk_1404b0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"

// @f4 0x1404b59f0
namespace f4m_1404b59f0 {
class BGSMenuIcon;
class BSFixedStringCS;
class TESQuest;
struct MESSAGEBOX_BUTTON;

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

extern char DAT_1438cc980; // src: PC_PDB_2019 cbuffer
extern unsigned int DAT_1438cce00; // src: PC_PDB_2019 uiinitFence
extern const char DAT_142c4bb83; // src: reasoned empty string fallback

inline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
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
        return data ? data : &DAT_142c4bb83;
    }

    Char* data;
    unsigned short length;
    unsigned short capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: modding community layout
class TESForm {
    void* vtable;
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

// src: modding community layout
class TESFullName {
    void* vtable;
    BSStringPool::Entry* fullName;
};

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
}   // namespace f4m_1404b59f0

// @f4 0x1404b5fc0
namespace f4m_1404b5fc0 {
// The constructor of ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 108 (0x6c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMessage;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404b5fc0 {
public:
    IFormFactory_1404b5fc0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404b5fc0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1404b5fc0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404b5fc0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404b5fc0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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
}   // namespace f4m_1404b5fc0
