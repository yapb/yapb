//
// YaPB, started from PODBot by Count Floyd
// Maintained by YaPB Team <yapb@jeefo.net>
//
// SPDX-License-Identifier: Unlicense
//

#pragma once

// line draw
namespace bot {

enum class DrawLineType : int32_t {
  Simple,
  Arrow,
  Num
};

// variable type
enum class Var : int32_t {
  Normal = 0,
  ReadOnly,
  Password,
  NoServer,
  GameRef,
  Xash3D // registrable only on xash3d engine
};

// supported cs's
enum class GameFlags : int32_t {
  None = 0,
  Modern = ystl::bit (0), // counter-strike 1.6 and above
  Xash3D = ystl::bit (1), // counter-strike 1.6 under the xash engine (additional flag)
  ConditionZero = ystl::bit (2), // counter-strike: condition zero
  Legacy = ystl::bit (3), // counter-strike 1.3-1.5 with/without steam
  Mobility = ystl::bit (4), // additional flag that bot is running on android (additional flag)
  ReHLDS = ystl::bit (5), // server engine is rehlds (SV_DropClient available)
  Metamod = ystl::bit (6), // game running under meta\mod
  CSDM = ystl::bit (7), // csdm mod currently in use
  FreeForAll = ystl::bit (8), // csdm mod with ffa mode
  ReGameDLL = ystl::bit (9), // server dll is a regamedll
  HasFakePings = ystl::bit (10), // on that game version we can fake bots pings
  HasBotVoice = ystl::bit (11), // on that game version we can use chatter
  AnniversaryHL25 = ystl::bit (12), // half-life 25th anniversary engine
  Xash3DLegacy = ystl::bit (13), // old xash3d-branch
  ZombieMod = ystl::bit (14), // zombie mod is active
  HasStudioModels = ystl::bit (15), // game supports studio models, so we can use hitbox-based aiming
  GoldClient = ystl::bit (16), // game is custom-built goldclient engine
  Spark = ystl::bit (17) // spark engine (spark_engine marker)
};
YSTL_ENABLE_ENUM_FLAGS (GameFlags);

// defines map type
enum class MapFlags : int32_t {
  None = 0,
  Assassination = ystl::bit (0),
  HostageRescue = ystl::bit (1),
  Demolition = ystl::bit (2),
  Escape = ystl::bit (3),
  KnifeArena = ystl::bit (4),
  FightYard = ystl::bit (5),
  GrenadeWar = ystl::bit (6),
  HasDoors = ystl::bit (10), // additional flags
  HasButtons = ystl::bit (11) // map has buttons
};
YSTL_ENABLE_ENUM_FLAGS (MapFlags);

// recursive entity search
enum class EntitySearchResult : int32_t {
  Continue,
  Break
};

// player body parts
enum class PlayerPart : int32_t {
  Invalid = -1,
  Head = 1,
  Chest,
  Stomach,
  LeftArm,
  RightArm,
  LeftLeg,
  RightLeg,
  Feet // custom!
};

// entity prototype
using EntityProto = void (*) (entvars_t *);

class Bot;

// per-bot input buttons, mirrored into entvars_t::button.
// every write goes through here; an untimed press lasts one frame, a timed one lasts seconds
class InputButtons final {
public:
  static constexpr int32_t kMaxBits = 32;

private:
  int32_t *bits_ = nullptr; // points at entvars_t::button
  ystl::CountdownTimer holds_[kMaxBits]; // per bit release timer, not started means untimed

private:
  void PressMask (int32_t mask, float seconds);
  void ReleaseMask (int32_t mask);

  bool Held (int32_t mask) const {
    return bits_ != nullptr && (*bits_ & mask) != 0;
  }

public:
  // binds the mirror field the buttons are written into
  void Bind (int32_t *bits) {
    bits_ = bits;
  }

  int32_t Bits () const {
    return bits_ != nullptr ? *bits_ : 0;
  }

