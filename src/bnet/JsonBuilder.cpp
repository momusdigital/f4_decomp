// Functions of bnet/JsonBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <new>
#include <cstddef>
#include <stdarg.h>
#include <cstdint>
#include <cstdarg>

// @f4 0x14260c2a0
// src: PC_PDB_2019 0x14260c2a0
// Releases the two owned heap blocks of the request payload and empties them.

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    char* first;
    char* last;
    char* limit;
};

struct InlineBuffer
{
    ~InlineBuffer()
    {
        if (heap.first != heap.last)
            heap.last = heap.first;
        size = 0;
    }

    HeapVector heap;
    uint64_t size;
};

struct RequestData
{
    ~RequestData();

    HeapVector head;
    uint8_t gap[0x1020 - sizeof(HeapVector)];
    InlineBuffer tail;
};

RequestData::~RequestData()
{
}


// @f4 0x142674c10
struct FixedString {
    std::vector<char> heapBuf;
    void* extra;
    char buffer[0x1000];

    FixedString(const char* str)
        : heapBuf(), extra(0) {
        buffer[0] = 0;
        heapBuf.clear();
        bnet_impl_detail_FixedString_Append_char_4096(str);
    }

    void bnet_impl_detail_FixedString_Append_char_4096(const char* str);
};

struct bnet_impl_JsonBuilder_ctor_char {
    FixedString text;
    void* stateBegin;
    void* stateEnd;
    void* stateCapacity;
    void* stateAllocator;

    bnet_impl_JsonBuilder_ctor_char(const char* str);
};

bnet_impl_JsonBuilder_ctor_char::bnet_impl_JsonBuilder_ctor_char(const char* str)
    : text(str)
    , stateBegin(0)
    , stateEnd(0)
    , stateCapacity(0)
    , stateAllocator(0) {
}

// @f4 0x142674c80
uint64_t * bnet_impl_JsonBuilder_ctor(uint64_t *argument1)
{
  uint64_t *tail = argument1;
  *argument1 = 0;
  argument1[1] = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  ((uint8_t *)argument1)[0x20] = 0;
  argument1[1] = *argument1;
  tail[0x204] = 0;
  tail[0x205] = 0;
  tail[0x206] = 0;
  tail[0x207] = 0;
  return argument1;
}

// @f4 0x142675300
extern const char str_empty_42[];
extern const char str_empty_76[];

void* bnet_impl_StringUtil_CodePointLength_char(const char*);
void bnet_impl_detail_FixedString_Append_char_4096(void*, void*);
void bnet_impl_detail_FixedString_Append_4096_uint64(void*, const char*, void*);

void bnet_impl_JsonBuilder_AddKey(void* object, void* object2)
{
    bnet_impl_detail_FixedString_Append_4096_uint64(object, str_empty_42, bnet_impl_StringUtil_CodePointLength_char(str_empty_42));
    bnet_impl_detail_FixedString_Append_char_4096(object, object2);
    bnet_impl_detail_FixedString_Append_4096_uint64(object, str_empty_76, bnet_impl_StringUtil_CodePointLength_char(str_empty_76));
}

// @f4 0x142675370
extern const char str_empty_42[];
extern const char str_empty_76[];

void* bnet_impl_StringUtil_CodePointLength_char(const char*);
void bnet_impl_detail_FixedString_Append_char_4096(void*, void*);
void bnet_impl_detail_FixedString_Append_4096_uint64(void*, const char*, void*);
void bnet_impl_JsonBuilder_AddSeparator(void*);

void bnet_impl_JsonBuilder_AddKeyObject(void* object, void* object2, void* object3)
{
    bnet_impl_JsonBuilder_AddSeparator(object);
    bnet_impl_detail_FixedString_Append_4096_uint64(object, str_empty_42, bnet_impl_StringUtil_CodePointLength_char(str_empty_42));
    bnet_impl_detail_FixedString_Append_char_4096(object, object2);
    bnet_impl_detail_FixedString_Append_4096_uint64(object, str_empty_76, bnet_impl_StringUtil_CodePointLength_char(str_empty_76));
    bnet_impl_detail_FixedString_Append_char_4096(object, object3);
}

