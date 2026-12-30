// Functions of bnet/VCCS/Catalog/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <string.h>
#include <algorithm>

// @f4 0x1426d1f80
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (apWhere) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

namespace bnet {

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* bnet_Logger_s_logFct;          // the log sink, when one is set
extern int bnet_Logger_s_minSeverity;            // the most severe level that is logged
extern int bnet_Logger_s_maxDetail;            // the logging threshold
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];   // the library's log category

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// FixedString<char,N,1,1,StdAllocator<char>>: the heap vector, the length and the characters in place.
template <size_t N>
struct FixedStringData {
    FixedStringData() : uiLength(0) { acBuffer[0] = 0; Clear(); }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    unsigned __int64 MaxSize() const { return kHeap.capacity() ? kHeap.capacity() - 1 : N - 1; }
    static bool LogEnabled() { return bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= bnet::kLoggerSeverity_Error && bnet_Logger_s_maxDetail >= 0; }

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// FixedString<char,40,1,1,StdAllocator<char>>.
struct FixedString40 : FixedStringData<40> {
    FixedString40() {}
    FixedString40(const FixedString40& arOther) { *this = arOther; }
    FixedString40& operator=(const FixedString40& arOther) { Clear(); bnet_impl_detail_FixedString_Append_40_uint64(arOther.c_str(), arOther.size()); return *this; }
    FixedString40& operator=(FixedString40&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.uiLength;
        } else {
            bnet_impl_detail_FixedString_Append_40_uint64(arOther.acBuffer, arOther.uiLength);
        }
        arOther.Clear();
        return *this;
    }
    void bnet_impl_detail_FixedString_Append_40_uint64(const char* apText, unsigned __int64 auiLength);   // Append
};