  // turns the bot movement intent into input buttons
  void Translate (Bot &bot);

  // movement; seconds > 0 makes the button release itself after that time
  void PressForward (float seconds = 0.0f) {
    PressMask (IN_FORWARD, seconds);
  }
  void PressBack (float seconds = 0.0f) {
    PressMask (IN_BACK, seconds);
  }
  void PressMoveLeft (float seconds = 0.0f) {
    PressMask (IN_MOVELEFT, seconds);
  }
  void PressMoveRight (float seconds = 0.0f) {
    PressMask (IN_MOVERIGHT, seconds);
  }
  void ReleaseStrafe () {
    ReleaseMask (IN_MOVELEFT | IN_MOVERIGHT);
  }
  void ReleaseMove () {
    ReleaseMask (IN_FORWARD | IN_BACK | IN_MOVELEFT | IN_MOVERIGHT);
  }

  bool IsMovingForward () const {
    return Held (IN_FORWARD);
  }
  bool IsMovingBack () const {
    return Held (IN_BACK);
  }
  bool IsMovingForwardBack () const {
    return Held (IN_FORWARD | IN_BACK);
  }
  bool IsStrafing () const {
    return Held (IN_MOVELEFT | IN_MOVERIGHT);
  }

  // actions
  void PressDuck (float seconds = 0.0f) {
    PressMask (IN_DUCK, seconds);
  }
  void ReleaseDuck () {
    ReleaseMask (IN_DUCK);
  }
  bool IsDucking () const {
    return Held (IN_DUCK);
  }

  void PressJump (float seconds = 0.0f) {
    PressMask (IN_JUMP, seconds);
  }
  void ReleaseJump () {
    ReleaseMask (IN_JUMP);
  }
  bool IsJumping () const {
    return Held (IN_JUMP);
  }

  void PressAttack (float seconds = 0.0f) {
    PressMask (IN_ATTACK, seconds);
  }
  void ReleaseAttack () {
    ReleaseMask (IN_ATTACK);
  }
  bool IsAttacking () const {
    return Held (IN_ATTACK);
  }

  void PressAttack2 (float seconds = 0.0f) {
    PressMask (IN_ATTACK2, seconds);
  }
  void ReleaseAttack2 () {
    ReleaseMask (IN_ATTACK2);
  }
  bool IsAttacking2 () const {
    return Held (IN_ATTACK2);
  }

  void PressReload (float seconds = 0.0f) {
    PressMask (IN_RELOAD, seconds);
  }
  bool IsReloading () const {
    return Held (IN_RELOAD);
  }

  void PressUse (float seconds = 0.0f) {
    PressMask (IN_USE, seconds);
  }

  void ReleaseAll ();

  // drops expired timed holds, then clears untimed presses left from the last frame
  void BeginFrame ();
};

// work around missing precache string allocation on original hlds
class EngineWrap final {
public:
  EngineWrap () = default;
  ~EngineWrap () = default;

private:
  const char *AllocStr (const char *str) const {
    return string_t::from (engfuncs.pfnAllocString (str));
  }

public:
  int32_t PrecacheModel (const char *model) const {
    return engfuncs.pfnPrecacheModel (AllocStr (model));
  }

  int32_t PrecacheSound (const char *sound) const {
    return engfuncs.pfnPrecacheSound (AllocStr (sound));
  }

  void SetModel (edict_t *ent, const char *model) {
    engfuncs.pfnSetModel (ent, AllocStr (model));
  }
};

// player model part info enumerator
class PlayerHitboxEnumerator final {
public:
  struct Info {
    float updated {};
    ystl::Vector head {};
    ystl::Vector stomach {};
    ystl::Vector feet {};
    ystl::Vector right {};
    ystl::Vector left {};
  } parts_[kGameMaxPlayers] {};

public:
  // get's the enemy part based on bone info
  ystl::Vector Get (edict_t *ent, PlayerPart part, float update_timestamp);

