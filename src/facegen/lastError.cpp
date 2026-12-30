// Functions of facegen/lastError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x14292da50  facegen/lastError.cpp:61
namespace ns_futSetLastError {
enum FutErrorCodeE : int { FUT_ERROR_NONE = 0 };
extern int lastError;
extern char lastError_txt_0;
void fr2Assert(const char* file, int line);
void FreeDefaultAlignedAllocation(void* block);
// src: PC_PDB_2019 0x14292da50
void futSetLastError(FutErrorCodeE err, std::basic_string<char, std::char_traits<char>, std::allocator<char> > txt)
{
    {
        if (lastError == 0)
        {
            uint64_t n = *(uint64_t*)((uint8_t*)&txt + 0x10);
            lastError = err;
            if ((uint32_t)n >= 0x100)
                fr2Assert("lastError.cpp", 0x44);
            uint32_t len = (uint32_t)n < 0x100 ? (uint32_t)n : 0xff;
            const char* src = *(uint64_t*)((uint8_t*)&txt + 0x18) >= 0x10 ? *(const char**)&txt : (const char*)&txt;
            memcpy(&lastError_txt_0, src, len);
            (&lastError_txt_0)[len] = 0;
        }
    }
}
}   // namespace ns_futSetLastError

// @f4 0x14292db10  facegen/lastError.cpp:78
namespace ns_futGetLastError {
enum FutErrorCodeE
{
    FUT_ERROR_NONE = 0
};

struct FutErrorC
{
    FutErrorCodeE code;
    char text[1];
};

extern FutErrorC lastError;

// src: PC_PDB_2019 0x14292db10
FutErrorCodeE futGetLastError(std::string& txt)
{
    txt.assign(lastError.text);
    return lastError.code;
}
}   // namespace ns_futGetLastError

// @f4 0x14292db60  facegen/lastError.cpp:84
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void* message, const char* text, size_t length);
void std_basic_string_char_std_char_traits_char_std_allocator_char_append_jsoncpp(void* message, const char* text, size_t length);

extern const char str_empty_40[];  // " : "
extern int lastError;          // lastError.code
extern char lastError_txt_0[];       // lastError.txt

bool futGetLastErrorMessage(std::string& txt)  // src: PC_PDB_2019 0x14292db60
{
    switch (lastError)
    {
    case 0:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "No errors", 9);
        break;
    case 1:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "File corrupt", 12);
        break;
    case 2:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "File of incorrect type", 22);
        break;
    case 3:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "File not found", 14);
        break;
    case 4:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "File not readable", 17);
        break;
    case 5:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "File not writeable", 18);
        break;
    case 6:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "File write error", 16);
        break;
    case 7:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "File seek error", 15);
        break;
    case 8:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "OpenGL initialization error", 27);
        break;
    case 9:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "Cannot load incompatible model", 30);
        break;
    case 10:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "Out of memory", 13);
        break;
    case 11:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "Error", 5);
        break;
    case 12:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "Dimension of the image is not power of 2", 40);
        break;
    default:
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&txt, "Undocumented error", 18);
        break;
    }

    if (lastError == 0)
        return true;

    size_t iLen = (size_t)-1;
    size_t iEnd = strlen(lastError_txt_0);
    if (iEnd != 0)
    {
        std_basic_string_char_std_char_traits_char_std_allocator_char_append_jsoncpp(&txt, str_empty_40, 3);
        if (lastError_txt_0[0] == 0)
        {
            iLen = 0;
        }
        else
        {
            iLen = strlen(lastError_txt_0);
        }
        std_basic_string_char_std_char_traits_char_std_allocator_char_append_jsoncpp(&txt, lastError_txt_0, iLen);
    }
    return false;
}

// @f4 0x14292dd50  facegen/lastError.cpp:167
namespace ns_futPrintLastError {
// The C++ library's string as far as this unit uses it (VS2012 layout).  src: PC_PDB_2019 (class name)
namespace std {
    template <class Elem>
    struct char_traits;
    template <class T>
    class allocator;

    template <class Elem, class Traits, class Alloc>
    class basic_string {
    public:
        enum {
            _BUF_SIZE = 16
        };

        basic_string() { _Tidy(); }
        ~basic_string() { _Tidy(true); }

        void _Tidy(bool _Built = false)
        {
            if (_Built && _BUF_SIZE <= _Myres) {
                ::operator delete(_Bx._Ptr);
            }
            _Myres = _BUF_SIZE - 1;
            _Mysize = 0;
            _Bx._Buf[0] = Elem();
        }

        union {
            Elem _Buf[_BUF_SIZE];
            Elem* _Ptr;
        } _Bx;
        size_t _Mysize;
        size_t _Myres;
    };
}

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > String;

// src: PC_PDB_2019 (function names)
bool futGetLastErrorMessage(String& arMessage);

// fr2Assert (bound in the shared symbol map)
void fr2Error(const char* apSystem, int aiLine, const char* apMessage);

// src: PC_PDB_2019 0x14292dd50
void futPrintLastError()
{
    String txt;
    futGetLastErrorMessage(txt);
    fr2Error("FUT System", 0, "Error");
}
}   // namespace ns_futPrintLastError

// @f4 0x14292ddc0  facegen/lastError.cpp:179
namespace ns_futAssertLastError {
void FreeDefaultAlignedAllocation(void* ptr);

namespace std
{
	template<class _Elem> struct char_traits;
	template<class _Ty> class allocator;
	template<class _Elem, class _Traits, class _Alloc> class basic_string;
	typedef basic_string<char, char_traits<char>, allocator<char> > string;
}

extern int lastError;

bool futGetLastErrorMessage(std::string& a1);
void fr2Error(const char* a1, int a2, const char* a3);

struct LocalString
{
	char buf[16];
	size_t size;
	size_t capacity;

	LocalString()
	{
		capacity = 15;
		size = 0;
		buf[0] = 0;
	}

	~LocalString()
	{
		if (capacity >= 0x10)
		{
			FreeDefaultAlignedAllocation(*(void**)&buf[0]);
		}
	}
};

// src: PC_PDB_2019 0x14292ddc0
void futAssertLastError()
{
	if (lastError != 0)
	{
		{
			LocalString str;
			futGetLastErrorMessage(*(std::string*)&str);
			fr2Error("FUT System", 0, "Error");
		}
		exit(-1);
	}
}
}   // namespace ns_futAssertLastError

// @f4 0x142b50ae0  VC/xmemory0:627
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_lastError();

void init_std_Error_objects_int_Generic_object_lastError()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_lastError);
}

// @f4 0x142b50af0  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_lastError();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_Iostream_object_lastError()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_lastError);
}

// @f4 0x142b50b00  VC/xmemory0:627
void atexit_std_Error_objects_int_System_object_lastError();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_System_object_lastError()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_lastError);
}

// @f4 0x142b50b10  VC/xlocnum:155
extern void* std_num_put_id_char;

void init_std_num_put_id_char_lastError()
{
    std_num_put_id_char = 0;
}

// @f4 0x142b50b20  VC/xlocnum:155
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_lastError()
{
    std_num_put_id_wchar_t = 0;
}

// @f4 0x142c0be50
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_lastError()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c0be60
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_lastError()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c0be70
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_lastError()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
