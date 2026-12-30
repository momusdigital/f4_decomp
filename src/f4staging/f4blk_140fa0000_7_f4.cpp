// src/f4staging/f4blk_140fa0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x140fa7a20
namespace f4m_140fa7a20 {
struct NiUpdateData;
class Actor;
class Explosion;
class bhkNPCollisionObject;

// src: modding community (form header and non-player actor form type)
enum class FormType : uint8_t {
    Actor = 0x41
};

class TESForm {
public:
    virtual ~TESForm();

    const void* sourceFiles;
    uint32_t formFlags;
    enum {
        DeletedShift = 5,
        InitiallyDisabledShift = 11
    };
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: RTTI (base class), modding community (packed handle reference count)
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff)
            return;

        DeleteThis();
    }
};

// src: RTTI (primary form and handle bases), PC_PDB_2019 (Get3D)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // The other virtuals in this partial declaration are identified by slot.
    virtual void ReferenceVirtual001();
    virtual void ReferenceVirtual002();
    virtual void ReferenceVirtual003();
    virtual void ReferenceVirtual004();
    virtual void ReferenceVirtual005();
    virtual void ReferenceVirtual006();
    virtual void ReferenceVirtual007();
    virtual void ReferenceVirtual008();
    virtual void ReferenceVirtual009();
    virtual void ReferenceVirtual010();
    virtual void ReferenceVirtual011();
    virtual void ReferenceVirtual012();
    virtual void ReferenceVirtual013();
    virtual void ReferenceVirtual014();
    virtual void ReferenceVirtual015();
    virtual void ReferenceVirtual016();
    virtual void ReferenceVirtual017();
    virtual void ReferenceVirtual018();
    virtual void ReferenceVirtual019();
    virtual void ReferenceVirtual020();
    virtual void ReferenceVirtual021();
    virtual void ReferenceVirtual022();
    virtual void ReferenceVirtual023();
    virtual void ReferenceVirtual024();
    virtual void ReferenceVirtual025();
    virtual void ReferenceVirtual026();
    virtual void ReferenceVirtual027();
    virtual void ReferenceVirtual028();
    virtual void ReferenceVirtual029();
    virtual void ReferenceVirtual030();
    virtual void ReferenceVirtual031();
    virtual void ReferenceVirtual032();
    virtual void ReferenceVirtual033();
    virtual void ReferenceVirtual034();
    virtual void ReferenceVirtual035();
    virtual void ReferenceVirtual036();
    virtual void ReferenceVirtual037();
    virtual void ReferenceVirtual038();
    virtual void ReferenceVirtual039();
    virtual void ReferenceVirtual040();
    virtual void ReferenceVirtual041();
    virtual void ReferenceVirtual042();
    virtual void ReferenceVirtual043();
    virtual void ReferenceVirtual044();
    virtual void ReferenceVirtual045();
    virtual void ReferenceVirtual046();
    virtual void ReferenceVirtual047();
    virtual void ReferenceVirtual048();
    virtual void ReferenceVirtual049();
    virtual void ReferenceVirtual050();
    virtual void ReferenceVirtual051();
    virtual void ReferenceVirtual052();
    virtual void ReferenceVirtual053();
    virtual void ReferenceVirtual054();
    virtual void ReferenceVirtual055();
    virtual void ReferenceVirtual056();
    virtual void ReferenceVirtual057();
    virtual void ReferenceVirtual058();
    virtual void ReferenceVirtual059();
    virtual void ReferenceVirtual060();
    virtual void ReferenceVirtual061();
    virtual void ReferenceVirtual062();
    virtual void ReferenceVirtual063();
    virtual void ReferenceVirtual064();
    virtual void ReferenceVirtual065();
    virtual void ReferenceVirtual066();
    virtual void ReferenceVirtual067();
    virtual void ReferenceVirtual068();
    virtual void ReferenceVirtual069();
    virtual void ReferenceVirtual070();
    virtual void ReferenceVirtual071();
    virtual void ReferenceVirtual072();
    virtual void ReferenceVirtual073();
    virtual void ReferenceVirtual074();
    virtual void ReferenceVirtual075();
    virtual void ReferenceVirtual076();
    virtual void ReferenceVirtual077();
    virtual void ReferenceVirtual078();
    virtual void ReferenceVirtual079();
    virtual void ReferenceVirtual080();
    virtual void ReferenceVirtual081();
    virtual void ReferenceVirtual082();
    virtual void ReferenceVirtual083();
    virtual void ReferenceVirtual084();
    virtual void ReferenceVirtual085();
    virtual void ReferenceVirtual086();
    virtual void ReferenceVirtual087();
    virtual void ReferenceVirtual088();
    virtual void ReferenceVirtual089();
    virtual void ReferenceVirtual090();
    virtual void ReferenceVirtual091();
    virtual void ReferenceVirtual092();
    virtual void ReferenceVirtual093();
    virtual void ReferenceVirtual094();
    virtual void ReferenceVirtual095();
    virtual void ReferenceVirtual096();
    virtual void ReferenceVirtual097();
    virtual void ReferenceVirtual098();
    virtual void ReferenceVirtual099();
    virtual void ReferenceVirtual100();
    virtual void ReferenceVirtual101();
    virtual void ReferenceVirtual102();
    virtual void ReferenceVirtual103();
    virtual void ReferenceVirtual104();
    virtual void ReferenceVirtual105();
    virtual void ReferenceVirtual106();
    virtual void ReferenceVirtual107();
    virtual void ReferenceVirtual108();
    virtual void ReferenceVirtual109();
    virtual void ReferenceVirtual110();
    virtual void ReferenceVirtual111();
    virtual void ReferenceVirtual112();
    virtual void ReferenceVirtual113();
    virtual void ReferenceVirtual114();
    virtual void ReferenceVirtual115();
    virtual void ReferenceVirtual116();
    virtual void ReferenceVirtual117();
    virtual void ReferenceVirtual118();
    virtual void ReferenceVirtual119();
    virtual void ReferenceVirtual120();
    virtual void ReferenceVirtual121();
    virtual void ReferenceVirtual122();
    virtual void ReferenceVirtual123();
    virtual void ReferenceVirtual124();
    virtual void ReferenceVirtual125();
    virtual void ReferenceVirtual126();
    virtual void ReferenceVirtual127();
    virtual void ReferenceVirtual128();
    virtual void ReferenceVirtual129();
    virtual void ReferenceVirtual130();
    virtual void ReferenceVirtual131();
    virtual void ReferenceVirtual132();
    virtual void ReferenceVirtual133();
    virtual void ReferenceVirtual134();
    virtual void ReferenceVirtual135();
    virtual void ReferenceVirtual136();
    virtual void ReferenceVirtual137();
    virtual void ReferenceVirtual138();
    virtual void ReferenceVirtual139();
    virtual NiAVObject* Get3D() const;