  // update bones positions for given player
  void Update (edict_t *ent);

  // reset all the poisitons
  void Reset ();
};

// fake client command state kept in one buffer with tokens into it
struct Command final {
  static constexpr size_t kMaxArgs = 80; // same argument limit as the engine
  static constexpr size_t kBufferSize = ystl::Strings::StaticBufferSize;

  char buffer[kBufferSize] {}; // formatted command text
  char tail_buffer[kBufferSize] {}; // args string for the gamedll (see tail)
  ystl::FixedArray<ystl::StringRef, kMaxArgs> args {}; // tokens into buffer
  ystl::StringRef tail {}; // pfncmd_args () result for the current part
  size_t length = 0; // formatted length of buffer
  size_t arg_count = 0;

  // drops tokens of the current part
  void Reset () {
    arg_count = 0;
    tail = {};
  }

  // true while a bot client command is being executed
  bool Active () const {
    return arg_count != 0;
  }

  // token by index, empty ref when out of bounds
  ystl::StringRef Argv (size_t index) const {
    return index < arg_count ? args[index] : ystl::StringRef {};
  }

  // null-terminates a token span in place, so that the gamedll can read it as a c-string
  void Terminate (ystl::StringRef span) {
    buffer[span.chars () - buffer + span.size ()] = ystl::kNullChar;
  }
};

// provides utility functions to not call original engine (less call-cost)
class Game final : public ystl::Singleton<Game> {
public:
  using EntitySearch = const ystl::Lambda<EntitySearchResult (edict_t *)> &;

private:
  ystl::FixedArray<int32_t, ystl::to_underlying (DrawLineType::Num)> draw_models_ {};
  ystl::FixedArray<int32_t, ystl::to_underlying (Team::Num)> spawn_count_ {};

  // bot client command
  bot::Command bot_cmd_ {};

  edict_t *start_entity_ {};
  edict_t *local_entity_ {};

  ystl::SharedLibrary game_lib_ {};
  ystl::SharedLibrary engine_lib_ {};
  EngineWrap engine_wrap_ {};

  bool precached_ {};

  GameFlags game_flags_ {};
  MapFlags map_flags_ {};

  ystl::CountdownTimer one_second_timer_ {}; // per second updated
  ystl::CountdownTimer half_second_timer_ {}; // per half second update

public:
  Game ();
  ~Game () = default;

public:
  // preaches internal stuff
  void Precache ();

  // initialize levels
  void LevelInitialize (edict_t *entities, int max);

  // when entity spawns
  void OnSpawnEntity (edict_t *ent);

  // when two entities touch
  void OnTouchEntity (edict_t *touched, edict_t *other);

  // shutdown levels
  void LevelShutdown ();

  // display world line
  void DrawLine (edict_t *ent, const ystl::Vector &start, const ystl::Vector &end, int width, int noise, const ystl::Color &color,
    int brightness, int speed, int life, DrawLineType type = DrawLineType::Simple) const;

  // display world axis-aligned box outline
  void DrawBox (edict_t *ent, const ystl::Vector &bbmin, const ystl::Vector &bbmax, int width, int noise, const ystl::Color &color,
    int brightness, int speed, int life) const;

  // we are on dedicated server ?
  bool IsDedicatedServer ();

  // get stripped down mod name
  const char *GetRunningModName ();

  // get the valid mapname
  const char *GetMapName ();

  // get the "any" entity origin
  ystl::Vector GetEntityOrigin (edict_t *ent);

  // registers a server command
  void RegisterEngineCommand (const char *command, void func ());

  // play's sound to client
  void PlaySound (edict_t *ent, const char *sound);

  // sends bot command
  void PrepareBotArgs (edict_t *ent);

  // checks whether software rendering is enabled
  bool IsSoftwareRenderer ();

  // checks if this is 25th anniversary half-life update
  bool Is25thAnniversaryUpdate ();