// Appends text: moves to the heap once the text outgrows the characters in place.
void FixedString40::bnet_impl_detail_FixedString_Append_40_uint64(const char* apText, unsigned __int64 auiLength)
{
    if (!apText) {
        if (auiLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        return;
    }
    if (!auiLength)
        return;
    const unsigned __int64 uiNewLength = uiLength + auiLength;
    const bool bDynamic = kHeap.capacity() != 0;
    if (bDynamic || uiNewLength > MaxSize()) {
        kHeap.resize(uiNewLength + 1);
        if (!bDynamic) {
            if (LogEnabled())
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "FixedString size exceeded original capacity, memory will be allocated");
            memcpy(&*kHeap.begin(), acBuffer, uiLength + 1);
            acBuffer[0] = 0;
        }
        memcpy(&*kHeap.begin() + uiLength, apText, auiLength);
        kHeap[uiNewLength] = 0;
        uiLength = uiNewLength;
    } else {
        if (MaxSize() < uiNewLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
        const unsigned __int64 uiCopy = std::min(auiLength, MaxSize() - uiLength);
        memcpy(acBuffer + uiLength, apText, uiCopy);
        uiLength += uiCopy;
        acBuffer[uiLength] = 0;
    }
}

// FixedString<char,300,1,1,StdAllocator<char>>.
struct FixedString300 : FixedStringData<300> {
    FixedString300() {}
    FixedString300(const FixedString300& arOther) { *this = arOther; }
    FixedString300& operator=(const FixedString300& arOther) { Clear(); bnet_impl_detail_FixedString_Append_300_uint64(arOther.c_str(), arOther.size()); return *this; }
    void bnet_impl_detail_FixedString_Append_300_uint64(const char* apText, unsigned __int64 auiLength);   // Append
    template <size_t M>
    void Append(const char (&acText)[M]) { bnet_impl_detail_FixedString_Append_300_uint64(acText, M - 1); }
};

// Appends text: moves to the heap once the text outgrows the characters in place.
void FixedString300::bnet_impl_detail_FixedString_Append_300_uint64(const char* apText, unsigned __int64 auiLength)
{
    if (!apText) {
        if (auiLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        return;
    }
    if (!auiLength)
        return;
    const unsigned __int64 uiNewLength = uiLength + auiLength;
    const bool bDynamic = kHeap.capacity() != 0;
    if (bDynamic || uiNewLength > MaxSize()) {
        kHeap.resize(uiNewLength + 1);
        if (!bDynamic) {
            if (LogEnabled())
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "FixedString size exceeded original capacity, memory will be allocated");
            memcpy(&*kHeap.begin(), acBuffer, uiLength + 1);
            acBuffer[0] = 0;
        }
        memcpy(&*kHeap.begin() + uiLength, apText, auiLength);
        kHeap[uiNewLength] = 0;
        uiLength = uiNewLength;
    } else {
        if (MaxSize() < uiNewLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
        const unsigned __int64 uiCopy = std::min(auiLength, MaxSize() - uiLength);
        memcpy(acBuffer + uiLength, apText, uiCopy);
        uiLength += uiCopy;
        acBuffer[uiLength] = 0;
    }
}

// ConvertUTF16toUTF8Code: the code unit of four hex digits.
unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* apHexDigits);

// UTF16toUTF8<FixedString<300>>: decodes \uXXXX escapes into the string, returns the characters it used.
unsigned __int64 bnet_impl_StringUtil_UTF16toUTF8_300_1(const char* apText, unsigned __int64 auiLength, FixedString300& arDest)
{
    const char* pEnd = apText + auiLength;
    for (const char* pCur = apText; pCur != pEnd; ++pCur) {
        if (*pCur == '\\' && (unsigned __int64)(pEnd - pCur) >= 6 && pCur[1] == 'u') {
            const char* pHex = pCur + 2;
            const unsigned short uiCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);
            if (uiCode < 0x80) {
                char acUtf8[2] = { (char)uiCode, 0 };
                arDest.Append(acUtf8);
            } else if (uiCode < 0x800) {
                char acUtf8[3] = { (char)((uiCode >> 6) | 0xC0), (char)((uiCode & 0x3F) | 0x80), 0 };
                arDest.Append(acUtf8);
            } else if ((unsigned short)(uiCode - 0xD800) > 0x7FF) {
                char acUtf8[4] = { (char)((uiCode >> 12) | 0xE0), (char)(((uiCode >> 6) & 0x3F) | 0x80), (char)((uiCode & 0x3F) | 0x80), 0 };
                arDest.Append(acUtf8);
            }
            pCur = pHex + 3;
        } else {
            arDest.bnet_impl_detail_FixedString_Append_300_uint64(pCur, 1);
        }
    }
    return pEnd - apText;
}

// The character an escape sequence stands for.
char bnet_JsonSubString_GetSpecialChar(char acEscaped);
// The language the session runs in.
unsigned int bnet_GlobalInfo_GetLanguage(void* apScratch);
// The name the catalog uses for a language.
const char* bnet_LanguageEnumToString(int aiLanguage);

// A range of characters in the reply text.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}
    FixedString40 bnet_BasicSubString_str_40() const;   // a FixedString copy of the text

    const char* pText;
    unsigned __int64 uiLength;
};

// One node of a parsed reply (0x48 bytes).
struct ElementNode {
    int iType;                                  // 0x00
    StringRef kName;                  // 0x08
    StringRef kValue;                 // 0x18
    unsigned __int64 uiValue;                   // 0x28
    unsigned __int64 uiChildCount;              // 0x30
    ElementNode* pChildren;           // 0x38
    unsigned __int64 uiReserved;                // 0x40

    const ElementNode* begin() const { return pChildren; }
    const ElementNode* end() const { return pChildren + uiChildCount; }
};

// The text of a string child at a path below a node.
int bnet_ElementNode_GetString(const ElementNode* apNode, const char* apPath, StringRef* apValue);

// LocalizationData::FieldData: a field's name and its localized text.
struct StringPair {
    StringPair() {}
    StringPair(const StringPair& arOther);

