// Functions of shared/events/BGSStoryEventMember in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1407ee2a0  shared/events/BGSStoryEventMember.cpp:18
struct SourceBuffer;

// A handle to an attached source, initialised empty.
struct SourceAttachment
{
    void* data;
    int32_t state;

    SourceAttachment() : data(0), state(0) {}
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(SourceAttachment* attachment, SourceBuffer* source, int32_t flags);

// A tagged entry holding an id, a signed 16-bit code read from two bytes, and an attached source.
struct CodedEntry
{
    int32_t id;
    int32_t code;
    SourceAttachment attachment;

    CodedEntry(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes);
    CodedEntry* BGSStoryEventMember_ctor(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes);
};

CodedEntry::CodedEntry(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes)
    : id(entryId)
{
    code = (codeBytes[1] << 8) + codeBytes[0];
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&attachment, source, 0);
}

CodedEntry* CodedEntry::BGSStoryEventMember_ctor(int32_t aeType, SourceBuffer* apName, const int8_t* apUniqueID)
{
    this->CodedEntry::CodedEntry(aeType, apName, apUniqueID);
    return this;
}

// @f4 0x1407ee2f0  shared/events/BGSStoryEventMember.cpp:30
extern const char str_empty[]; // ""

// Reasoned: the name at 0x8, or "".
struct BGSStoryEventMember
{
    const char* BGSStoryEventMember_QName() const;

    uint8_t     unk00[0x8];
    const char* Name_pString; // 0x8
};

const char* BGSStoryEventMember::BGSStoryEventMember_QName() const
{
    return Name_pString ? Name_pString : str_empty;
}

// @f4 0x1407ee310  shared/events/BGSStoryEventMember.h:47
struct Object;

struct Object
{
	signed char u0;
	signed char u1;
};

unsigned int BGSStoryEventMember_ConvertStringIDToUniqueID(Object* apUniqueID)
{

	return (apUniqueID->u1 << 8) + apUniqueID->u0;
}
