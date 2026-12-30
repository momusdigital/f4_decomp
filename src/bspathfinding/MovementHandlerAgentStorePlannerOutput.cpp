// Functions of bspathfinding/MovementHandlerAgentStorePlannerOutput in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <locale>
#include <new>
#include <intrin.h>
#include "shared/FixedString.h"
#include "shared/MovementAgent.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/BSTDerivedCreator.h"
#include "types/IPipelineStageInterface.h"
#include "types/IMovementQueryDesiredDeltas.h"

// @f4 0x1425509b0  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:26
namespace ns_MovementHandlerAgentStorePlannerOutput_ctor {
struct MovementHandlerAgentStorePlannerOutput;

class IMovementControllerRegisterInterface;
struct MovementHandlerAgentStorePlannerOutput
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    float State_Translation_EulerAngles_x; // +0x30
    float State_Translation_EulerAngles_y; // +0x34
    float State_Translation_EulerAngles_z; // +0x38
    uint8_t pad3c[0x4];
    int State_Translation_fSpeed; // +0x40
    uint8_t pad44[0xc];
    float State_Angle_x; // +0x50
    float State_Angle_y; // +0x54
    float State_Angle_z; // +0x58
    uint8_t pad5c[0x4];
    IMovementControllerRegisterInterface* pRegisterInterface; // +0x60
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char MovementHandlerAgentStorePlannerOutput_vftable_MovementAgent[];
extern unsigned char MovementHandlerAgentStorePlannerOutput_vftable_IMovementHandlerAgent[];
extern unsigned char MovementHandlerAgentStorePlannerOutput_vftable[];
void MovementHandlerAgent_ctor(void*);

void* MovementHandlerAgentStorePlannerOutput_ctor(MovementHandlerAgentStorePlannerOutput* apArg1)
{
    MovementHandlerAgent_ctor(apArg1);
    apArg1->m0 = MovementHandlerAgentStorePlannerOutput_vftable_MovementAgent;
    apArg1->m18 = MovementHandlerAgentStorePlannerOutput_vftable_IMovementHandlerAgent;
    apArg1->m20 = MovementHandlerAgentStorePlannerOutput_vftable;
    apArg1->State_Translation_EulerAngles_x = NiPoint3_ZERO;
    apArg1->State_Translation_EulerAngles_y = NiPoint3_ZERO_y;
    apArg1->State_Translation_EulerAngles_z = NiPoint3_ZERO_z;
    (&apArg1->State_Translation_fSpeed)[0] = 0;
    apArg1->State_Angle_x = NiPoint3_ZERO;
    apArg1->State_Angle_y = NiPoint3_ZERO_y;
    (&apArg1->State_Angle_z)[0] = NiPoint3_ZERO_z;
    apArg1->pRegisterInterface = 0;
    return apArg1;
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_ctor

// @f4 0x142550a50  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:41
namespace ns_MovementHandlerAgentStorePlannerOutput_QClassAgentType {
extern uint32_t S4_MovementHandlerAgentStorePlannerOutput;
extern FixedString typeString_MovementHandlerAgentStorePlannerOutput;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString_address();

// The "Store Planner Output" name, built on first use and released at exit.
const FixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType()
{
    if (!(S4_MovementHandlerAgentStorePlannerOutput & 1))
    {
        S4_MovementHandlerAgentStorePlannerOutput |= 1;
        BSFixedString_ctor_char(&typeString_MovementHandlerAgentStorePlannerOutput, "Store Planner Output");
        atexit_atonexit(atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString_address);
    }
    return &typeString_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_QClassAgentType

// @f4 0x142550ac0  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:33
namespace ns_MovementHandlerAgentStorePlannerOutput_GetAgentType {
extern int S4_MovementHandlerAgentStorePlannerOutput;
extern unsigned char typeString_MovementHandlerAgentStorePlannerOutput[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString();

void* MovementHandlerAgentStorePlannerOutput_GetAgentType()
{
    if ((S4_MovementHandlerAgentStorePlannerOutput & 1) == 0)
    {
        S4_MovementHandlerAgentStorePlannerOutput = S4_MovementHandlerAgentStorePlannerOutput | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentStorePlannerOutput, "Store Planner Output");
        atexit_atonexit(atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_GetAgentType

// @f4 0x142550b20  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:50
namespace ns_MovementHandlerAgentStorePlannerOutput_GetAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStorePlannerOutput_GetAgentSaveType() { return 21; }
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_GetAgentSaveType

// @f4 0x142550b30  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:66
namespace ns_MovementHandlerAgentStorePlannerOutput_RegisterWithController {
class MovementHandlerAgentStorePlannerOutput;

extern const void* IMovementQueryDesiredDeltas_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementHandlerAgentStorePlannerOutput's vtable); the function's name is not known. Keeps the registry it is given at +0x60 and
// asks it (its second virtual function) for the interface IMovementQueryDesiredDeltas_TypeString, stored at +0x20.
void MovementHandlerAgentStorePlannerOutput_RegisterWithController(MovementHandlerAgentStorePlannerOutput* object, IMovementControllerRegisterInterface& arRegisterInterface)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x60) = &arRegisterInterface;
    arRegisterInterface.Find(&IMovementQueryDesiredDeltas_TypeString, bytes + 0x20);
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_RegisterWithController

// @f4 0x142550b60  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:79
namespace ns_MovementHandlerAgentStorePlannerOutput_UnregisterWithController {
class MovementHandlerAgentStorePlannerOutput;

extern const void* IMovementQueryDesiredDeltas_TypeString;

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementHandlerAgentStorePlannerOutput's vtable); the function's name is not known. Withdraws the interface IMovementQueryDesiredDeltas_TypeString from the
// registry kept at +0x60 (its fifth virtual function) and forgets the registry.
void MovementHandlerAgentStorePlannerOutput_UnregisterWithController(MovementHandlerAgentStorePlannerOutput* object)
{
    IMovementControllerRegisterInterface*& registry = *reinterpret_cast<IMovementControllerRegisterInterface**>(reinterpret_cast<char*>(object) + 0x60);
    if (registry) {
        registry->Remove(&IMovementQueryDesiredDeltas_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_UnregisterWithController

// @f4 0x142550ba0  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:94
namespace ns_MovementHandlerAgentStorePlannerOutput_UpdateSmallDelta {
// MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta  // src: PC_PDB_2019 0x142550ba0


// Private stand-ins until include/ has these types: names and layouts from the PDB (src: PDB 1.10.155).
// src: PDB 1.10.155 (members, the copy constructor and assignment it declares, operator-)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (constructors, the conversion to __m128, operator-, operator=)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
    }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }

    const NiPoint3A& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
};

// src: PDB 1.10.155 (members, QEulerAngles, QSpeed, SetEulerAnglesAndSpeed and its parameters)
class MovementVector
{
public:
    const NiPoint3A& QEulerAngles() const { return EulerAngles; }
    float QSpeed() const { return fSpeed; }
    void SetEulerAnglesAndSpeed(const NiPoint3& arEulerAngles, float afSpeed)
    {
        EulerAngles = arEulerAngles;
        fSpeed = afSpeed;
    }

    NiPoint3A EulerAngles;
    float fSpeed;
};


// src: PDB 1.10.155 (virtual slots 0-4, GetEulerAngles and its parameter)
struct IMovementState
{
    void GetEulerAngles(NiPoint3& arRetEulerAngles) const { DoGetEulerAngles(arRetEulerAngles); }

    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
};


// src: PDB 1.10.155 (base, member, destructor)
class MovementAgent : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};


struct MovementHandlerUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;

// src: PDB 1.10.155 (members)
struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

struct MovementHandlerAgentUpdateDataLargeDelta;

// src: PDB 1.10.155 (base, virtual slots 1-3)
struct IMovementHandlerAgent : public IPipelineStageInterface
{
    virtual const BSFixedString& GetHandlerAgentType() const = 0;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta&) = 0;
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta&) = 0;
};

// src: PDB 1.10.155 (bases)
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent
{
};



// src: PDB 1.10.155 (members; the two arenas before Translation are one gap)
struct MovementHandlerUpdateDataSmallDelta
{
    uint8_t unknown000[0x80];
    MovementVector Translation;
    NiPoint3 Angle;
};


// src: PDB 1.10.155 (bases, members, UpdateSmallDelta's access)
class MovementHandlerAgentStorePlannerOutput : public MovementHandlerAgent, public IMovementQueryDesiredDeltas
{
public:
    struct StateData
    {
        MovementVector Translation;
        NiPoint3 Angle;
    };

private:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

public:
    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

void MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    NiPoint3 eulerAngles;
    pMovementState->GetEulerAngles(eulerAngles);
    State.Angle = arUpdateData.rUpdateData.Angle - eulerAngles;
    State.Translation.SetEulerAnglesAndSpeed(arUpdateData.rUpdateData.Translation.QEulerAngles() - eulerAngles,
                                             arUpdateData.rUpdateData.Translation.QSpeed());
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_UpdateSmallDelta

// @f4 0x142550c60  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:106
class MovementHandlerAgentStorePlannerOutput;

void MovementHandlerAgentStorePlannerOutput_UpdateLargeDelta(MovementHandlerAgentStorePlannerOutput*)
{
}

// @f4 0x142550c70  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:112
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float MovementHandlerAgentStorePlannerOutput_GetDesiredMovementSpeed(Obj* self) { return self->m_value; }

// @f4 0x142550c80  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:118
namespace ns_MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle {
class MovementHandlerAgentStorePlannerOutput;
struct MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Sub {
    void* vtable;
};

struct NiPoint3 {
    uint32_t x;
    uint32_t y;
    float z;
};

extern "C" void MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle(void* self, NiPoint3* arOutEuler)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Sub* sub = *reinterpret_cast<MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Sub**>(base - 0x10);
    void** vtable = *reinterpret_cast<void***>(sub);
    typedef void (*VFunc)(MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle_Sub*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtable[4]);
    // Slot 4 writes all three angles, including the heading at +8.
    __declspec(align(16)) float actorEuler[3];
    func(sub, actorEuler);
    arOutEuler->x = *reinterpret_cast<uint32_t*>(base + 0x10);
    arOutEuler->y = *reinterpret_cast<uint32_t*>(base + 0x14);
    arOutEuler->z = *reinterpret_cast<float*>(base + 0x18) - actorEuler[2];
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle

// @f4 0x142550cd0  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:127
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Cls {
    uint8_t unk00[0x30];
    float f30;
    float f34;
    float f38;
};

extern "C" void MovementHandlerAgentStorePlannerOutput_GetDesiredAngle(Cls* self, Vec3* out)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 0x10);
    void** vtable = *reinterpret_cast<void***>(obj);
    Vec3 tmp;
    reinterpret_cast<void(__fastcall*)(void*, Vec3*)>(vtable[4])(obj, &tmp);
    out->x = self->f30;
    out->y = self->f34;
    out->z = self->f38;
    out->x -= tmp.x;
    out->y -= tmp.y;
    out->z -= tmp.z;
}

// @f4 0x142550d40  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:136
namespace ns_MovementHandlerAgentStorePlannerOutput_SaveGame {
class BSPathingStreamWrite {
public:
    virtual void Entry00();
    virtual void WriteFloat(float value);
};

struct MovementHandlerAgentStorePlannerOutput {
    uint8_t unk00[0x30];
    float State_Translation_EulerAngles_x;
    float State_Translation_EulerAngles_y;
    float State_Translation_EulerAngles_z;
    uint32_t unk3c;
    float State_Translation_fSpeed;
    uint8_t unk44[0xc];
    float State_Angle_x;
    float State_Angle_y;
    float State_Angle_z;
};

void MovementHandlerAgentStorePlannerOutput_SaveGame(const MovementHandlerAgentStorePlannerOutput* self, BSPathingStreamWrite& arStream)
{
    arStream.WriteFloat(self->State_Translation_EulerAngles_x);
    arStream.WriteFloat(self->State_Translation_EulerAngles_y);
    arStream.WriteFloat(self->State_Translation_EulerAngles_z);
    arStream.WriteFloat(self->State_Translation_fSpeed);
    arStream.WriteFloat(self->State_Angle_x);
    arStream.WriteFloat(self->State_Angle_y);
    arStream.WriteFloat(self->State_Angle_z);
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_SaveGame

// @f4 0x142550dd0  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:144
class Stream
{
public:
    virtual void v00();
    virtual void Value(void* value);
};

struct Output
{
    char pad00[0x30];
    float a;            // 0x30
    float b;            // 0x34
    float c;            // 0x38
    char pad3c[4];
    float d;            // 0x40
    char pad44[0x50 - 0x44];
    uint32_t e;         // 0x50
    uint32_t f;         // 0x54
    uint32_t g;         // 0x58

    void MovementHandlerAgentStorePlannerOutput_LoadGame(Stream* stream);
};

void Output::MovementHandlerAgentStorePlannerOutput_LoadGame(Stream* stream)
{
    struct V3 { float x, y, z; } v; float w;
    stream->Value(&v.x);
    stream->Value(&v.y);
    stream->Value(&v.z);
    stream->Value(&w);
    a = v.x; b = v.y; c = v.z; d = w;
    stream->Value(&e);
    stream->Value(&f);
    stream->Value(&g);
}

// @f4 0x142550e80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStorePlannerOutput {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementHandlerAgentStorePlannerOutput;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStorePlannerOutput

// @f4 0x142550ed0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStorePlannerOutput {
class MovementHandlerAgentStorePlannerOutput;


template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_MovementAgent(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_MovementAgent()->factories.BSTScatterTableBase_SetAtImpl_MovementAgent(key, factory);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_MovementHandlerAgentStorePlannerOutput(const BSFixedString& key);
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > StorePlannerOutputFactory;

template <>
StorePlannerOutputFactory* StorePlannerOutputFactory::AutoRegisterFactory_ctor_MovementHandlerAgentStorePlannerOutput(const BSFixedString& aIdentifier)
{
    this->AutoRegisterFactory::AutoRegisterFactory(aIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStorePlannerOutput

// @f4 0x142550f20  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentStorePlannerOutput {

// BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput> // src: PDB 1.10.155
struct AutoRegisterMovementAgentCreator
{
    AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentStorePlannerOutput(const BSFixedString* arIdentifier, unsigned char aucSaveType);

    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterFactory/AutoRegisterMovementAgentCreator specializations.
extern char AutoRegisterFactory_vftable_MovementHandlerAgentStorePlannerOutput[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentStorePlannerOutput[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();                                   // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_MovementAgent(void* table, const BSFixedString* id, AutoRegisterMovementAgentCreator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void MovementAgent_RegisterSaveType(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator::AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentStorePlannerOutput(const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    AutoRegisterMovementAgentCreator* registeredCreator = this;
    this->vftable = &AutoRegisterFactory_vftable_MovementHandlerAgentStorePlannerOutput;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_MovementAgent();
    BSTScatterTableBase_SetAtImpl_MovementAgent(&instance->factories, arIdentifier, &registeredCreator);

    this->vftable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentStorePlannerOutput;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentStorePlannerOutput

// @f4 0x142551040
namespace ns_MovementHandlerAgentStorePlannerOutput_dtor {
// MovementHandlerAgentStorePlannerOutput_dtor: runs IMovementQueryDesiredDeltas_dtor on its part at +0x20, then MovementHandlerAgent_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void IMovementQueryDesiredDeltas_dtor();
};

struct MovementHandlerAgentStorePlannerOutput {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t pMovementState;  // 10
    uint64_t unk18;  // 18
    Inner part;  // 20

    void MovementHandlerAgent_dtor();
    void MovementHandlerAgentStorePlannerOutput_dtor();
};

void MovementHandlerAgentStorePlannerOutput::MovementHandlerAgentStorePlannerOutput_dtor()
{
    part.IMovementQueryDesiredDeltas_dtor();
    MovementHandlerAgent_dtor();
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_dtor

// @f4 0x142551080
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentStorePlannerOutput_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput

// @f4 0x1425510d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput

// @f4 0x142551120
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput

// @f4 0x142551170

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentStorePlannerOutput_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1425511c0
namespace ns_MovementHandlerAgentStorePlannerOutput_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void IMovementQueryDesiredDeltas_dtor(void* ptr);
void MovementHandlerAgent_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementHandlerAgentStorePlannerOutput_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    IMovementQueryDesiredDeltas_dtor(self + 32);
    MovementHandlerAgent_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_scalar_deleting_dtor

// @f4 0x142551230  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentStorePlannerOutput {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentStorePlannerOutput;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementHandlerAgentStorePlannerOutput_ctor(void* memory);  // MovementHandlerAgentStorePlannerOutput's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementHandlerAgentStorePlannerOutput on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
    if (memory) {
        return MovementHandlerAgentStorePlannerOutput_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentStorePlannerOutput

// @f4 0x142551280  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentStorePlannerOutput(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3f480  bscore/bscoremath.h:47
extern float DEG_1_MovementHandlerAgentStorePlannerOutput;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentStorePlannerOutput;

void init_DEG_15_MovementHandlerAgentStorePlannerOutput()
{
	DEG_15_MovementHandlerAgentStorePlannerOutput = real_41700000 * DEG_1_MovementHandlerAgentStorePlannerOutput;
}

// @f4 0x142b3f4a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementHandlerAgentStorePlannerOutput {
extern float DEG_TO_RAD_MovementHandlerAgentStorePlannerOutput;
extern float DEG_1_MovementHandlerAgentStorePlannerOutput;

void init_DEG_1_MovementHandlerAgentStorePlannerOutput()
{
    DEG_1_MovementHandlerAgentStorePlannerOutput = DEG_TO_RAD_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentStorePlannerOutput

// @f4 0x142b3f5e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput {
extern float DEG_15_MovementHandlerAgentStorePlannerOutput;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput = DEG_15_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput

// @f4 0x142b3f600  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStorePlannerOutput {
extern float DEG_1_MovementHandlerAgentStorePlannerOutput;
extern float fSmallAngleS_MovementHandlerAgentStorePlannerOutput;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStorePlannerOutput()
{
    fSmallAngleS_MovementHandlerAgentStorePlannerOutput = DEG_1_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStorePlannerOutput

// @f4 0x142b3f620  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementHandlerAgentStorePlannerOutput;
extern float fSmallAngleSpeedS_MovementHandlerAgentStorePlannerOutput;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStorePlannerOutput()
{
    fSmallAngleSpeedS_MovementHandlerAgentStorePlannerOutput = DEG_1_MovementHandlerAgentStorePlannerOutput;
}

// @f4 0x142c03cc0
namespace ns_atexit_autoRegisterMovementHandlerAgentStorePlannerOutput {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentStorePlannerOutput;

void atexit_autoRegisterMovementHandlerAgentStorePlannerOutput()
{
    autoRegisterMovementHandlerAgentStorePlannerOutput = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentStorePlannerOutput

// @f4 0x142c03cd0
namespace ns_atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentStorePlannerOutput;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentStorePlannerOutput); }
}   // namespace ns_atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString
