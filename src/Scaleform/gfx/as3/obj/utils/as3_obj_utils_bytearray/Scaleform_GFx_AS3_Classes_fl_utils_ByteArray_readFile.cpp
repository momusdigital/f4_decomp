// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_ByteArray.cpp:2669 (Classes::fl_utils::ByteArray::readFile),
//      :1064 (Instances::fl_utils::ByteArray::Write), :1113 (Resize); Src/Kernel/SF_File.h, SF_SysFile.h, SF_String.h;
//      Src/GFx/GFx_ASString.h; Src/GFx/AS3/AS3_VM.h; Src/GFx/AS3/Abc/AS3_Abc_Type.h:60 (WARN_NOT_IMPLEMENTED)
// src: PC_PDB_2019 0x1422a5850
#include <string.h>
#include <intrin.h>

namespace Scaleform {
typedef unsigned char    UByte;
typedef unsigned int     UInt32;
typedef int              SInt32;
typedef __int64          SInt64;
typedef unsigned __int64 UPInt;

class SysAllocPaged;
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    class LimitHandler;
    virtual ~MemoryHeap() {}
    virtual void        CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void        DestroyArena(UPInt arena) = 0;
    virtual bool        ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void        SetLimitHandler(LimitHandler* handler) = 0;
    virtual void        SetLimit(UPInt newLimit) = 0;
    virtual void        AddRef() = 0;
    virtual void        Release() = 0;
    virtual void*       Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*       Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*       Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void        Free(void* ptr) = 0;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

#define SF_MAX_SINT32 SInt32(0x7FFFFFFF)
#define SF_MAX_SINT   int(SF_MAX_SINT32)

namespace Alg {
template <typename T> inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

class String
{
public:
    struct DataDesc
    {
        UPInt   Size;
        SInt32  RefCount;
        char    Data[1];
        void Release()
        {
            if (_InterlockedExchangeAdd((long*)&RefCount, -1) - 1 == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
    String(const char* data, UPInt buflen);
    ~String() { GetData()->Release(); }
};

template <class T>
class Pickable
{
    T* pV;
public:
    explicit Pickable(T* p) : pV(p) {}
};

class RefCountImplCore
{
protected:
    int RefCount;
public:
    virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
    void Release();   // RefCountImpl::Release (the kit binds this address to RefCountVImpl::Release)
};

template<class C>
class Ptr
{
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
};

class FileConstants
{
public:
    enum OpenFlags { Open_Read = 1, Open_Buffered = 32 };
    enum Modes { Mode_Read = 0444, Mode_ReadWrite = 0666 };
};

class File : public RefCountImpl, public FileConstants
{
public:
    virtual const char* GetFilePath() = 0;
    virtual bool        IsValid() = 0;
    virtual bool        IsWritable() = 0;
    virtual int         Tell() = 0;
    virtual SInt64      LTell() = 0;
    virtual int         GetLength() = 0;
    virtual SInt64      LGetLength() = 0;
    virtual int         GetErrorCode() = 0;
    virtual int         Write(const UByte* pbuffer, int numBytes) = 0;
    virtual int         Read(UByte* pbuffer, int numBytes) = 0;
};

class DelegatedFile : public File
{
protected:
    Ptr<File> pFile;
public:
    virtual const char* GetFilePath();
    virtual bool   IsValid();
    virtual bool   IsWritable();
    virtual int    Tell();
    virtual SInt64 LTell();
    virtual int    GetLength();
    virtual SInt64 LGetLength()                       { return pFile->LGetLength(); }
    virtual int    GetErrorCode();
    virtual int    Write(const UByte* pbuffer, int numBytes);
    virtual int    Read(UByte* pbuffer, int numBytes) { return pFile->Read(pbuffer, numBytes); }
};

class SysFile : public DelegatedFile
{
public:
    SysFile();
    bool Open(const String& path, int flags = Open_Read|Open_Buffered, int mode = Mode_ReadWrite);
};

namespace GFx {

class ASStringManager;
class ASStringNode
{
public:
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pNextAlloc;
    int              RefCount;
    UInt32           HashFlags;
    UInt32           Size;
    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};
class ASStringManager
{
public:
    char         Pad0[0x68];
    ASStringNode NullStringNode;
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
};
class ASString
{
public:
    ASStringNode* pNode;
    ~ASString() { pNode->Release(); }
    const char* ToCStr() const  { return pNode->pData; }
    UPInt       GetSize() const { return pNode->Size; }
    bool        IsNull() const  { return pNode == pNode->pManager->GetNullStringNode(); }
};

namespace AS3 {

class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning, Output_Action };
    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* msg) = 0;
};

class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError     = 1125,
        eNullArgumentError   = 1507,
        eFileOpenError       = 1500
    };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID  ID;
        ASString Message;
    };
    char     Pad0[0x20];
    FlashUI* UI;
    FlashUI& GetUI() { return *UI; }
    // The kit binds the game's VM::ThrowTypeError (0x1420d8800) as ThrowUninitializedError and its
    // VM::ThrowRangeError (0x1420d87c0) as ThrowSecurityError (shifted map names; tools/LESSONS.md 2026-11-27).
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
    void ThrowError(const Error& e);
};

template <class T>
class SPtr
{
    T* pObject;
public:
    SPtr& operator=(Pickable<T> v);
    T* operator->() const { return pObject; }
};


class Traits
{
public:
    char Pad0[0x80];
    VM*  pVM;
    VM& GetVM() const { return *pVM; }
};

namespace InstanceTraits { namespace fl_utils { class ByteArray; } }
namespace Instances { namespace fl_utils { class ByteArray; } }

namespace ClassTraits {
class Traits : public AS3::Traits
{
public:
    char Pad88[0xc8 - 0x88];
    InstanceTraits::fl_utils::ByteArray* ITraits;
    InstanceTraits::fl_utils::ByteArray& GetInstanceTraits() const { return *ITraits; }
};
}

namespace InstanceTraits { namespace fl_utils {
class ByteArray
{
public:
    static Pickable<Instances::fl_utils::ByteArray> MakeInstance(ByteArray& t);
};
}}

}}

