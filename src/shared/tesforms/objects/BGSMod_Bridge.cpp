// Functions of shared/tesforms/objects/BGSMod_Bridge in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "shared/ManagedObject.h"

// @f4 0x1402f0920  shared/tesforms/objects/BGSMod_Bridge.cpp:47
namespace ns_BGSMod_Property_CompareLT_float {
struct Value
{
    char reserved1[8];
    float component1;
};

bool BGSMod_Property_CompareLT_float(const Value& aValue, const Value& apTest)
{
    return !(aValue.component1 <= apTest.component1);
}
}   // namespace ns_BGSMod_Property_CompareLT_float

// @f4 0x1402f0930  shared/tesforms/objects/BGSMod_Bridge.cpp:54
namespace ns_BGSMod_Property_CompareLE_float {
struct Record
{
    unsigned __int64 field00;
    float value;
};

// src: reasoned - reports whether the right float is not greater than the left, including unordered inputs.
bool IsRightFloatNotGreater(const Record* aValue, const Record* apTest)
{
    return !(apTest->value > aValue->value);
}
}   // namespace ns_BGSMod_Property_CompareLE_float

// @f4 0x1402f0940  shared/tesforms/objects/BGSMod_Bridge.cpp:61
namespace ns_BGSMod_Property_CompareGT_float {
struct Value
{
    char reserved1[8];
    float component1;
};

bool BGSMod_Property_CompareGT_float(const Value& aValue, const Value& apTest)
{
    return !(aValue.component1 >= apTest.component1);
}
}   // namespace ns_BGSMod_Property_CompareGT_float

// @f4 0x1402f0950  shared/tesforms/objects/BGSMod_Bridge.cpp:68
namespace ns_BGSMod_Property_CompareGE_float {
struct Record
{
    unsigned __int64 field00;
    float value;
};

// src: reasoned - reports whether the left float is not greater than the right, including unordered inputs.
bool IsLeftFloatNotGreater(const Record* aValue, const Record* apTest)
{
    return !(aValue->value > apTest->value);
}
}   // namespace ns_BGSMod_Property_CompareGE_float

// @f4 0x1402f0980  shared/tesforms/objects/BGSMod_Bridge.cpp:33
struct LocalS
{
    int unk00;
    int unk04;
    int unk08;
};

bool BGSMod_Property_CompareEQ_int(const LocalS *a, const LocalS *b)
{
    return b->unk08 == a->unk08;
}

// @f4 0x1402f0990  shared/tesforms/objects/BGSMod_Bridge.cpp:40
// Item compared by the id at 0x08.
struct IdItem
{
    void* unk00;
    uint32_t id;  // 0x08
};

// Returns whether the two items have different ids.
bool BGSMod_Property_CompareNE_int(const IdItem* first, const IdItem* second)
{
    return second->id != first->id;
}

// @f4 0x1402f09a0  shared/tesforms/objects/BGSMod_Bridge.cpp:47
namespace ns_BGSMod_Property_CompareLT_int {
struct Record
{
    unsigned __int64 field00;
    int value;
};

// src: reasoned - compares the signed values in descending order.
bool IsRecordValueGreater(const Record* aValue, const Record* apTest)
{
    return apTest->value < aValue->value;
}
}   // namespace ns_BGSMod_Property_CompareLT_int

// @f4 0x1402f09b0  shared/tesforms/objects/BGSMod_Bridge.cpp:54
namespace ns_BGSMod_Property_CompareLE_int {
struct Record
{
    unsigned __int64 field00;
    int value;
};

// src: reasoned - compares the signed record values in descending inclusive order.
bool IsRecordValueGreaterOrEqual(const Record* aValue, const Record* apTest)
{
    return apTest->value <= aValue->value;
}
}   // namespace ns_BGSMod_Property_CompareLE_int