    FixedString40 kName;              // 0x000
    FixedString300 kValue;            // 0x048
};

StringPair::StringPair(const StringPair& arOther) : kName(arOther.kName), kValue(arOther.kValue)
{
}

// The map's name for the pushed element.
struct Item : StringPair {
};

// The heap part of the field list.
struct Vec : std::vector<Item, bnet::_impl::StdAllocator<Item> > {
    void push_back(const Item& arItem);
};

void Vec::push_back(const Item& arItem)
{
    if (_Inside(&arItem)) {
        const size_type uiIndex = &arItem - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        _Getal().construct(_Mylast, _Myfirst[uiIndex]);
        ++_Mylast;
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        _Getal().construct(_Mylast, arItem);
        ++_Mylast;
    }
}

// FixedVector<FieldData, 5>: the heap vector, the count and five fields in place.
struct LocalLocalizationData : Vec {
    enum { Capacity = 5 };

    bool IsUsingStaticBuffer() const { return empty(); }
    void std_vector_reserve_LocalizationData(unsigned __int64 auiCount);   // reserve
    void bnet_impl_FixedVector_CopyStaticToDynamic_Catalog(unsigned __int64 auiCount);   // move the fields in place to the heap

    void PushBack(const Item& arItem) {
        if (!IsUsingStaticBuffer()) {
            Vec::push_back(arItem);
            uiCount = size();
        } else {
            const unsigned __int64 uiNewCount = uiCount + 1;
            if (uiNewCount > Capacity) {
                bnet_impl_FixedVector_CopyStaticToDynamic_Catalog(uiNewCount);
                Vec::push_back(arItem);
                uiCount = size();
            } else {
                get_allocator().construct(&acStatic[uiNewCount - 1], arItem);
                ++uiCount;
            }
        }
    }

    unsigned __int64 uiCount;
    StringPair acStatic[Capacity];
};

// src: reasoned name 0x1426d1f80: Converter::ConvertLocalizationData, the localized text of every field for the session's language.
void bnet_VCCS_Catalog_Converter_ConvertLocalizationData(const ElementNode& arNode, LocalLocalizationData& arData, __int64& arError)
{
    arError = 0;

    const ElementNode* const* const pChildrenField = &arNode.pChildren;
    const unsigned __int64* const pCountField = &arNode.uiChildCount;
    char cChar;
    const unsigned int uiLanguage = bnet_GlobalInfo_GetLanguage(&cChar);
    const unsigned __int64 uiCount = arNode.uiChildCount;
    if (uiCount > (!arData.empty() ? arData.capacity() : 5))
        arData.std_vector_reserve_LocalizationData(uiCount);


    for (const ElementNode* pChild = arNode.pChildren; pChild != *pChildrenField + *pCountField; ++pChild) {

        Item kField;
        const char* pLanguageName = bnet_LanguageEnumToString(uiLanguage);
        StringRef kText;
        if (bnet_ElementNode_GetString(pChild, pLanguageName, &kText) == 0) {
            const char* pText = kText.pText;
            const char* pEnd = kText.pText + kText.uiLength;
            bool bEscaped = false;
            for (; pText != pEnd; ++pText) {
                char cOut;
                if (bEscaped) {
                    if (*pText == 'u') {
                        pText = pText - 2 + bnet_impl_StringUtil_UTF16toUTF8_300_1(pText - 1, 6, kField.kValue);
                        bEscaped = false;
                        continue;
                    }
                    bEscaped = false;
                    cOut = bnet_JsonSubString_GetSpecialChar(*pText);
                } else {
                    cOut = *pText;
                    if (cOut == '\\') {
                        bEscaped = true;
                        continue;
                    }
                }
                cChar = cOut;
                kField.kValue.bnet_impl_detail_FixedString_Append_300_uint64(&cChar, 1);
            }
            kField.kName = pChild->kName.bnet_BasicSubString_str_40();
            arData.PushBack(kField);
        }
    }
}