// @f4 0x1426753f0
namespace ns_bnet_impl_JsonBuilder_AddKeyValue {
extern const char str_empty_42[];
extern const char str_empty_76[];

void bnet_impl_JsonBuilder_AddSeparator(void* jsonBuilder);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_4096_uint64(void* jsonBuilder, const char* str, size_t len);
void bnet_impl_detail_FixedString_Append_char_4096(void* jsonBuilder, const char* str);

struct StringView
{
    const char* m_data;
    char pad[8];
    const char* m_end;
    char pad2[8];
    char m_smallString[0x20];
};

void bnet_impl_JsonBuilder_AddKeyValue(void* jsonBuilder, const char* value, StringView* strView)
{
    bnet_impl_JsonBuilder_AddSeparator(jsonBuilder);
    size_t len1 = bnet_impl_StringUtil_CodePointLength_char(str_empty_42);
    bnet_impl_detail_FixedString_Append_4096_uint64(jsonBuilder, str_empty_42, len1);
    bnet_impl_detail_FixedString_Append_char_4096(jsonBuilder, value);
    size_t len2 = bnet_impl_StringUtil_CodePointLength_char(str_empty_76);
    bnet_impl_detail_FixedString_Append_4096_uint64(jsonBuilder, str_empty_76, len2);
    const char* data = strView->m_data;
    if (strView->m_end == strView->m_data)
    {
        data = strView->m_smallString;
    }
    bnet_impl_detail_FixedString_Append_char_4096(jsonBuilder, data);
}
}   // namespace ns_bnet_impl_JsonBuilder_AddKeyValue

// @f4 0x142675480
namespace ns_bnet_impl_JsonBuilder_AddSeparator {
extern const char str_empty_24[];
size_t bnet_impl_StringUtil_CodePointLength_char(const char*);
void bnet_impl_detail_FixedString_Append_4096_uint64(void*,const char*,size_t);
namespace bnet { namespace _impl {
struct JsonContainerState {
    unsigned int kind;
    bool hasValue;
};
struct JsonContainerStack {
    JsonContainerState* data;
    JsonContainerState* inlineMarker;
    size_t capacity;
    size_t count;
    JsonContainerState inlineBuffer[16];
    JsonContainerState& Back() {
        if(data!=inlineMarker) return data[count-1];
        return inlineBuffer[count-1];
    }
};
class JsonBuilder {
public:
    unsigned char textStorage[4128];
    JsonContainerStack containers;
    void AddSeparator();
};
// src: PDB 1.10.155, Library linked identity 0x142675480
void JsonBuilder::AddSeparator() {
    if(containers.Back().hasValue) {
        size_t length=bnet_impl_StringUtil_CodePointLength_char(str_empty_24);
        bnet_impl_detail_FixedString_Append_4096_uint64(this,str_empty_24,length);
    }
    containers.Back().hasValue=true;
}
} }
}   // namespace ns_bnet_impl_JsonBuilder_AddSeparator

// @f4 0x142675770
namespace ns_bnet_impl_JsonBuilder_ArrayBegin_char {
// One open JSON scope: its kind and whether it already holds a value.
struct JsonFrame
{
    int kind;
    bool hasItems;
};

// The heap part of the frame stack (a vector: first, last, end of storage).
struct JsonFrameVector
{
    bool Inside(const JsonFrame* apFrame) const { return apFrame < end && begin <= apFrame; }
    uint64_t Size() const { return end - begin; }

    void std_vector_Reserve_JsonBuilder(uint64_t aCount);   // reserve (no map name)

    void std_vector_push_back_JsonBuilder(const JsonFrame& arFrame);   // adds a frame after a reserve (no map name)

    void push_back(const JsonFrame& arFrame)
    {
        if (Inside(&arFrame))
        {
            uint64_t index = &arFrame - begin;
            if (end == heapEnd)
                std_vector_Reserve_JsonBuilder(1);
            ::new (end) JsonFrame(begin[index]);
            ++end;
        }
        else
        {
            if (end == heapEnd)
                std_vector_Reserve_JsonBuilder(1);
            ::new (end) JsonFrame(arFrame);
            ++end;
        }
    }

    JsonFrame* begin;
    JsonFrame* end;
    JsonFrame* heapEnd;
};

// Small vector of frames with six inline slots.
struct Holder
{
    void ReserveAndCopy(uint64_t n);

