#pragma once
// The members of BSSocketServer by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSSocketServer
{
    char pad00[0x8];
    unsigned __int64 Socket;   // 0x08
    unsigned __int64 ServerSocket;   // 0x10
};
}