  // check if engine is goldclient listenserver
  bool IsGoldClientListenServer ();

  // detect xash3d before cvar registration, the sentinel needs the flag early
  void DetectXashEngine ();

  // load the cs binary in non metamod mode
  bool LoadCsBinary ();

  void ConstructCsBinaryName (ystl::SmallArray<ystl::String> &libs);

  // do post-load stuff
  bool Postload ();

  // detects if csdm mod is in use
  void ApplyGameModes ();

  // executes stuff every 1 second
  void SlowFrame ();

  // runs engine-side per-frame updates, no dllapi/metamod forwarding
  void UpdateFrame ();

  // runs bot ai and client/fakeping refresh (post startframe body)
  void FrameBots ();

  // convenience wrapper for tests: UpdateFrame + FrameBots
  void Frame ();

  // game session init (gamemod init hook body)
  void OnGameInit ();

  // entity spawn and transparent glass fix
  void OnSpawn (edict_t *ent);
  void FixSpawnFlags (edict_t *ent);

  // client lifecycle helpers
  void OnClientConnect (edict_t *ent, const char *addr);
  void OnCreateNamedEntity ();
  bool IsBotCommandTarget (edict_t *ent);

  // legacy engine lookup and movement hooks
  void OnLegacyLookup (const char *value);
  void OnPlayerMove (playermove_t *pm);
  void AdjustCmdSeed (edict_t *player, unsigned int &seed);

  // metamod detach body
  void Shutdown ();

  // search entities by variable field
  void SearchEntities (ystl::StringRef field, ystl::StringRef value, EntitySearch functor);

  // search entities in sphere
  void SearchEntities (const ystl::Vector &position, float radius, EntitySearch functor) const;

  // check if map has entity
  bool HasEntityInGame (ystl::StringRef classname) const;

  // print the version to server console on startup
  void PrintBotVersion () const;

  // ensure prosperous gaming environment as per: https://github.com/yapb/yapb/issues/575
  void EnsureHealthyGameEnvironment ();

  // creates a fake client's a nd resets all the entvars
  edict_t *CreateFakeClient (ystl::StringRef name);

  // mark breakable entity as invalid
  void MarkBreakableAsInvalid (edict_t *ent);

  // is developer mode ?
  bool IsDeveloperMode () const;

  // entity utils
public:
  // check if entity is alive
  bool IsAliveEntity (edict_t *ent) const;

  // checks if entity is fakeclient
  bool IsFakeClientEntity (edict_t *ent) const;

  // check if entity is a player
  bool IsPlayerEntity (edict_t *ent) const;

  // check if entity is a monster
  bool IsMonsterEntity (edict_t *ent) const;

  // check if entity is a item
  bool IsItemEntity (edict_t *ent) const;

  // check if entity is a hostage entity
  bool IsHostageEntity (edict_t *ent) const;

  // check if entity is a door entity
  bool IsDoorEntity (edict_t *ent) const;

  // check if entity is planted or dropped c4
  bool IsBombEntity (edict_t *ent) const;

  // this function is checking that pointed by ent pointer obstacle, can be destroyed
  bool IsBreakableEntity (edict_t *ent, bool initial_seed = false) const;

  // checks if same model omitting the models directory
  bool IsEntityModelMatches (const edict_t *ent, ystl::StringRef model) const;

  // check if entity is a vip
  bool IsPlayerVip (edict_t *ent) const;

  // public inlines
public:
  // get the current time on server
  float Time () const {
    return globals->time;
  }

  // get "maxplayers" limit on server
  int MaxClients () const {
    return globals->maxClients;
  }

  // get the fakeclient command interface
  bool IsBotCmd () const {
    return bot_cmd_.Active ();
  }

  // gets custom engine args for client command
  const char *BotArgs () const {
    return bot_cmd_.tail.chars ();
  }

  // gets custom engine argv for client command
  const char *BotArgv (int32_t index) const {
    return bot_cmd_.Argv (static_cast<size_t> (index)).chars ();
  }

