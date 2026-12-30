// Functions of bnet/ConnectionInfo/Server in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <assert.h>
#include <stddef.h>
#include <algorithm>
#include <bitset>
#include <type_traits>
#include <atomic>
#include <stdexcept>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1425f24f0
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct bnet_ConnectionInfo_Server_dtor_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x108];
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint8_t unk138[0x110];
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
};

extern "C" void bnet_ConnectionInfo_Server_dtor(bnet_ConnectionInfo_Server_dtor_Struct* self)
{
    uint64_t* p248 = &self->unk248;
    if (*p248 != 0) {
        bnet_impl_detail_ToValue_ctor_helper_address(reinterpret_cast<void*>(*p248));
        self->unk248 = 0;
        self->unk250 = 0;
        self->unk258 = 0;
    }
    uint64_t* p120 = &self->unk120;
    if (*p120 != 0) {
        bnet_impl_detail_ToValue_ctor_helper_address(reinterpret_cast<void*>(*p120));
        self->unk120 = 0;
        self->unk128 = 0;
        self->unk130 = 0;
    }
    uint64_t* p00 = &self->unk00;
    if (*p00 != 0) {
        bnet_impl_detail_ToValue_ctor_helper_address(reinterpret_cast<void*>(*p00));
        self->unk00 = 0;
        self->unk08 = 0;
        self->unk10 = 0;
    }
}

// @f4 0x142620150
void* bnet_ConnectionInfo_Server_GetUrl(void* value)
{
    return value;
}

// @f4 0x142620180
uint32_t bnet_ConnectionInfo_Server_IsSecure(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x242);
}

// @f4 0x142643f80
namespace ns_bnet_ConnectionInfo_Server_ctor {
// FixedString: bnet's string with a 0x800-character inline buffer (0x142644e60 is its Append).
// The heap block of a string, freed when anything after it fails.
struct CharBlock
{
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharBlock() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharBlock();
};

class FixedString
{
	public:
		FixedString( const FixedString& arOther ) : uiLength( 0 )
		{
			acBuffer[ 0 ] = 0;
			kHeap.pLast = kHeap.pFirst;
			size_t uiOther = arOther.uiLength;
			Append( arOther.c_str(), uiOther );
		}
		~FixedString();

		const char* c_str() const { return kHeap.pEnd == kHeap.pFirst ? acBuffer : kHeap.pFirst; }
		void Append( const char* apText, size_t auiLength );

		CharBlock kHeap;
		volatile size_t uiLength;
		char acBuffer[0x80];
};

namespace bnet
{
	struct FixedStringW128
	{
		FixedStringW128( FixedStringW128&& arOther );
		~FixedStringW128();

		uint8_t unk000[0x120];   // 000
	};
}

// A wide name whose constructor forwards to bnet::FixedStringW128's move constructor.
struct LabelT : bnet::FixedStringW128
{
	LabelT( bnet::FixedStringW128&& arOther )
		: bnet::FixedStringW128( static_cast<bnet::FixedStringW128&&>( arOther ) )
	{
	}
	~LabelT();
};

// A record of two wide names, three small values and a narrow string (0x142643f80 is its move constructor).
// src: reasoned name: the struct whose copy constructor the map binds at 0x142644040
struct IdentityRecord
{
	IdentityRecord( IdentityRecord&& arOther );

	bnet::FixedStringW128 Name;        // 000
	LabelT Label;                      // 120
	uint16_t usValue;                  // 240
	uint8_t ucValue;                   // 242
	uint32_t uiValue;                  // 244
	FixedString Text;                  // 248
};

// src: map size match 0x142643f80
IdentityRecord::IdentityRecord( IdentityRecord&& arOther )
	: Name( static_cast<bnet::FixedStringW128&&>( arOther.Name ) )
	, Label( static_cast<bnet::FixedStringW128&&>( arOther.Label ) )
	, usValue( arOther.usValue )
	, ucValue( arOther.ucValue )
	, uiValue( arOther.uiValue )
	, Text( arOther.Text )
{
}
}   // namespace ns_bnet_ConnectionInfo_Server_ctor

// @f4 0x142644180
namespace ns_bnet_ConnectionInfo_Server_ctor_3 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned short m20; // +0x20
    uint8_t pad22[0xfe];
    void* m120; // +0x120
    void* m128; // +0x128
    void* m130; // +0x130
    void* m138; // +0x138
    unsigned short m140; // +0x140
    uint8_t pad142[0xfe];
    unsigned short m240; // +0x240
    unsigned char m242; // +0x242
    uint8_t pad243[0x5];
    void* m248; // +0x248
    void* m250; // +0x250
    void* m258; // +0x258
    void* m260; // +0x260
    unsigned char m268; // +0x268
};


Object* bnet_ConnectionInfo_Server_ctor_3(Object* apArg1)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m8 = apArg1->m0;
    (&apArg1->m120)[0] = 0;
    apArg1->m128 = 0;
    apArg1->m130 = 0;
    apArg1->m138 = 0;
    apArg1->m140 = 0;
    apArg1->m128 = (&apArg1->m120)[0];
    (&apArg1->m240)[0] = 0;
    apArg1->m242 = 0;
    (&apArg1->m248)[0] = 0;
    apArg1->m250 = 0;
    apArg1->m258 = 0;
    apArg1->m260 = 0;
    apArg1->m268 = 0;
    apArg1->m250 = (&apArg1->m248)[0];
    return apArg1;
}
}   // namespace ns_bnet_ConnectionInfo_Server_ctor_3

