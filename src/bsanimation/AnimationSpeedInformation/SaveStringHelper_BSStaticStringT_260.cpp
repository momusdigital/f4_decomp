#include <string.h>
#include <stddef.h>

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64 aiNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    unsigned __int64 Write(const void* apBuffer, unsigned int auiBytes) { unsigned __int64 uiWritten = DoWrite(apBuffer, auiBytes); m_uiAbsoluteCurrentPos += uiWritten; return uiWritten; }
protected:
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes) = 0;
public:
    unsigned __int64 m_uiAbsoluteCurrentPos;
};

extern const char str_empty[];   // the empty string

template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T pMemberString[N];
};

template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    unsigned int length() const { if (sLen == 0xFFFF) return static_cast<unsigned int>(strlen(pString)); return sLen; }
    const T* c_str() const { return pString ? pString : str_empty; }
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

namespace
{
    template <class T> void SaveStringHelper(NiBinaryStream& arStream, const T& arStringC);

    // Writes the string's length plus one as a byte (0 for an empty string), then the characters and the terminator.
    // src: PC_PDB_2019 0x1416ed0e0
    template <> void SaveStringHelper<BSStaticStringT<260> >(NiBinaryStream& arStream, const BSStaticStringT<260>& arStringC)
    {
        unsigned char ucsize = arStringC.length() ? static_cast<unsigned char>(arStringC.length() + 1) : 0;
        arStream.Write(&ucsize, 1);
        if (ucsize)
            arStream.Write(arStringC.c_str(), ucsize);
    }
}