    void PushBack(const JsonFrame& arFrame)
    {
        if (frames.begin != frames.end)
        {
            frames.push_back(arFrame);
            count = frames.Size();
        }
        else
        {
            const uint64_t newCount = count + 1;
            if (newCount > 6)
            {
                ReserveAndCopy(newCount);
                frames.std_vector_push_back_JsonBuilder(arFrame);
                count = frames.Size();
            }
            else
            {
                JsonFrame* pSlot = &inlineItems[newCount - 1];
                ::new (pSlot) JsonFrame(arFrame);
                ++count;
            }
        }
    }

    JsonFrameVector frames;
    uint64_t count;
    JsonFrame inlineItems[6];
};

namespace bnet {
namespace _impl {
struct JsonBuilder {
    char buffer[0x1020];
    Holder frames;

    void AddSeparator();
};
}
}

uint64_t bnet_impl_StringUtil_CodePointLength_char(const void* s);
void* bnet_impl_detail_FixedString_Append_4096_uint64(bnet::_impl::JsonBuilder* b, const void* s, uint64_t len);
void bnet_impl_detail_FixedString_Append_char_4096(bnet::_impl::JsonBuilder* b, const void* key);
extern char str_empty_42[];
extern char str_empty_76[];
extern char str_empty_47[];

// Opens a JSON object scope and writes its first members (no map name; the builder and frame-stack names are the
// map names of the callees it calls).
void* bnet_impl_JsonBuilder_ArrayBegin_char(bnet::_impl::JsonBuilder* self, const void* key)
{
    self->AddSeparator();
    {
        JsonFrame frame;
        frame.kind = 1;
        frame.hasItems = false;
        self->frames.PushBack(frame);
    }
    bnet_impl_detail_FixedString_Append_4096_uint64(self, str_empty_42, bnet_impl_StringUtil_CodePointLength_char(str_empty_42));
    bnet_impl_detail_FixedString_Append_char_4096(self, key);
    bnet_impl_detail_FixedString_Append_4096_uint64(self, str_empty_76, bnet_impl_StringUtil_CodePointLength_char(str_empty_76));
    return bnet_impl_detail_FixedString_Append_4096_uint64(self, str_empty_47, bnet_impl_StringUtil_CodePointLength_char(str_empty_47));
}
}   // namespace ns_bnet_impl_JsonBuilder_ArrayBegin_char

// @f4 0x142675900
namespace ns_bnet_impl_JsonBuilder_ArrayBegin {
struct SmallVecItem
{
    int iValue;
    bool bFlag;
};

struct SmallVecHolder
{
    SmallVecItem* pBegin;
    SmallVecItem* pEnd;
    SmallVecItem* pCapEnd;
    union
    {
        uint64_t uiCount;
        SmallVecItem aInline[7];
    };

