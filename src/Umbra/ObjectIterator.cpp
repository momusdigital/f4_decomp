// Functions of Umbra/ObjectIterator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <float.h>
#include <stdint.h>
#include <cmath>
#include <math.h>

// @f4 0x1428a6be0
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct SubA0
{
    uint64_t ma0;
    uint64_t ma8;
    uint64_t mb0;
    uint8_t padb8[0x8];
    uint64_t mc0;
    uint64_t mc8;
    uint64_t md0;
    int md8;
    float mdc;
};

struct Object
{
    Object5* volatile m0;
    int m8;
    uint8_t padc[0x4];
    int m10;
    int m14;
    unsigned int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
    uint8_t pad38[0x10];
    int m48;
    int32_t m4c;
    unsigned char m50;
    uint8_t pad51[0x7];
    void* m58;
    unsigned char m60;
    uint8_t pad61[0x3f];
    SubA0 sub;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x30];
    bool m30;
    bool pad31[0x1f];
    int m50;
};

struct Object5
{
    void* m0;
    Object4* m8;
};

static inline void init_sub(SubA0* s)
{
    s->ma0 = 0;
    s->ma8 = 0;
    s->mb0 = 0;
    s->mc0 = 0;
    s->mc8 = 0;
    s->md0 = 0;
    s->md8 = 0;
    (&s->mdc)[0] = 3.402823466e+38f;
}

extern "C" void Umbra_calculateTaskRange(int, int, int, int, void*, void*) throw();
Object* Umbra_ObjectIterator_1_ctor(Object* apArg1, Object2* apArg2, bool apArg3, int apArg4, int apArg5)
{
    apArg1->m10 = apArg4;
    apArg1->m14 = apArg5;
    (&apArg1->m18)[0] = 0xffffffff;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    Object5* m0val = (Object5*)(apArg2->m0);
    init_sub(&apArg1->sub);
    apArg1->m0 = m0val;
    Object4* child = apArg2->m0->m8;
    if (child != 0 && child->m30 && !apArg3)
    {
        Object4* child2 = apArg1->m0->m8;
        int value2 = child2 ? child2->m50 : 0;
        apArg1->m48 = value2;
        Umbra_calculateTaskRange(apArg1->m10, apArg1->m14, value2, 1, &apArg1->m50, &apArg1->m4c);
        apArg1->m8 = 0;
        apArg1->m60 = 0;
        return apArg1;
    }
    apArg1->m48 = 1;
    *(uint64_t*)(0x4c + (uint8_t*)apArg1) = 1;
    apArg1->m8 = 0;
    void* value7 = apArg2->m0->m0;
    apArg1->m60 = 1;
    apArg1->m58 = value7;
    return apArg1;
}

// @f4 0x1428a89a0
// Does nothing (an empty override or callback).
void Umbra_ObjectIterator_1_dtor()
{
}

// @f4 0x1428b09d0
// src: Reasoned from the byte displacement and zero sentinel of the serialized arrays.
struct TomeRelativeOffset
{
    uint32_t bytes;

    bool present() const
    {
        return bytes != 0;
    }

    TomeRelativeOffset advanced(uint32_t displacement) const
    {
        TomeRelativeOffset next = {bytes + displacement};
        return next;
    }

    const char* resolve(const void* tome) const
    {
        return bytes == 0 ? 0 : reinterpret_cast<const char*>(tome) + bytes;
    }
};

// src: Reasoned from the array offsets relative to the header.
struct TomeHeader
{
    uint32_t unknown00;
    uint32_t unknown04;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint32_t objectCount;
    TomeRelativeOffset boundsOffset;
    TomeRelativeOffset recordsOffset;
};

// src: Reasoned from the offset, stride and count of each stored array.
struct TomeArraySlice
{
    const TomeHeader* tome;
    TomeRelativeOffset offset;
    uint32_t stride;
    uint32_t count;

    TomeArraySlice(const TomeHeader* source, TomeRelativeOffset start, uint32_t elementSize, uint32_t size)
        : tome(source), offset(start), stride(elementSize), count(size)
    {
    }
};

// src: Reasoned from the starting index and count used to select objects.
struct TomeObjectRange
{
    uint64_t unknown00;
    uint32_t objectCount;
    uint32_t objectStart;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint32_t unknown68;
    bool hasRecords;
    uint8_t unknown6D;
    uint16_t unknown6E;
    uint64_t unknown70;
    const char* bounds;
    uint32_t boundsCount;
    uint32_t unknown84;
    uint64_t unknown88;
    const char* records;
    uint32_t recordsCount;

    void Umbra_ObjectIterator_1_initBounds(const TomeHeader* tome);
};

