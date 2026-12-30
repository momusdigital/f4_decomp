// Functions of Scaleform/gfx/as3/obj/net/as3_obj_net_socket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "shared/HandlerBaseA.h"
#include "shared/HandlerBaseB.h"
#include "shared/PmfBaseA.h"
#include "shared/PmfBaseB.h"
#include "shared/StaticDispatchReceiver_State.h"
#include "shared/StaticDispatchReceiver_Target.h"

// @f4 0x1421cb5d0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:698
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBoolean()
{
}

// @f4 0x1421cb5e0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:715
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeByte()
{
}

// @f4 0x1421cb5f0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:732
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBytes()
{
}

// @f4 0x1421cb600  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:774
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeDouble()
{
}

// @f4 0x1421cb610  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:792
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeFloat()
{
}

// @f4 0x1421cb620  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:811
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeInt()
{
}

// @f4 0x1421cb630  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:829
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeMultiByte()
{
}

// @f4 0x1421cb640  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:880
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class Socket
{
public:
    void writeObject(const Value& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::writeObject() is not implemented"
void Socket::writeObject(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::writeObject() is not implemented\n");
}

}
}
}
}
}

// @f4 0x1421cb670  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:887
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeShort()
{
}

// @f4 0x1421cb680  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:925
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTF()
{
}

// @f4 0x1421cb690  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:950
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTFBytes()
{
}

// @f4 0x1421cb6a0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:907
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUnsignedInt()
{
}

// @f4 0x142b19ab0  Scaleform/kernel/sf_hash.h:1209
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Net_All()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

// @f4 0x142b19af0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:64
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_NetConnection {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_NetConnection)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_NetConnection() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_NetConnection = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_NetConnection

// @f4 0x142b19b20  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:65
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_3 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedProxyTypeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_3() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connectedProxyTypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_3

// @f4 0x142b19b50  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:67
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_5 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_5

// @f4 0x142b19b80  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:69
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_7 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_7() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_7

// @f4 0x142b19bb0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:71
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_9 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_uriGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_9() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_9 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_uriGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_9

// @f4 0x142b19be0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:72
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_10 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_usingTLSGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_10() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_10 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_usingTLSGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_10

// @f4 0x142b19c10  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:62
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_Object {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_Object)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_Object() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_Object = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_Object

// @f4 0x142b19c40  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:75
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_13 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_13() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_13 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetConnection_13

// @f4 0x142b19c70  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:305
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_2_Object {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dataGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_2_Object)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_2_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_2_Object = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_dataGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_2_Object

// @f4 0x142b19ca0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:308
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_5 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_5

// @f4 0x142b19cd0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:310
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_7 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_sizeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_7() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_sizeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_7

// @f4 0x142b19d00  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:311
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_8 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clear(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_8() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clear;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_8

// @f4 0x142b19d30  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:312
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_9 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_9() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_9 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SharedObject_9

// @f4 0x142b19d60  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:303
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_0_Object {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_0_Object)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_0_Object() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_0_Object = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_SharedObject_0_Object

// @f4 0x142b19d90  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:81
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_1 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesPendingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_1() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesPendingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_1

// @f4 0x142b19dc0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:82
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_2 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_connectedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_connectedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_2

// @f4 0x142b19df0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:83
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_3 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_endianGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_3() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_endianGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_3

// @f4 0x142b19e20  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:85
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_5 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_localAddressGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_localAddressGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_5

// @f4 0x142b19e50  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:86
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_6 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_localPortGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_localPortGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_6

// @f4 0x142b19e80  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:87
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_7 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_7() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_7

// @f4 0x142b19eb0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:89
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_9 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_remoteAddressGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_9() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_9 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_remoteAddressGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_9

// @f4 0x142b19ee0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_10 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_remotePortGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_10() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_10 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_remotePortGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_10

// @f4 0x142b19f10  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_ulong {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesAvailableGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_ulong)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_ulong() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_ulong = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_bytesAvailableGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_Socket_ulong

// @f4 0x142b19f40  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:96
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_16 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readBoolean(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_16)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_16() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_16 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readBoolean;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_16

// @f4 0x142b19f70  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:97
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_17 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_17)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_17() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_17 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_17

// @f4 0x142b19fa0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:99
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_19 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readDouble(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_19)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_19() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_19 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readDouble;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_19

// @f4 0x142b19fd0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:100
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_20 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readFloat(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_20() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_20 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readFloat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_20

// @f4 0x142b1a000  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:101
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_21 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readInt(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_21)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_21() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_21 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readInt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_21

// @f4 0x142b1a030  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:103
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_23 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readObject(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_23)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_23() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_23 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readObject;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_23

// @f4 0x142b1a060  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:104
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_24 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readShort(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_24)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_24() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_24 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readShort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_24

// @f4 0x142b1a090  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:105
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_25 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_25)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_25() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_25 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_25

// @f4 0x142b1a0c0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:106
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_26 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedInt(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_26)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_26() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_26 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedInt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_26