    void PushBackVec(const SmallVecItem& arVal);
};

struct SmallVecOwner
{
    uint8_t aPrefix[0x1020];
    SmallVecHolder kItems;
};

struct SignalData
{
    uint8_t ucState;
};

extern SignalData str_empty_47;

extern "C" {
void bnet_impl_FixedVector_CopyStaticToDynamic_JsonBuilder(SmallVecHolder* apHolder, uint64_t auiNewSize);
void std_vector_Reserve_JsonBuilder(SmallVecHolder* apHolder, uint64_t auiExtra);
void std_vector_push_back_JsonBuilder(SmallVecHolder* apHolder, const SmallVecItem& arVal);
uint64_t bnet_impl_StringUtil_CodePointLength_char(SignalData* apSignal);
void bnet_impl_detail_FixedString_Append_4096_uint64(SmallVecOwner* apOwner, SignalData* apSignal, uint64_t auiVal);
}

inline void SmallVecHolder::PushBackVec(const SmallVecItem& arVal)
{
    if (&arVal < pEnd && pBegin <= &arVal) {
        int64_t iIdx = &arVal - pBegin;
        if (pEnd == pCapEnd)
            std_vector_Reserve_JsonBuilder(this, 1);
        ::new (pEnd) SmallVecItem(pBegin[iIdx]);
        ++pEnd;
    } else {
        if (pEnd == pCapEnd)
            std_vector_Reserve_JsonBuilder(this, 1);
        ::new (pEnd) SmallVecItem(arVal);
        ++pEnd;
    }
}

void bnet_impl_JsonBuilder_ArrayBegin(SmallVecOwner* apOwner)
{
    {
        SmallVecHolder* pHolder = &apOwner->kItems;
        SmallVecItem kItem;
        kItem.iValue = 1;
        kItem.bFlag = false;

        if (pHolder->pBegin != pHolder->pEnd) {
            pHolder->PushBackVec(kItem);
            pHolder->uiCount = static_cast<uint64_t>(pHolder->pEnd - pHolder->pBegin);
        } else {
            uint64_t uiNewCount = pHolder->uiCount + 1;
            if (uiNewCount > 6) {
                bnet_impl_FixedVector_CopyStaticToDynamic_JsonBuilder(pHolder, uiNewCount);
                std_vector_push_back_JsonBuilder(pHolder, kItem);
                pHolder->uiCount = static_cast<uint64_t>(pHolder->pEnd - pHolder->pBegin);
            } else {
                ::new (&pHolder->aInline[uiNewCount]) SmallVecItem(kItem);
                ++pHolder->uiCount;
            }
        }
    }

    uint64_t uiCtx = bnet_impl_StringUtil_CodePointLength_char(&str_empty_47);
    bnet_impl_detail_FixedString_Append_4096_uint64(apOwner, &str_empty_47, uiCtx);
}
}   // namespace ns_bnet_impl_JsonBuilder_ArrayBegin

// @f4 0x142675a40
namespace ns_bnet_impl_JsonBuilder_ArrayEnd {
extern "C" void* str_empty_75;
extern "C" void* bnet_impl_StringUtil_CodePointLength_char(void* str);
extern "C" void bnet_impl_detail_FixedString_Append_4096_uint64(void* self, void* str, void* arg);

struct Cls {
    uint8_t unk00[0x1020];
    void* p1020;
    void* p1028;
    uint8_t unk1030[0x8];
    uint64_t count1038;
};

extern "C" void bnet_impl_JsonBuilder_ArrayEnd(Cls* self)
{
    void* s = bnet_impl_StringUtil_CodePointLength_char(&str_empty_75);
    bnet_impl_detail_FixedString_Append_4096_uint64(self, &str_empty_75, s);
    if (self->count1038 != 0) {
        void* p = self->p1028;
        if (self->p1020 != p) {
            p = reinterpret_cast<uint8_t*>(p) - 8;
            self->p1028 = p;
        }
        self->count1038 = self->count1038 - 1;
    }
}
}   // namespace ns_bnet_impl_JsonBuilder_ArrayEnd

// @f4 0x142675d20
struct TargetStruct
{
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[0x1038 - 0x20];
    uint64_t unk1038;
};

extern "C" bool bnet_impl_JsonBuilder_IsEmpty(TargetStruct* self)
{
    if (self->unk1038 != 0 || self->unk18 != 0)
    {
        return false;
    }
    return true;
}

// @f4 0x142675d50
// One entry of the small array: a 32-bit key and a flag byte.  src: reasoned name
struct SmallArrayEntry {
    uint32_t m_key;   // +0x00
    uint8_t m_flag;   // +0x04
    uint8_t m_pad05[3];
};

// A small array that stores its elements inline until it grows to the heap.
// The heap pointer and its limit sit at +0x1020/+0x1028, the count at +0x1038
// and the inline elements at +0x1040.  src: reasoned name
struct SmallArrayList {
    uint8_t m_pad0000[0x1020];
    SmallArrayEntry* m_pItems;  // +0x1020
    SmallArrayEntry* m_pLimit;  // +0x1028
    uint8_t m_pad1030[0x08];
    uint64_t m_uiCount;         // +0x1038
    SmallArrayEntry m_inline[1];// +0x1040
};

// Returns the flag of the current (last) entry, from the heap block when the
// array has grown and from the inline storage otherwise.  src: reasoned name
uint8_t GetCurrentFlag(const SmallArrayList* self)
{
    const SmallArrayEntry* items;
    if (self->m_pItems != self->m_pLimit)
        items = self->m_pItems;
    else
        items = self->m_inline;
    return items[self->m_uiCount - 1].m_flag;
}

