// Functions of bnet/Memory in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14262b6c0
namespace ns_bnet_impl_Memory_Delete_bnet_UgcCreationResult {
struct Worker;
void bnet_Ugc_CreationClubAuthorData_dtor(Worker*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Element
{
    ~Element() {}
    void* value;
};

struct List
{
    ~List()
    {
        if (first) {
            for (Element* it = first; it != last; ++it) {
                it->~Element();
            }
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }

    Element* first;
    Element* last;
    Element* end;
};

struct Thread
{
    ~Thread()
    {
        if (running) {
            bnet_Ugc_CreationClubAuthorData_dtor(reinterpret_cast<Worker*>(this));
            running = false;
        }
    }

    unsigned char state[0x128];
    bool running;
};

struct Object
{
    unsigned char head[8];
    List list;
    unsigned char gap20[0x18];
    Thread thread;
};

void bnet_impl_Memory_Delete_bnet_UgcCreationResult(Object* object)
{
    if (object) {
        object->~Object();
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_UgcCreationResult

// @f4 0x14262b720
namespace ns_bnet_impl_Memory_Deleter_bnet_UgcCreationResult {
struct Worker;
void bnet_Ugc_CreationClubAuthorData_dtor(Worker*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Element
{
    ~Element() {}
    void* value;
};

struct List
{
    ~List()
    {
        if (first) {
            for (Element* it = first; it != last; ++it) {
                it->~Element();
            }
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }

    Element* first;
    Element* last;
    Element* end;
};

struct Thread
{
    ~Thread()
    {
        if (running) {
            bnet_Ugc_CreationClubAuthorData_dtor(reinterpret_cast<Worker*>(this));
            running = false;
        }
    }

    unsigned char state[0x128];
    bool running;
};

struct Object
{
    unsigned char head[8];
    List list;
    unsigned char gap20[0x18];
    Thread thread;
};

void bnet_impl_Memory_Deleter_bnet_UgcCreationResult(Object* object)
{
    if (object) {
        object->~Object();
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_UgcCreationResult
