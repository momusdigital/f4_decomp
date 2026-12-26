// src/f4staging/f4blk_141b20000_9_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x141b29d00
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_141b29d00 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

enum INPUT_DEVICE {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(QBuffer())[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(QBuffer())[index]; }
};

// bodies of the game's out-of-line copies 0x140011fe0 and 0x1400248f0

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class ControlMap : public BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer> {
public:
    struct UserEventMapping {
        BSFixedString EventID;   // name is a guess (compared by MappingsNameEqualsFunc)
        int32_t iInputKey;       // name is a guess (sorted by MappingsValueCompFunc)
        uint8_t ucIndex;         // name is a guess (compared by MappingsIndexEqualsFunc)
        bool bRemappable;        // name is a guess (only these entries are saved and loaded)
        uint16_t uiUnknown0E;    // meaning unknown
        uint32_t uiUnknown10;    // meaning unknown
        uint32_t uiUnknown14;    // meaning unknown
    };

    class InputContext {
    public:
        BSTArray<UserEventMapping, BSTArrayHeapAllocator> DeviceMappingsA[3];   // name is a guess (one per device)
    };

protected:
    void SetMappings(INPUT_DEVICE aeDevice, unsigned char const* apDataArray, unsigned int uiNumBytes);
    static bool MappingsIndexEqualsFunc(const UserEventMapping& arMapping, unsigned char aucIndex);

    InputContext* pControlMapA[33];
};

template <class T, class Func, class Allocator, class Key>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const Key& arKey, unsigned int auiStart, const Func& arFunc)
{
    const unsigned int uiSize = arArray.size;
    unsigned int uiFound = (unsigned int)-1;
    for (unsigned int i = auiStart; i < uiSize && uiFound == (unsigned int)-1; ++i) {
        if (arFunc(arArray[i], arKey))
            uiFound = i;
    }
    return uiFound;
}

// src: PC_PDB_2019 0x141b29d00
void ControlMap::SetMappings(INPUT_DEVICE aeDevice, unsigned char const* apDataArray, unsigned int uiNumBytes)
{
    if (uiNumBytes == 0 || apDataArray == nullptr || apDataArray[0] != 5)
        return;
    if (apDataArray[1] <= 0 && apDataArray[2] <= 0)
        return;

    BSTArray<UserEventMapping, BSTArrayHeapAllocator>& mappings = pControlMapA[0]->DeviceMappingsA[aeDevice];
    unsigned short usPos = 3;
    unsigned short usSize = (unsigned short)((apDataArray[1] << 8) | apDataArray[2]);
    while (usPos < usSize && usPos < uiNumBytes) {
        unsigned char ucIndex = apDataArray[usPos++];
        unsigned char ucByte0 = apDataArray[usPos++];
        unsigned char ucByte1 = apDataArray[usPos++];
        unsigned char ucByte2 = apDataArray[usPos++];
        unsigned char ucByte3 = apDataArray[usPos++];
        int iKey = (((ucByte0 << 8 | ucByte1) << 8 | ucByte2) << 8) | ucByte3;

        unsigned int uiFound = Find(mappings, ucIndex, 0, &MappingsIndexEqualsFunc);
        if (uiFound != (unsigned int)-1 && mappings[uiFound].bRemappable)
            mappings[uiFound].iInputKey = iKey;
    }
}
}   // namespace f4m_141b29d00
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