// @f4 0x142675d90
namespace ns_bnet_impl_JsonBuilder_ObjectBegin_char {
// One open JSON scope: its kind and whether it already holds a value.
struct JsonFrame
{
    int kind;
    bool hasItems;
};

// The heap part of the frame stack (a vector: first, last, end of storage).
struct JsonFrameVector
{
    bool Inside(const JsonFrame* apFrame) const { return apFrame < end && begin <= apFrame; }
    uint64_t Size() const { return end - begin; }

    void std_vector_Reserve_JsonBuilder(uint64_t aCount);   // reserve (no map name)

    void std_vector_push_back_JsonBuilder(const JsonFrame& arFrame);   // adds a frame after a reserve (no map name)

    void push_back(const JsonFrame& arFrame)
    {
        if (Inside(&arFrame))
        {
            uint64_t index = &arFrame - begin;
            if (end == heapEnd)
                std_vector_Reserve_JsonBuilder(1);
            ::new (end) JsonFrame(begin[index]);
            ++end;
        }
        else
        {
            if (end == heapEnd)
                std_vector_Reserve_JsonBuilder(1);
            ::new (end) JsonFrame(arFrame);
            ++end;
        }
    }

    JsonFrame* begin;
    JsonFrame* end;
    JsonFrame* heapEnd;
};

// Small vector of frames with six inline slots.
struct Holder
{
    void ReserveAndCopy(uint64_t n);

    void PushBack(const JsonFrame& arFrame)
    {
        if (frames.begin != frames.end)
        {
            frames.push_back(arFrame);
            count = frames.Size();
        }
        else
        {
            const uint64_t newCount = count + 1;
            if (newCount > 6)
            {
                ReserveAndCopy(newCount);
                frames.std_vector_push_back_JsonBuilder(arFrame);
                count = frames.Size();
            }
            else
            {
                JsonFrame* pSlot = &inlineItems[newCount - 1];
                ::new (pSlot) JsonFrame(arFrame);
                ++count;
            }
        }
    }

    JsonFrameVector frames;
    uint64_t count;
    JsonFrame inlineItems[6];
};

namespace bnet {
namespace _impl {
struct JsonBuilder {
    char buffer[0x1020];
    Holder frames;

    void AddSeparator();
};
}
}

uint64_t bnet_impl_StringUtil_CodePointLength_char(const void* s);
void* bnet_impl_detail_FixedString_Append_4096_uint64(bnet::_impl::JsonBuilder* b, const void* s, uint64_t len);
void bnet_impl_detail_FixedString_Append_char_4096(bnet::_impl::JsonBuilder* b, const void* key);
extern char str_empty_42[];   // "\""
extern char str_empty_76[];   // "\": "
extern char str_empty_73[];   // "{ "

// Writes a key and opens a JSON object as its value: pushes an object frame, then writes "key": { (no map name;
// the builder and frame-stack names are the map names of the callees it calls). Sibling of 0x142675770 (array).
void* bnet_impl_JsonBuilder_ObjectBegin_char(bnet::_impl::JsonBuilder* self, const void* key)
{
    self->AddSeparator();
    {
        JsonFrame frame;
        frame.kind = 0;
        frame.hasItems = false;
        self->frames.PushBack(frame);
    }
    bnet_impl_detail_FixedString_Append_4096_uint64(self, str_empty_42, bnet_impl_StringUtil_CodePointLength_char(str_empty_42));
    bnet_impl_detail_FixedString_Append_char_4096(self, key);
    bnet_impl_detail_FixedString_Append_4096_uint64(self, str_empty_76, bnet_impl_StringUtil_CodePointLength_char(str_empty_76));
    return bnet_impl_detail_FixedString_Append_4096_uint64(self, str_empty_73, bnet_impl_StringUtil_CodePointLength_char(str_empty_73));
}
}   // namespace ns_bnet_impl_JsonBuilder_ObjectBegin_char

// @f4 0x142675f20
namespace ns_bnet_impl_JsonBuilder_ObjectBegin {
// One open JSON scope: its kind and whether a value was already written in it
// (bnet_impl_JsonBuilder_AddSeparator writes the ", " separator when bHasValue is set, then sets it).
struct JsonScope
{
    enum Type { kObject = 0, kArray = 1 };   // guess: "{ " pushes 0, "[ " pushes 1