protected:
    // The unresolved members are identified by their offsets.
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
};

// src: RTTI
class Actor : public TESObjectREFR {};

// src: reasoned name (handle resolver's owning output)
struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : object(nullptr) {}

    TESObjectREFR* object;
};

// src: reasoned name (handle resolver)
bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& result);

// src: reasoned name (typed reference handle)
struct ObjectRefHandle {
    uint32_t value;

    bool Resolve(SmartPtr_14000ac90& result) const
    {
        return ResolveHandle_14000ac90(&value, result);
    }

    bool HasValue() const
    {
        return value != 0;
    }
};

// src: reasoned name (owns the reference acquired by handle resolution)
class ShooterReference {
public:
    explicit ShooterReference(ObjectRefHandle handle)
    {
        SmartPtr_14000ac90 resolved;
        handle.Resolve(resolved);
        object = resolved.object;
    }

    ~ShooterReference()
    {
        if (object)
            object->DecRefCount();
    }

    TESObjectREFR* Get() const { return object; }

private:
    ShooterReference(const ShooterReference&);
    ShooterReference& operator=(const ShooterReference&);

    TESObjectREFR* object;
};

// src: modding community (Havok shape header)
class hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
};

// src: RTTI
class hknpSphereShape : public hknpShape {};

// src: PC_PDB_2019 (methods), reasoned names (projectile state)
class Projectile : public TESObjectREFR {
public:
    void Kill();
    void GetDesiredTargetWorldLoc(Actor* shooter, NiPoint3& loc);
    void AimAtPoint(const NiPoint3& loc);
    void Move(float delta);

protected:
    void Sync3DWithReference(bool force, bool moved, NiAVObject* object);
    Explosion* CheckExplosion(float delta);

    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    bhkNPCollisionObject* collisionObject;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    ObjectRefHandle shooter;
    ObjectRefHandle desiredTarget;

