// Functions of facegen/binaryFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>
#include <stdio.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include "types/FutBinaryFileC.h"
#include "enums/FutErrorCodeE.h"

// @f4 0x14292de40  facegen/binaryFile.cpp:28
namespace ns_FutBinaryFileC_ctor {
// src: PC_PDB_2019 0x14292de40
// FutBinaryFileC::FutBinaryFileC(std::basic_string<char,...> const& a_fileId)
// FaceGen/binaryFile.cpp

namespace std {

template<class C> struct char_traits {};
template<class T> class allocator {};

template<class C, class Traits, class Alloc>
class basic_string
{
    union Bx { C buf[16]; C* ptr; } _Bx;
    size_t _Mysize;
    size_t _Myres;
public:
    basic_string()
    {
        _Myres = 15;
        _Mysize = 0;
        _Bx.buf[0] = 0;
    }
    ~basic_string();
    basic_string& assign(const basic_string& s, size_t pos, size_t n) throw(...);
    basic_string& operator=(const basic_string& s)
    {
        if (this != &s)
            assign(s, 0, (size_t)-1);
        return *this;
    }
    size_t size() const { return _Mysize; }
    C& operator[](size_t i)
    {
        C* p = _Bx.buf;
        if (_Myres >= 16)
            p = _Bx.ptr;
        return p[i];
    }
};

}

extern "C" void fr2Assert(char const* file, int line);

class _iobuf;
class FutBinaryFileC
{
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_fname;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > fileId;
    _iobuf* fptr;
public:
    FutBinaryFileC(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& a_fileId);
    virtual void vf();
};

FutBinaryFileC::FutBinaryFileC(
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& a_fileId)
{
    fileId = a_fileId;
    if (fileId.size() != 8)
        fr2Assert("binaryFile.cpp", 31);
    fptr = 0;
    fileId[5] = '0';
}
}   // namespace ns_FutBinaryFileC_ctor

// @f4 0x14292def0  facegen/binaryFile.cpp:44
namespace ns_FutBinaryFileC_changeFileId {
struct Str {
    union { void* p; char buf[0x10]; };
    uint64_t size;   // +0x10
    uint64_t cap;    // +0x18
};

class _iobuf;
struct FutBinaryFileC {
    char pad[0x28];
    Str fileId;         // +0x28
    _iobuf* fptr;   // +0x48
    void changeFileId(Str* other);
};

void fr2Assert(const char*, int);
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(Str*, const Str*, uint64_t, uint64_t);

void FutBinaryFileC::changeFileId(Str* newFileId)
{
    if (newFileId->size != 8)
        fr2Assert("binaryFile.cpp", 0x2d);
    if (fptr != 0)
        fr2Assert("binaryFile.cpp", 0x2e);
    Str* s = &fileId;
    if (s != newFileId)
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(s, newFileId, 0, (uint64_t)-1);
    if (s->cap >= 0x10)
        ((char*)s->p)[5] = '0';
    else
        s->buf[5] = '0';
}
}   // namespace ns_FutBinaryFileC_changeFileId

// @f4 0x14292ea50  facegen/binaryFile.cpp:270
namespace ns_FutBinaryFileC_writeHeader {
// Stand-in for the VS2012 std::string layout; the copy constructor's assign is called by address.
struct GameString
{
	GameString(const GameString& a_rhs)
	{
		reserved = 15;
		size = 0;
		buffer[0] = 0;
		std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(a_rhs, 0, static_cast<uint64_t>(-1));
	}

	GameString& std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(const GameString& a_rhs, uint64_t a_pos, uint64_t a_count);  // assign

	char     buffer[16];  // 00
	uint64_t size;        // 10
	uint64_t reserved;    // 18
};

void futSetLastError(int32_t a_level, GameString a_fileName);  // report a file error

// src: RTTI owner (FutBinaryFileC, virtual function slot 5) - writes a_count items; on failure reports and closes.
class FutBinaryFileC
{
public:
	virtual void Unk00();
	virtual void openForRead();
	virtual void openForOverwrite();
	virtual void openForUpdate();
	virtual void openForAppend();
	virtual bool Write(const void* a_data, uint32_t a_size, uint32_t a_count);  // 28
	virtual void readHeader();
	virtual void write();
	virtual void read();
	virtual void seek();
	virtual void Close();  // 50

	GameString fileName;  // 08
	uint64_t   unk28;     // 28
	uint64_t   unk30;     // 30
	uint64_t   fileId__Mysize;     // 38
	uint64_t   fileId__Myres;     // 40
	FILE*      file;      // 48
};

bool FutBinaryFileC::Write(const void* data, uint32_t size, uint32_t num)
{
	if (!file)
		return false;
	if (fwrite(data, size, num, file) != num) {
		futSetLastError(FUTERR_FILE_WRITE_ERROR, fileName);
		Close();
		return false;
	}
	return true;
}
}   // namespace ns_FutBinaryFileC_writeHeader

// @f4 0x14292eaf0  facegen/binaryFile.cpp:291
struct _iobuf;

