// Functions of game/script/eventhandlers/BGSGameScriptDistanceEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "shared/FixedLengthMemoryManagementPol.h"

// @f4 0x14147bd80  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:294
// src: modding community (the engine's pooled string handle)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* QString() const;

    void* pData;
};

// A string in a fixed buffer of N characters.  src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>)
template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }

    int SPrintF(const char* format, ...);
    const T* QString() const { return pString ? pString : ""; }

private:
    T fixedBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T> class BSTSmartPointer;

namespace BSScript {

class Object {
public:
    void CastToString(char* buffer, uint32_t bufferSize, bool quoteStrings) const;
};

// src: modding community (vtable order: ConvertHandleToString is slot 15)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& name) const = 0;
};

// src: modding community (vtable order: GetObjectHandlePolicy is slot 52); the earlier slots are not modelled yet
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void Unknown0F();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1A();
    virtual void Unknown1B();
    virtual void Unknown1C();
    virtual void Unknown1D();
    virtual void Unknown1E();
    virtual void Unknown1F();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown2A();
    virtual void Unknown2B();
    virtual void Unknown2C();
    virtual void Unknown2D();
    virtual void Unknown2E();
    virtual void Unknown2F();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
};

}  // namespace BSScript

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};

extern const char str_s_s_registered_for_distance_event_betwee[];   // the description format: prefix, object, A, B, "less than"/"greater than", distance

namespace GameScript {
namespace Internal {

// A script's registration for a distance event between two objects.
struct DistanceEventData
{
    unsigned int uiRefCount;                       // 0x00
    BSTSmartPointer<BSScript::Object> spObject;    // 0x08 the registered script object
    uint64_t uiObjectA;                            // 0x10 handle of the first object
    uint64_t uiObjectB;                            // 0x18 handle of the second object
    float fDistanceSquared;                        // 0x20
    int iType;                                     // 0x24 0: fires when closer than the distance
};

}  // namespace Internal
}  // namespace GameScript

// The lambda in Game/Script/EventHandlers/BGSGameScriptDistanceEventHandler.cpp that describes one distance event
// registration: what it captures, in order.
class lambda_47fb9cba502debe7eadb015ef20a4823 {
public:
    void operator()(BSFixedString& arMessage) const;

private:
    const char* pPrefix;
    uint64_t uiUnused;
    BSScript::IVirtualMachine& arVM;
    const GameScript::Internal::DistanceEventData& arData;
};

// src: PC_PDB_2019 0x14147bd80
void lambda_47fb9cba502debe7eadb015ef20a4823::operator()(BSFixedString& arMessage) const
{
    char buffer[1024];
    arData.spObject.pPtr->CastToString(buffer, 1024, false);

    BSScript::IObjectHandlePolicy& rPolicy = arVM.GetObjectHandlePolicy();
    BSFixedString objString1;
    BSFixedString objString2;
    rPolicy.ConvertHandleToString(arData.uiObjectA, objString1);
    rPolicy.ConvertHandleToString(arData.uiObjectB, objString2);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> objectName;
    const float fDistance = sqrtf(arData.fDistanceSquared);
    const char* pObjectB = objString2.QString();
    const char* pObjectA = objString1.QString();
    objectName.SPrintF(str_s_s_registered_for_distance_event_betwee, pPrefix, buffer, pObjectA, pObjectB,
                        arData.iType == 0 ? "less than" : "greater than", fDistance);
    arMessage = objectName.QString();
}