// src: Reasoned from resolving and prefetching two arrays for the selected objects.
void TomeObjectRange::Umbra_ObjectIterator_1_initBounds(const TomeHeader* tome)
{
    TomeArraySlice bounds(tome, tome->boundsOffset, 24, tome->objectCount);
    TomeArraySlice records(tome, tome->recordsOffset, 32, tome->objectCount);
    if (bounds.offset.present())
        bounds = TomeArraySlice(tome, bounds.offset.advanced(this->objectStart * 24), 24, this->objectCount);
    if (records.offset.present())
        records = TomeArraySlice(tome, records.offset.advanced(this->objectStart * 32), 32, this->objectCount);

    this->hasRecords = records.offset.present();

    const char* boundsData = bounds.offset.resolve(bounds.tome);
    this->bounds = boundsData;
    this->boundsCount = boundsData ? bounds.count : 0;
    _mm_prefetch(boundsData, _MM_HINT_T0);

    const char* recordsData = records.offset.resolve(records.tome);
    this->records = recordsData;
    this->recordsCount = recordsData ? records.count : 0;
    _mm_prefetch(recordsData, _MM_HINT_T0);
}

// @f4 0x1428b2b90
namespace ns_Umbra_ObjectIterator_1_nextTome {
namespace Umbra
{
// src: Reasoned from the mapped tome's record count and relative array offsets.
struct TomeRangeData
{
    uint64_t header[8];
    int recordCount;
    unsigned int firstArrayOffset;
    unsigned int secondArrayOffset;
};

// src: PC_PDB_2019 0x142905060
class MappedTome
{
public:
    uintptr_t mappingHeader[2];
    const TomeRangeData* tome;
    uintptr_t mappingState[3];
};

// src: PC_PDB_2019 0x142905060
class QueryState
{
public:
    void mapTome(MappedTome& mappedTome, int tomeIndex);
};

// src: PC_PDB_2019 0x1428aa720
void calculateTaskRange(int jobIndex, int jobCount, int itemCount, int alignment, int* first,
                        int* count);

// src: Reasoned from the relative offset, record stride, and element count.
struct RecordArraySlice
{
    struct RelativeOffset
    {
        unsigned int bytes;

        RelativeOffset(unsigned int bytes) : bytes(bytes) {}
        operator unsigned int() const { return bytes; }
    };

    RecordArraySlice(const TomeRangeData* base, const RelativeOffset& offset, unsigned int stride, int count)
        : base(base), offset(offset), stride(stride), count(count)
    {
    }

    RecordArraySlice subrange(int first, int length) const
    {
        return RecordArraySlice(base, offset + first * stride, stride, length);
    }

    const TomeRangeData* base;
    RelativeOffset offset;
    unsigned int stride;
    int count;
};

// src: Reasoned from the resulting array address and element count.
struct RecordArrayView
{
    void* context;
    const char* data;
    int count;

    void set(const RecordArraySlice& slice)
    {
        data = slice.offset == 0 ? nullptr : reinterpret_cast<const char*>(slice.base) + slice.offset;
        count = data ? slice.count : 0;
        _mm_prefetch(data, _MM_HINT_T0);
    }
};

// src: Reasoned from selecting a tome and preparing its record arrays.
struct TomeRangeIterator
{
    QueryState* query;
    int recordCount;
    int firstRecord;
    int jobIndex;
    int jobCount;
    MappedTome mappedTome;
    int tomeCursor;
    int tomesRemaining;
    int nextTomeIndex;
    const TomeRangeData* currentTome;
    bool splitTome;
    unsigned int firstCursor;
    unsigned int secondCursor;
    bool hasSecond;
    RecordArrayView firstArray;
    RecordArrayView secondArray;
};
}

// src: Reasoned from advancing the mapped tome and preparing its record arrays.
void advanceTomeRange(Umbra::TomeRangeIterator* iterator)
{
    using namespace Umbra;

    int& count = iterator->recordCount;
    int& first = iterator->firstRecord;
    if (iterator->splitTome) {
        calculateTaskRange(iterator->jobIndex, iterator->jobCount,
                           iterator->currentTome->recordCount, 2, &first, &count);
        --iterator->tomesRemaining;
    } else {
        do {
            iterator->query->mapTome(iterator->mappedTome, iterator->nextTomeIndex);
            const TomeRangeData* mapped = iterator->mappedTome.tome;
            first = 0;
            iterator->currentTome = mapped;
            const int mappedCount = mapped->recordCount;
            ++iterator->nextTomeIndex;
            --iterator->tomesRemaining;
            count = mappedCount;
        } while (count == 0 && iterator->tomesRemaining != 0);
    }

    const TomeRangeData* tome = iterator->currentTome;
    RecordArraySlice firstArray(tome, tome->firstArrayOffset, 24, tome->recordCount);
    RecordArraySlice secondArray(tome, tome->secondArrayOffset, 32, tome->recordCount);
    if (firstArray.offset) {
        firstArray = firstArray.subrange(first, count);
    }
    if (secondArray.offset) {
        secondArray = secondArray.subrange(first, count);
    }

    iterator->hasSecond = secondArray.offset != 0;
    iterator->firstArray.set(firstArray);
    iterator->secondArray.set(secondArray);
}
}   // namespace ns_Umbra_ObjectIterator_1_nextTome