    uint32_t eType;
    bool bHasValue;

    JsonScope(uint32_t aeType, bool abHasValue) : eType(aeType), bHasValue(abHasValue) {}
};

struct Holder;

void std_vector_Reserve_JsonBuilder(Holder* apStack, uint64_t auiCount);          // grow heap storage
void std_vector_push_back_JsonBuilder(Holder* apStack, const JsonScope& arValue);   // heap push_back

// Small vector of JSON scopes: six inline entries, then heap storage
// (bnet fixed vector layout). Class name from the shared symbol map.
struct Holder
{
    JsonScope* pFirst;
    JsonScope* pLast;
    JsonScope* pEnd;
    uint64_t uiSize;
    JsonScope aStorage[6];

    void ReserveAndCopy(uint64_t auiCount);

    // Same body as the game's out-of-line copy std_vector_push_back_JsonBuilder.
    void HeapPushBack(const JsonScope& arValue)
    {
        if (&arValue < pLast && pFirst <= &arValue)
        {
            uint64_t uiIndex = &arValue - pFirst;
            if (pLast == pEnd)
                std_vector_Reserve_JsonBuilder(this, 1);
            ::new (pLast) JsonScope(pFirst[uiIndex]);
            ++pLast;
        }
        else
        {
            if (pLast == pEnd)
                std_vector_Reserve_JsonBuilder(this, 1);
            ::new (pLast) JsonScope(arValue);
            ++pLast;
        }
    }

    void push_back(const JsonScope& arValue)
    {
        if (pFirst != pLast)
        {
            HeapPushBack(arValue);
            uiSize = pLast - pFirst;
        }
        else
        {
            uint64_t uiNewSize = uiSize + 1;
            if (uiNewSize > 6)
            {
                ReserveAndCopy(uiNewSize);
                std_vector_push_back_JsonBuilder(this, arValue);
                uiSize = pLast - pFirst;
            }
            else
            {
                ::new ((void*)(aStorage + uiNewSize - 1)) JsonScope(arValue);
                ++uiSize;
            }
        }
    }
};

// Output text: bnet fixed string layout with 4096 characters of inline storage.
struct JsonText
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4096];   // real fixed-size text buffer (the append routine caps at 0xfff characters)
};

struct JsonWriter;

void bnet_impl_JsonBuilder_AddSeparator(JsonWriter* apWriter);   // writes ", " if the open scope already has a value
uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* apString);   // string length
void bnet_impl_detail_FixedString_Append_4096_uint64(JsonWriter* apWriter, const char* apText, uint64_t auiLength);   // append text

struct JsonWriter
{
    JsonText kText;
    Holder kScopes;

    void BeginObject();
    void BeginObjectValue();
    void BeginArray();
};

// src: reasoned from the "{ " literal it appends and the object scope it pushes
// (no separator call: the object is not written as a value of an open scope)
void JsonWriter::BeginObject()
{
    kScopes.push_back(JsonScope(JsonScope::kObject, false));
    bnet_impl_detail_FixedString_Append_4096_uint64(this, "{ ", bnet_impl_StringUtil_CodePointLength_char("{ "));
}
}   // namespace ns_bnet_impl_JsonBuilder_ObjectBegin

// @f4 0x142676060
namespace ns_bnet_impl_JsonBuilder_ObjectEnd {
extern "C" void* str_empty_74;
extern "C" void* bnet_impl_StringUtil_CodePointLength_char(void* str);
extern "C" void bnet_impl_detail_FixedString_Append_4096_uint64(void* self, void* str, void* arg);

struct Cls {
    uint8_t unk00[0x1020];
    void* p1020;
    void* p1028;
    uint8_t unk1030[0x8];
    uint64_t count1038;
};

extern "C" void bnet_impl_JsonBuilder_ObjectEnd(Cls* self)
{
    void* s = bnet_impl_StringUtil_CodePointLength_char(&str_empty_74);
    bnet_impl_detail_FixedString_Append_4096_uint64(self, &str_empty_74, s);
    if (self->count1038 != 0) {
        void* p = self->p1028;
        if (self->p1020 != p) {
            p = reinterpret_cast<uint8_t*>(p) - 8;
            self->p1028 = p;
        }
        self->count1038 = self->count1038 - 1;
    }
}
}   // namespace ns_bnet_impl_JsonBuilder_ObjectEnd

