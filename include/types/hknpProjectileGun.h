// hknpProjectileGun: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpFirstPersonGun.h"

class hkTransformf;
struct hknpBodyId;
struct hknpEvent;
struct hknpEventHandlerInput;
class hknpWorld;

class hknpGunProjectile;
class hknpProjectileGun : public hknpFirstPersonGun
{
public:
    virtual ~hknpProjectileGun();
    virtual void onGunFired(hknpWorld *, const hkTransformf &);
    virtual void onUpdate(float, hknpWorld *, hknpBodyId, const hkTransformf &, bool, bool);
    virtual void destroyAgedProjectiles(float);
    void onContactImpulseEvent(const hknpEventHandlerInput &, const hknpEvent &);
    void clearProjectiles();
    void removeDestroyedProjectiles();
    void updateProjectiles(float);
    void clearHitProjectiles();

    int m_maxProjectiles;   // 0x40
    float m_reloadTime;   // 0x44
    float m_reload;   // 0x48
    __declspec(align(8)) uint8_t m_projectiles[0x10];   // hkArray<hknpGunProjectile *,hkContainerHeapAllocator>, 0x50
    hknpWorld *m_npWorld;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hknpGunProjectile *getFirstActiveProjectile() const;
    void addProjectile(hknpWorld *, hknpGunProjectile *);
};   // 0x68
