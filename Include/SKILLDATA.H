/****************************************************************************/
/*    FILE:  SKILLDATA.H      (included by SKILLS.C only)                   */
/****************************************************************************/
/* { name, description, branch, tier, column, ranks (0 = no limit),
     { effect, for each rank } }
   A skill's place in the table is how it is saved: add only at the end. */

static const char *G_warriorBranches[SKILL_BRANCHES] = {
    "Fury", "Guard", "Campaign"
} ;

#define FURY        0
#define GUARD       1
#define CAMPAIGN    2

static const T_skill G_warriorSkills[] = {
    /* Fury */
    { "Brutality", "+3% melee damage", FURY, 0, 0, 10,
        { { SKILL_MELEE_DAMAGE, 3 } } },
    { "Quick Hands", "+3% attack speed", FURY, 0, 2, 5,
        { { SKILL_ATTACK_SPEED, 3 } } },
    { "Keen Edge", "+2% critical hit chance", FURY, 1, 0, 5,
        { { SKILL_CRITICAL_CHANCE, 2 } } },
    { "First Strike", "+6% damage to unhurt foes", FURY, 1, 1, 5,
        { { SKILL_OPENING_DAMAGE, 6 } } },
    { "Bloodthirst", "Each blow heals 0.4% of your health", FURY, 1, 2, 5,
        { { SKILL_LIFE_ON_HIT, 4 } } },
    { "Savagery", "+15% critical hit damage", FURY, 2, 0, 5,
        { { SKILL_CRITICAL_DAMAGE, 15 } } },
    { "Executioner", "+8% damage to foes below 35% health", FURY, 2, 1, 5,
        { { SKILL_FINISHING_DAMAGE, 8 } } },
    { "Might", "+1% melee damage, without limit", FURY, 2, 2, 0,
        { { SKILL_MELEE_DAMAGE, 1 } } },
    { "Rampage", "Each kill heals 2% of your health", FURY, 3, 0, 5,
        { { SKILL_LIFE_ON_KILL, 20 } } },
    { "Frenzy", "+4% attack speed", FURY, 3, 2, 3,
        { { SKILL_ATTACK_SPEED, 4 } } },
    { "Butcher", "+25% melee damage, criticals heal 2%", FURY, 4, 1, 1,
        { { SKILL_MELEE_DAMAGE, 25 }, { SKILL_LIFE_ON_CRITICAL, 20 } } },

    /* Guard */
    { "Vigor", "+3% maximum health", GUARD, 0, 0, 10,
        { { SKILL_MAX_HEALTH, 3 } } },
    { "Thick Skin", "-2% damage taken", GUARD, 0, 2, 5,
        { { SKILL_DAMAGE_REDUCTION, 2 } } },
    { "Recovery", "+15% health regeneration", GUARD, 1, 0, 5,
        { { SKILL_HEALTH_REGEN, 15 } } },
    { "Warding", "-4% fire, acid, shock, poison", GUARD, 1, 1, 5,
        { { SKILL_ELEMENT_REDUCTION, 4 } } },
    { "Hardened", "+2 armor", GUARD, 1, 2, 5,
        { { SKILL_ARMOR, 2 } } },
    { "Evasion", "+2% chance to dodge a blow", GUARD, 2, 0, 5,
        { { SKILL_DODGE, 2 } } },
    { "Sure Footing", "Survive falls 20% harder", GUARD, 2, 1, 3,
        { { SKILL_FALL, 20 } } },
    { "Fortitude", "+1% maximum health, without limit", GUARD, 2, 2, 0,
        { { SKILL_MAX_HEALTH, 1 } } },
    { "Last Stand", "-5% damage taken below 30% health", GUARD, 3, 0, 5,
        { { SKILL_WOUNDED_REDUCTION, 5 } } },
    { "Bulwark", "-3% damage taken", GUARD, 3, 2, 3,
        { { SKILL_DAMAGE_REDUCTION, 3 } } },
    { "Unbreakable", "Once a mission, survive a killing blow", GUARD, 4, 1, 1,
        { { SKILL_UNBREAKABLE, 1 } } },

    /* Campaign */
    { "Pack Mule", "+10% load you can carry", CAMPAIGN, 0, 0, 5,
        { { SKILL_MAX_LOAD, 10 } } },
    { "Stride", "+3% movement speed", CAMPAIGN, 0, 2, 5,
        { { SKILL_MOVEMENT, 3 } } },
    { "Veteran", "+2% experience", CAMPAIGN, 1, 0, 10,
        { { SKILL_EXPERIENCE, 2 } } },
    { "Leap", "+8% jump", CAMPAIGN, 1, 1, 3,
        { { SKILL_JUMP, 8 } } },
    { "Rations", "25% less food and water used", CAMPAIGN, 1, 2, 3,
        { { SKILL_RATIONS, 25 } } },
    { "Scavenger", "+10% chance of Torment objects", CAMPAIGN, 2, 0, 5,
        { { SKILL_LOOT, 10 } } },
    { "Haggler", "Pay 3% less when buying in the store", CAMPAIGN, 2, 1, 5,
        { { SKILL_PRICES, 3 } } },
    { "Endurance", "+2% health and mana regen, no limit", CAMPAIGN, 2, 2, 0,
        { { SKILL_HEALTH_REGEN, 2 }, { SKILL_MANA_REGEN, 2 } } },
    { "Battle Lore", "+8% maximum mana and mana regen", CAMPAIGN, 3, 0, 5,
        { { SKILL_MAX_MANA, 8 }, { SKILL_MANA_REGEN, 8 } } },
    { "Weapon Lore", "+4% melee damage", CAMPAIGN, 3, 2, 5,
        { { SKILL_MELEE_DAMAGE, 4 } } },
    { "Legend", "+10% damage, health and experience", CAMPAIGN, 4, 1, 1,
        { { SKILL_MELEE_DAMAGE, 10 }, { SKILL_MAX_HEALTH, 10 },
          { SKILL_EXPERIENCE, 10 } } },
} ;

/****************************************************************************/
/*    END OF FILE:  SKILLDATA.H                                             */
/****************************************************************************/
