---
id: blueprints-fx-index
description: "Pickups, explosion and heal visuals, damage numbers: effects and collectibles."
parent: blueprints-index
kind: note
---
# Blueprints — fx

Pickups, explosion and heal visuals, damage numbers: effects and collectibles.

## Children
- [[bp-pickup-heal]] — BP_PickupHeal, the red heal pickup.
- [[bp-pickup-ore]] — BP_PickupOre, the cyan ore pickup.
- [[bp-pickup-aurelite]] — BP_PickupAurelite, the golden meta ore pickup, its materials, trail and icon.
- [[bp-pickup-xp]] — BP_PickupXP, the cyan XP pickup.
- [[bp-pickup-rare-ore-shard]] — BP_PickupRareOreShard, the emerald rare ore shard pickup.
- [[bp-pickup-sparkle]] — BP_PickupSparkle, the legacy XP collect sparkle, deleted in task-560 (history).
- [[bp-deposit-crystal-material]] — M_DepositCrystalGlow, the lit and rim-lit crystal material of the Duskite and heal deposits.
- [[bp-blob-shadow-material]] — M_BlobShadow and MI_BlobShadow, the unlit radial fake shadow disc under robots, miner and drone.
- [[bp-aim-laser-material]] — M_AimLaser, the translucent unlit aim laser material of the miner (core, glow, tip fade).
- [[bp-ground-aim-zone-material]] — M_GroundAimZone, the unlit translucent strip and ring material of the ground aim zone.
- [[bp-explosion-fx]] — BP_ExplosionFX, the explosion visual.
- [[bp-explosion-fx-barrel]] — BP_ExplosionFX_Barrel, the barrel explosion visual (burst and ring).
- [[bp-explosion-shockwave]] — M_ExplosionShockwave and its orange instance, the explosion ground ring decal.
- [[bp-heal-ring]] — BP_HealRing, the green ring on heal.
- [[bp-damage-numbers]] — NS_DamageNumbers, M_DamageNumber and the digit atlas, the floating damage numbers.
- [[bp-robot-death-puff]] — NS_RobotDeathPuff and the M_CartoonBlast materials, the cartoon robot death flash.
- [[bp-heavy-death-puff]] — NS_HeavyDeathPuff, the same flash 3x larger for the heavy.
- [[bp-kamikaze-death-puff]] — NS_KamikazeDeathPuff, the former warm puff kept for the kamikaze death.
- [[bp-robot-debris]] — NS_RobotDebris, the robot debris pieces.
- [[bp-shield-debris]] — NS_ShieldDebris, the five shield pieces thrown when the shield breaks.
- [[bp-barrel-explosion]] — NS_BarrelExplosion and M_BarrelExplosionSprite, the explosion Niagara burst.
- [[bp-dig-impact]] — NS_DigImpact and M_DigChip, the drone laser impact sparks, chips and dust.
- [[bp-dig-debris]] — NS_DigDebris, the one-shot burst of block-coloured debris when the drone breaks a block.
- [[bp-explosion-wall-debris]] — NS_ExplosionWallDebris, the one-shot burst of at most 60 block-coloured sprites thrown away from an explosion centre.
- [[bp-drone-thruster]] — NS_DroneThruster and M_DroneThruster, the drone engine exhaust driven by User.Speed.
- [[bp-shooter-charge]] — NS_ShooterCharge, the red charge-up glow and inward sparks at the shooter cannon tip.
- [[bp-heavy-slam-impact]] — NS_HeavySlamImpact, the one-shot dust ring (User.Radius) and rock chips of the heavy slam.
- [[bp-console-hack-complete]] — NS_ConsoleHackComplete, the one-shot green ring and white-gold sparks at the console hack complete.
- [[bp-bonus-chest-open]] — NS_BonusChestOpen, the one-shot yellow turning rays and floating sparks at the bonus chest lid opening.
- [[bp-extractor-rotor-wash]] — NS_ExtractorRotorWash, the rotor-wash swirls and cartoon ground blast under the four extractor rotors, driven by User.Intensity and User.HeightAboveFloor.
- [[bp-extractor-ground-wind]] — NS_ExtractorGroundWind and M_ExtractorGroundWind, the textured beige ground wind puffs, streaks and dots under the extractor.
- [[extractor-blast-references]] — the five cartoon ground wind references of the extractor ground blast and the one it follows.
- [[bp-muzzle-flash]] — NS_MuzzleFlash (green, rifle and turrets), NS_MuzzleFlashShotgun (white-gold) and their materials, the stylised flash per shot.
- [[bp-level-up-burst]] — NS_LevelUpText and NS_LevelUpWave, the gold level-up text and floor wave.
- [[bp-shot-impact-spark]] — NS_ShotImpactSpark, the former impact spark, no longer played by any shot Blueprint (NS_ShotImpactSparkGreen deleted in task-560).
- [[bp-shot-impact-burst]] — NS_ShotImpactBurstGreen, GreenSmall and White, the flat cartoon burst where a player shot hits a robot or a block.
- [[bp-player-laser-shot-material]] — M_PlayerLaserShot, the unlit green material of the rifle and turret shots.
- [[bp-player-shot-trail-material]] — M_PlayerShotTrail and the TrailMesh plane, the green tapering trail behind rifle and turret bullets.

## Relations
- [[blueprints-index]] — parent index.