// @f4 0x142b1a0f0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:107
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_27 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedShort(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_27)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_27() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_27 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUnsignedShort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_27

// @f4 0x142b1a120  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:108
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_28 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTF(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_28)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_28() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_28 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTF;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_28

// @f4 0x142b1a150  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:91
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_11 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_11() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_11 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_11

// @f4 0x142b1a180  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:93
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_13 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_13() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_13 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_13

// @f4 0x142b1a1b0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:95
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_15 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_flush();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_15)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_15 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_Socket_flush;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Socket_15

// @f4 0x142b1a1e0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:41
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLLoader {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLLoader)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLLoader() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLLoader = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLLoader_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLLoader

// @f4 0x142b1a210  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:61
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_2 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_2

// @f4 0x142b1a240  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:63
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_4

// @f4 0x142b1a270  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:65
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_6 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_6

// @f4 0x142b1a2a0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:67
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_8 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_8() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_8

// @f4 0x142b1a2d0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:69
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_10 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_10

// @f4 0x142b1a300  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:59
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_0 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_net_URLRequest_0

// @f4 0x142b1a330  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:75
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_Array {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_Array)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_Array()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_Array = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_Array

// @f4 0x142b1a360  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:77
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_18 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_ASString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_18)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_18()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_18 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlGet_ASString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_18

// @f4 0x142b1a390  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:79
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_20 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_20() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_20 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_20

// @f4 0x142b1a3c0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:81
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_22 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_22)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_22() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_22 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_22

// @f4 0x142b1a3f0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:71
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_12 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_12() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_12 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_12

// @f4 0x142b1a420  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:73
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_14 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_14)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_14()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_14 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLRequest_14

// @f4 0x142b1a450  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:35
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLVariables {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLVariables_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_URLVariables)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLVariables()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_URLVariables = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLVariables_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_URLVariables

// @f4 0x142b1a480  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:63
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_NetConnection {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_NetConnection)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_NetConnection() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_NetConnection = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_clientSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_NetConnection

// @f4 0x142b1a4b0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:66
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_4 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_defaultObjectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_4() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_defaultObjectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_4

// @f4 0x142b1a4e0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:68
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_6 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_6() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_objectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_6

// @f4 0x142b1a510  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_8 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_8() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_proxyTypeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetConnection_8

// @f4 0x142b1a540  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:304
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_1 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_clientSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_1

// @f4 0x142b1a570  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:306
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_3 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_defaultObjectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_defaultObjectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_SharedObject_3

// @f4 0x142b1a5a0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:307
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_fpsSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_4()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_fpsSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_4

// @f4 0x142b1a5d0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:309
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_6 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_6() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_objectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_6

// @f4 0x142b1a600  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:314
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_11 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_flush();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_11)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_11()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_11 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_flush;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_11

// @f4 0x142b1a630  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:316
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_13 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setDirty(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_13() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_13 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setDirty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SharedObject_13

// @f4 0x142b1a660  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:84
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_endianSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_4()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_Socket_endianSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_4

// @f4 0x142b1a690  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:88
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_8 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_8() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_objectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_8

// @f4 0x142b1a6c0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:109
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_29 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTFBytes(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_29)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_29() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_29 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readUTFBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_29

// @f4 0x142b1a6f0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:110
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_30 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBoolean(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_30)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_30() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_30 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBoolean;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_30

// @f4 0x142b1a720  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:111
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_31 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_31)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_31() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_31 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_31

// @f4 0x142b1a750  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:113
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_33 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeDouble(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_33)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_33() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_33 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeDouble;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_33

// @f4 0x142b1a780  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:114
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_34 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeFloat(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_34)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_34() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_34 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeFloat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_34

// @f4 0x142b1a7b0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:115
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_35 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeInt(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_35)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_35() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_35 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeInt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_35

// @f4 0x142b1a7e0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:117
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_37 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeObject(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_37)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_37() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_37 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeObject;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_37

// @f4 0x142b1a810  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:118
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_38 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeShort(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_38)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_38() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_38 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeShort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_38

// @f4 0x142b1a840  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:119
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_39 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUnsignedInt(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_39)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_39() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_39 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUnsignedInt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_39

// @f4 0x142b1a870  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:120
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_40 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTF(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_40)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_40() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_40 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTF;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_40

// @f4 0x142b1a8a0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:121
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_41 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTFBytes(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_41)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_41() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_41 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeUTFBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_41

// @f4 0x142b1a8d0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:92
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_12 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_12() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_12 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_timeoutSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Socket_12

// @f4 0x142b1a900  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:42
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLLoader {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_load();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLLoader)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLLoader()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLLoader = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLLoader_load;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLLoader

// @f4 0x142b1a930  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_1 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_authenticateSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_1

// @f4 0x142b1a960  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:62
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_3 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_cacheResponseSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_net_URLRequest_3