  // gets custom engine argc for client command
  int32_t BotArgc () const {
    return static_cast<int32_t> (bot_cmd_.arg_count);
  }

  // gets edict pointer out of entity index
  YSTL_FORCE_INLINE edict_t *EntityOfIndex (const int index) const {
    if (!start_entity_) [[unlikely]] {
      return engfuncs.pfnPEntityOfEntIndex (index);
    }
    return static_cast<edict_t *> (start_entity_ + index);
  };

  // gets edict pointer out of entity index (player)
  YSTL_FORCE_INLINE edict_t *PlayerOfIndex (const int index) const {
    if (!start_entity_) [[unlikely]] {
      return engfuncs.pfnPEntityOfEntIndex (index + 1);
    }
    return EntityOfIndex (index) + 1;
  };

  // gets edict index out of it's pointer
  YSTL_FORCE_INLINE int IndexOfEntity (const edict_t *ent) const {
    return static_cast<int> (ent - start_entity_);
  };

  // gets edict index of it's pointer (player)
  YSTL_FORCE_INLINE int IndexOfPlayer (const edict_t *ent) const {
    return IndexOfEntity (ent) - 1;
  }

  // verify entity isn't null
  YSTL_FORCE_INLINE bool IsNullEntity (const edict_t *ent) const {
    return !start_entity_ || !ent || !IndexOfEntity (ent) || ent->free;
  }

  // get the worldspawn entity
  edict_t *GetStartEntity () const {
    return start_entity_;
  }

  // get spawn count for team
  int GetSpawnCount (Team team) const {
    return spawn_count_[team];
  }

  // gets the player team
  Team GetPlayerTeam (edict_t *ent) const;

  // gets the player team (real in ffa)
  Team GetRealPlayerTeam (edict_t *ent) const;

  // get real gamedll team (matches gamedll indices)
  Team GetPlayerTeamGame (edict_t *ent) const {
    return GetRealPlayerTeam (ent) + Team::CT;
  }

  // sets the precache to uninitialized
  void SetUnprecached () {
    precached_ = false;
  }

  // gets the local entity (host edict)
  edict_t *GetLocalEntity () {
    return local_entity_;
  }

  // sets the local entity (host edict)
  void SetLocalEntity (edict_t *ent) {
    local_entity_ = ent;
  }

  // sets player start entity draw models
  void SetPlayerStartDrawModels ();

  // check the engine visibility wrapper
  bool CheckVisibility (edict_t *ent, uint8_t *set);

  // get pvs/pas visibility set
  uint8_t *GetVisibilitySet (Bot *bot, bool pvs) const;

  // what kind of game engine / game dll / mod / tool we're running ?
  bool Is (const GameFlags type) const {
    return has_flag (game_flags_, type);
  }

  // adds game flag
  void AddGameFlag (const GameFlags type) {
    game_flags_ |= type;
  }

  // clears game flag
  void ClearGameFlag (const GameFlags type) {
    game_flags_ &= ~type;
  }

  // gets the map type
  bool MapIs (const MapFlags type) const {
    return has_flag (map_flags_, type);
  }

  // get loaded gamelib
  const ystl::SharedLibrary &Lib () {
    return game_lib_;
  }

  // get loaded engine lib
  const ystl::SharedLibrary &Elib () {
    return engine_lib_;
  }

  // check if map has breakables
  bool HasBreakables () const;

  // is breakable entity is valid ?
  bool IsBreakableValid (edict_t *ent) const;

  // find variable value by variable name
  ystl::StringRef FindCvar (ystl::StringRef name) {
    return engfuncs.pfnCVarGetString (name.chars ());
  }

  // helper to sending the client message
  void SendClientMessage (bool console, edict_t *ent, ystl::StringRef message);

  // helper to sending the server message
  void SendServerMessage (ystl::StringRef message);

