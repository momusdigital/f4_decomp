// BSFixedString.h: the engine's interned string handle (header wave 5, 2 Dec 2026; standards Q5: use it, do not
// redefine it). Layout from PC_PDB_2019 (class BSFixedString, 8 bytes: BSStringPool::Entry* pData; credit mathisto),
// as in chaosen3's generated headers (v2).
// Members (header wave of 10 Dec 2026, requested by contributor #900310): the ones the PDB or the shared map names at a
// 1.10.163 address, out of line as in the game, with their addresses. The accessors are always declared. The constructors,
// the destructor and the assignments are opt-in: #define BSFIXEDSTRING_SPECIAL_MEMBERS before the first #include. They make
// every local or member BSFixedString construct and destroy itself as the game's code does (e.g. a copy, then the
// destructor at the end of the scope); the tree was matched with the plain handle, so the default stays as it was. The
// verifier files a function that defines the macro in a staging unit of its own, so no other unit changes.
// Still flag-only under Q5 (flag_only_headers.json): a private copy is not refused.
#pragma once
#include "f4_common.h"

namespace BSStringPool {
    class Entry;
}
class BSFixedStringCS;

class BSFixedString {
public:
#if defined(BSFIXEDSTRING_SPECIAL_MEMBERS)
    BSFixedString();   // 0x141b41ca0
    BSFixedString(const char* apString);   // 0x141b41d40
    BSFixedString(const wchar_t* apString);   // 0x141b42b60
    BSFixedString(const BSFixedString& arString);   // 0x141b41d70
    BSFixedString(const BSFixedStringCS& arString);   // 0x141b41dc0
    BSFixedString(BSFixedString&& arString);   // 0x141b41e40
    ~BSFixedString();   // 0x141b41e60
    BSFixedString& operator=(const char* apString);   // 0x141b41e70 (the same code as operator<<)
    BSFixedString& operator=(const wchar_t* apString);   // 0x141b42c10
    BSFixedString& operator=(const BSFixedString& arString);   // 0x141b41ed0
    BSFixedString& operator=(const BSFixedStringCS& arString);   // 0x141b41f40
    BSFixedString& operator=(BSFixedString&& arString);   // 0x141b41fc0
#endif
    BSFixedString& operator<<(const char* apString);   // 0x141b41e70
    operator const char*() const;   // 0x140003270
    bool operator!() const;   // 0x141b42010
    const char* QString() const;   // 0x141b41fe0
    unsigned int QLength() const;   // 0x141b42170
    bool QEmpty() const;   // 0x1400daec0
    static const BSFixedString& QEmptyString();   // 0x140158810

    BSStringPool::Entry* pData;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int Compare(const BSFixedString &) const;
};