// @f4 0x142b1a990  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:64
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_5 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_5()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_contentTypeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_5

// @f4 0x142b1a9c0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:66
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_7 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_7() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_dataSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_7

// @f4 0x142b1a9f0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:68
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_9 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_9() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_9 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_digestSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_9

// @f4 0x142b1aa20  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:76
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_17_Array {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_17_Array)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_17_Array()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_17_Array = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_requestHeadersSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_17_Array

// @f4 0x142b1aa50  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:78
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_19 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_19)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_19()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_19 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_urlSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_19

// @f4 0x142b1aa80  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_21 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_21)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_21() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_21 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_useCacheSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_21

// @f4 0x142b1aab0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:82
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_23 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_23)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_23() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_23 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_userAgentSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_23

// @f4 0x142b1aae0  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_11 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_11)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_11()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_11 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_followRedirectsSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_11

// @f4 0x142b1ab10  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:72
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_13 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_13() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_13 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_manageCookiesSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_13

// @f4 0x142b1ab40  Scaleform/gfx/as3/obj/net/as3_obj_net_urlrequest.cpp:74
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_15 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_15)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_15()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_15 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLRequest_methodSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLRequest_15

// @f4 0x142b1ab70  Scaleform/gfx/as3/obj/net/as3_obj_net_urlvariables.cpp:34
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLVariables {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLVariables_decode();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_URLVariables)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLVariables()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_URLVariables = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_net_URLVariables_decode;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_URLVariables

// @f4 0x142b1aba0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:74
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_12 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_call(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_12() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_12 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_call;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_12

// @f4 0x142b1abd0  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:76
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_14 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connect(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_14)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_14() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_14 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_connect;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_NetConnection_14

// @f4 0x142b1ac00  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:313
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_SharedObject_NetConnection {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_connect(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_SharedObject_NetConnection)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_SharedObject_NetConnection() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_SharedObject_NetConnection = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_connect;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_SharedObject_NetConnection

// @f4 0x142b1ac30  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:315
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_12 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_send(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_12() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_12 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_send;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_12

// @f4 0x142b1ac60  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:317
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_14 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setProperty(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_14)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_14() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_14 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_SharedObject_setProperty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_SharedObject_14

// @f4 0x142b1ac90  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:102
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_22 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readMultiByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_22)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_22() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_22 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readMultiByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_22

// @f4 0x142b1acc0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:116
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_36 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeMultiByte(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_36)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_36() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_36 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeMultiByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Socket_36

// @f4 0x142b1acf0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:94
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_Socket {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_connect(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_Socket)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_Socket() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_Socket = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_connect;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_net_Socket

// @f4 0x142b1ad20  Scaleform/gfx/as3/obj/net/as3_obj_net_netconnection.cpp:73
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_NetConnection {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_NetConnection_addHeader(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc3_Method_NetConnection)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_NetConnection() {
    Scaleform_GFx_AS3_ThunkFunc3_Method_NetConnection = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_NetConnection_addHeader;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_NetConnection

// @f4 0x142b1ad50  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:825
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_SharedObject {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getLocal();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc3_Method_SharedObject)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_SharedObject()
{
    Scaleform_GFx_AS3_ThunkFunc3_Method_SharedObject = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getLocal;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_SharedObject

// @f4 0x142b1ad80  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:98
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_18 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_readBytes(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_18)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_18() {
    Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_18 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_readBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_18

// @f4 0x142b1adb0  Scaleform/gfx/as3/obj/net/as3_obj_net_socket.cpp:112
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_32 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBytes(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_32)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_32() {
    Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_32 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_net_Socket_writeBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_Socket_32

// @f4 0x142b1ade0  Scaleform/gfx/as3/obj/net/as3_obj_net_sharedobject.cpp:826
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc4_Method_fl_net {
// A class with two bases, so its member pointers carry an adjustment.
struct BaseA {
    int a;
};
struct BaseB {
    int b;
};
struct Handler : BaseA, BaseB {
    void Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getRemote();
};

// The global member-function pointer.
extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc4_Method_fl_net)();

// Static initializer: point the global member-function pointer at Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getRemote.
void init_Scaleform_GFx_AS3_ThunkFunc4_Method_fl_net()
{
    Scaleform_GFx_AS3_ThunkFunc4_Method_fl_net = &Handler::Scaleform_GFx_AS3_Classes_fl_net_SharedObject_getRemote;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc4_Method_fl_net

// @f4 0x142b1ae10  Scaleform/gfx/as3/obj/net/as3_obj_net_urlloader.cpp:40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc5_Method_fl_net {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_net_URLLoader_addEventListener();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc5_Method_fl_net)();

void init_Scaleform_GFx_AS3_ThunkFunc5_Method_fl_net()
{
    Scaleform_GFx_AS3_ThunkFunc5_Method_fl_net = &Handler::Scaleform_GFx_AS3_Instances_fl_net_URLLoader_addEventListener;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc5_Method_fl_net
