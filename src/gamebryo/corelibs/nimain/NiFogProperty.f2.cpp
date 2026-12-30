// Functions of gamebryo/corelibs/nimain/NiFogProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141bd1f00  gamebryo/corelibs/nimain/NiFogProperty.cpp:96
// Reference: saved FNV nifogproperty.cpp equality logic; target compares two three-float color values. No inherited volatile casts used.
struct Color {float red,green,blue;bool operator==(const Color& other)const{return red==other.red && green==other.green && blue==other.blue;}};
struct Object {void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short flags,field2a;float depth;Color first,second;bool Enabled()const{return ((unsigned char)flags&1)!=0;}unsigned Function()const{return flags&6;}bool NiProperty_IsEqual(const Object*);bool NiFogProperty_IsEqual(const Object*);};
bool Object::NiFogProperty_IsEqual(const Object* pkObject){if(NiProperty_IsEqual(pkObject) && pkObject->Enabled()==Enabled() && depth==pkObject->depth && pkObject->Function()==Function() && first==pkObject->first && second==pkObject->second)return true;return false;}
