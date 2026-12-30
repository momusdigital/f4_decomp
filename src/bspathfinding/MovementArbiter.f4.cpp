// Functions of bspathfinding/MovementArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14253aaa0  bscore/BSTScatterTable.h:209
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    void* data;
};

struct NamedEntry {
    uint8_t kind;
    BSFixedString name;
    void* value;

    NamedEntry(const uint8_t& entryKind, const BSFixedString& entryName, void* entryValue)
        : kind(entryKind), name(entryName), value(entryValue)
    {
    }
};

// Constructs a named entry (kind, a copy of the name, value) in the storage it is given, unless the storage is null.
void BSTScatterTableKernel_ConstructEntry_uchar_6(void* apEntry, void* apNext, const uint8_t* aKey, const BSFixedString* aValue)
{
    new (apEntry) NamedEntry(*aKey, *aValue, apNext);
}