// @f4 0x1426760c0
namespace ns_bnet_impl_JsonBuilder_Push {
extern "C" void bnet_impl_JsonBuilder_AddSeparator(void* self);
extern "C" void bnet_impl_detail_FixedString_Append_char_4096(void* self, void* ptr);

struct bnet_impl_JsonBuilder_Push_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint8_t unk20[0x20];
};

extern "C" void bnet_impl_JsonBuilder_Push(void* self, bnet_impl_JsonBuilder_Push_Struct* param)
{
    void* obj = self;
    bnet_impl_JsonBuilder_AddSeparator(obj);
    void* ptr = param->unk00;
    if (param->unk10 == ptr) {
        ptr = param->unk20;
    }
    bnet_impl_detail_FixedString_Append_char_4096(obj, ptr);
}
}   // namespace ns_bnet_impl_JsonBuilder_Push

// @f4 0x142676100
namespace ns_bnet_impl_JsonBuilder_PushArrayBegin {
// One open JSON scope: its kind and whether a value was already written in it
// (bnet_impl_JsonBuilder_AddSeparator writes the ", " separator when bHasValue is set, then sets it).
struct JsonScope
{
    enum Type { kObject = 0, kArray = 1 };   // guess: "{ " pushes 0, "[ " pushes 1

    uint32_t eType;
    bool bHasValue;

    JsonScope(uint32_t aeType, bool abHasValue) : eType(aeType), bHasValue(abHasValue) {}
};

struct Holder;

void std_vector_Reserve_JsonBuilder(Holder* apStack, uint64_t auiCount);          // grow heap storage
void std_vector_push_back_JsonBuilder(Holder* apStack, const JsonScope& arValue);   // heap push_back

// Small vector of JSON scopes: six inline entries, then heap storage
// (bnet fixed vector layout). Class name from the shared symbol map.
struct Holder
{
    JsonScope* pFirst;
    JsonScope* pLast;
    JsonScope* pEnd;
    uint64_t uiSize;
    JsonScope aStorage[6];

    void ReserveAndCopy(uint64_t auiCount);

    // Same body as the game's out-of-line copy std_vector_push_back_JsonBuilder.
    void HeapPushBack(const JsonScope& arValue)
    {
        if (&arValue < pLast && pFirst <= &arValue)
        {
            uint64_t uiIndex = &arValue - pFirst;
            if (pLast == pEnd)
                std_vector_Reserve_JsonBuilder(this, 1);
            ::new (pLast) JsonScope(pFirst[uiIndex]);
            ++pLast;
        }
        else
        {
            if (pLast == pEnd)
                std_vector_Reserve_JsonBuilder(this, 1);
            ::new (pLast) JsonScope(arValue);
            ++pLast;
        }
    }

    void push_back(const JsonScope& arValue)
    {
        if (pFirst != pLast)
        {
            HeapPushBack(arValue);
            uiSize = pLast - pFirst;
        }
        else
        {
            uint64_t uiNewSize = uiSize + 1;
            if (uiNewSize > 6)
            {
                ReserveAndCopy(uiNewSize);
                std_vector_push_back_JsonBuilder(this, arValue);
                uiSize = pLast - pFirst;
            }
            else
            {
                ::new ((void*)(aStorage + uiNewSize - 1)) JsonScope(arValue);
                ++uiSize;
            }
        }
    }
};

// Output text: bnet fixed string layout with 4096 characters of inline storage.
struct JsonText
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4096];   // real fixed-size text buffer (the append routine caps at 0xfff characters)
};

struct JsonWriter;

void bnet_impl_JsonBuilder_AddSeparator(JsonWriter* apWriter);   // writes ", " if the open scope already has a value
uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* apString);   // string length
void bnet_impl_detail_FixedString_Append_4096_uint64(JsonWriter* apWriter, const char* apText, uint64_t auiLength);   // append text

struct JsonWriter
{
    JsonText kText;
    Holder kScopes;