// @f4 0x1402f09c0  shared/tesforms/objects/BGSMod_Bridge.cpp:61
namespace ns_BGSMod_Property_CompareGT_int {
struct Record
{
    unsigned __int64 field00;
    int value;
};

// src: reasoned - compares the signed record values in ascending order.
bool IsRecordValueLess(const Record* aValue, const Record* apTest)
{
    return apTest->value > aValue->value;
}
}   // namespace ns_BGSMod_Property_CompareGT_int

// @f4 0x1402f09d0  shared/tesforms/objects/BGSMod_Bridge.cpp:68
// A comparable engine record: the value tested by this routine sits at offset 8.
struct SortRecord {
    void* unk00;
    int32_t value;
};

// Returns true when the second record's value is not less than the first's.
bool BGSMod_Property_CompareGE_int(SortRecord* first, SortRecord* second) {
    return second->value >= first->value;
}

// @f4 0x1402f09e0  shared/tesforms/objects/BGSMod_Bridge.cpp:75
struct BGSMod_Property_CompareWithin_int_Range
{
    uint64_t unk00;
    int32_t  low;   // 0x08
    uint8_t  unk0C[0x1c];
    int32_t  high;  // 0x28
};

// Reasoned: whether the value at 0x08 lies within the range.
struct BGSMod_Property_CompareWithin_int_Value
{
    bool BGSMod_Property_CompareWithin_int(const BGSMod_Property_CompareWithin_int_Range* range) const;

    uint64_t unk00;
    int32_t  value; // 0x08
};

bool BGSMod_Property_CompareWithin_int_Value::BGSMod_Property_CompareWithin_int(const BGSMod_Property_CompareWithin_int_Range* range) const
{
    if (value >= range->low && value <= range->high)
        return true;
    return false;
}

// @f4 0x1402f0a00  shared/tesforms/objects/BGSMod_Bridge.cpp:84
// Reasoned: an iterator (position at 0x08); compares two iterators (==).
struct BGSMod_Property_CompareStringEQ_char_Iterator
{
    bool BGSMod_Property_CompareStringEQ_char(const BGSMod_Property_CompareStringEQ_char_Iterator& other) const;

    uint64_t unk00;
    void*    position; // 0x08
};

bool BGSMod_Property_CompareStringEQ_char_Iterator::BGSMod_Property_CompareStringEQ_char(const BGSMod_Property_CompareStringEQ_char_Iterator& other) const
{
    return other.position == position;
}

// @f4 0x1402f0a10  shared/tesforms/objects/BGSMod_Bridge.cpp:93
// Reasoned: an iterator (position at 0x08); compares two iterators (!=).
struct BGSMod_Property_CompareStringNE_char_Iterator
{
    bool BGSMod_Property_CompareStringNE_char(const BGSMod_Property_CompareStringNE_char_Iterator& other) const;

    uint64_t unk00;
    void*    position; // 0x08
};

bool BGSMod_Property_CompareStringNE_char_Iterator::BGSMod_Property_CompareStringNE_char(const BGSMod_Property_CompareStringNE_char_Iterator& other) const
{
    return other.position != position;
}

// @f4 0x1402f0a20  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSMod_Bridge_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1402f0a30  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Bridge_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1402f0a80  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Bridge_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1402f0ad0  shared/tesforms/objects/BGSMod_Bridge.cpp:190
namespace ns_BGSMod_Property_BridgeI_Compare {
// src: PC_PDB_2019 0x1402f0ad0

class TBO_InstanceData;

namespace BGSMod
{

namespace Filter
{
    // The code every filter value carries in its first field. A property value reports the kind of value it
    // holds (a float, an integer or a form); the operator entry of a condition carries the comparison instead.
    enum OP
    {
        kFloat = 0,
        kInt = 1,
        kForm = 2,
        kNone = 0xFF,
        kEqual = 0x80,
        kNotEqual = 0x81,
        kGreater = 0x82,
        kGreaterOrEqual = 0x83,
        kLess = 0x84,
        kLessOrEqual = 0x85,
        kRange = 0x86
    };

    union TypeUnion
    {
        bool     b;
        int32_t  i;
        float    f;
        void*    p;
        uint64_t u;
    };