  // helper for sending hud messages to client
  void SendHudMessage (edict_t *ent, const hudtextparms_t &htp, ystl::StringRef message);

  // send server command
  template <typename... Args> void ServerCommand (const char *fmt, Args &&...args) {
    engfuncs.pfnServerCommand (
      ystl::strings.concat (ystl::strings.format (fmt, ystl::forward<Args> (args)...), "\n", ystl::Strings::StaticBufferSize));
  }

  // send a bot command
  template <typename... Args> void Command (edict_t *ent, const char *fmt, Args &&...args) {
    const auto result = ystl::fmtwrap ().exec (bot_cmd_.buffer, bot::Command::kBufferSize, fmt, ystl::forward<Args> (args)...);

    // snprintf returns the would-be length on truncation, clamp to the real one
    bot_cmd_.length = result > 0 ? ystl::min (static_cast<size_t> (result), bot::Command::kBufferSize - 1) : 0;
    PrepareBotArgs (ent);
  }

  // prints data to servers console
  template <typename... Args> void Print (const char *fmt, Args &&...args) {
    SendServerMessage (
      ystl::strings.concat (ystl::strings.format (conf.Translate (fmt), ystl::forward<Args> (args)...), "\n", ystl::Strings::StaticBufferSize));
  }

  // prints center message to specified player
  template <typename... Args> void ClientPrint (edict_t *ent, const char *fmt, Args &&...args) {
    if (IsNullEntity (ent)) {
      Print (fmt, ystl::forward<Args> (args)...);
      return;
    }
    SendClientMessage (true, ent,
      ystl::strings.concat (ystl::strings.format (conf.Translate (fmt), ystl::forward<Args> (args)...), "\n", ystl::Strings::StaticBufferSize));
  }

  // prints message to client console
  template <typename... Args> void CenterPrint (edict_t *ent, const char *fmt, Args &&...args) {
    if (IsNullEntity (ent)) {
      Print (fmt, ystl::forward<Args> (args)...);
      return;
    }
    SendClientMessage (false, ent,
      ystl::strings.concat (ystl::strings.format (conf.Translate (fmt), ystl::forward<Args> (args)...), "\n", ystl::Strings::StaticBufferSize));
  }
};

class MessageWriter final {
private:
  bool auto_destruct_ { false };

public:
  MessageWriter () = default;

  MessageWriter (int dest, int type, const ystl::Vector &pos = nullptr, edict_t *to = nullptr) {
    Start (dest, type, pos, to);
    auto_destruct_ = true;
  }

  ~MessageWriter () {
    if (auto_destruct_) {
      end ();
    }
  }

public:
  MessageWriter &Start (int dest, int type, const ystl::Vector &pos = nullptr, edict_t *to = nullptr) {
    engfuncs.pfnMessageBegin (dest, type, pos, to);
    return *this;
  }

  void end () {
    engfuncs.pfnMessageEnd ();
  }

  MessageWriter &WriteByte (int val) {
    engfuncs.pfnWriteByte (val);
    return *this;
  }

  MessageWriter &WriteLong (int val) {
    engfuncs.pfnWriteLong (val);
    return *this;
  }

  MessageWriter &WriteChar (int val) {
    engfuncs.pfnWriteChar (val);
    return *this;
  }

  MessageWriter &WriteShort (int val) {
    engfuncs.pfnWriteShort (val);
    return *this;
  }

  MessageWriter &WriteCoord (float val) {
    engfuncs.pfnWriteCoord (val);
    return *this;
  }

  MessageWriter &WriteString (const char *val) {
    engfuncs.pfnWriteString (val);
    return *this;
  }

public:
  static uint16_t Fu16 (float value, float scale) {
    return static_cast<uint16_t> (
      ystl::clamp (value * ystl::bit (static_cast<short> (scale)), 0.0f, static_cast<float> (ystl::numeric_limits<uint16_t>::max ())));
  }

