#pragma warning(disable: 4291)
#include "f4_common.h"

struct BSFixedString {
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
    uint32_t length;
};

struct BSFixedStringStorage {
    uint64_t unk00;
    uint64_t unk08;
};

struct FlagNameEntry {
    uint32_t mask;
    uint32_t unk04;
    const char* name;
};

extern FlagNameEntry kFlagReferenceMapC_BSInputEnableManager[];
extern BSFixedString sUnknownFlagC_BSInputEnableManager;
extern uint32_t S1_BSInputEnableManager;
extern uint8_t atexit_lambda_3abba1c1_operator_sUnknownFlagC;

void BSFixedString_ctor(BSFixedString* str);
void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
void atexit_atonexit(void* arg);
void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(void* arg);

// Raw-symbol declarations for the two BSFixedString methods the target calls
// by address. Declaring them extern "C" makes the relocation bind to the
// exact symbol names carried by the original object.
extern "C" void BSFixedString_operator_shl(BSFixedString* dest, const char* text);
extern "C" void BSFixedString_ctor_2(BSFixedString* dest, const BSFixedString* src);

inline void* operator new(size_t, void* ptr) throw() { return ptr; }

void ConvertFlagsToStrings_lambda_3abba1c1(uint32_t auiFlags, bool abFlagsAreForceEnable, void* akConversionFunction, void* arsFlagsAsStrings)
{
    BSFixedStringStorage sflagName;
    BSFixedString* name = (BSFixedString*)&sflagName;

    for (uint8_t index = 0; index < 32; ++index)
    {
        uint32_t mask = 1u << index;
        uint8_t cond = abFlagsAreForceEnable ? (auiFlags & mask) != 0 : (auiFlags & mask) == 0;
        if (cond)
        {
            BSFixedString_ctor(name);

            uint32_t flags = S1_BSInputEnableManager;
            if ((flags & 1) == 0)
            {
                S1_BSInputEnableManager = flags | 1;
                new (&sUnknownFlagC_BSInputEnableManager) BSFixedString("<UNKNOWN>");
                atexit_atonexit(&atexit_lambda_3abba1c1_operator_sUnknownFlagC);
            }

            BSFixedString_operator_assign(name, &sUnknownFlagC_BSInputEnableManager);

            uint8_t found = 0;
            uint32_t entryIndex = 0;
            do
            {
                if (entryIndex >= 11)
                    break;
                found = (kFlagReferenceMapC_BSInputEnableManager[entryIndex].mask == mask);
                if (found)
                    BSFixedString_operator_shl(name, kFlagReferenceMapC_BSInputEnableManager[entryIndex].name);
                ++entryIndex;
            } while (!found);

            if (found)
            {
                void* slot = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(arsFlagsAsStrings);
                if (slot != 0)
                    BSFixedString_ctor_2((BSFixedString*)slot, name);
            }

            name->~BSFixedString();
        }
    }
}
