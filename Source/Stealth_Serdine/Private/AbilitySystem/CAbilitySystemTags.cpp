// Fill out your copyright notice in the Description page of Project Settings.


#include "CAbilitySystemTags.h"

UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_STAT_DEAD, "stat.dead", "tag added to the character when they are dead")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_STAT_STUN, "stat.stun", "tag added to the character when they are stunned")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_STAT_GUNJAMMED, "stat.gunJammed", "tag added to the character when their gun is jammed")

//Tags for things like sprinting and crouching
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_CROUCH, "ability.crouch", "tag added to the character whenever they are crouching.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_SPRINT, "ability.sprint", "tag added to the character whenever they are sprinting.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_CRAWL, "ability.crawl", "tag added to the character whenever they are crawling.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_AIM, "ability.aim", "tag added to the character whenever they are aiming.")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_ABILITY_SPRINTCOOLDOWN, "ability.sprintCooldown", "tag added to the character to stop them from using sprint until cooldown.")

//Enemy
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_PERCEPTION_TARGET_CHANGE, "enemy.perception.target.change", "enemy target change")