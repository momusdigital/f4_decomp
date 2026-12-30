// Functions of bnet/NetworkLoop/Connection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <bitset>
#include <intrin.h>
#include <vector>
#include <atomic>

// @f4 0x1426462f0
namespace bnet
{
    // First member (0xA68 bytes), moved by its own move constructor.
    struct Payload
    {
        Payload(Payload&& arOther) { bnet_ConnectionInfo_Server_ctor(this, &arOther); }
        ~Payload();

        static Payload* bnet_ConnectionInfo_Server_ctor(Payload* apThis, Payload* apOther);

        char m_data[0xA68];
    };

    // Second member: an owned buffer {begin, end, flag} whose move leaves the source empty.
    namespace bnet_HttpConnection_ctor
    {
        struct OwnedBuffer
        {
            OwnedBuffer(OwnedBuffer&& arOther);
            ~OwnedBuffer();

            void* m_begin;      // 00
            void* m_end;        // 08
            bool m_owned;       // 10
        };
    }
    typedef bnet_HttpConnection_ctor::OwnedBuffer LocalOwnedBuffer;

    // src: reasoned name (unknown bnet record: move constructor of its two members)
    struct Record
    {
        Record(Record&& arOther);

        Payload m_payload;        // 000
        LocalOwnedBuffer m_buffer;     // A68
    };

    Record::Record(Record&& arOther)
        : m_payload(static_cast<Payload&&>(arOther.m_payload)),
          m_buffer(static_cast<LocalOwnedBuffer&&>(arOther.m_buffer))
    {
    }
}

// @f4 0x142646340
unsigned char* InitializeFields0And8And10(unsigned char* p);

struct Base_bnet_ConnectionInfo_Server_ctor_2
{
    Base_bnet_ConnectionInfo_Server_ctor_2();
    ~Base_bnet_ConnectionInfo_Server_ctor_2();
    char pad[0xa68];
};

struct Derived_bnet_NetworkLoop_Connection_ctor : Base_bnet_ConnectionInfo_Server_ctor_2
{
    Derived_bnet_NetworkLoop_Connection_ctor();
    unsigned char fields[0x20];
};

Derived_bnet_NetworkLoop_Connection_ctor::Derived_bnet_NetworkLoop_Connection_ctor()
{
    InitializeFields0And8And10(fields);
}

// @f4 0x142646530
void bnet_HttpConnection_dtor(void*);
void bnet_ConnectionInfo_Server_dtor(void*);

struct Base
{
    ~Base()
    {
        bnet_ConnectionInfo_Server_dtor(this);
    }
};

struct Member
{
    ~Member()
    {
        bnet_HttpConnection_dtor(this);
    }
};

struct Connection
{
    Base base;
    unsigned char pad[0xa67];
    Member fieldA68;

    ~Connection()
    {
    }
};

void bnet_NetworkLoop_Connection_dtor(Connection* connection)
{
    connection->~Connection();
}