template<class T, int SID> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy {};
template<class T, class Allocator, class SizePolicy>
struct ArrayData
{
    T*     Data;
    UPInt  Size;
    UPInt  Policy;
    void Resize(UPInt newSize);
};
template<class T, int SID = 2>
struct ArrayLH_POD
{
    ArrayData<T, AllocatorLH_POD<T, SID>, ArrayDefaultPolicy> Data;
    UPInt GetSize() const       { return Data.Size; }
    void  Resize(UPInt newSize) { Data.Resize(newSize); }
    T*    GetDataPtr()          { return Data.Data; }
};

namespace GFx { namespace AS3 {

namespace Instances { namespace fl_utils {
class ByteArray
{
public:
    char              Pad0[0x44];
    UInt32            Position;
    UInt32            Length;
    ArrayLH_POD<UByte> Data;

    void Write(const void* src, UInt32 buff_size);
    void Resize(UInt32 size);
};

inline void ByteArray::Resize(UInt32 size)
{
    const UPInt oldSize = Data.GetSize();

    if (size > oldSize)
    {
        Data.Resize(size);
        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
    }

    Length = size;

    if (Position > Length)
        Position = Length;
}

inline void ByteArray::Write(const void* src, UInt32 buff_size)
{
    const UInt32 size = Position + buff_size;
    if (size >= Data.GetSize())
        Resize(Position + buff_size);
    else if (size >= Length)
        Length = size;

    memcpy(Data.GetDataPtr() + Position, src, buff_size);
    Position += buff_size;
}
}}

class Object
{
public:
    char               Pad0[0x28];
    ClassTraits::Traits* pTraits;
    VM& GetVM() const { return pTraits->GetVM(); }
};

class Class : public Object
{
public:
    InstanceTraits::fl_utils::ByteArray& GetInstanceTraits() const { return pTraits->GetInstanceTraits(); }
};

namespace Classes { namespace fl_utils {

class ByteArray : public Class
{
public:
    void readFile(SPtr<Instances::fl_utils::ByteArray>& result, const ASString& filename);
};

void ByteArray::readFile(SPtr<Instances::fl_utils::ByteArray>& result, const ASString& filename)
{
    GetVM().GetUI().Output(FlashUI::Output_Warning, "The method " "class_::ByteArray::readFile()" " is not implemented\n");
    VM& vm = GetVM();

    if (filename.IsNull())
        return GetVM().ThrowUninitializedError(VM::Error(VM::eNullArgumentError, vm));

    SysFile file;
    if (file.Open(
        String(filename.ToCStr(), filename.GetSize()),
        FileConstants::Open_Read | FileConstants::Open_Buffered),
        FileConstants::Mode_Read
        )
    {
        const SInt64 size = file.LGetLength();

        if (size >= SF_MAX_SINT)
            return vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));

        InstanceTraits::fl_utils::ByteArray& itr = GetInstanceTraits();
        result = itr.MakeInstance(itr);
        UByte buff[1024];
        int read_left = static_cast<int>(size);
        int read_num;

        while (read_left)
        {
            read_num = Alg::Min<int>(read_left, sizeof(buff));
            file.Read(buff, read_num);
            result->Write(buff, read_num);
            read_left -= read_num;
        }

        result->Position = 0;
    }
    else
        vm.ThrowError(VM::Error(VM::eFileOpenError, vm));
}

}}
}}}
