// Functions of bsscript/BSScriptUnlinkedTypes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x14278c8f0  bsscript/BSScriptUnlinkedTypes.cpp:1234
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

namespace BSScript
{
    namespace ByteCode
    {
        // src: PC_PDB_2019 0x14278c8f0
        enum Opcode
        {
        };

        struct InstructionInfo
        {
            char pad00[12];
        };
    }

    namespace UnlinkedTypes
    {
        // src: PC_PDB_2019 BSScript::UnlinkedTypes::InstructionStream
        class InstructionStream
        {
        public:
            char pad00[0x28];
            ByteCode::InstructionInfo* pCurrentInstruction;
        };

        struct ArgumentArray
        {
            ArgumentArray()
            {
                BSTArrayHeapAllocator_ctor(&allocator);
                BSTArrayBase_ctor(&base);
            }

            BSTArrayHeapAllocator allocator;
            BSTArrayBase base;
        };

        // src: PC_PDB_2019 BSScript::UnlinkedTypes::InstructionBuilder
        class InstructionBuilder
        {
        public:
            InstructionBuilder(InstructionStream& arBuilder, ByteCode::Opcode aeOpcode);

            InstructionStream& rBuilder;
            ByteCode::Opcode eOpcode;
            unsigned int uiNumArguments;
            ByteCode::InstructionInfo* pInstruction;
            bool bAllArgsValid;
            ArgumentArray AllArgumentsA;
        };

        // src: PC_PDB_2019 0x14278c8f0
        InstructionBuilder::InstructionBuilder(InstructionStream& arBuilder, ByteCode::Opcode aeOpcode)
            : rBuilder(arBuilder), eOpcode(aeOpcode), uiNumArguments(0), pInstruction(0), bAllArgsValid(true)
        {
            pInstruction = rBuilder.pCurrentInstruction++;
        }
    }
}

// @f4 0x142791dd0
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

class Member_BSScript_ByteCode_PackedInstructionStream_dtor
{
public:
    ~Member_BSScript_ByteCode_PackedInstructionStream_dtor() throw();
    char pad[0x10];
};

class Member_BSScript_Internal_VDescTable_dtor
{
public:
    ~Member_BSScript_Internal_VDescTable_dtor() throw();
    char pad[0x20];
};

struct ScrapArray
{
    ~ScrapArray() throw()
    {
        if (alloc.data)
        {
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator alloc;    // 0x60
    BSTArrayBase base;              // 0x78
};

class Holder_BSScript_Internal_ScriptFunction_CreationParameters_dtor
{
public:
    ~Holder_BSScript_Internal_ScriptFunction_CreationParameters_dtor() throw();

    BSFixedString name0;            // 0x00
    BSFixedString name8;            // 0x08
    BSFixedString name10;           // 0x10
    char pad18[8];
    Member_BSScript_Internal_VDescTable_dtor m20;       // 0x20
    BSFixedString name40;           // 0x40
    Member_BSScript_ByteCode_PackedInstructionStream_dtor m48;       // 0x48
    BSFixedString name58;           // 0x58
    ScrapArray array;     // 0x60
};

Holder_BSScript_Internal_ScriptFunction_CreationParameters_dtor::~Holder_BSScript_Internal_ScriptFunction_CreationParameters_dtor() throw()
{
}
