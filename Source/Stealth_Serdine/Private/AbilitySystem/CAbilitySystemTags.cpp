// Fill out your copyright notice in the Description page of Project Settings.


#include "CAbilitySystemTags.h"

UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_STAT_DEAD, "stat.dead", "tag added to the character when they are dead")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_STAT_STUN, "stat.stun", "tag added to the character when they are stunned")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_STAT_GUNJAMMED, "stat.gunJammed", "tag added to the character when their gun is jammed")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_STAT_DODAMAGE, "stat.doDamage", "tag added to the character so they do damage")

//Tags for things like sprinting and crouching
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_CROUCH, "ability.crouch", "tag added to the character whenever they are crouching.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_SPRINT, "ability.sprint", "tag added to the character whenever they are sprinting.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_CRAWL, "ability.crawl", "tag added to the character whenever they are crawling.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_AIM_THROW, "ability.aim.throw", "tag added to the character whenever they are aiming with a melee weapon.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_AIM_GUN, "ability.aim.gun", "tag added to the character whenever they are aiming with a range weapon.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_SPRINTCOOLDOWN, "ability.sprintCooldown", "tag added to the character to stop them from using sprint until cooldown.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_SHOOTCOOLDOWN, "ability.shootCooldown", "tag added to the character to stop them from using sprint until cooldown.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_BASICATTACK, "ability.basicAttack", "tag added for use with the basic melee attack.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_WEAPONHELDTYPE_MELEE, "ability.weaponType.melee", "tag added to character to identify if they are holding a melee weapon.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_WEAPONHELDTYPE_RANGE, "ability.weaponType.range", "tag added to character to identify if they are holding a range weapon.")

//Enemy
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_PERCEPTION_TARGET_CHANGE, "enemy.perception.target.change", "enemy target change")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ENEMY_ATTACK, "enemy.attack", "enemy attack")