extern void* imp_fread;


extern "C" void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(void* result, const void* source, size_t pos, size_t count);
extern "C" void futSetLastError(unsigned int code, const void* message);


// src: PC_PDB_2019 0x14292eaf0
bool FutBinaryFileC::readHeader(void* data, unsigned int size, unsigned int num)
{
    _iobuf* stream = fptr;
    if (stream == 0)
        return false;

    size_t count = num;
    if (((size_t (__cdecl *)(void*, size_t, size_t, _iobuf*))imp_fread)(data, size, count, stream) != count)
    {
        char message[0x20];
        *(size_t*)(message + 0x18) = 0xF;
        *(size_t*)(message + 0x10) = 0;
        message[0] = 0;
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(message, (uint8_t*)this + 8, 0, (size_t)-1);
        futSetLastError(FUTERR_FILE_CORRUPT, message);
        void** vtable = *(void***)this;
        ((void (__fastcall *)(FutBinaryFileC*))vtable[10])(this);
        return false;
    }
    return true;
}

// @f4 0x14292eb90  facegen/binaryFile.cpp:316
namespace ns_FutBinaryFileC_write {
struct FutBinaryFileC {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FutBinaryFileC_write(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((FutBinaryFileC*)((__int64)(self)))->s5();
    return;
}
}   // namespace ns_FutBinaryFileC_write

// @f4 0x14292eba0  facegen/binaryFile.cpp:332
namespace ns_FutBinaryFileC_read {
struct FutBinaryFileC {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void FutBinaryFileC_read(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((FutBinaryFileC*)((__int64)(self)))->s6();
    return;
}
}   // namespace ns_FutBinaryFileC_read

// @f4 0x14292ebb0  facegen/binaryFile.cpp:346
namespace ns_FutBinaryFileC_seek {
// The runtime library's narrow string (16-byte inline buffer, size, capacity).
struct FileName {
	union {
		char buffer[16];
		char* pointer;
	} text;
	size_t size;
	size_t capacity;

	FileName(const FileName& other)
	{
		capacity = 15;
		size = 0;
		text.buffer[0] = 0;
		std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(other, 0, static_cast<size_t>(-1));
	}

	FileName& std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(const FileName& other, size_t position, size_t count);
};

void futSetLastError(int code, FileName message);

class FutBinaryFileC
{
public:
	virtual ~FutBinaryFileC();
	virtual void openForRead();
	virtual void openForOverwrite();
	virtual void openForUpdate();
	virtual void openForAppend();
	virtual void writeHeader();
	virtual void readHeader();
	virtual void write();
	virtual void read();
	virtual bool seek(long offset);
	virtual void Close();

	FileName name;  // 0x08
	uint64_t unk28;
	uint64_t unk30;
	uint64_t fileId__Mysize;
	uint64_t fileId__Myres;
	FILE* file;  // 0x48
};

// Moves to an absolute offset; on failure records error 7 with the file's name and closes the file.
bool FutBinaryFileC::seek(long offsetFromBeginning)
{
	if (!file)
		return false;
	if (fseek(file, offsetFromBeginning, SEEK_SET) != 0) {
		futSetLastError(FUTERR_FILE_SEEK_ERROR, name);
		Close();
		return false;
	}
	return true;
}
}   // namespace ns_FutBinaryFileC_seek

// @f4 0x14292ec30  facegen/binaryFile.cpp:365
extern char str_empty[];
struct Object {
    char pad00[8];
    char name[0x40];  // 08
    FILE* file;       // 48
};
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void* name, const char* text, uint32_t length);

// Closes the file (when open) and clears the name.
void FutBinaryFileC_close(Object* object)
{
    if (object->file) {
        fclose(object->file);
    }
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(object->name, str_empty, 0);
    object->file = 0;
}

// @f4 0x14292ec80  facegen/file_ptr.hpp:81
// A file handle owner.
struct FileHolder
{
	FILE* m_file;  // 00

	void file_ptr_dtor();
};

// Closes the file when one is open.
void FileHolder::file_ptr_dtor()
{
	if (m_file)
		fclose(m_file);
}

// @f4 0x14292eca0  facegen/file_ptr.hpp:45
struct UnkObject {
    void* unk00;
};

void* file_ptr_operator_cast_iobuf(UnkObject* self) {
    return self->unk00;
}

// @f4 0x14292ecb0  facegen/file_ptr.hpp:107
// Closes the held file, if any, and clears the holder.
void file_ptr_close(FILE** holder)
{
    if (*holder) {
        fclose(*holder);
    }
    *holder = 0;
}

// @f4 0x142b50b30  VC/xmemory0:627
void atexit_std_Error_objects_int_Generic_object_binaryFile();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_Generic_object_binaryFile()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_binaryFile);
}

// @f4 0x142b50b40  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_binaryFile();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_Iostream_object_binaryFile()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_binaryFile);
}

// @f4 0x142b50b50  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_binaryFile();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_System_object_binaryFile()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_binaryFile);
}