  static short Fs16 (float value, float scale) {
    return static_cast<short> (ystl::clamp (value * ystl::bit (static_cast<short> (scale)),
      static_cast<float> (-ystl::numeric_limits<short>::max ()), static_cast<float> (ystl::numeric_limits<short>::max ())));
  }
};

class LightMeasure final : public ystl::Singleton<LightMeasure> {
private:
  lightstyle_t lightstyle_[MAX_LIGHTSTYLES] {};
  uint32_t lightstyle_value_[MAX_LIGHTSTYLEVALUE] {};
  bool do_animation_ = false;

  ystl::Color point_;
  model_t *world_model_ = nullptr;

public:
  LightMeasure () {
    InitializeLightstyles ();
    point_.reset ();
  }

public:
  void InitializeLightstyles ();
  void AnimateLight ();
  void UpdateLight (int style, char *value);

  float GetLightLevel (const ystl::Vector &point);
  float GetSkyColor ();

private:
  template <typename S, typename M> bool RecursiveLightPoint (const M *node, const ystl::Vector &start, const ystl::Vector &end);
  template <typename S, typename M> static bool LightPointProc (LightMeasure *self, const ystl::Vector &start, const ystl::Vector &end);

public:
  void ResetWorldModel () {
    world_model_ = nullptr;
  }

  void SetWorldModel (model_t *model) {
    if (world_model_) {
      return;
    }
    world_model_ = model;
  }

  model_t *GetWorldModel () const {
    return world_model_;
  }

  void EnableAnimation (bool enable) {
    do_animation_ = enable;
  }
};

// shape for the interesting-entity registry below
template <typename Kind> struct TrackedEntity {
  edict_t *ent {};
  Kind kind {};
};

enum class EntityKind : uint8_t {
  Pickup,
  Hostage,
  Button,
  Csdm,
  Monster,
  Breakable
};

using InterestingEntity = TrackedEntity<EntityKind>;

enum class GrenadeKind : uint8_t {
  Flash,
  Explosive,
  Smoke,
  Other
};

struct ActiveGrenade {
  edict_t *ent {};
  GrenadeKind kind {};
  ystl::Vector origin {}; // smoke detonation point, frozen as the cloud never moves, empty until it pops
};

// hashes an edict by its entity index for the detonation stash
struct EdictHash {
  uint32_t operator() (const edict_t *key) const noexcept {
    return Game::instance ().IndexOfEntity (key);
  }
};

// offload bot manager class from things it shouldn't do
class GameState final : public ystl::Singleton<GameState> {
private:
  bool bomb_planted_ {}; // is bomb planted ?
  bool round_over_ {}; // well, round is over>
  bool reset_hud_ {}; // reset hud is called for some one
  int team_drops_[2] {}; // weapon drops to poor teammates this round, per team

  float time_bomb_planted_ {}; // time the bomb were planted
  float time_round_start_ {}; // time round has started
  float time_round_end_ {}; // time round ended
  float time_round_mid_ {}; // middle point timestamp of a round

  ystl::Vector bomb_origin_ {}; // stored bomb origin
  edict_t *bomb_entity_ {}; // stored bomb entity

  ystl::Array<ActiveGrenade> active_grenades_ {}; // holds currently active grenades on the map
  ystl::Array<InterestingEntity> interesting_entities_ {}; // holds currently interesting entities on the map

  // frozen smoke detonation points, folded onto the grenade record each sweep
  ystl::HashMap<edict_t *, ystl::Vector, EdictHash> smoke_detonations_ {};

  ystl::IntervalTimer interesting_entities_update_time_ {}; // time to update interesting entities
  ystl::IntervalTimer active_grenades_update_time_ {}; // time to update active grenades

public:
  GameState () = default;
  ~GameState () = default;

public:
  const ystl::Vector &GetBombOrigin () const {
    return bomb_origin_;
  }

  edict_t *GetBombEntity () const {
    return bomb_entity_;
  }

