// Functions of gamebryo/corelibs/nimain/NiString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <windows.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1429727f0  gamebryo/corelibs/nimain/NiString.cpp:462
namespace ns_NiString_GetSubstring {
void NiFree(void* pvMem);

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const
    {
        return (unsigned int)(m_kHandle == 0 ? 0 : GetLength(m_kHandle));
    }

    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}
// src: PC_PDB_2019 0x1429727f0
NiString NiString::GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const
{
    if (uiBegin < uiEnd && m_kHandle != 0 && uiBegin < Length() && uiEnd <= Length())
    {
        size_t stLength = uiEnd - uiBegin;
        NiString kString((unsigned int)(stLength + 2));
        NiStrncpy(kString.m_kHandle, stLength + 1, m_kHandle + uiBegin, stLength);
        kString.m_kHandle[uiEnd - uiBegin] = 0;
        kString.CalcLength();
        return kString;
    }
    return NiString();
}
}   // namespace ns_NiString_GetSubstring

// @f4 0x142972d40  gamebryo/corelibs/nimain/NiString.cpp:1394
namespace ns_NiString_Left {
void NiFree(void* pvMem);

// src: Gamebryo (NiString: a reference-counted string handle with its header in front of the characters)
class NiString
{
public:
    typedef char* StringHandle;

    explicit NiString(size_t stBuffLength)
    {
        m_kHandle = Allocate(stBuffLength);
        m_kHandle[0] = '\0';
        CalcLength();
    }
    explicit NiString(StringHandle kHandle) : m_kHandle(kHandle) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString()
    {
        DecRefCount(m_kHandle);
    }

    unsigned int Length() const { return (unsigned int)GetLength(m_kHandle); }
    static size_t GetLength(const StringHandle& kHandle) { if (kHandle == 0) return 0; return GetHeader(kHandle)->m_cchStringLength; }

