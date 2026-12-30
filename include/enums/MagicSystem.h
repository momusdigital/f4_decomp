// MagicSystem
// src: PC_PDB_2019
#pragma once

namespace MagicSystem
{
    enum CastingSource
    {
        LEFT_HAND,
        RIGHT_HAND,
        OTHER,
        INSTANT,
        CASTING_SOURCE_COUNT,
    };

    enum WardState
    {
        WS_NONE,
        WS_ABSORB,
        WS_BREAK,
        WS_COUNT,
    };

    enum Delivery
    {
        SELF,
        TOUCH,
        AIMED,
        TARGET_ACTOR,
        TARGET_LOCATION,
        DELIVERY_COUNT,
    };

    enum CannotCastReason
    {
        NOCAST_OK,
        NOCAST_MAGICKA,
        NOCAST_POWERUSED,
        NOCAST_RANGEDUNDERWATER,
        NOCAST_MULTIPLECAST,
        NOCAST_ITEM_CHARGE,
        NOCAST_CASTWHILESHOUTING,
        NOCAST_SHOUTWHILECASTING,
        NOCAST_SHOUTWHILERECOVERING,
        NOCAST_CUSTOMREASON_START = 0x64,
    };

    enum SoundID
    {
        ESSID_DRAWSHEATHE_LPM,
        ESSID_CHARGE,
        ESSID_READY_LOOP,
        ESSID_RELEASE,
        ESSID_CAST_LOOP,
        ESSID_HIT,
        ESSID_COUNT,
    };

    enum SpellType
    {
        SPELL,
        DISEASE,
        POWER,
        LESSER_POWER,
        ABILITY,
        POISON,
        ENCHANTMENT,
        POTION,
        WORTCRAFT,
        LEVELED_SPELL,
        ADDICTION,
        VOICE_POWER,
        STAFF_ENCHANTMENT,
        SCROLL,
        SPELL_TYPE_COUNT,
    };

    enum CastingType
    {
        CONSTANT_EFFECT,
        FIRE_AND_FORGET,
        CONCENTRATION,
        CASTING_COUNT,
    };
}