// @f4 0x142644aa0
namespace ns_bnet_ConnectionInfo_Server_operator_assign {
struct FixedString
{
    void* m0;
    void* m8;
    void* volatile m10;
    uint64_t m18;
    char m20;
};

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120;
    uint8_t pad121[0x11f];
    unsigned short m240;
    unsigned char m242;
    uint8_t pad243[0x1];
    int m244;
    FixedString m248;
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(FixedString*, FixedString*);
void bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1(void*, void*);
void bnet_impl_detail_FixedString_Append_2048_uint64(FixedString*, char*, uint64_t);

Object* bnet_ConnectionInfo_Server_operator_assign(Object* apArg1, Object* apArg2)
{
    bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1(apArg1, apArg2);
    bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1(&apArg1->m120, &apArg2->m120);
    apArg1->m240 = apArg2->m240;
    apArg1->m242 = apArg2->m242;
    apArg1->m244 = apArg2->m244;
    FixedString* sub = &apArg1->m248;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    FixedString* sub2 = &apArg2->m248;
    if (sub2->m10 != sub2->m0)
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(sub, sub2);
        sub->m18 = sub2->m18;
    }
    else
    {
        bnet_impl_detail_FixedString_Append_2048_uint64(sub, &sub2->m20, sub2->m18);
    }
    sub2->m18 = 0;
    (&sub2->m20)[0] = 0;
    sub2->m8 = sub2->m0;
    return apArg1;
}
}   // namespace ns_bnet_ConnectionInfo_Server_operator_assign

// @f4 0x142644b70
namespace ns_bnet_ConnectionInfo_Server_operator_assign_2 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + 128-wchar inline buffer.
// Neutral stand-in name: this instantiation's Append (bnet_impl_detail_FixedString_Append_wchar_t_128) is not in the symbol map.
class FixedWString
{
public:
    FixedWString& operator=(const FixedWString& that)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_data.clear();
        bnet_impl_detail_FixedString_Append_wchar_t_128(that.c_str(), that.length());
        return *this;
    }

private:
    void bnet_impl_detail_FixedString_Append_wchar_t_128(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[128];          // 0x20
};

// Char fixed string: the symbol map binds its Append as ?Append@FixedString@@QEAAXPEBD_K@Z.
class FixedString
{
public:
    FixedString& operator=(const FixedString& that)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_data.clear();
        Append(that.c_str(), that.length());
        return *this;
    }

    void Append(const char* ptr, size_t len);

private:
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

struct Strings
{
    Strings* bnet_ConnectionInfo_Server_operator_assign_2(const Strings& other);

    FixedWString first;   // 0x000
    FixedWString second;  // 0x120
    uint16_t flags16;               // 0x240
    uint8_t flags8;                 // 0x242
    uint32_t flags32;               // 0x244
    FixedString path;               // 0x248
};

// Implicit-style member-wise copy assignment.
Strings* Strings::bnet_ConnectionInfo_Server_operator_assign_2(const Strings& other)
{
    first = other.first;
    second = other.second;
    flags16 = other.flags16;
    flags8 = other.flags8;
    flags32 = other.flags32;
    path = other.path;
    return this;
}
}   // namespace ns_bnet_ConnectionInfo_Server_operator_assign_2

// @f4 0x142644d60
namespace ns_bnet_ConnectionInfo_Server_operator_eq {
struct Part{void* field000;void* field008;void* field010;void* field018;void* field020;void* field028;void* field030;void* field038;void* field040;void* field048;void* field050;void* field058;void* field060;void* field068;void* field070;void* field078;void* field080;void* field088;void* field090;void* field098;void* field0a0;void* field0a8;void* field0b0;void* field0b8;void* field0c0;void* field0c8;void* field0d0;void* field0d8;void* field0e0;void* field0e8;void* field0f0;void* field0f8;void* field100;void* field108;void* field110;void* field118;bool bnet_impl_detail_FixedString_operator_eq_wchar_t_128(const Part*);};struct Tail{bool bnet_impl_detail_FixedString_operator_eq_char(const Tail*);};struct Object{Part first,second;unsigned short field240;unsigned char field242,field243;unsigned field244;Tail tail;bool bnet_ConnectionInfo_Server_operator_eq(const Object*);};bool Object::bnet_ConnectionInfo_Server_operator_eq(const Object* other){if(first.bnet_impl_detail_FixedString_operator_eq_wchar_t_128(&other->first)&&second.bnet_impl_detail_FixedString_operator_eq_wchar_t_128(&other->second)&&field240==other->field240&&field242==other->field242&&field244==other->field244&&tail.bnet_impl_detail_FixedString_operator_eq_char(&other->tail))return true;return false;}
}   // namespace ns_bnet_ConnectionInfo_Server_operator_eq

// @f4 0x142647050
struct Obj {
    char m_pad_0x0[0x244];
    int m_value;
};

int bnet_ConnectionInfo_Server_GetProtocol(Obj* self) { return self->m_value; }