    // One filter value: the code that tells how uValue is read, and the value itself. A condition is a run
    // of these entries: the value, the operator, and the upper bound of a range operator.
    class Value
    {
    public:
        OP        eOP;
        TypeUnion uValue;
    };

    typedef bool (*CompareFn)(Value arValue, Value const* apOther);
}

namespace Property
{

// The bridge interface: entry 3 is GetPropertyDisplayName and entry 10 GetPropertyValue in the game's
// bridge vtables. The entries this function never reaches are left out.
class BridgeI
{
public:
    virtual void Entry0() = 0;
    virtual void Entry1() = 0;
    virtual void Entry2() = 0;
    virtual char const* GetPropertyDisplayName(unsigned int auiProperty) const = 0;
    virtual void Entry4() = 0;
    virtual void Entry5() = 0;
    virtual void Entry6() = 0;
    virtual void Entry7() = 0;
    virtual void Entry8() = 0;
    virtual void Entry9() = 0;
    virtual bool GetPropertyValue(unsigned int auiProperty, TBO_InstanceData const& arInstance,
                                  BGSMod::Filter::Value& arValue) const = 0;

    bool Compare(unsigned int auiProperty, TBO_InstanceData const* apInstanceMin,
                 BGSMod::Filter::Value const* apItemA) const;
};

// The comparison handlers, by value kind (row) and by operator (column).
extern BGSMod::Filter::CompareFn const BGSMod_Property_Funcs[3][7];

bool BridgeI::Compare(unsigned int auiProperty, TBO_InstanceData const* apInstanceMin,
                      BGSMod::Filter::Value const* apItemA) const
{
    BGSMod::Filter::Value utype;
    utype.eOP = BGSMod::Filter::kNone;
    utype.uValue.u = 0;
    if (GetPropertyValue(auiProperty, *apInstanceMin, utype))
    {
        bool bMatch = false;
        BGSMod::Filter::OP eType = apItemA[0].eOP;
        if (eType == utype.eOP)
        {
            unsigned int uiOp = apItemA[1].eOP;
            if (eType <= BGSMod::Filter::kForm &&
                uiOp >= BGSMod::Filter::kEqual && uiOp <= BGSMod::Filter::kRange)
            {
                BGSMod::Filter::CompareFn pfn = BGSMod_Property_Funcs[eType][uiOp - BGSMod::Filter::kEqual];
                if (pfn)
                    bMatch = pfn(utype, apItemA);
            }
        }
        return bMatch;
    }
    return false;
}

}

}
}   // namespace ns_BGSMod_Property_BridgeI_Compare

// @f4 0x1402f0ba0  shared/tesforms/objects/BGSMod_Bridge.cpp:160
namespace ns_BGSMod_Property_DoCompare {
namespace BGSMod {
struct Property
{
    struct Value
    {
        int32_t iType;
        uint32_t uiData0;
        uint64_t uiData1;
    };
    struct Mod
    {
        int32_t iType;
        uint32_t pad04;
        uint64_t uiData;
        uint32_t uiOp;
    };

    typedef bool (*CompareFunction)(Value aValue, const Mod* apItemA);

    static bool DoCompare(Value aValue, const Mod* apItemA);
};
}

extern BGSMod::Property::CompareFunction BGSMod_Property_Funcs[3][7];

// src: PC_PDB_2019 0x1402f0ba0
bool BGSMod::Property::DoCompare(Value aValue, const Mod* apItemA)
{
    int iType = apItemA->iType;
    if (iType == aValue.iType)
    {
        uint32_t uiOp = apItemA->uiOp;
        if (iType <= 2 && uiOp >= 0x80 && uiOp <= 0x86)
        {
            CompareFunction pfn = BGSMod_Property_Funcs[iType][uiOp - 0x80];
            if (pfn)
                return pfn(aValue, apItemA);
        }
    }
    return false;
}
}   // namespace ns_BGSMod_Property_DoCompare
