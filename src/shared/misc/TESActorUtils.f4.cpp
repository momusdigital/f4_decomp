// Functions of shared/misc/TESActorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdlib>
#include <new>
#include "types/BGSEquipSlot.h"

// @f4 0x1401e6b20  shared/misc/TESActorUtils.cpp:39
namespace ns_ActorUtils_GetBodyPart3D_BGSBodyPartData {
class BSFixedString  // src: RTTI
{
public:
	~BSFixedString();

	BSFixedString* BSFixedString_ctor();  // construct empty
	BSFixedString& BSFixedString_operator_assign(const BSFixedString& a_rhs);  // assign
	uint32_t QLength() const;  // length

	const char* data;  // 00
};

struct NameEntry
{
	BSFixedString name;       // 00
	BSFixedString shortName;  // 08
};

struct BGSBodyPartData
{
	NameEntry* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(int32_t a_index);
};

struct NiAVObject
{
	void* BSUtilities_GetObjectByName(const BSFixedString& a_name, bool a_recursive, bool a_exact);
};

void* ActorUtils_GetBodyPart3D_BGSBodyPartData(BGSBodyPartData* apPartData, NiAVObject& arRoot, const int32_t* a_index, bool abTarget)
{
	void* result = 0;
	if (*a_index < 0x1A) {
		BSFixedString name;
		name.BSFixedString_ctor();
		if (apPartData) {
			NameEntry* entry = apPartData->BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(*a_index);
			if (entry)
				name.BSFixedString_operator_assign(abTarget ? entry->shortName : entry->name);
		}
		if (name.QLength())
			result = arRoot.BSUtilities_GetObjectByName(name, true, true);
	}
	return result;
}
}   // namespace ns_ActorUtils_GetBodyPart3D_BGSBodyPartData

// @f4 0x1401e6f70  shared/tesforms/character/TESRace.h:704
namespace ns_TESRace_GetEquipSlotNode {
class BSFixedString
{
public:
    explicit BSFixedString(const char* text);

private:
    const void* entry;
};


struct EquipSlotData
{
    BGSEquipSlot* slot;
    BSFixedString node;
};

class BGSEquipIndex
{
public:
    unsigned int GetIndex() const { return index; }

private:
    unsigned int index;
};

struct EquipSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

class TESRace
{
public:
    const BSFixedString& GetEquipSlotNode(BGSEquipIndex equipIndex) const;

private:
    unsigned char precedingRaceData[0x5d8];
    EquipSlotArray equipSlots;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern "C" void atexit_BSFixedString_QEmptyString_empty();

// src: PC_PDB_2019 0x1401e6f70
const BSFixedString& TESRace::GetEquipSlotNode(BGSEquipIndex aEquipIndex) const
{
    const unsigned int index = aEquipIndex.GetIndex();
    if (index < equipSlots.size)
        return static_cast<const EquipSlotData*>(equipSlots.data)[index].node;

    const unsigned int initialized = BSFixedString_QEmptyString_local_static_guard;
    if (!(initialized & 1))
    {
        BSFixedString_QEmptyString_local_static_guard = initialized | 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        std::atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_TESRace_GetEquipSlotNode
