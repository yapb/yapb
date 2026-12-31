//
// YaPB, started from PODBot by Count Floyd
// Maintained by YaPB Team <yapb@jeefo.net>
//
// SPDX-License-Identifier: Unlicense
//

#pragma once

// counter-strike team id's (internal for bot)
namespace bot {

enum class Team : int32_t {
  Terrorist = 0,
  CT,
  Spectator,
  Unassigned,
  Invalid = -1,
  Num = Spectator,
};
YSTL_ENABLE_ENUM_ARITHMETIC (Team);

// counter-strike team id's (used by gamedll, for reference)
enum class CSTeam : int32_t {
  Unassigned = 0,
  Terrorist,
  CT,
  Spectator,
  Any = 5,
  Invalid = -1,
};

// personalities defines
enum class Personality : int32_t {
  Normal = 0,
  Rusher,
  Careful,
  Invalid = -1
};

// bot difficulties
enum class Difficulty : int32_t {
  Noob,
  Easy,
  Normal,
  Hard,
  Expert,
  Invalid = -1
};
YSTL_ENABLE_ENUM_ARITHMETIC (Difficulty);

// class-select menu slot, team dependent: T 1=terror 2=leet 3=arctic 4=guerilla 5=militia(cz), CT 1=urban 2=gsg9 3=sas 4=gign 5=spetsnaz(cz)
enum class Skin : int32_t {
  Random = 0, // let the game pick a class

  Terror = 1,
  Leet = 2,
  Arctic = 3,
  Guerilla = 4,
  Militia = 5,

  Urban = 1,
  Gsg9 = 2,
  Sas = 3,
  Gign = 4,
  Spetsnaz = 5,
};
YSTL_ENABLE_ENUM_ARITHMETIC (Skin);

constexpr auto kInfiniteDistance = 9999999.0f;
constexpr auto kInvalidLightLevel = kInfiniteDistance;
constexpr float kPlayerJumpTakeoff = 268.0f; // engine jump takeoff speed, ~45u height at 800 gravity

// minimal configuration file version accepted by the bot (older configs are rejected before parsing)
constexpr auto kMinimalConfigVersionMajor = 4;
constexpr auto kMinimalConfigVersionMinor = 7;
constexpr auto kBotThinkInterval = 1.0f / 40.0f;
constexpr auto kBotFullThinkInterval = 1.0f / 10.0f;
constexpr auto kGrenadeCheckTime = 0.6f;
constexpr auto kSprayDistance = 272.0f;
constexpr auto kSprayDistanceX2 = kSprayDistance * 2;
constexpr auto kMaxChatterRepeatInterval = 99.0f;
constexpr auto kGrenadeDamageRadius = 385.0f;
constexpr auto kViewFrameUpdate = 1.0f / 25.0f;
constexpr auto kMinMovedDistance = ystl::sqrf (2.0f);
constexpr auto kStuckMaxDuration = 0.75f;
constexpr auto kStuckLatchDuration = 0.5f;
constexpr auto kStuckSpeedThreshold = 60.0f; // rolling speed under this while wanting to move counts as stuck
constexpr auto kStuckUnstuckDistance = 75.0f; // crawl this far from the stuck spot to clear the state
constexpr auto kStuckLandGrace = 0.35f; // after landing, ground speed rebuilds before stuck checks resume
constexpr auto kStuckProgressSpeed = 120.0f; // speed toward the destination that counts as escaped
constexpr auto kStuckProgressClearance = 48.0f; // open space ahead needed before an escape counts
constexpr auto kStrafeHoldMax = 1.5f; // longest a strafe escape is held past its probe while the way ahead stays blocked
constexpr auto kStrafeKeepTime = 2.0f; // re-stuck within this time keeps the previous strafe side
constexpr auto kStrafeKeepRadius = 96.0f; // re-stuck within this distance keeps the previous strafe side
constexpr auto kPredictMinCos = 0.2588f; // cos 75: predicted spots stay on the side the enemy was last seen
constexpr auto kFailedLinkMemory = 10.0f; // a link failing again within this time is blocked instead of detoured
constexpr auto kDetourRadius = 256.0f; // farthest side node a detour may pick
constexpr auto kBreakableShootWindow = 3.5f; // a breakable that loses no health in this window counts as unbreakable
constexpr auto kLadderJumpOffWeight = 100; // a climber stuck on a ladder jumps off before anything else
constexpr auto kLadderApproachRange = 64.0f; // flat run-up to the ladder entry walked at reduced speed
constexpr auto kLadderClimbRise = 16.0f; // a ladder target further up or down than this is a climb, closer is stepping off
constexpr auto kLadderLineUpStandoff = 24.0f; // line up with the rungs this far in front of the face, short of touching it
constexpr auto kLadderLineUpSlack = 4.0f; // off the rung line by less than this, walk straight in
constexpr auto kLadderCrouchExit = 36.0f; // on a ladder, duck only when a crouch node is within this height
constexpr auto kBreakableNearAim = 96.0f; // within this range the bot aims at the breakable's near face, not its centre
constexpr auto kAvoidStallTime = 0.4f; // pinned under avoidance this long, terrain probing takes over
constexpr auto kAvoidQueueTimeout = 2.0f; // queued behind a hindrance in a choke this long, back out
constexpr auto kAvoidYieldTime = 0.5f; // back out window once a queued bot yields
constexpr auto kCopyGoalRepath = 1.0f; // minimum gap between goal-copy repaths while stuck with a hindrance
constexpr auto kAimDriftYawDeg = 2.0f; // idle view drift, yaw amplitude in degrees
constexpr auto kAimDriftPitchDeg = 2.0f; // idle view drift, pitch amplitude in degrees
constexpr auto kAimDriftYawRate = 33.0f; // idle yaw drift speed, degrees per second
constexpr auto kAimDriftPitchRate = 13.0f; // idle pitch drift speed, degrees per second
constexpr auto kInfiniteDistanceLong = static_cast<int> (kInfiniteDistance);
constexpr auto kMaxWeapons = 32;
constexpr auto kNumWeapons = 26;
constexpr auto kNumCollisionResponses = 4;
constexpr auto kGameMaxPlayers = 32;
constexpr auto kInvalidNodeIndex = -1;
constexpr auto kConfigExtension = "cfg";
constexpr auto kBombHearDistance = 1536.0f;
constexpr auto kBombPanicHearDistance = 2048.0f;
constexpr auto kBombSiteGoalRadius = 1024.0f; // goals this close to a checked one belong to the same site
constexpr auto kHostageStragglerDistance = 1500.0f; // wait for a trailed hostage up to this far

} // namespace bot
