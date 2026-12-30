#include "f4_common.h"
#include "MemoryManager.h"
#include <string>
#include <vector>

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

    void* pData;
};

namespace BSResource {
class Stream {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void write();
    virtual void unk40();
    virtual void seek();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual bool GetFileName(BSFixedString& arName) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSResourceNiBinaryStream {
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, bool abWriteable, bool abHasBuffer);

    void* vtbl;          // 00
    unsigned __int64 m_uiAbsoluteCurrentPos;
    unsigned __int64 spStream_pPtr;
    unsigned __int64 pBuffer;
    unsigned __int64 uiStreamPos;
    unsigned __int64 unk28;
};

enum FutErrorCodeE {
    FUT_ERR_NONE = 0
};

void futSetLastError(FutErrorCodeE aeCode, std::string aMessage);

class FutBinaryFileC {
public:
    virtual ~FutBinaryFileC();
    virtual void openForRead();
    virtual void openForOverwrite();
    virtual void openForUpdate();
    virtual void openForAppend();
    virtual void writeHeader();
    virtual bool read(char* apBuffer, unsigned int auiSize, int aiExact);
    virtual void write();
    virtual void unk40();
    virtual void seek();
    virtual void close();

    std::string m_fileName;     // 08
    std::string m_fileType;     // 28
    unsigned __int64 uiUnk48;   // 48
};

class BSResourceFaceGenBinaryFile : public FutBinaryFileC {
public:
    bool openForRead(const std::string& arpName, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream);

    BSResourceNiBinaryStream* pStream;   // 50
};

class CharBuffer : public std::vector<char> {
public:
    static __forceinline char* Copy(const_iterator aFirst, const_iterator aLast, char* apDest, std::allocator<char>& arAl)
    {
        for (; aFirst != aLast; ++aFirst, ++apDest)
            arAl.construct(apDest, *aFirst);
        return apDest;
    }
    __forceinline CharBuffer() {}
    __forceinline CharBuffer(const CharBuffer& arOther)
    {
        if (_Buy(arOther.size()))
        {
            this->_Mylast = Copy(arOther.begin(), arOther.end(), this->_Myfirst, this->_Getal());
        }
    }
    __forceinline ~CharBuffer()
    {
        if (this->_Myfirst) {
            void (std::_Container_base0::*pfOrphan)() = &std::_Container_base0::_Orphan_all;
            (this->*pfOrphan)();
            this->_Getal().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
        }
        this->_Myfirst = 0;
        this->_Mylast = 0;
        this->_Myend = 0;
    }
};

// src: PC_PDB_2019 0x140669e00
bool BSResourceFaceGenBinaryFile::openForRead(const std::string& arpName, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream)
{
    bool bResult = false;
    std::string& rName = m_fileName;
    rName = arpName;
    pStream = new BSResourceNiBinaryStream(arpStream, true, false);
    if (pStream) {
        CharBuffer buff;
        buff.resize(m_fileType.size() + 1);
        if (rName == "") {
            BSFixedString name;
            if (arpStream->GetFileName(name))
                rName = name.QString();
        }
        bResult = read(&buff[0], (unsigned int)m_fileType.size(), 1);
        if (bResult) {
            CharBuffer buff2(buff);
            buff2[5] = m_fileType[5];
            if (m_fileType.compare(&buff2[0]) != 0) {
                futSetLastError((FutErrorCodeE)2, rName);
                close();
                bResult = false;
            } else {
                char cVersion = buff[5];
                if (cVersion > '0' && m_fileType[5] != cVersion) {
                    futSetLastError((FutErrorCodeE)4, std::string(rName));
                    close();
                    bResult = false;
                } else {
                    m_fileType[5] = cVersion;
                    bResult = true;
                }
            }
        }
    } else {
        futSetLastError((FutErrorCodeE)4, rName);
    }
    return bResult;
}