  bool IsBombPlanted () const {
    return bomb_planted_;
  }

  float GetTimeBombPlanted () const {
    return time_bomb_planted_;
  }

  float GetRoundStartTime () const {
    return time_round_start_;
  }

  float GetRoundMidTime () const {
    return time_round_mid_;
  }

  float GetRoundEndTime () const {
    return time_round_end_;
  }

  float GetRoundTimeLeft () const {
    return time_round_end_ - Game::instance ().Time ();
  }

  int GetTeamDrops (Team team) const {
    const int idx = ystl::to_underlying (team);
    return idx >= 0 && idx < 2 ? team_drops_[idx] : 0;
  }

  void IncTeamDrops (Team team) {
    const int idx = ystl::to_underlying (team);
    if (idx >= 0 && idx < 2) {
      ++team_drops_[idx];
    }
  }

  bool IsRoundTimeLow (const float threshold = 30.0f) const {
    return time_round_end_ - Game::instance ().Time () <= threshold;
  }

  bool IsRoundOver () const {
    return round_over_;
  }

  bool IsResetHud () const {
    return reset_hud_;
  }

  void SetResetHud (bool reset_hud) {
    reset_hud_ = reset_hud;
  }

  void SetRoundOver (bool round_over) {
    round_over_ = round_over;
  }

  const ystl::Array<ActiveGrenade> &GetActiveGrenades () {
    return active_grenades_;
  }

  const ystl::Array<InterestingEntity> &GetInterestingEntities () {
    return interesting_entities_;
  }

  bool HasActiveGrenades () const {
    return !active_grenades_.empty ();
  }

  bool HasInterestingEntities () const {
    return !interesting_entities_.empty ();
  }

public:
  float GetBombTimeLeft () const;

  void SetBombPlanted (bool is_planted);
  void SetBombOrigin (bool reset = false, const ystl::Vector &pos = nullptr);
  void RoundStart ();
  void UpdateActiveGrenade ();
  void UpdateInterestingEntities ();

  // records a smoke detonation point on its grenade, stashing it until the sweep sees it
  void TrackSmokeDetonation (edict_t *ent, const ystl::Vector &pos);
  bool IsEarlyRound (const float timestamp) const;
};

// owns breakable entity classification, seeding and keyvalue exclusions
class BreakableRegistry final : public ystl::Singleton<BreakableRegistry> {
private:
  ystl::HashSet<int32_t> valid_ {};
  ystl::HashSet<int32_t> invalid_ {};
  bool has_any_ {};

public:
  BreakableRegistry () = default;
  ~BreakableRegistry () = default;

public:
  // clears all state at level shutdown
  void Reset ();

  // starts a fresh seed pass, invalid entries from keyvalues are kept
  void BeginSeed ();

  // finishes a seed pass, keyvalue exclusions are no longer needed
  void EndSeed ();

  // classifies and seeds one entity during level initialization
  void Seed (edict_t *ent);

  // handles material and other keyvalue exclusions before the seed pass
  void OnKeyValue (edict_t *ent, const KeyValueData *kvd);

  // marks an entity as excluded for the current map
  void MarkInvalid (edict_t *ent);

  // refreshes the map-wide "has breakables" flag after an entity sweep
  void SetHasAny (bool has) {
    has_any_ = has;
  }

  bool IsValid (edict_t *ent) const;
  bool HasAny () const {
    return has_any_;
  }

  // checks if the entity can be shot and destroyed
  bool IsBreakable (edict_t *ent, bool initial_seed = false) const;
};

// expose globals
YSTL_EXPOSE_GLOBAL_SINGLETON (Game, game);
YSTL_EXPOSE_GLOBAL_SINGLETON (GameState, game_state);
YSTL_EXPOSE_GLOBAL_SINGLETON (BreakableRegistry, breakables);
YSTL_EXPOSE_GLOBAL_SINGLETON (LightMeasure, illum);

} // namespace bot