    void BeginObject();
    void BeginObjectValue();
    void BeginArray();
};

// src: reasoned from the value separator call, the "[ " literal it appends and the array scope it pushes
void JsonWriter::BeginArray()
{
    bnet_impl_JsonBuilder_AddSeparator(this);
    kScopes.push_back(JsonScope(JsonScope::kArray, false));
    bnet_impl_detail_FixedString_Append_4096_uint64(this, "[ ", bnet_impl_StringUtil_CodePointLength_char("[ "));
}
}   // namespace ns_bnet_impl_JsonBuilder_PushArrayBegin

// @f4 0x142676240
namespace ns_bnet_impl_JsonBuilder_PushObjectBegin {
// One open JSON scope: its kind and whether a value was already written in it
// (bnet_impl_JsonBuilder_AddSeparator writes the ", " separator when bHasValue is set, then sets it).
struct JsonScope
{
    enum Type { kObject = 0, kArray = 1 };   // guess: "{ " pushes 0, "[ " pushes 1

    uint32_t eType;
    bool bHasValue;

    JsonScope(uint32_t aeType, bool abHasValue) : eType(aeType), bHasValue(abHasValue) {}
};

struct Holder;

void std_vector_Reserve_JsonBuilder(Holder* apStack, uint64_t auiCount);          // grow heap storage
void std_vector_push_back_JsonBuilder(Holder* apStack, const JsonScope& arValue);   // heap push_back

// Small vector of JSON scopes: six inline entries, then heap storage
// (bnet fixed vector layout). Class name from the shared symbol map.
struct Holder
{
    JsonScope* pFirst;
    JsonScope* pLast;
    JsonScope* pEnd;
    uint64_t uiSize;
    JsonScope aStorage[6];

    void ReserveAndCopy(uint64_t auiCount);

    // Same body as the game's out-of-line copy std_vector_push_back_JsonBuilder.
    void HeapPushBack(const JsonScope& arValue)
    {
        if (&arValue < pLast && pFirst <= &arValue)
        {
            uint64_t uiIndex = &arValue - pFirst;
            if (pLast == pEnd)
                std_vector_Reserve_JsonBuilder(this, 1);
            ::new (pLast) JsonScope(pFirst[uiIndex]);
            ++pLast;
        }
        else
        {
            if (pLast == pEnd)
                std_vector_Reserve_JsonBuilder(this, 1);
            ::new (pLast) JsonScope(arValue);
            ++pLast;
        }
    }

    void push_back(const JsonScope& arValue)
    {
        if (pFirst != pLast)
        {
            HeapPushBack(arValue);
            uiSize = pLast - pFirst;
        }
        else
        {
            uint64_t uiNewSize = uiSize + 1;
            if (uiNewSize > 6)
            {
                ReserveAndCopy(uiNewSize);
                std_vector_push_back_JsonBuilder(this, arValue);
                uiSize = pLast - pFirst;
            }
            else
            {
                ::new ((void*)(aStorage + uiNewSize - 1)) JsonScope(arValue);
                ++uiSize;
            }
        }
    }
};

// Output text: bnet fixed string layout with 4096 characters of inline storage.
struct JsonText
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4096];   // real fixed-size text buffer (the append routine caps at 0xfff characters)
};

struct JsonWriter;

void bnet_impl_JsonBuilder_AddSeparator(JsonWriter* apWriter);   // writes ", " if the open scope already has a value
uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* apString);   // string length
void bnet_impl_detail_FixedString_Append_4096_uint64(JsonWriter* apWriter, const char* apText, uint64_t auiLength);   // append text

struct JsonWriter
{
    JsonText kText;
    Holder kScopes;

    void BeginObject();
    void BeginObjectValue();
    void BeginArray();
};

// src: reasoned from the value separator call, the "{ " literal it appends and the object scope it pushes
void JsonWriter::BeginObjectValue()
{
    bnet_impl_JsonBuilder_AddSeparator(this);
    kScopes.push_back(JsonScope(JsonScope::kObject, false));
    bnet_impl_detail_FixedString_Append_4096_uint64(this, "{ ", bnet_impl_StringUtil_CodePointLength_char("{ "));
}
}   // namespace ns_bnet_impl_JsonBuilder_PushObjectBegin