// @f4 0x142b50b60  VC/xmemory0:627
extern void* std_num_put_id_char;

void init_std_num_put_id_char_binaryFile()
{
    std_num_put_id_char = 0;
}

// @f4 0x142b50b70  VC/xmemory0:627
extern __int64 std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_binaryFile()
{
	std_num_put_id_wchar_t = 0;
}

// @f4 0x142b50b80  bscore/bscoremath.h:46
extern float DEG_1_binaryFile;
extern float real_41200000;
extern float DEG_10_binaryFile;

void init_DEG_10_binaryFile()
{
	DEG_10_binaryFile = real_41200000 * DEG_1_binaryFile;
}

// @f4 0x142b50ba0  bscore/bscoremath.h:53
extern float DEG_1_binaryFile;
extern float real_42f00000;
extern float DEG_120_binaryFile;

void init_DEG_120_binaryFile()
{
	DEG_120_binaryFile = real_42f00000 * DEG_1_binaryFile;
}

// @f4 0x142b50bc0  bscore/bscoremath.h:54
extern float DEG_1_binaryFile;
extern float real_43070000;
extern float DEG_135_binaryFile;

void init_DEG_135_binaryFile()
{
	DEG_135_binaryFile = real_43070000 * DEG_1_binaryFile;
}

// @f4 0x142b50be0  bscore/bscoremath.h:55
extern float DEG_1_binaryFile;
extern float real_43160000;
extern float DEG_150_binaryFile;

void init_DEG_150_binaryFile()
{
	DEG_150_binaryFile = real_43160000 * DEG_1_binaryFile;
}

// @f4 0x142b50c00  bscore/bscoremath.h:47
extern float DEG_1_binaryFile;
extern float real_41700000;
extern float DEG_15_binaryFile;

void init_DEG_15_binaryFile()
{
	DEG_15_binaryFile = real_41700000 * DEG_1_binaryFile;
}

// @f4 0x142b50c20  bscore/bscoremath.h:56
extern float DEG_1_binaryFile;
extern float real_43340000;
extern float DEG_180_binaryFile;

void init_DEG_180_binaryFile()
{
	DEG_180_binaryFile = real_43340000 * DEG_1_binaryFile;
}

// @f4 0x142b50c40  bscore/bscoremath.h:44
extern float DEG_TO_RAD_binaryFile;
extern float DEG_1_binaryFile;

void init_DEG_1_binaryFile()
{
    DEG_1_binaryFile = DEG_TO_RAD_binaryFile;
}

// @f4 0x142b50c60  bscore/bscoremath.h:57
extern float DEG_1_binaryFile;
extern float real_43870000;
extern float DEG_270_binaryFile;

void init_DEG_270_binaryFile()
{
	DEG_270_binaryFile = real_43870000 * DEG_1_binaryFile;
}

// @f4 0x142b50c80  bscore/bscoremath.h:48
extern float DEG_1_binaryFile;
extern float real_41f00000;
extern float DEG_30_binaryFile;

void init_DEG_30_binaryFile()
{
	DEG_30_binaryFile = real_41f00000 * DEG_1_binaryFile;
}

// @f4 0x142b50ca0  bscore/bscoremath.h:58
extern float DEG_1_binaryFile;
extern float real_43b40000;
extern float DEG_360_binaryFile;

void init_DEG_360_binaryFile()
{
	DEG_360_binaryFile = real_43b40000 * DEG_1_binaryFile;
}

// @f4 0x142b50cc0  bscore/bscoremath.h:49
extern float DEG_1_binaryFile;
extern float DEG_45_binaryFile;

void init_DEG_45_binaryFile()
{
    DEG_45_binaryFile = DEG_1_binaryFile * 45.0f;
}

// @f4 0x142b50ce0  bscore/bscoremath.h:45
extern float DEG_1_binaryFile;
extern float real_40a00000;
extern float DEG_5_binaryFile;

void init_DEG_5_binaryFile()
{
	DEG_5_binaryFile = real_40a00000 * DEG_1_binaryFile;
}

// @f4 0x142b50d00  bscore/bscoremath.h:50
extern float DEG_1_binaryFile;
extern float real_42700000;
extern float DEG_60_binaryFile;

void init_DEG_60_binaryFile()
{
	DEG_60_binaryFile = real_42700000 * DEG_1_binaryFile;
}

// @f4 0x142b50d20  bscore/bscoremath.h:51
extern float DEG_1_binaryFile;
extern float real_42960000;
extern float DEG_75_binaryFile;

void init_DEG_75_binaryFile()
{
	DEG_75_binaryFile = real_42960000 * DEG_1_binaryFile;
}

// @f4 0x142b50d40  bscore/bscoremath.h:52
extern float DEG_1_binaryFile;
extern float real_42b40000;
extern float DEG_90_binaryFile;

void init_DEG_90_binaryFile()
{
	DEG_90_binaryFile = real_42b40000 * DEG_1_binaryFile;
}

// @f4 0x142c0be80
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_binaryFile()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c0be90
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_binaryFile()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c0bea0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_binaryFile()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