    NiString Left(unsigned int uiCount) const;

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
    static StringHeader* GetHeader(StringHandle kHandle) { return (StringHeader*)(kHandle - sizeof(StringHeader)); }
    static void IncRefCount(StringHandle kHandle)
    {
        if (kHandle)
            InterlockedIncrement64(&GetHeader(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle)
        {
            StringHeader* pkHeader = GetHeader(kHandle);
            InterlockedDecrement64(&pkHeader->m_RefCount);
            if (pkHeader->m_RefCount == 0)
                Deallocate(kHandle);
            kHandle = 0;
        }
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetHeader(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetHeader(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

// NiString::Left: a new string holding the first uiCount characters.
// src: PC_PDB_2019 0x142972d40
NiString NiString::Left(unsigned int uiCount) const
{
    unsigned int uiStart = 0;
    unsigned int uiEnd = uiStart + uiCount;
    if (uiEnd > Length())
        uiEnd = Length();

    if (uiStart < uiEnd && uiStart < Length() && uiEnd <= Length())
    {
        NiString kString(uiEnd - uiStart + 2);
        strncpy_s(kString.m_kHandle, (size_t)(uiEnd - uiStart) + 1, m_kHandle + uiStart, (size_t)(uiEnd - uiStart));
        kString.m_kHandle[uiEnd - uiStart] = '\0';
        kString.CalcLength();
        return kString;
    }

    return NiString((StringHandle)0);
}
}   // namespace ns_NiString_Left

// @f4 0x142972e60  gamebryo/corelibs/nimain/NiString.cpp:1417
namespace ns_NiString_Right {
void NiFree(void* pvMem);

// src: Gamebryo (NiString: a reference-counted string handle with its header in front of the characters)
class NiString
{
public:
    typedef char* StringHandle;

    explicit NiString(size_t stBuffLength)
    {
        m_kHandle = Allocate(stBuffLength);
        m_kHandle[0] = '\0';
        CalcLength();
    }
    explicit NiString(StringHandle kHandle) : m_kHandle(kHandle) {}
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString()
    {
        DecRefCount(m_kHandle);
    }

    unsigned int Length() const { return (unsigned int)GetLength(m_kHandle); }
    static size_t GetLength(const StringHandle& kHandle) { if (kHandle == 0) return 0; return GetHeader(kHandle)->m_cchStringLength; }

    NiString Right(unsigned int uiCount) const;

protected:
    struct StringHeader
    {
        size_t m_cbBufferSize;
        LONG64 m_RefCount;
        size_t m_cchStringLength;
    };

    static char* Allocate(size_t stCount);
    static StringHeader* GetHeader(StringHandle kHandle) { return (StringHeader*)(kHandle - sizeof(StringHeader)); }
    static void IncRefCount(StringHandle kHandle)
    {
        if (kHandle)
            InterlockedIncrement64(&GetHeader(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle)
    {
        if (kHandle)
        {
            StringHeader* pkHeader = GetHeader(kHandle);
            InterlockedDecrement64(&pkHeader->m_RefCount);
            if (pkHeader->m_RefCount == 0)
                Deallocate(kHandle);
            kHandle = 0;
        }
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetHeader(kHandle));
            kHandle = 0;
        }
    }
    void CalcLength()
    {
        if (m_kHandle)
            GetHeader(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

// NiString::Right: a new string holding the last uiCount characters.
// src: PC_PDB_2019 0x142972e60
NiString NiString::Right(unsigned int uiCount) const
{
    unsigned int uiStart = 0;
    unsigned int uiEnd = Length();
    int iStart = (int)(uiEnd - uiCount);
    if (iStart > 0)
        uiStart = iStart;
    if (uiEnd > Length())
        uiEnd = Length();

    if (uiStart < uiEnd && uiStart < Length() && uiEnd <= Length())
    {
        NiString kString(uiEnd - uiStart + 2);
        strncpy_s(kString.m_kHandle, (size_t)(uiEnd - uiStart) + 1, m_kHandle + uiStart, (size_t)(uiEnd - uiStart));
        kString.m_kHandle[uiEnd - uiStart] = '\0';
        kString.CalcLength();
        return kString;
    }

    return NiString((StringHandle)0);
}
}   // namespace ns_NiString_Right

// @f4 0x1429745c0  gamebryo/corelibs/nimain/NiString.cpp:977
namespace ns_NiString_FromInt {
void NiFree(void* pvMem) throw();
int FormatTextBuffer(char* pcBuffer, size_t stBufferSize, const char* pcFormat, ...);

inline void NiMemcpy(void* pvDest, size_t stDestSize, const void* pvSrc, size_t stCount)
{
    memcpy_s(pvDest, stDestSize, pvSrc, stCount);
}

class NiString
{
public:
    typedef char* StringHandle;
    struct StringHeader
    {
        size_t m_cbBufferSize;
        size_t m_RefCount;
        size_t m_cchStringLength;
    };

    NiString(unsigned int uiBuffLength)
    {
        m_kHandle = Allocate(uiBuffLength);
        m_kHandle[0] = 0;
        CalcLength();
    }
    NiString() : m_kHandle(0) {}
    NiString(const char* pcString)
    {
        m_kHandle = AllocateAndCopy(pcString);
        CalcLength();
    }
    NiString(const NiString& kString)
    {
        m_kHandle = kString.m_kHandle;
        IncRefCount(m_kHandle);
    }
    ~NiString() { DecRefCount(m_kHandle); }

    unsigned int Length() const
    {
        return (unsigned int)(m_kHandle == 0 ? 0 : GetLength(m_kHandle));
    }

    void SetAt(unsigned int ui, char c);
    static NiString FromInt(int iValue);
    void Concatenate(char ch);
    void ToUpper();
    void ToLower();
    NiString GetSubstring(unsigned int uiBegin, unsigned int uiEnd) const;
    NiString Mid(unsigned int uiStart, unsigned int uiCount) const;
    NiString Left(unsigned int uiCount) const;
    NiString Right(unsigned int uiCount) const;

protected:
    static StringHandle Allocate(size_t stCount);
    static StringHandle AllocateAndCopyHandle(StringHandle kHandle);
    static StringHandle AllocateAndCopy(const char* pcStr)
    {
        if (pcStr == 0)
            return 0;
        size_t stLength = strlen(pcStr);
        StringHandle kHandle = Allocate(stLength);
        if (kHandle == 0)
            return 0;
        NiMemcpy(kHandle, stLength + 1, pcStr, stLength + 1);
        GetRealBufferStart(kHandle)->m_cchStringLength = stLength;
        return kHandle;
    }
    static size_t GetRefCount(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_RefCount;
    }
    void CopyOnWrite(bool bForceCopy = false)
    {
        if ((m_kHandle && GetRefCount(m_kHandle) > 1) || bForceCopy)
        {
            StringHandle kOldHandle = m_kHandle;
            m_kHandle = AllocateAndCopyHandle(m_kHandle);
            DecRefCount(kOldHandle);
        }
    }
    static StringHeader* GetRealBufferStart(const StringHandle& kHandle)
    {
        return (StringHeader*)(kHandle - sizeof(StringHeader));
    }
    static size_t GetLength(const StringHandle& kHandle)
    {
        return GetRealBufferStart(kHandle)->m_cchStringLength;
    }
    static void IncRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        _InterlockedIncrement64((__int64*)&GetRealBufferStart(kHandle)->m_RefCount);
    }
    static void DecRefCount(StringHandle& kHandle, bool bValidate = false)
    {
        if (kHandle == 0)
            return;
        StringHeader* pHeader = GetRealBufferStart(kHandle);
        _InterlockedDecrement64((__int64*)&pHeader->m_RefCount);
        if (pHeader->m_RefCount == 0)
            Deallocate(kHandle);
        kHandle = 0;
    }
    static void Deallocate(StringHandle& kHandle)
    {
        if (kHandle)
        {
            NiFree(GetRealBufferStart(kHandle));
            kHandle = 0;
        }
    }
    bool Resize(unsigned int uiDelta);
    void SetLength(size_t stLength)
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = stLength;
    }
    size_t GetBufferSize() const
    {
        return m_kHandle ? GetRealBufferStart(m_kHandle)->m_cbBufferSize - sizeof(StringHeader) : 0;
    }
    void CalcLength()
    {
        if (m_kHandle == 0)
            return;
        GetRealBufferStart(m_kHandle)->m_cchStringLength = strlen(m_kHandle);
    }

    StringHandle m_kHandle;
};

inline void NiStrncpy(char* pcDest, size_t stDestSize, const char* pcSrc, size_t stCount)
{
    strncpy_s(pcDest, stDestSize, pcSrc, stCount);
}

// src: PC_PDB_2019 0x1429745c0
NiString NiString::FromInt(int i)
{
    char acString[32];
    FormatTextBuffer(acString, 32, "%d", i);
    return NiString(acString);
}
}   // namespace ns_NiString_FromInt

// @f4 0x1429763f0  gamebryo/corelibs/nimain/NiString.cpp:1496
namespace ns_IsTrue {
void NiFree(void* apMemory);

// src: Gamebryo (NiString: a reference-counted string; its StringData header sits before the characters)
class NiString
{
public:
    typedef char* StringHandle;

    struct StringData
    {
        size_t m_cbBufferSize;   // 0x00
        size_t m_RefCount;       // 0x08
        size_t m_cbStringLength; // 0x10
    };

    NiString(const NiString& arString);
    ~NiString() { DecRefCount(m_kHandle); }

    __declspec(noalias) bool ToBool(bool& abValue);

protected:
    static StringData* GetRealBufferStart(const StringHandle& akHandle) { return reinterpret_cast<StringData*>(akHandle - sizeof(StringData)); }

    static void Deallocate(StringHandle& akHandle)
    {
        if (akHandle)
        {
            NiFree(GetRealBufferStart(akHandle));
            akHandle = 0;
        }
    }

    static void DecRefCount(StringHandle& akHandle)
    {
        if (!akHandle)
            return;
        StringData* pData = GetRealBufferStart(akHandle);
        _InterlockedDecrement64(reinterpret_cast<__int64*>(&pData->m_RefCount));
        if (pData->m_RefCount == 0)
            Deallocate(akHandle);
        akHandle = 0;
    }

    StringHandle m_kHandle;
};

// Whether the string reads as true.
// src: PC_PDB_2019 0x1429763f0
bool IsTrue(NiString strStr)
{
    bool b = false;
    if (strStr.ToBool(b))
        return b;
    return false;
}
}   // namespace ns_IsTrue