    ObjectRefHandle GetShooter() const
    {
        return shooter;
    }

    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;
    uint64_t unknown210;
    uint64_t unknown218;
    float range;
    float speedMult;
    uint32_t unknown228;
    uint32_t unknown22C;
    uint32_t unknown230;
    uint32_t unknown234;
    uint32_t unknown238;
    uint32_t unknown23C;
    uint32_t unknown240;
    uint32_t unknown244;
    uint32_t unknown248;
    uint32_t unknown24C;
    uint32_t unknown250;
    float distanceMoved;
    uint64_t unknown258;
    uint64_t unknown260;
    uint64_t unknown268;
};

// src: PC_PDB_2019 0x140fa7a20
class ConeProjectile : public Projectile {
public:
    virtual void UpdateImpl(float afDelta);

private:
    void CheckEnvironment(float afDelta);

    enum class ImpactResult : uint32_t;
    ImpactResult eImpactResult;
    float fEnvironmentTimer;
    float fConeAngleTangent;
    float fInitialCollisionSphereRadius;
    NiPoint3 Origin;
    hkRefPtr<hknpSphereShape> spCollisionShape;
};

// src: PC_PDB_2019 (fBS2HkScaleSC)
extern const float DAT_145ad6c58;

// src: PC_PDB_2019 0x140fa7a20
void ConeProjectile::UpdateImpl(float afDelta)
{
    if (!(range >= distanceMoved))
        Kill();

    const uint32_t flags = formFlags;
    // Q14: Read each flag as the low bit of its shifted byte.
    if ((static_cast<uint8_t>(flags >> DeletedShift) & 1) ||
        (static_cast<uint8_t>(flags >> InitiallyDisabledShift) & 1))
        return;

    bool stopped = speedMult <= 0.0f;
    Actor* shooterActor = nullptr;
    const ShooterReference spshooter(GetShooter());

    TESObjectREFR* shooterRef = spshooter.Get();
    if (shooterRef && shooterRef->formType == FormType::Actor)
        shooterActor = static_cast<Actor*>(shooterRef);

    NiPoint3 loc;
    if (desiredTarget.HasValue() && shooterActor) {
        GetDesiredTargetWorldLoc(shooterActor, loc);
        AimAtPoint(loc);
    }

    if (!stopped) {
        Move(afDelta);
        if (collisionObject && distanceMoved > 0.0f) {
            const float radius = distanceMoved * fConeAngleTangent + fInitialCollisionSphereRadius;
            spCollisionShape->m_convexRadius = radius * DAT_145ad6c58;
        }
    }

    NiAVObject* scene = Get3D();
    Sync3DWithReference(false, !stopped, nullptr);
    if (scene)
        scene->UpdateWorldData(nullptr);

    CheckExplosion(afDelta);
    CheckEnvironment(afDelta);

    if (!(range >= distanceMoved)) {
        if (scene)
            scene->SetAppCulled(true);
        Kill();
    }
}
}   // namespace f4m_140fa7a20
