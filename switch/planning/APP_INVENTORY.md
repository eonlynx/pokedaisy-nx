# Android source inventory

Generated from the tree for the 100% audit. It lists every Kotlin and C/C++
source file under `app/` with its line count and the classes/composables it
declares. Generated data tables (`*Gen.kt`, tables, species/text/map data) are
listed as data sources; the handwritten UI/logic audit is in `AUDIT_100.md`
and `PARITY_GAPS.md`.

Kotlin files: **956**, lines: **410513**.

## Kotlin

| File | Lines | Classes / objects / interfaces | @Composables |
|---|---:|---|---|
| `com\pokedaisy\app\achievements\BadgeDownload.kt` | 15 |  | 0 |
| `com\pokedaisy\app\achievements\RaNative.kt` | 61 | object RaNative | 0 |
| `com\pokedaisy\app\achievements\RetroAchievements.kt` | 779 | class RaUser; class RaEvent; object RetroAchievements; class GameProgress; class ProgressGate | 0 |
| `com\pokedaisy\app\AndroidGbaInput.kt` | 15 |  | 0 |
| `com\pokedaisy\app\AndroidPictures.kt` | 13 | object AndroidPictures | 0 |
| `com\pokedaisy\app\AppUpdate.kt` | 240 | class AppUpdateFlow | 1 |
| `com\pokedaisy\app\AppUpdater.kt` | 117 | object AppUpdater; class Release | 0 |
| `com\pokedaisy\app\AudioEffects.kt` | 14 | object AudioEffects | 0 |
| `com\pokedaisy\app\AudioEffectsTrack.kt` | 47 | object AudioEffectsTrack | 0 |
| `com\pokedaisy\app\BattleInputController.kt` | 1189 | class BattleInputController; class SwitchAddrs; class GridOption; class CursorAddrs; enum class MenuCells; enum class SwitchPhase; class Step; object HiddenMenuSteer | 0 |
| `com\pokedaisy\app\BestEffortShare.kt` | 77 | object BestEffortShare | 0 |
| `com\pokedaisy\app\BpsPatch.kt` | 124 | class BpsPatch; class Error; enum class Reason; class Cursor | 0 |
| `com\pokedaisy\app\cheats\Cheats.kt` | 285 | class Cheat; enum class CheatType; object CheatFiles; object CheatCodes; object CheatCheck; class Result; class CheatStore; class Import; object DsCheats; class Words | 0 |
| `com\pokedaisy\app\cheats\MgbaCheatParser.kt` | 7 | object MgbaCheatParser | 0 |
| `com\pokedaisy\app\companion\Achievements.kt` | 108 | interface CompanionAchievements; class AchievementsState; class Leaderboard; class LeaderboardEntry; class LeaderboardPage; class ChallengeIndicator; class LeaderboardTracker; class AchievementGame; class Achievement; class AchievementPopup; enum class Kind | 0 |
| `com\pokedaisy\app\companion\BattleInput.kt` | 39 | interface BattleInput | 0 |
| `com\pokedaisy\app\companion\ClassicFlyAction.kt` | 38 | class ClassicFlyAction | 0 |
| `com\pokedaisy\app\companion\CompanionSettings.kt` | 515 | interface CompanionSettings; enum class FfMode; enum class GameAspect; enum class ScreenFilter; enum class GridStrength; enum class Smoothing; enum class FfMusicMode; enum class FlightAreaMode; enum class FlyStyle; enum class BattleStyle | 0 |
| `com\pokedaisy\app\companion\coop\CoopBackoff.kt` | 19 | class CoopBackoff | 0 |
| `com\pokedaisy\app\companion\coop\CoopChannel.kt` | 247 | class CoopTimings; class CoopChannel; interface Listener; class Calls | 0 |
| `com\pokedaisy\app\companion\coop\CoopDirect.kt` | 165 | class PipeWriter; class DirectSocket; class DirectListener | 0 |
| `com\pokedaisy\app\companion\coop\CoopEvent.kt` | 21 | interface CoopEvent; class Ready; class Relay; class Connected; class Frame; class Disconnected; class DialFailed; class LanPeer; class LanGone; class Path; class Error | 0 |
| `com\pokedaisy\app\companion\coop\CoopFrames.kt` | 49 | object CoopFrames | 0 |
| `com\pokedaisy\app\companion\coop\CoopIdentity.kt` | 26 | object CoopIdentity | 0 |
| `com\pokedaisy\app\companion\coop\CoopInvite.kt` | 32 | object CoopInvite | 0 |
| `com\pokedaisy\app\companion\coop\CoopIpHello.kt` | 117 | class CoopIpHelloServer; object CoopIpHelloClient | 0 |
| `com\pokedaisy\app\companion\coop\CoopKeys.kt` | 50 | object CoopKeys | 0 |
| `com\pokedaisy\app\companion\coop\CoopLan.kt` | 272 | interface CoopLan; interface Listener; object NoCoopLan; class NsdCoopLan | 0 |
| `com\pokedaisy\app\companion\coop\CoopLinkImpl.kt` | 255 | class CoopLinkImpl | 0 |
| `com\pokedaisy\app\companion\coop\CoopLobby.kt` | 239 | class CoopLobby; class Host; enum class Problem; class State; interface FindResult; class Found; object NotFound; object BadCode; object Limit; object Offline; class Pending | 0 |
| `com\pokedaisy\app\companion\coop\CoopLobbyWire.kt` | 98 | object CoopLobbyWire; class Listing; interface Answer; class Hosted; class Found; class Rooms; class Error; class Writer | 0 |
| `com\pokedaisy\app\companion\coop\CoopModel.kt` | 112 | class CoopSaveId; class CoopPartner; class CoopPair; interface CoopState; class Off; class Connecting; class Connected; class Disconnected; enum class CoopOffReason; enum class CoopDropReason; class CoopMessage; interface CoopLink | 0 |
| `com\pokedaisy\app\companion\coop\CoopNoise.kt` | 195 | class CoopCipher; class CoopNoise | 0 |
| `com\pokedaisy\app\companion\coop\CoopPairing.kt` | 370 | class CoopPairing; interface Step; class Inviting; class Connecting; class Confirm; class WaitingForPartner; class Paired; class Failed; class LanEntry; enum class CoopPairFail; class Candidate | 0 |
| `com\pokedaisy\app\companion\coop\CoopPairs.kt` | 145 | class CoopPairs | 0 |
| `com\pokedaisy\app\companion\coop\CoopQr.kt` | 252 | object CoopQr; class Grid | 0 |
| `com\pokedaisy\app\companion\coop\CoopRelay.kt` | 25 | object CoopRelay | 0 |
| `com\pokedaisy\app\companion\coop\CoopRelaySocket.kt` | 24 | interface CoopRelaySocket; interface Listener; interface CoopRelayConnector; interface CoopLobbyConnector | 0 |
| `com\pokedaisy\app\companion\coop\CoopSession.kt` | 371 | object CoopSession; class Own | 0 |
| `com\pokedaisy\app\companion\coop\CoopTicket.kt` | 129 | class CoopAddress; class CoopTicket | 0 |
| `com\pokedaisy\app\companion\coop\CoopTransport.kt` | 18 | interface CoopTransport | 0 |
| `com\pokedaisy\app\companion\coop\CoopWire.kt` | 112 | object CoopWire; class CoopHello | 0 |
| `com\pokedaisy\app\companion\coop\lock\CoopLockModel.kt` | 16 | enum class LockRefusal; interface LockWait; object Partner; class AtStory; class CoopLockUi; interface CoopLockActions | 0 |
| `com\pokedaisy\app\companion\coop\lock\CoopLockRules.kt` | 13 | object CoopLockRules | 0 |
| `com\pokedaisy\app\companion\coop\lock\CoopLockStore.kt` | 63 | class CoopLockStore; class Entry | 0 |
| `com\pokedaisy\app\companion\coop\lock\CoopLockWire.kt` | 48 | interface LockMsg; class Propose; class Answer; object Off; class Status; class Hold; object CoopLockWire | 0 |
| `com\pokedaisy\app\companion\coop\lock\CoopStoryHold.kt` | 24 | class CoopStoryHold; class Step | 0 |
| `com\pokedaisy\app\companion\coop\OkHttpRelayConnector.kt` | 53 | class OkHttpRelayConnector | 0 |
| `com\pokedaisy\app\companion\coop\RelayCoopTransport.kt` | 735 | class RelayCoopTransport; enum class RoomKind; class Attempt; class Room; class Chan; class Dial; class Start; class RoomBackoff | 0 |
| `com\pokedaisy\app\companion\data\ActiveTables.kt` | 867 | enum class GameKind; class HackText | 0 |
| `com\pokedaisy\app\companion\data\AreaMap.kt` | 397 | object AreaMap; class MapId; class Floor; class Area; class MapInfo; class Tileset; class AreaMapTables; class Numbers; object AreaMaps; class Optional | 0 |
| `com\pokedaisy\app\companion\data\AreaMapTablesGen.kt` | 257 |  | 0 |
| `com\pokedaisy\app\companion\data\AshGrayGen.kt` | 220 |  | 0 |
| `com\pokedaisy\app\companion\data\AutoRunPolicy.kt` | 11 | object AutoRunPolicy | 0 |
| `com\pokedaisy\app\companion\data\BattleBall.kt` | 116 | object BattleBall; class Fns | 0 |
| `com\pokedaisy\app\companion\data\BestEffort.kt` | 572 | object BestEffort; class Candidate; enum class Part; class Match; class Fit; class Verdict; enum class Miss; class TextFit; class RomText; object Globals; class Saved; class BestEffortReport; class BestEffortSharing; object BestEffortStore; enum class Source; class Entry | 0 |
| `com\pokedaisy\app\companion\data\BitmapTtf.kt` | 178 | object BitmapTtf | 0 |
| `com\pokedaisy\app\companion\data\Black2Redux.kt` | 101 | object Black2Redux; class Data | 0 |
| `com\pokedaisy\app\companion\data\BlockedGames.kt` | 58 | class BlockedGame; class BlockedAction; object BlockedGames | 0 |
| `com\pokedaisy\app\companion\data\BoxSwap.kt` | 323 | class BoxSwapFns; enum class BoxSwapResult; class BoxMove; enum class BoxSortResult; class Stored | 0 |
| `com\pokedaisy\app\companion\data\CacheFiles.kt` | 69 |  | 0 |
| `com\pokedaisy\app\companion\data\CloverGen.kt` | 2110 |  | 0 |
| `com\pokedaisy\app\companion\data\Concurrency.kt` | 70 | class SerialQueue; class LockedMap; class LockedLru | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopAfter.kt` | 17 | interface CoopOp; class WriteMon; class GiveMon; class RemoveItem; class TrainerFlag; class Prize; object WhiteOut; class Evolve; object Save; object CoopAfter | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopBattle.kt` | 81 | interface CoopMonCheck; object Ok; class Refused; object CoopBattle; class ArmArguments | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopBattleChannel.kt` | 10 | interface CoopBattleChannel | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopBattleWire.kt` | 223 | enum class CoopCancel; interface CoopBattleMsg; class Status; class Offer; class Answer; class Cancel; class ResultAck; class LinkBlock; class LinkReady; class CaughtMon; class StoryState; object CoopBattleWire | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopCatchStore.kt` | 98 | interface CoopCatchStore; class MemoryCatchStore; class FileCatchStore | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopCore.kt` | 39 | interface CoopCore; class CoopIdentity; object CoopNotices | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopEmeraldGen.kt` | 9 | object CoopEmeraldGen | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopJoin.kt` | 112 | object CoopJoinRules; class Spot; class StoryAt; object CoopJoin; class CoopHostJoin; interface State; object Idle; class Asking; class Accepted; object Single; class CoopPartnerJoin; interface State; object Idle; class Prompt; class Joining; object Declined | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopLinkBattle.kt` | 325 | interface CoopLinkEngine; interface CoopBattleUiSink; class CoopLinkEnd; class CoopLinkBattle | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopLinkFlow.kt` | 649 | interface CoopLinkEnv; class CoopLinkFlow; enum class Phase | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopLinkUi.kt` | 15 | interface CoopHostUi; interface CoopPartnerUi | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopOpQueue.kt` | 60 | class CoopOpQueue | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopPresenceLink.kt` | 12 | interface CoopPresenceLink | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopStory.kt` | 36 | enum class StoryKind; class StoryEvent; class TrainerWin; object CoopStory | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopStoryGen.kt` | 240 |  | 0 |
| `com\pokedaisy\app\companion\data\coop\CoopStorySpots.kt` | 40 | object CoopStorySpots | 0 |
| `com\pokedaisy\app\companion\data\coop\PartnerArt.kt` | 93 | object PartnerArt | 0 |
| `com\pokedaisy\app\companion\data\coop\Presence.kt` | 103 | object PresenceMode; class PresenceUpdate; object PresenceCodec; object PresenceLook | 0 |
| `com\pokedaisy\app\companion\data\coop\PresenceSmoother.kt` | 152 | class PartnerPlacement; object PartnerFrames; class PresenceSmoother; class Entry | 0 |
| `com\pokedaisy\app\companion\data\CoreKey.kt` | 17 | object CoreKey | 0 |
| `com\pokedaisy\app\companion\data\CrystalLanguages.kt` | 9 |  | 0 |
| `com\pokedaisy\app\companion\data\DayNight.kt` | 39 | object DayNight | 0 |
| `com\pokedaisy\app\companion\data\DecompIconSource.kt` | 180 | object DecompIconSource | 0 |
| `com\pokedaisy\app\companion\data\DexDetails.kt` | 741 | enum class EvoScheme; class EvoLayout; enum class EvoTime; class EvoReq; class Level; object LevelUp; object Friendship; class Time; object Trade; class TradeFor; class UseItem; class Hold; class Gender; class Stats; object Random; class Beauty; class KnowsMove; class KnowsMoveType; class SpeciesInParty; class TypeInParty; object DarkInParty; class AtPlace; object SomePlace; class Weather; class Nature; class Crits; class HpLost; class Recoil; class Scroll; class Steps | 0 |
| `com\pokedaisy\app\companion\data\DsInstantText.kt` | 89 | object DsInstantText; class Found | 0 |
| `com\pokedaisy\app\companion\data\DsPorts.kt` | 58 | class NdsPort; object DsPorts | 0 |
| `com\pokedaisy\app\companion\data\DsReusableTms.kt` | 49 | object DsReusableTms; class Found | 0 |
| `com\pokedaisy\app\companion\data\EliteReduxGen.kt` | 6172 |  | 0 |
| `com\pokedaisy\app\companion\data\ElysiumGen.kt` | 1894 |  | 0 |
| `com\pokedaisy\app\companion\data\EmeraldLanguages.kt` | 121 | class GameText | 0 |
| `com\pokedaisy\app\companion\data\EmeraldTextDeGen.kt` | 1310 |  | 0 |
| `com\pokedaisy\app\companion\data\EmeraldTextEsGen.kt` | 1310 |  | 0 |
| `com\pokedaisy\app\companion\data\EmeraldTextFrGen.kt` | 1310 |  | 0 |
| `com\pokedaisy\app\companion\data\EmeraldTextItGen.kt` | 1310 |  | 0 |
| `com\pokedaisy\app\companion\data\EmeraldTextJaGen.kt` | 1310 |  | 0 |
| `com\pokedaisy\app\companion\data\EmeraldTextKaizoGen.kt` | 1669 |  | 0 |
| `com\pokedaisy\app\companion\data\EmeraldTextLegacyGen.kt` | 2033 |  | 0 |
| `com\pokedaisy\app\companion\data\EmulatorCore.kt` | 36 | interface EmulatorCore; object None | 0 |
| `com\pokedaisy\app\companion\data\EpsilonEmerald.kt` | 14 | object EpsilonEmerald | 0 |
| `com\pokedaisy\app\companion\data\EpsilonEmeraldGen.kt` | 3309 |  | 0 |
| `com\pokedaisy\app\companion\data\Evolutions.kt` | 101 | class Evolution; object EvolutionSource | 0 |
| `com\pokedaisy\app\companion\data\ExpShare.kt` | 172 | object ExpShare; enum class Mode; class Found | 0 |
| `com\pokedaisy\app\companion\data\ExpTables.kt` | 101 |  | 0 |
| `com\pokedaisy\app\companion\data\FfMenuWatch.kt` | 245 | object FfMenuWatch | 0 |
| `com\pokedaisy\app\companion\data\FfMusicKey.kt` | 45 | object FfMusicKey | 0 |
| `com\pokedaisy\app\companion\data\FieldItems.kt` | 1303 | class FieldItemFns; class PartyItemFns; class MailboxLayout; enum class ItemUseResult; class ItemUseOutcome; interface GameCalls; class FieldItemSupport; enum class SlotVerdict; class PartyTarget; class PartyTargets | 0 |
| `com\pokedaisy\app\companion\data\FieldItemsPortsGen.kt` | 1684 |  | 0 |
| `com\pokedaisy\app\companion\data\FieldItemsRechargedEmeraldGen.kt` | 51 |  | 0 |
| `com\pokedaisy\app\companion\data\FieldItemSupportCache.kt` | 27 | class FieldItemSupportCache | 0 |
| `com\pokedaisy\app\companion\data\Flash.kt` | 204 | class FlashFns; enum class FlashResult | 0 |
| `com\pokedaisy\app\companion\data\Flight.kt` | 156 | class FlightFns; enum class FlightVehicle | 0 |
| `com\pokedaisy\app\companion\data\FlightArea.kt` | 230 | object FlightArea; class MapInfo; class Raw; class SeenMaps; class Keeper | 0 |
| `com\pokedaisy\app\companion\data\Fly.kt` | 332 | class FlyFns; class FlyWithoutMove; object FlyWithoutMoveGame; class FlySpots; class RegionMapPin; class HealWarp; enum class FlyResult; class FlyTargets | 0 |
| `com\pokedaisy\app\companion\data\GameDataRecordsGen.kt` | 2565 |  | 0 |
| `com\pokedaisy\app\companion\data\GameField.kt` | 17 | object GameField | 0 |
| `com\pokedaisy\app\companion\data\GameOptionPatches.kt` | 43 | interface RomOptionPatcher; object GameOptionPatches; class Result | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxpdGen.kt` | 1155 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxpfGen.kt` | 1155 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxpiGen.kt` | 1155 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxpjGen.kt` | 1156 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxpsGen.kt` | 1155 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxvdGen.kt` | 1155 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxvfGen.kt` | 1155 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxviGen.kt` | 1155 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxvjGen.kt` | 1156 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextAxvsGen.kt` | 1155 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBpgdGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBpgfGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBpgiGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBpgjGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBpgsGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBprdGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBprfGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBpriGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBprjGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GameTextBprsGen.kt` | 1203 |  | 0 |
| `com\pokedaisy\app\companion\data\GbField.kt` | 560 | class GbField; class Gen1; class CrystalEngine; object Crystal; object CrystalDe; class GoldSilver; object Gold; object Silver; object CrystalLegacy | 0 |
| `com\pokedaisy\app\companion\data\GbGamePatches.kt` | 180 | object GbGamePatches; class Found | 0 |
| `com\pokedaisy\app\companion\data\GbPartySwitch.kt` | 138 | interface GbPartySwitch; class GbPartyMenu; class GbPartyMon; class Gen1PartySwitch; class Gen2PartySwitch | 0 |
| `com\pokedaisy\app\companion\data\Gen1Art.kt` | 425 | object Gen1Art; class Gen1ArtTables | 0 |
| `com\pokedaisy\app\companion\data\Gen1Charset.kt` | 36 | enum class Gen1Charset | 0 |
| `com\pokedaisy\app\companion\data\Gen1Dex.kt` | 435 | class Gen1DexTables; object Gen1Dex; object Gen1Pic; class Pic | 0 |
| `com\pokedaisy\app\companion\data\Gen1Music.kt` | 245 | class Gen1MusicTables; object Gen1Music | 0 |
| `com\pokedaisy\app\companion\data\Gen1Reader.kt` | 450 | class Gen1Config | 0 |
| `com\pokedaisy\app\companion\data\Gen1SpeciesBrown.kt` | 517 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen1SpeciesPureRgb.kt` | 352 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen1SpeciesYellow.kt` | 197 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen1SpeciesYellowLegacy.kt` | 351 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen2Art.kt` | 602 | object Gen2Art; class Gen2ArtTables | 0 |
| `com\pokedaisy\app\companion\data\Gen2Dex.kt` | 785 | class Gen2DexTables; class Gen2PackedText; object Gen2Lz; object Gen2Dex; class PackedRun | 0 |
| `com\pokedaisy\app\companion\data\Gen2PolishedCrystalGen.kt` | 575 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen2Reader.kt` | 685 | class Gen2Config | 0 |
| `com\pokedaisy\app\companion\data\Gen2SpeciesCrystal.kt` | 572 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen2SpeciesCrystalLegacy.kt` | 572 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen2SpeciesPolishedCrystal.kt` | 818 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen2SpeciesPrism.kt` | 879 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen2TextCrystalDeGen.kt` | 885 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen2TextGoldSilverDeGen.kt` | 884 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen3Mon.kt` | 643 | class PartyMonLayout; enum class BoxRecordFormat; class Gen3Substructs; class BattleMonLayout | 0 |
| `com\pokedaisy\app\companion\data\Gen4Charmap.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen4Dex.kt` | 296 | class Gen4DexTables; object Gen4Dex; class Pages | 0 |
| `com\pokedaisy\app\companion\data\Gen4MachinesPlatinum.kt` | 12 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen4Reader.kt` | 1007 | class Gen4Config; class Gen4Pokegear; class Gen4TownMap; class TownMapMark; class Gen4Battle; class Gen4ManagedBattle; class FlySpot; class Gen4RecordFacts; class Gen4BattleRead; class Gen4MapRead | 0 |
| `com\pokedaisy\app\companion\data\Gen4TablesHeartGold.kt` | 2455 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen4TablesPlatinum.kt` | 3217 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen4Text.kt` | 75 | object Gen4Text | 0 |
| `com\pokedaisy\app\companion\data\Gen4TownMapHeartGold.kt` | 586 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen4TownMapPlatinum.kt` | 791 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen5DexBlack.kt` | 41 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen5Field.kt` | 41 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen5ItemsBlack.kt` | 1538 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen5Lz.kt` | 116 | object Gen5Lz; class Arm9 | 0 |
| `com\pokedaisy\app\companion\data\Gen5Reader.kt` | 518 | class Gen5Config; class Gen5TownMapPlace; class Gen5Battle; class Gen5BattleRead | 0 |
| `com\pokedaisy\app\companion\data\Gen5TablesBlack.kt` | 2026 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen5TablesBlack2.kt` | 882 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen5Text.kt` | 79 | object Gen5Text | 0 |
| `com\pokedaisy\app\companion\data\Gen5TownMapBlack.kt` | 84 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen5TownMapBlack2.kt` | 145 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen5TownMapWhite.kt` | 107 |  | 0 |
| `com\pokedaisy\app\companion\data\Gen5TownMapWhite2.kt` | 145 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosCeruleum.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosCfru.kt` | 18 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosDreamstone.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosFireRed.kt` | 8 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosGlazed.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosGsChronicles.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosHns.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosImperium.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosLazarus.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosMariomon.kt` | 13 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosOopsAllEevees.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosOrangeIslands.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosQuetzal.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosRecordKeepers.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosRhythm.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosRowe.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosSeaglass.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosSoulGold.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosSwordShield.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosTeamRocketV3.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GenderRatiosWishes.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\Gfx.kt` | 81 | object Gfx | 0 |
| `com\pokedaisy\app\companion\data\GhostGreyGen.kt` | 1769 |  | 0 |
| `com\pokedaisy\app\companion\data\GoldSilverLanguages.kt` | 9 |  | 0 |
| `com\pokedaisy\app\companion\data\GrowthRatesCeruleum.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GrowthRatesDreamstone.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GrowthRatesRecordKeepers.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GrowthRatesTeamRocketV3.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\GrowthRatesWishes.kt` | 5 |  | 0 |
| `com\pokedaisy\app\companion\data\Guide.kt` | 282 | class GuideEntry; enum class Randomized; class GuideSection; class GuidePage; class GameGuide; interface GuideWorld; interface Have; class Flag; class Item; class Caught; class GuideContext; class Boss; enum class GuideId | 0 |
| `com\pokedaisy\app\companion\data\GuideAmethyst.kt` | 58 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreas.kt` | 187 | enum class AreaKind; class AreaThing | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasAmethystGen.kt` | 685 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasAmethystV141Gen.kt` | 690 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasAshGrayGen.kt` | 333 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasCeliaGen.kt` | 485 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasEmeraldGen.kt` | 408 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasEmeraldLegacyGen.kt` | 462 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasFireRedGen.kt` | 411 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasGaiaGen.kt` | 445 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasGhostGreyGen.kt` | 531 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasGsChroniclesGen.kt` | 583 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasHeartAndSoulGen.kt` | 572 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasLeafGreenGen.kt` | 411 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasLetsGoGen.kt` | 244 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasOdysseyGen.kt` | 529 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasOrangeIslandsGen.kt` | 304 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasRadicalRedGen.kt` | 624 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasRechargedYellowGen.kt` | 455 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasRechargedYellowV180Gen.kt` | 457 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasRechargedYellowV190Gen.kt` | 451 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasRechargedYellowV194Gen.kt` | 457 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasRocketEditionGen.kt` | 410 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasRubySapphireGen.kt` | 357 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasSwordShieldGen.kt` | 553 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasUltraVioletGen.kt` | 427 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAreasUnboundGen.kt` | 911 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideAshGray.kt` | 42 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideBlack.kt` | 122 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideBlack2.kt` | 136 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideCelia.kt` | 32 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideClover.kt` | 24 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideCrystal.kt` | 190 | class CrystalGuideRam; class CrystalEngineWorld; object CrystalWorld; object CrystalLegacyWorld | 0 |
| `com\pokedaisy\app\companion\data\GuideCrystalGen.kt` | 776 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideCrystalLegacyGen.kt` | 784 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideDreamstone.kt` | 52 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideEliteRedux.kt` | 26 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideElysium.kt` | 24 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideEmerald.kt` | 218 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideEmeraldLegacy.kt` | 89 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideEpsilonEmerald.kt` | 26 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideFireRed.kt` | 203 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGaia.kt` | 35 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGen1.kt` | 176 | class Gen1GuideRam; class Gen1World; class Slot; class Line | 0 |
| `com\pokedaisy\app\companion\data\GuideGen1Gen.kt` | 1446 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGen2Tables.kt` | 68 | class Gen2WildTables; class Slot; class Gen2BossTables; class Mon | 0 |
| `com\pokedaisy\app\companion\data\GuideGen4.kt` | 152 | class Gen4World; class Slot; class EncSet; class Wild | 0 |
| `com\pokedaisy\app\companion\data\GuideGen4HeartGoldGen.kt` | 1129 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGen4PlatinumGen.kt` | 934 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGen5.kt` | 153 | class Gen5World; class Slot; class EncSet; class Wild; class Extras | 0 |
| `com\pokedaisy\app\companion\data\GuideGen5Black2Gen.kt` | 755 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGen5BlackGen.kt` | 576 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGen5White2Gen.kt` | 755 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGen5WhiteGen.kt` | 576 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGhostGrey.kt` | 57 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGlazed.kt` | 20 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideGsChronicles.kt` | 42 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideHeartAndSoul.kt` | 80 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideHeartGold.kt` | 174 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideImperium.kt` | 33 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideLazarus.kt` | 41 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideLetsGo.kt` | 34 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideMariomon.kt` | 21 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideMonomyth.kt` | 61 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideOdyssey.kt` | 41 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideOrangeIslands.kt` | 37 |  | 0 |
| `com\pokedaisy\app\companion\data\GuidePlatinum.kt` | 133 |  | 0 |
| `com\pokedaisy\app\companion\data\GuidePolishedCrystal.kt` | 205 | object PolishedCrystalWorld | 0 |
| `com\pokedaisy\app\companion\data\GuidePolishedCrystalGen.kt` | 1379 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideQuetzal.kt` | 83 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideRadicalRed.kt` | 37 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideRechargedEmerald.kt` | 65 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideRechargedYellow.kt` | 65 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideRocketEdition.kt` | 44 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideRom.kt` | 1297 | class GuideTables; class NightWild; class WildLayout; class SaveBank; class TrainerMonLayout; class SaveProgress; class EncounterSlot; class MapEncounters; class TrainerMon; object GuideRomSource | 0 |
| `com\pokedaisy\app\companion\data\GuideRubySapphire.kt` | 212 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideSeaglass.kt` | 33 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideSoulGold.kt` | 71 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideSwordShield.kt` | 44 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideTeamRocket.kt` | 26 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideTmt2.kt` | 33 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideUltraViolet.kt` | 24 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideUnbound.kt` | 45 |  | 0 |
| `com\pokedaisy\app\companion\data\GuideWishes.kt` | 32 |  | 0 |
| `com\pokedaisy\app\companion\data\Hashes.kt` | 55 | class Crc32; class Sha1 | 0 |
| `com\pokedaisy\app\companion\data\HeartfeltGold.kt` | 91 | object HeartfeltGold; class Data | 0 |
| `com\pokedaisy\app\companion\data\HmFree.kt` | 179 | object HmFree; class Patch; class Found | 0 |
| `com\pokedaisy\app\companion\data\InstantText.kt` | 131 | object InstantText; class Write; class Patch | 0 |
| `com\pokedaisy\app\companion\data\ItemDescriptionsTmBrown.kt` | 61 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemDescriptionsTmPureRgb.kt` | 61 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemDescriptionsTmYellow.kt` | 61 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemDescriptionsTmYellowLegacy.kt` | 60 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemDescriptionsYellow.kt` | 88 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNames.kt` | 377 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesAmethyst.kt` | 597 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesAmethystV141.kt` | 683 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesBrown.kt` | 170 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesBrownV601.kt` | 170 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesCelia.kt` | 426 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesCeruleum.kt` | 834 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesCrystal.kt` | 260 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesCrystalClear.kt` | 260 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesCrystalLegacy.kt` | 260 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesDreamstone.kt` | 858 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesGlazed.kt` | 349 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesGoldSilver.kt` | 260 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesGsChronicles.kt` | 708 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesHns.kt` | 904 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesImperium.kt` | 1004 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesLazarus.kt` | 870 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesMariomon.kt` | 828 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesOopsAllEevees.kt` | 753 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesOrangeIslands.kt` | 312 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesPolishedCrystal.kt` | 390 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesPrism.kt` | 361 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesPureRgb.kt` | 143 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesQuetzal.kt` | 844 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesRadicalRed.kt` | 750 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesRechargedYellow.kt` | 355 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesRecordKeepers.kt` | 832 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesRhythm.kt` | 805 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesRogue.kt` | 878 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesRowe.kt` | 847 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesSeaglass.kt` | 838 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesSoulGold.kt` | 933 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesSwordShield.kt` | 734 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesTeamRocketV3.kt` | 1048 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesTmt2.kt` | 849 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesUnbound.kt` | 687 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesWishes.kt` | 927 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemNamesYellow.kt` | 157 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemPocketsQuetzal.kt` | 246 |  | 0 |
| `com\pokedaisy\app\companion\data\ItemTextGame.kt` | 624 |  | 0 |
| `com\pokedaisy\app\companion\data\KeyCodes.kt` | 91 | object KeyCodes | 0 |
| `com\pokedaisy\app\companion\data\KeyItems.kt` | 39 | object KeyItems | 0 |
| `com\pokedaisy\app\companion\data\LetsGoGen.kt` | 5321 |  | 0 |
| `com\pokedaisy\app\companion\data\LevelCap.kt` | 112 | object LevelCap; class Site; class Found; class Cap | 0 |
| `com\pokedaisy\app\companion\data\LibraryKinds.kt` | 24 | enum class RomCategory; enum class LibraryView | 0 |
| `com\pokedaisy\app\companion\data\LittleEndianBytes.kt` | 54 | interface LittleEndianReader; class LittleEndianBytes | 0 |
| `com\pokedaisy\app\companion\data\LocalClock.kt` | 8 |  | 0 |
| `com\pokedaisy\app\companion\data\Logs.kt` | 17 | object Logs | 0 |
| `com\pokedaisy\app\companion\data\M4aSongs.kt` | 138 | class M4aSongs; class Signature | 0 |
| `com\pokedaisy\app\companion\data\MapMusicEmerald.kt` | 111 | object MapMusicEmerald | 0 |
| `com\pokedaisy\app\companion\data\MapMusicFireRed.kt` | 115 | object MapMusicFireRed | 0 |
| `com\pokedaisy\app\companion\data\MapSecData.kt` | 138 | class MapSecInfo | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataBrown.kt` | 245 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataBrownV601.kt` | 243 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataCeruleum.kt` | 219 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataCrystal.kt` | 495 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataCrystalClear.kt` | 616 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataDreamstone.kt` | 261 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataEmerald.kt` | 221 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataGlazed.kt` | 218 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataGoldSilver.kt` | 474 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataGsChronicles.kt` | 115 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataHns.kt` | 132 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataImperium.kt` | 229 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataLazarus.kt` | 137 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataMariomon.kt` | 446 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataOopsAllEevees.kt` | 115 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataOrangeIslands.kt` | 115 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataPolishedCrystal.kt` | 764 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataPrism.kt` | 574 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataPureRgb.kt` | 255 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataQuetzal.kt` | 278 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataRecordKeepers.kt` | 218 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataRhythm.kt` | 115 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataRogue.kt` | 222 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataRowe.kt` | 232 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataSoulGold.kt` | 325 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataSwordShield.kt` | 115 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataTeamRocketV3.kt` | 389 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataUnbound.kt` | 114 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataWishes.kt` | 240 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecDataYellow.kt` | 255 |  | 0 |
| `com\pokedaisy\app\companion\data\MapSecNamesRechargedYellow.kt` | 120 |  | 0 |
| `com\pokedaisy\app\companion\data\MemoryReader.kt` | 47 | interface MemoryReader; object InProcessReader; class RamSnapshot; class Buffers | 0 |
| `com\pokedaisy\app\companion\data\ModernEmerald.kt` | 119 | object ModernEmerald; class Settings | 0 |
| `com\pokedaisy\app\companion\data\ModernEmeraldGen.kt` | 2110 |  | 0 |
| `com\pokedaisy\app\companion\data\ModifiedUtf8.kt` | 53 |  | 0 |
| `com\pokedaisy\app\companion\data\MonArt.kt` | 320 | object MonArt; class Mon; enum class Source; class Raw; class Reader; class Rom | 0 |
| `com\pokedaisy\app\companion\data\MonArtSigsGen.kt` | 433 | object MonArtSigs | 0 |
| `com\pokedaisy\app\companion\data\MonomythGen.kt` | 2473 |  | 0 |
| `com\pokedaisy\app\companion\data\MonomythIcons.kt` | 89 | object MonomythIcons; class Streams | 0 |
| `com\pokedaisy\app\companion\data\MonStats.kt` | 140 | class MonStats; enum class StatKind | 0 |
| `com\pokedaisy\app\companion\data\MoveAdvice.kt` | 313 | class MoveStats; enum class MoveKind; class AdviceMon; enum class Verdict; class AdviceReason; class MoveAdvice; object MoveAdvisor; enum class Group | 0 |
| `com\pokedaisy\app\companion\data\MoveCategoriesGen.kt` | 26 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveData.kt` | 358 | class MoveInfo | 0 |
| `com\pokedaisy\app\companion\data\MoveDataAmethyst.kt` | 833 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataBrown.kt` | 259 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataBrownV601.kt` | 259 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataCelia.kt` | 1205 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataCeruleum.kt` | 939 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataCrystal.kt` | 256 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataCrystalLegacy.kt` | 256 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataDreamstone.kt` | 939 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataGlazed.kt` | 359 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataGsChronicles.kt` | 889 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataHns.kt` | 939 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataImperium.kt` | 942 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataLazarus.kt` | 941 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataMariomon.kt` | 1681 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataOopsAllEevees.kt` | 847 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataOrangeIslands.kt` | 359 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataPolishedCrystal.kt` | 279 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataPrism.kt` | 259 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataPureRgb.kt` | 170 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataQuetzal.kt` | 854 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataRadicalRed.kt` | 935 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataRechargedYellow.kt` | 360 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataRecordKeepers.kt` | 852 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataRhythm.kt` | 847 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataRogue.kt` | 854 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataRowe.kt` | 948 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataSeaglass.kt` | 939 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataSoulGold.kt` | 940 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataSwordShield.kt` | 847 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataTeamRocketV3.kt` | 939 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataTmt2.kt` | 1174 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataUnbound.kt` | 926 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataWishes.kt` | 939 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataYellow.kt` | 170 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveDataYellowLegacy.kt` | 170 |  | 0 |
| `com\pokedaisy\app\companion\data\MoveLearning.kt` | 101 | class LearnOption; enum class TmFit; class TmLearner; object MoveLearning | 0 |
| `com\pokedaisy\app\companion\data\MoveLearningWatch.kt` | 85 | class MoveLearningWatch | 0 |
| `com\pokedaisy\app\companion\data\MoveOrder.kt` | 93 | enum class MoveOrderResult | 0 |
| `com\pokedaisy\app\companion\data\MoveStatsGen.kt` | 578 |  | 0 |
| `com\pokedaisy\app\companion\data\NativeConfigsGen.kt` | 5723 |  | 0 |
| `com\pokedaisy\app\companion\data\NativeReader.kt` | 1074 | class NativeConfig; class QuetzalNames; class MapShape; class SummarySelect; class PcStorageLayout; class CfruStorage; class Bag3Layout; class Bag4Layout; class ItemFlagsBag; class PackedBagLayout | 0 |
| `com\pokedaisy\app\companion\data\NdsArt.kt` | 1656 | object NdsArt; class Names; class MonIcons; class Gen5Files; class Oam; class NameBanks; class DexFiles; class Narc | 0 |
| `com\pokedaisy\app\companion\data\NdsPortsGen.kt` | 39 |  | 0 |
| `com\pokedaisy\app\companion\data\Nuzlocke.kt` | 274 | enum class NuzlockeOutcome; class NuzlockeEncounter; class NuzlockeMon; class NuzlockeRules; class NuzlockeRun; class NuzlockePartyMon; class NuzlockeSample; class NuzlockeEvent; class FirstEncounter; class AreaUsed; class Dupe; class Caught; class Died; class DeadInParty; class NuzlockeTracker | 0 |
| `com\pokedaisy\app\companion\data\OdysseyGen.kt` | 1638 |  | 0 |
| `com\pokedaisy\app\companion\data\OriginHeartGold.kt` | 89 | object OriginHeartGold; class Data | 0 |
| `com\pokedaisy\app\companion\data\PartySwap.kt` | 22 | enum class PartySwapResult | 0 |
| `com\pokedaisy\app\companion\data\Pc.kt` | 69 | class PcFns | 0 |
| `com\pokedaisy\app\companion\data\PcMenuScript.kt` | 154 | object PcMenuScript | 0 |
| `com\pokedaisy\app\companion\data\PlayerLook.kt` | 730 | enum class LookEngine; enum class LookChar; enum class LookPart; object PlayerLook; class Scan; class Ref; class Block; class Pal; class Patch; class Worn; class Dressed; object LookArt; interface LookFingerprint; object Fingerprints | 0 |
| `com\pokedaisy\app\companion\data\PlayerLookSigsGen.kt` | 153 | enum class LookBlob | 0 |
| `com\pokedaisy\app\companion\data\Pokedex.kt` | 1988 | enum class DexFlagBlock; class DexFlags; class SpeciesInfoDex; class PokedexTables; class BaseStatsLayout; class PokedexState; class DexEntry; object PokedexSource; object Gen3Text | 0 |
| `com\pokedaisy\app\companion\data\PokegearMap.kt` | 123 | object PokegearMap | 0 |
| `com\pokedaisy\app\companion\data\PokemonCenter.kt` | 299 | object PokemonCenter; class Found; class Relearn; enum class CenterResult | 0 |
| `com\pokedaisy\app\companion\data\Poller.kt` | 1392 | class TelemetrySampler; interface PickAnswer; class Pick; object None; object Keep; object Seen | 0 |
| `com\pokedaisy\app\companion\data\PropertiesText.kt` | 92 | object PropertiesText | 0 |
| `com\pokedaisy\app\companion\data\QuetzalNamesGen.kt` | 4104 |  | 0 |
| `com\pokedaisy\app\companion\data\QuetzalV084Gen.kt` | 23 |  | 0 |
| `com\pokedaisy\app\companion\data\QuetzalV1Gen.kt` | 17 |  | 0 |
| `com\pokedaisy\app\companion\data\QuietPatches.kt` | 96 | object QuietPatches; class Found | 0 |
| `com\pokedaisy\app\companion\data\RandomizedRetail.kt` | 160 | class RandomizedRetailRom; class RandomizedGuide; object RandomizedRetail | 0 |
| `com\pokedaisy\app\companion\data\RandomizedRetailGen.kt` | 243 |  | 0 |
| `com\pokedaisy\app\companion\data\RechargedEmeraldGen.kt` | 2221 |  | 0 |
| `com\pokedaisy\app\companion\data\RegionMapLayoutsGen.kt` | 26 |  | 0 |
| `com\pokedaisy\app\companion\data\RegionMapModel.kt` | 265 | class RegionLayout; class MapTiles; class MapPick; class RegionMapMark; class RegionMapModel; object PlayerMapTile | 0 |
| `com\pokedaisy\app\companion\data\RegionMapWatch.kt` | 124 | object RegionMapWatch; class Watch | 0 |
| `com\pokedaisy\app\companion\data\RenegadePlatinum.kt` | 82 | object RenegadePlatinum; class Data | 0 |
| `com\pokedaisy\app\companion\data\RepelRefill.kt` | 22 | object RepelRefill | 0 |
| `com\pokedaisy\app\companion\data\RetailDumps.kt` | 79 | class RetailDump; object RetailDumps | 0 |
| `com\pokedaisy\app\companion\data\RetailDumpsGen.kt` | 8 |  | 0 |
| `com\pokedaisy\app\companion\data\RetailEngine.kt` | 117 | object RetailEngine; class Proof; class RetailEngineBuild; class Site | 0 |
| `com\pokedaisy\app\companion\data\RetailEngineGen.kt` | 183 |  | 0 |
| `com\pokedaisy\app\companion\data\RetailPortsGen.kt` | 89 |  | 0 |
| `com\pokedaisy\app\companion\data\ReusableTms.kt` | 102 | object ReusableTms; class Site | 0 |
| `com\pokedaisy\app\companion\data\RewindPolicy.kt` | 5 | object RewindPolicy | 0 |
| `com\pokedaisy\app\companion\data\RideOn.kt` | 153 | enum class RideVehicle; object RideOn; class Sprite | 0 |
| `com\pokedaisy\app\companion\data\RideVehiclesGen.kt` | 35 | object RideVehiclesGen; class Art | 0 |
| `com\pokedaisy\app\companion\data\RocketEditionGen.kt` | 1460 |  | 0 |
| `com\pokedaisy\app\companion\data\RomArt.kt` | 652 | object RomArt; class Image; class Party; object Png | 0 |
| `com\pokedaisy\app\companion\data\RomArtSigsGen.kt` | 311 | enum class RomBlob | 0 |
| `com\pokedaisy\app\companion\data\RomFiles.kt` | 89 | class FileLittleEndian | 0 |
| `com\pokedaisy\app\companion\data\RomIdentityReader.kt` | 74 | class RomIdentityReader | 0 |
| `com\pokedaisy\app\companion\data\RomItemText.kt` | 122 | class ItemDescTable; object RomItemText | 0 |
| `com\pokedaisy\app\companion\data\RomNames.kt` | 151 | class RomNames | 0 |
| `com\pokedaisy\app\companion\data\RomNameTables.kt` | 109 | class RomNameTable; object RomNameTables | 0 |
| `com\pokedaisy\app\companion\data\RomRegionMap.kt` | 242 | object RomRegionMap; class Data; class Parsed; interface Rom; class BytesRom; class FileRom | 0 |
| `com\pokedaisy\app\companion\data\SacredGold.kt` | 59 | object SacredGold; class Data | 0 |
| `com\pokedaisy\app\companion\data\save\Gen3BoxMon.kt` | 172 | class Gen3BoxMon | 0 |
| `com\pokedaisy\app\companion\data\save\Gen3Events.kt` | 66 | enum class Gen3Event; class Flags; enum class State | 0 |
| `com\pokedaisy\app\companion\data\save\Gen3Legal.kt` | 77 | object Gen3Legal; class Tables | 0 |
| `com\pokedaisy\app\companion\data\save\Gen3MonRules.kt` | 171 | enum class Gen3Gender; object Gen3Species; object Gen3Personality; object Gen3GameData; object Gen3StatCalc; object Gen3StatLimits; object Gen3Names | 0 |
| `com\pokedaisy\app\companion\data\save\Gen3SaveData.kt` | 660 | class BoxSlot; class MonRef; class Party; class Pc; class SaveEditRefused; class ItemStack; class Gen3SaveData; class Box; class PartyMon; class DexCounts; class Gen3SaveEditor | 0 |
| `com\pokedaisy\app\companion\data\save\Gen3SaveFile.kt` | 280 | enum class Gen3SaveFormat; enum class BagPocket; class PocketLayout; class Gen3SaveFile; enum class SlotStatus; class Parsed; class Ok; class Failed; class Slot | 0 |
| `com\pokedaisy\app\companion\data\save\Gen3Trade.kt` | 191 | class TradeSide; object Gen3Trade; interface TradeRules; class TradeRefused | 0 |
| `com\pokedaisy\app\companion\data\save\Gen4Save.kt` | 1193 | enum class Gen4Layout; class Gen4SaveFile; class Parsed; class Ok; class Failed; class Check; class Check; class Gen4BoxMon; class Gen4GameData; class Gen4SaveData; class Gen4SaveEditor | 0 |
| `com\pokedaisy\app\companion\data\save\Gen4Trade.kt` | 97 | object Gen4Trade | 0 |
| `com\pokedaisy\app\companion\data\save\Gen5Save.kt` | 897 | enum class Gen5Layout; class Gen5SaveFile; class Parsed; class Ok; class Failed; class Gen5BoxMon; class Gen5GameData; class Gen5SaveData; class Gen5SaveEditor; class Pocket | 0 |
| `com\pokedaisy\app\companion\data\save\Gen5Trade.kt` | 97 | object Gen5Trade | 0 |
| `com\pokedaisy\app\companion\data\save\MissingDex.kt` | 149 | object MissingDex; enum class Way; class Owned; class Entry | 0 |
| `com\pokedaisy\app\companion\data\save\PalPark.kt` | 212 | object PalPark; class Name | 0 |
| `com\pokedaisy\app\companion\data\save\PalParkTablesGen.kt` | 92 | object PalParkChars | 0 |
| `com\pokedaisy\app\companion\data\save\PokeTransfer.kt` | 112 | object PokeTransfer | 0 |
| `com\pokedaisy\app\companion\data\save\RomMonIcons.kt` | 111 | class RomMonIcons | 0 |
| `com\pokedaisy\app\companion\data\save\RomMonSprites.kt` | 71 | class RomMonSprites | 0 |
| `com\pokedaisy\app\companion\data\save\SaveCollection.kt` | 32 | object SaveCollection; class Item; enum class Sort | 0 |
| `com\pokedaisy\app\companion\data\save\SaveGen4ItemsGen.kt` | 51 |  | 0 |
| `com\pokedaisy\app\companion\data\save\SaveModel.kt` | 195 | interface SaveMon; class PartyEntry; interface MonSave; enum class BoxSort; class EditorSnapshot; interface MonSaveEditor; interface SaveGameData; enum class PocketKind; class SavePocket; class DexSummary; interface TrainerBagEditor | 0 |
| `com\pokedaisy\app\companion\data\save\SaveSpeciesGen.kt` | 181 |  | 0 |
| `com\pokedaisy\app\companion\data\save\SaveTablesGen.kt` | 3841 |  | 0 |
| `com\pokedaisy\app\companion\data\save\SpeciesDexGen.kt` | 80 | class TradeEvolution | 0 |
| `com\pokedaisy\app\companion\data\save\TradeBack.kt` | 64 | object TradeBack | 0 |
| `com\pokedaisy\app\companion\data\ScenicFly.kt` | 344 | object ScenicFly; class MapId; class Conn; class Placed; class World; class Grid; class Edge; class LongHeap | 0 |
| `com\pokedaisy\app\companion\data\ShinyHunt.kt` | 39 | class ShinyHunt; class Step | 0 |
| `com\pokedaisy\app\companion\data\ShinyOdds.kt` | 593 | object ShinyOdds; class Target; interface FoeTarget; interface FoeRoller; class Roller; class DsTarget; class DsRoller; class GbTarget; class GbRoller | 0 |
| `com\pokedaisy\app\companion\data\ShopWatch.kt` | 73 | object ShopWatch | 0 |
| `com\pokedaisy\app\companion\data\Smol.kt` | 178 | object Smol; class BitReader | 0 |
| `com\pokedaisy\app\companion\data\SnapshotCache.kt` | 171 | object SnapshotCache | 0 |
| `com\pokedaisy\app\companion\data\SnapshotView.kt` | 620 | class MoveVsFoe; class MoveView; class MonView; class ExpProgress; class ItemView; class LocationView; class BestEffortView; class GameOption; class GamePickerView; class SnapshotView; class BoxesView; class BoxView | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNames.kt` | 389 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesAmethyst.kt` | 1258 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesAmethystV141.kt` | 1273 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesBrown.kt` | 236 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesCelia.kt` | 422 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesCeruleum.kt` | 1529 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesCrystal.kt` | 256 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesDreamstone.kt` | 1528 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesGaia.kt` | 915 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesGlazed.kt` | 409 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesGsChronicles.kt` | 1293 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesHns.kt` | 1433 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesImperium.kt` | 1540 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesLazarus.kt` | 673 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesMariomon.kt` | 1377 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesNationalDex.kt` | 1039 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesOopsAllEevees.kt` | 1247 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesOrangeIslands.kt` | 392 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesPolishedCrystal.kt` | 345 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesPrism.kt` | 260 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesPureRgb.kt` | 156 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesQuetzal.kt` | 1534 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesRadicalRed.kt` | 1355 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesRechargedYellow.kt` | 392 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesRecordKeepers.kt` | 1534 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesRhythm.kt` | 1523 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesRogue.kt` | 1676 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesRowe.kt` | 1470 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesSoulGold.kt` | 1044 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesSwordShield.kt` | 1247 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesTeamRocketV3.kt` | 1685 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesTmt2.kt` | 1654 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesUnbound.kt` | 1271 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesWishes.kt` | 1585 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesNamesYellow.kt` | 156 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypes.kt` | 390 | class SpeciesTypes | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesBrown.kt` | 257 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesCelia.kt` | 419 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesCeruleum.kt` | 1528 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesCrystal.kt` | 256 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesDreamstone.kt` | 1527 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesGlazed.kt` | 408 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesGsChronicles.kt` | 1293 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesHns.kt` | 1432 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesImperium.kt` | 1539 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesLazarus.kt` | 672 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesMariomon.kt` | 1376 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesOopsAllEevees.kt` | 1247 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesOrangeIslands.kt` | 391 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesPolishedCrystal.kt` | 381 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesPrism.kt` | 259 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesPureRgb.kt` | 156 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesQuetzal.kt` | 1533 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesRadicalRed.kt` | 1355 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesRecordKeepers.kt` | 1533 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesRhythm.kt` | 1523 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesRogue.kt` | 1675 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesRowe.kt` | 1469 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesSeaglass.kt` | 507 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesSoulGold.kt` | 1043 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesSwordShield.kt` | 1247 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesTeamRocketV3.kt` | 1684 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesTmt2.kt` | 1650 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesUnbound.kt` | 1297 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesWishes.kt` | 1584 |  | 0 |
| `com\pokedaisy\app\companion\data\SpeciesTypesYellow.kt` | 156 |  | 0 |
| `com\pokedaisy\app\companion\data\SpritePack.kt` | 146 | object SpritePack; interface Item; class Hero; class Text; class Mon; class Result; class NotAPack | 0 |
| `com\pokedaisy\app\companion\data\StateFiles.kt` | 101 | class StateFiles | 0 |
| `com\pokedaisy\app\companion\data\StateResume.kt` | 52 | class StateResume | 0 |
| `com\pokedaisy\app\companion\data\TeamRocketGen.kt` | 4830 |  | 0 |
| `com\pokedaisy\app\companion\data\Telemetry.kt` | 210 | class Mon; class BattleMon; class Item; class MoveLearningPrompt; class Telemetry; class PcBoxes; class PcBox; class IconTables; class TelemetryDecodeException | 0 |
| `com\pokedaisy\app\companion\data\TextFormat.kt` | 24 |  | 0 |
| `com\pokedaisy\app\companion\data\TextLook.kt` | 241 | enum class TextPart; class CodeSig; object TextLook; object TextArt | 0 |
| `com\pokedaisy\app\companion\data\TextLookSigsGen.kt` | 22 | enum class TextBlob; object TextLookCode | 0 |
| `com\pokedaisy\app\companion\data\TmTeach.kt` | 177 | class TmFns | 0 |
| `com\pokedaisy\app\companion\data\TradeEvolution.kt` | 108 | class TradeEvoFns; enum class TradeEvoResult | 0 |
| `com\pokedaisy\app\companion\data\TrainerCard.kt` | 514 | enum class CardStyle; class TrainerCardSave; class CardIcon; class TrainerCardInfo | 0 |
| `com\pokedaisy\app\companion\data\TrainerCardArt.kt` | 793 | object TrainerCardArt; class Blobs; class Art; class Layout; enum class GlyphCols; class Words; class EuroKanto; class EuroHoenn; class Text | 0 |
| `com\pokedaisy\app\companion\data\TypeChart.kt` | 115 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartBrown.kt` | 234 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartCelia.kt` | 260 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartCeruleum.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartCrystal.kt` | 137 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartDreamstone.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartGlazed.kt` | 149 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartHns.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartImperium.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartLazarus.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartMariomon.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartOrangeIslands.kt` | 153 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartPolishedCrystal.kt` | 150 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartPrism.kt` | 198 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartPureRgb.kt` | 137 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartQuetzal.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartRecordKeepers.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartRogue.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartRowe.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartSoulGold.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartTeamRocketV3.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartTmt2.kt` | 3065 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartUnbound.kt` | 145 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartUtil.kt` | 217 | class TypeMatchup; class TypeMatchups; class MoveInfoLookup | 0 |
| `com\pokedaisy\app\companion\data\TypeChartWishes.kt` | 147 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartYellow.kt` | 107 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeChartYellowLegacy.kt` | 104 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeNames.kt` | 54 |  | 0 |
| `com\pokedaisy\app\companion\data\TypeNamesCelia.kt` | 46 |  | 0 |
| `com\pokedaisy\app\companion\data\UltraVioletGen.kt` | 29 |  | 0 |
| `com\pokedaisy\app\companion\data\UnboundIconSource.kt` | 147 | object UnboundIconSource | 0 |
| `com\pokedaisy\app\companion\data\UnboundTextFrGen.kt` | 3037 |  | 0 |
| `com\pokedaisy\app\companion\data\UnboundTextItGen.kt` | 3129 |  | 0 |
| `com\pokedaisy\app\companion\data\WildEncounters.kt` | 138 | object WildEncounters | 0 |
| `com\pokedaisy\app\companion\data\WishesRandomizer.kt` | 124 | object WishesRandomizer; class SpeciesInfoView; object GuideRandomizer | 0 |
| `com\pokedaisy\app\companion\data\YellowLanguages.kt` | 21 |  | 0 |
| `com\pokedaisy\app\companion\data\YellowTextDeGen.kt` | 728 |  | 0 |
| `com\pokedaisy\app\companion\data\YellowTextEsGen.kt` | 728 |  | 0 |
| `com\pokedaisy\app\companion\data\YellowTextFrGen.kt` | 728 |  | 0 |
| `com\pokedaisy\app\companion\data\YellowTextItGen.kt` | 728 |  | 0 |
| `com\pokedaisy\app\companion\DeltaSkin.kt` | 281 | enum class SkinSystem; class SkinRect; class SkinEdges; class SkinItem; class SkinRepresentation; class DeltaSkin; object TouchDirs; class SkinFit; class Placed | 0 |
| `com\pokedaisy\app\companion\DeltaSkinStore.kt` | 164 | class InstalledSkin; class DeltaSkinStore; class ImportResult | 0 |
| `com\pokedaisy\app\companion\DeviceBattery.kt` | 13 | class BatteryStatus; object DeviceBattery | 0 |
| `com\pokedaisy\app\companion\Discord.kt` | 9 | object Discord | 0 |
| `com\pokedaisy\app\companion\DsCoreSettings.kt` | 65 | enum class DsCore | 0 |
| `com\pokedaisy\app\companion\DsLayoutSettings.kt` | 115 | enum class DsLayout; class DsBox; class DsArrangement; object DsLayouts | 0 |
| `com\pokedaisy\app\companion\FavoriteItems.kt` | 25 | object FavoriteItems | 0 |
| `com\pokedaisy\app\companion\FeatureTips.kt` | 174 | enum class TipId; class TipRecord; interface TipStore; class TipScheduler; object FeatureTips | 0 |
| `com\pokedaisy\app\companion\FieldHudSettings.kt` | 57 | enum class FieldHudLayout; enum class FieldHudLook; enum class FieldHudSize; enum class FieldHudPart; class FieldHudStyle | 0 |
| `com\pokedaisy\app\companion\FieldItemUse.kt` | 57 | class FieldItemUse | 0 |
| `com\pokedaisy\app\companion\FlyAction.kt` | 19 | interface FlyAction | 0 |
| `com\pokedaisy\app\companion\FoldPosture.kt` | 53 | enum class FoldMode; class FoldPosture; enum class Kind | 0 |
| `com\pokedaisy\app\companion\GameActions.kt` | 102 | class GameActions; enum class Source | 0 |
| `com\pokedaisy\app\companion\GameBattleInput.kt` | 71 | class GameBattleInput | 0 |
| `com\pokedaisy\app\companion\GameBindings.kt` | 25 | class GameBindings | 0 |
| `com\pokedaisy\app\companion\GameCheats.kt` | 72 | class GameCheats | 0 |
| `com\pokedaisy\app\companion\GameOptions.kt` | 243 | class GameOptions; class Discovery; class Patches; class Inputs | 0 |
| `com\pokedaisy\app\companion\GamePickActions.kt` | 12 | class GamePickActions | 0 |
| `com\pokedaisy\app\companion\GameRuntime.kt` | 203 | class GameRuntime | 0 |
| `com\pokedaisy\app\companion\GameSampler.kt` | 57 | class GameSampler | 0 |
| `com\pokedaisy\app\companion\i18n\Fold.kt` | 48 |  | 0 |
| `com\pokedaisy\app\companion\i18n\guide\GuideTextEmerald.kt` | 276 |  | 0 |
| `com\pokedaisy\app\companion\i18n\guide\GuideTextFireRed.kt` | 275 |  | 0 |
| `com\pokedaisy\app\companion\i18n\guide\GuideTextQuetzal.kt` | 74 |  | 0 |
| `com\pokedaisy\app\companion\i18n\guide\GuideTextRubySapphire.kt` | 44 |  | 0 |
| `com\pokedaisy\app\companion\i18n\guide\GuideTextUnbound.kt` | 31 |  | 0 |
| `com\pokedaisy\app\companion\i18n\GuideText.kt` | 21 |  | 0 |
| `com\pokedaisy\app\companion\i18n\L10n.kt` | 133 | enum class AppLanguage; class Tr; object L10n | 0 |
| `com\pokedaisy\app\companion\i18n\Tables.kt` | 24 |  | 0 |
| `com\pokedaisy\app\companion\i18n\TrCompanion.kt` | 451 |  | 0 |
| `com\pokedaisy\app\companion\i18n\TrCompanionInfo.kt` | 248 |  | 0 |
| `com\pokedaisy\app\companion\i18n\TrCoop.kt` | 95 |  | 0 |
| `com\pokedaisy\app\companion\i18n\TrCoopBattle.kt` | 24 |  | 0 |
| `com\pokedaisy\app\companion\i18n\TrCoopLock.kt` | 40 |  | 0 |
| `com\pokedaisy\app\companion\i18n\TrCore.kt` | 62 |  | 0 |
| `com\pokedaisy\app\companion\i18n\TrLibrary.kt` | 611 |  | 0 |
| `com\pokedaisy\app\companion\i18n\TrSettings.kt` | 745 |  | 0 |
| `com\pokedaisy\app\companion\ItemUse.kt` | 99 | interface ItemUse; class CenterSupport | 0 |
| `com\pokedaisy\app\companion\KeyCapture.kt` | 137 | class KeyCapture; class Request | 0 |
| `com\pokedaisy\app\companion\LegacyLibraryStore.kt` | 57 | class LegacyLibraryStore | 0 |
| `com\pokedaisy\app\companion\LibraryAddedDates.kt` | 64 | class LibraryAddedDates; class Entry; object LibraryAddedFiles | 0 |
| `com\pokedaisy\app\companion\LibraryCoordinator.kt` | 67 | enum class LibrarySection; class LibraryActions; class LibraryCoordinator; enum class Change; enum class Dialog | 0 |
| `com\pokedaisy\app\companion\LibraryPreferences.kt` | 84 | enum class LibrarySort; class LibraryPreferences; class Storage; class Record | 0 |
| `com\pokedaisy\app\companion\LibraryProjection.kt` | 29 | class LibraryProjection | 0 |
| `com\pokedaisy\app\companion\LightCompanion.kt` | 61 | enum class LightCompanionMode; object LightCompanion | 0 |
| `com\pokedaisy\app\companion\NewFeatures.kt` | 290 | object NewFeatures | 0 |
| `com\pokedaisy\app\companion\Nuzlocke.kt` | 93 | object Nuzlocke | 0 |
| `com\pokedaisy\app\companion\PlaybackPolicy.kt` | 41 | object PlaybackPolicy; enum class Scene | 0 |
| `com\pokedaisy\app\companion\PokemonPicturesSwitch.kt` | 15 | object PokemonPicturesSwitch | 0 |
| `com\pokedaisy\app\companion\PreferenceStore.kt` | 25 | interface PreferenceStore; class PreferenceEdit | 0 |
| `com\pokedaisy\app\companion\PrefsCompanionSettings.kt` | 140 | class PrefsCompanionSettings; enum class Change | 0 |
| `com\pokedaisy\app\companion\QuickMenuSettings.kt` | 53 | enum class QuickAction; enum class QuickMenuStyle | 0 |
| `com\pokedaisy\app\companion\SaveImportFlow.kt` | 54 | class SaveImportFlow; class Request; class Pending; enum class Failure; class Problem | 0 |
| `com\pokedaisy\app\companion\SetupFlow.kt` | 53 | class SetupFlow; enum class Exit; class Visit | 0 |
| `com\pokedaisy\app\companion\SmartFf.kt` | 26 |  | 0 |
| `com\pokedaisy\app\companion\StateSlotController.kt` | 81 | class StateSlotController | 0 |
| `com\pokedaisy\app\companion\StateSlots.kt` | 29 | interface StateSlots; class Slot | 0 |
| `com\pokedaisy\app\companion\StoredCompanionSettings.kt` | 176 | interface StoredCompanionSettings | 0 |
| `com\pokedaisy\app\companion\SupportAsk.kt` | 21 | object SupportAsk; enum class Site | 0 |
| `com\pokedaisy\app\companion\TelemetryStore.kt` | 187 | class TelemetryStore | 0 |
| `com\pokedaisy\app\companion\TouchControlsSettings.kt` | 262 | enum class TouchShow; enum class TouchPreset; enum class TouchLook; enum class TouchColors; enum class TouchPosition; enum class TouchButton; enum class TouchSize; class TouchPlace; enum class Anchor; class TouchLayout; class TouchControlsStyle; class TouchStage | 0 |
| `com\pokedaisy\app\companion\TouchStyleCodec.kt` | 58 | object TouchStyleCodec | 0 |
| `com\pokedaisy\app\companion\ui\AchievementsScreen.kt` | 687 | object AchievementBadges; enum class AchievementFilter; class AchievementFocus; object AchievementPopupRoute; object AchievementIcons | 12 |
| `com\pokedaisy\app\companion\ui\AppPages.kt` | 310 | class SetupRomsModel; class SetupSaveFolder; class SetupSavesModel; object AppLinks | 12 |
| `com\pokedaisy\app\companion\ui\AreaMapView.kt` | 219 | object AreaMapChoice | 4 |
| `com\pokedaisy\app\companion\ui\AspectPicker.kt` | 192 |  | 3 |
| `com\pokedaisy\app\companion\ui\AssetImages.kt` | 191 | object GameArt | 6 |
| `com\pokedaisy\app\companion\ui\BatteryIndicator.kt` | 70 |  | 1 |
| `com\pokedaisy\app\companion\ui\BattleButtons.kt` | 318 | enum class BattleButtonsWindow | 4 |
| `com\pokedaisy\app\companion\ui\BattleControlsGen5.kt` | 1430 | enum class Gen5Page; class G5; class LabelColors; enum class Gen5Word | 26 |
| `com\pokedaisy\app\companion\ui\BattleControlsScreen.kt` | 959 |  | 22 |
| `com\pokedaisy\app\companion\ui\BattleFocusScreen.kt` | 246 |  | 5 |
| `com\pokedaisy\app\companion\ui\BattleInfoScreen.kt` | 929 |  | 25 |
| `com\pokedaisy\app\companion\ui\BattleLists.kt` | 334 |  | 6 |
| `com\pokedaisy\app\companion\ui\BattleStyleIntro.kt` | 125 | class PreviewBattleInput | 2 |
| `com\pokedaisy\app\companion\ui\Blink.kt` | 35 |  | 1 |
| `com\pokedaisy\app\companion\ui\BoxesScreen.kt` | 1051 | class BoxesUiState; class BoxSwapAnim; class SwapArt; class Trim; object PcColors; object BoxWallpapers; enum class Pattern; class Paper | 14 |
| `com\pokedaisy\app\companion\ui\CategoryArt.kt` | 86 | class CategoryLook; object CategoryLooks; object PixelFont | 1 |
| `com\pokedaisy\app\companion\ui\CfruPartyStylesGen.kt` | 90 |  | 0 |
| `com\pokedaisy\app\companion\ui\CheatAddForm.kt` | 82 |  | 1 |
| `com\pokedaisy\app\companion\ui\ClickSound.kt` | 49 |  | 0 |
| `com\pokedaisy\app\companion\ui\CompanionBack.kt` | 42 | class CompanionBack; class Entry | 2 |
| `com\pokedaisy\app\companion\ui\CompanionKeys.kt` | 185 | enum class MenuKey; class CompanionKeys; class Entry; class StickEntry; class FocusStarts; class Action | 4 |
| `com\pokedaisy\app\companion\ui\CompanionScreen.kt` | 1428 | object CompanionStatusBar; object GameStart | 13 |
| `com\pokedaisy\app\companion\ui\CompanionSettingsScreen.kt` | 1293 | enum class Page; class SettingsUiState; class Selector; class Confirm | 1 |
| `com\pokedaisy\app\companion\ui\CompanionSkin.kt` | 500 | enum class SkinShadow; class SkinColors; class SkinHud; class CompanionSkin; object CompanionSkins | 0 |
| `com\pokedaisy\app\companion\ui\Components.kt` | 267 | class NotchedShape; class PixelCornerShape | 11 |
| `com\pokedaisy\app\companion\ui\CoopBattleOverlays.kt` | 96 | class CoopOverlayState | 1 |
| `com\pokedaisy\app\companion\ui\CoopBattleUi.kt` | 89 | class CoopJoinPromptState | 6 |
| `com\pokedaisy\app\companion\ui\CoopLockUi.kt` | 136 | interface CoopLockAsk; class Ask | 2 |
| `com\pokedaisy\app\companion\ui\CoopUi.kt` | 433 | class CoopSaveChoice; class CoopPairActions; enum class CoopPairTab; class CoopRoomsUi; class CoopPairView | 16 |
| `com\pokedaisy\app\companion\ui\DaisyBackdrop.kt` | 175 | class Blob; class Petal | 1 |
| `com\pokedaisy\app\companion\ui\DeviceDates.kt` | 16 |  | 0 |
| `com\pokedaisy\app\companion\ui\DexDetailPages.kt` | 370 | enum class DexSection; class FamilyRow; class AreaPlace; class DexMoves | 7 |
| `com\pokedaisy\app\companion\ui\DocsScreen.kt` | 457 | interface DocsSource; object DocsSources; class DocsUiState; enum class Status | 11 |
| `com\pokedaisy\app\companion\ui\DsBackdrops.kt` | 183 | enum class DsPattern; class BattleTones | 3 |
| `com\pokedaisy\app\companion\ui\DsBattleMenu.kt` | 1045 | class DsBattleMenuState; enum class DsLook; class DsButtonColors; class PtButtonColors | 19 |
| `com\pokedaisy\app\companion\ui\DsLayoutPicker.kt` | 135 |  | 2 |
| `com\pokedaisy\app\companion\ui\DsTouchWindow.kt` | 301 |  | 4 |
| `com\pokedaisy\app\companion\ui\ExpandIntro.kt` | 89 |  | 1 |
| `com\pokedaisy\app\companion\ui\FeatureTip.kt` | 311 | class FeatureTip; object FlyStyleAsk; object BattleRetryAsk | 6 |
| `com\pokedaisy\app\companion\ui\FieldHud.kt` | 1842 | enum class FieldHudPanel; class HudWild; class HudInk; object FieldHudFit; class HudParts; enum class CornerPart; class HudCornerItem; object HudGlassLook; object HudWhiteGlassLook; object HudWindowLook | 46 |
| `com\pokedaisy\app\companion\ui\GameFieldHud.kt` | 6 |  | 0 |
| `com\pokedaisy\app\companion\ui\GamePanelLayout.kt` | 48 |  | 0 |
| `com\pokedaisy\app\companion\ui\GamePicker.kt` | 201 |  | 7 |
| `com\pokedaisy\app\companion\ui\GamePicture.kt` | 26 |  | 1 |
| `com\pokedaisy\app\companion\ui\GameQuickActions.kt` | 103 | class GameQuickActions | 0 |
| `com\pokedaisy\app\companion\ui\GameScreenState.kt` | 149 | class PortraitPanelState; class GameScreenState; class GameScreenFrames | 0 |
| `com\pokedaisy\app\companion\ui\GameStatusBar.kt` | 117 |  | 2 |
| `com\pokedaisy\app\companion\ui\GbaMenu.kt` | 1224 | object OptionColors; interface OptionLook; object Live; class RainbowColors; class OverlayStart; class OverlayStack; class Entry | 16 |
| `com\pokedaisy\app\companion\ui\GbaPartySlot.kt` | 503 | class Px; class PartySlotAssets | 2 |
| `com\pokedaisy\app\companion\ui\GbaSlider.kt` | 213 | class SettingSlider | 3 |
| `com\pokedaisy\app\companion\ui\GbaText.kt` | 326 | class GbaTextMetrics | 8 |
| `com\pokedaisy\app\companion\ui\GuideScreen.kt` | 591 | class GuideSource; class GuideUiState | 6 |
| `com\pokedaisy\app\companion\ui\ImagePixels.kt` | 36 | interface PictureCodec | 0 |
| `com\pokedaisy\app\companion\ui\ItemPartyPicker.kt` | 127 | class ItemPick | 3 |
| `com\pokedaisy\app\companion\ui\ItemsScreen.kt` | 1717 | enum class ItemSort; object OwnItemNames; class BagPalette; class HgssBagState; class ItemNotice | 15 |
| `com\pokedaisy\app\companion\ui\ItemToast.kt` | 158 | class ItemGain | 2 |
| `com\pokedaisy\app\companion\ui\KeyCaptureUi.kt` | 116 |  | 3 |
| `com\pokedaisy\app\companion\ui\LibraryIcons.kt` | 567 | object LibraryIcons | 0 |
| `com\pokedaisy\app\companion\ui\LibraryNavigationDialogs.kt` | 18 |  | 1 |
| `com\pokedaisy\app\companion\ui\LibraryScreen.kt` | 493 | enum class LibrarySupport; class LibraryGame; object LibraryBadgeColors; class LibraryMenuItem; class LibraryPresentation; class LibraryFocus | 15 |
| `com\pokedaisy\app\companion\ui\LibraryTools.kt` | 631 | class LibraryTool; object ToolIcons | 4 |
| `com\pokedaisy\app\companion\ui\LinkSlots.kt` | 44 |  | 1 |
| `com\pokedaisy\app\companion\ui\LogoGen.kt` | 49 |  | 0 |
| `com\pokedaisy\app\companion\ui\MapScreen.kt` | 1149 | class MapSelection; enum class MapLabelStyle | 11 |
| `com\pokedaisy\app\companion\ui\MonDetailScreen.kt` | 1056 |  | 25 |
| `com\pokedaisy\app\companion\ui\MonStatsSection.kt` | 289 | class StatCells | 8 |
| `com\pokedaisy\app\companion\ui\MoreScreen.kt` | 143 |  | 2 |
| `com\pokedaisy\app\companion\ui\MoveDetailPage.kt` | 248 | class AttackChart | 4 |
| `com\pokedaisy\app\companion\ui\MoveLearningHudCard.kt` | 105 |  | 1 |
| `com\pokedaisy\app\companion\ui\MoveLearnUi.kt` | 201 | class LearnContext | 8 |
| `com\pokedaisy\app\companion\ui\NuzlockeScreen.kt` | 187 |  | 3 |
| `com\pokedaisy\app\companion\ui\PalParkScreen.kt` | 173 | class PalParkState | 1 |
| `com\pokedaisy\app\companion\ui\PanelResizeHandle.kt` | 68 |  | 1 |
| `com\pokedaisy\app\companion\ui\PartyScreen.kt` | 1164 | class PartySlotColors; class HpBarColors; class PartyPalette; class SlotGeometry | 8 |
| `com\pokedaisy\app\companion\ui\PartySlotStyle.kt` | 107 | class PartySlotStyle; class DiagonalBand; object PartySlotLayout | 0 |
| `com\pokedaisy\app\companion\ui\PartySlotStylesGen.kt` | 112 |  | 0 |
| `com\pokedaisy\app\companion\ui\PcBoxesScreen.kt` | 596 | class PcBoxesState; enum class Page; enum class DetailTab; class Editing; object Money; object Coins; class Stack; class AddItem; class NewStack; class HeldItem; class Move; class Nature; class Ability; class Level; class Friendship; class Nickname; class Stat; class Release; class RenameBox; class SortBox; object Search; class Dex; class Event; enum class DexAction | 12 |
| `com\pokedaisy\app\companion\ui\PerformanceOverlay.kt` | 142 | class PerfReading; class Stat | 2 |
| `com\pokedaisy\app\companion\ui\PixelIcons.kt` | 799 | object PixelIcons | 10 |
| `com\pokedaisy\app\companion\ui\PixelShapes.kt` | 147 | class Corner; class PixelRoundedShape | 0 |
| `com\pokedaisy\app\companion\ui\PlayerLookPicker.kt` | 208 |  | 2 |
| `com\pokedaisy\app\companion\ui\PokedexScreen.kt` | 621 | enum class DexFilter; class DexUiState; class DexOrder | 15 |
| `com\pokedaisy\app\companion\ui\PokeTransferScreen.kt` | 172 | class PokeTransferState | 1 |
| `com\pokedaisy\app\companion\ui\PortraitPanel.kt` | 187 | object PortraitLayout; class Tap; enum class Grip; class Arrangement | 1 |
| `com\pokedaisy\app\companion\ui\ProduceKeyed.kt` | 33 | class KeyedProduceScope | 1 |
| `com\pokedaisy\app\companion\ui\QuickMenu.kt` | 1086 | interface QuickActions; class QuickMenuState; class RingPlaces; class HealShow | 13 |
| `com\pokedaisy\app\companion\ui\QuickViewPills.kt` | 179 | object QuickViewLooks | 2 |
| `com\pokedaisy\app\companion\ui\SaveBagScreen.kt` | 405 |  | 8 |
| `com\pokedaisy\app\companion\ui\SaveCollectionScreen.kt` | 207 | class CollectionState | 2 |
| `com\pokedaisy\app\companion\ui\SaveMissingPage.kt` | 109 | class MissingView; enum class MissingFilter | 2 |
| `com\pokedaisy\app\companion\ui\SaveMonPage.kt` | 287 |  | 10 |
| `com\pokedaisy\app\companion\ui\SaveTrainerPage.kt` | 113 |  | 4 |
| `com\pokedaisy\app\companion\ui\SeasonalThemeWindow.kt` | 122 |  | 2 |
| `com\pokedaisy\app\companion\ui\SettingIcons.kt` | 92 |  | 0 |
| `com\pokedaisy\app\companion\ui\SettingRows.kt` | 714 | class SettingRow; object SettingsLook | 13 |
| `com\pokedaisy\app\companion\ui\SharedGameScreen.kt` | 146 |  | 1 |
| `com\pokedaisy\app\companion\ui\SidePanel.kt` | 331 |  | 9 |
| `com\pokedaisy\app\companion\ui\SidePanelState.kt` | 75 | class SidePanelState; class Arrangement | 0 |
| `com\pokedaisy\app\companion\ui\StatesScreen.kt` | 281 | object StateThumbs | 2 |
| `com\pokedaisy\app\companion\ui\StyledPanels.kt` | 122 |  | 3 |
| `com\pokedaisy\app\companion\ui\SuggestionsScreen.kt` | 262 | class Suggestion | 4 |
| `com\pokedaisy\app\companion\ui\SupportWindow.kt` | 149 |  | 2 |
| `com\pokedaisy\app\companion\ui\TabIcons.kt` | 261 | object TabIcons; class TabIcon | 0 |
| `com\pokedaisy\app\companion\ui\TextInputFocus.kt` | 17 | class TextInputFocus | 0 |
| `com\pokedaisy\app\companion\ui\theme\AppFont.kt` | 55 | enum class AppFont; object AppFonts | 0 |
| `com\pokedaisy\app\companion\ui\theme\DarkMode.kt` | 51 | enum class DarkModeSetting; object DarkMode; interface ThemeStore | 0 |
| `com\pokedaisy\app\companion\ui\theme\FontSource.kt` | 26 | interface FontSource | 0 |
| `com\pokedaisy\app\companion\ui\theme\NightColors.kt` | 97 |  | 0 |
| `com\pokedaisy\app\companion\ui\theme\PrefsThemeStore.kt` | 9 | class PrefsThemeStore | 0 |
| `com\pokedaisy\app\companion\ui\theme\Seasons.kt` | 64 | object ThemeClock; enum class Season | 0 |
| `com\pokedaisy\app\companion\ui\theme\Theme.kt` | 761 | class ThemeSpec; object AppColors; class GameBackground | 8 |
| `com\pokedaisy\app\companion\ui\theme\ThemeMotifs.kt` | 207 | class ThemeMotif; object ThemeMotifs | 0 |
| `com\pokedaisy\app\companion\ui\theme\UiStyle.kt` | 324 | enum class UiStyle; object UiStyles; class UiStylePalette; class CellColors; class KeyColors | 0 |
| `com\pokedaisy\app\companion\ui\TouchControls.kt` | 914 | class TouchInput; class PadPaint; class TouchPressed; class TouchHits; class TouchHitModel; class TouchPressTracker | 3 |
| `com\pokedaisy\app\companion\ui\TouchControlsPage.kt` | 318 | class TouchSkinUi | 2 |
| `com\pokedaisy\app\companion\ui\TouchEditorState.kt` | 57 | class TouchEditorState; class Request | 1 |
| `com\pokedaisy\app\companion\ui\TouchGeometry.kt` | 495 | object TouchGeometry; enum class Shape; class Item; class Placed; class Builder | 0 |
| `com\pokedaisy\app\companion\ui\TouchInputRegions.kt` | 22 |  | 0 |
| `com\pokedaisy\app\companion\ui\TouchSkins.kt` | 96 | object SkinImages | 1 |
| `com\pokedaisy\app\companion\ui\TradeScreen.kt` | 323 | class TradeState; class Trip; enum class Kind | 3 |
| `com\pokedaisy\app\companion\ui\TrainerCardScreen.kt` | 138 |  | 2 |
| `com\pokedaisy\app\companion\ui\Tweaks.kt` | 35 | object CompanionTweaks; enum class Tweak | 0 |
| `com\pokedaisy\app\companion\ui\WhatsNewWindow.kt` | 118 |  | 3 |
| `com\pokedaisy\app\companion\ui\XyBattleMenu.kt` | 438 | class XyAction | 7 |
| `com\pokedaisy\app\companion\ui\XyFieldHud.kt` | 403 | class XyMapSpot; class XyWildRow; enum class XyPanel | 5 |
| `com\pokedaisy\app\companion\ui\XyParty.kt` | 319 | object XyColors; class XyTint | 4 |
| `com\pokedaisy\app\companion\WhatsNew.kt` | 237 | object WhatsNew; class Section; class Notes | 0 |
| `com\pokedaisy\app\CompanionColors.kt` | 196 | object CompanionColors | 1 |
| `com\pokedaisy\app\CompanionFocus.kt` | 209 |  | 3 |
| `com\pokedaisy\app\CompanionSupport.kt` | 107 | object CompanionSupport; enum class Verdict | 0 |
| `com\pokedaisy\app\ComposeHostOwner.kt` | 37 | class ComposeHostOwner | 0 |
| `com\pokedaisy\app\Controllers.kt` | 14 | object Controllers | 0 |
| `com\pokedaisy\app\CoopBattles.kt` | 363 | interface CoopFrameHook; interface CoopEmu; interface CoopGlueEnv; class CoopBattleGlue; class CoopLinkChannel; class CoopPresenceChannel; interface CoopApp; object CoopBattles; object CoopEmeraldRam; class MgbaLinkEngine; class MgbaCoopCore | 0 |
| `com\pokedaisy\app\CoopGuards.kt` | 34 | object CoopGuards; enum class Hold; enum class StateBlock | 0 |
| `com\pokedaisy\app\CoopLinkActivity.kt` | 30 | class CoopLinkActivity | 0 |
| `com\pokedaisy\app\CoopLock.kt` | 294 | interface LockNative; object MgbaLockNative; enum class LockNotice; class CoopLock | 0 |
| `com\pokedaisy\app\CoopLockNative.kt` | 28 | object CoopLockNative | 0 |
| `com\pokedaisy\app\CoopPresence.kt` | 170 | interface PartnerCore; object MgbaPartnerCore; class CoopPresence; class Arrival | 0 |
| `com\pokedaisy\app\CoopSettingsPages.kt` | 291 | class CoopSettingsPages | 4 |
| `com\pokedaisy\app\CoverArtSync.kt` | 117 | object CoverArtSync; enum class Status; enum class Source; class ScreenScraperPass | 0 |
| `com\pokedaisy\app\CoverPicker.kt` | 273 | interface CoverSource; class LibraryCoverSource; object ThumbCache | 4 |
| `com\pokedaisy\app\CoverSync.kt` | 148 | class CoverSync | 4 |
| `com\pokedaisy\app\CpuUsage.kt` | 33 | class CpuUsage | 0 |
| `com\pokedaisy\app\CrashReports.kt` | 107 | object CrashReports | 0 |
| `com\pokedaisy\app\DevicePerformance.kt` | 31 | object DevicePerformance | 0 |
| `com\pokedaisy\app\DocsApi.kt` | 136 | object DocsApi; class Manual; class Section; class Page; class Span; class Block; class Heading; class Paragraph; class Bullets; class Image; class Note; class Table; object Rule; class Refresh; class Updated; object Unchanged; class Failed | 0 |
| `com\pokedaisy\app\DocsCache.kt` | 117 | class DocsCache; class Reply; class Offline; class CachedDocsSource | 0 |
| `com\pokedaisy\app\DocsSearch.kt` | 206 | class DocsSearch; class Hit; class Record; class Alt; class Section; class Acc; class Scored | 0 |
| `com\pokedaisy\app\DocsStore.kt` | 16 | class StoreDocsSource; object DocsStore | 0 |
| `com\pokedaisy\app\DsFrameSkip.kt` | 109 | class DsFrameSkip | 0 |
| `com\pokedaisy\app\DsShots.kt` | 66 | class DsShots | 0 |
| `com\pokedaisy\app\DsTransitionHold.kt` | 103 | class DsTransitionHold | 0 |
| `com\pokedaisy\app\DualScreenPresentation.kt` | 164 | class DualScreenPresentation | 0 |
| `com\pokedaisy\app\EmulatorEngine.kt` | 2394 | class EmulatorEngine; class FfGroupFit; enum class VsyncPace; class RefreshAverage; class AudioTroubleWatch; class AudioTap; enum class LoopAction | 0 |
| `com\pokedaisy\app\EmulatorView.kt` | 1119 | class EmulatorView; class OverlaySource; class BuiltIn; class Imported; class LoadedPass; class FrameRenderer; class Program; class RetroProgram; class RenderTarget | 0 |
| `com\pokedaisy\app\FeatureFlags.kt` | 42 | object FeatureFlags | 0 |
| `com\pokedaisy\app\FfMusicBudget.kt` | 127 | object FfMusicBudget; class Song | 0 |
| `com\pokedaisy\app\FfMusicCache.kt` | 201 | class FfMusicCache | 0 |
| `com\pokedaisy\app\FfMusicPlayer.kt` | 173 | class FfMusicPlayer; class Clip; class Streamer; class Wav | 0 |
| `com\pokedaisy\app\FfMusicRenderer.kt` | 390 | object RenderCoreLock; interface SongRenderer; class FfMusicRenderer; enum class Outcome | 0 |
| `com\pokedaisy\app\FlacPcm.kt` | 96 | object FlacPcm | 0 |
| `com\pokedaisy\app\FlacWriter.kt` | 339 | object FlacWriter; class FrameEncoder; class Plan; class BitWriter | 0 |
| `com\pokedaisy\app\GameClickSound.kt` | 66 | class GameClickSound | 0 |
| `com\pokedaisy\app\GameInfo.kt` | 298 | class GameInfo; class Section; class GamePick | 2 |
| `com\pokedaisy\app\GameMedia.kt` | 234 | object GameMedia; enum class Kind; class Info; enum class Result; enum class MatchedBy; class Match | 0 |
| `com\pokedaisy\app\GameSaves.kt` | 111 | object GameSaves; class Result; class Loaded; class Failed | 0 |
| `com\pokedaisy\app\GameSavesAndroid.kt` | 17 |  | 0 |
| `com\pokedaisy\app\GameScreenView.kt` | 123 | class GameScreenView | 1 |
| `com\pokedaisy\app\GameTitles.kt` | 453 | object GameTitles; class Entry | 0 |
| `com\pokedaisy\app\GameViewportView.kt` | 121 | class GameViewportView | 0 |
| `com\pokedaisy\app\GameVolume.kt` | 29 | object GameVolume | 0 |
| `com\pokedaisy\app\GbaControls.kt` | 168 | object GbaControls; enum class Group; enum class Btn; class KeyMaps | 0 |
| `com\pokedaisy\app\GbaInput.kt` | 175 | class GbaInput | 0 |
| `com\pokedaisy\app\Gen1Loop.kt` | 46 | class Gen1LoopWatch | 0 |
| `com\pokedaisy\app\Gen1MusicRenderer.kt` | 188 | class Gen1MusicRenderer; class Background; enum class Outcome | 0 |
| `com\pokedaisy\app\GlCaps.kt` | 34 | object GlCaps | 0 |
| `com\pokedaisy\app\HatRepeat.kt` | 53 | class HatRepeat | 0 |
| `com\pokedaisy\app\HomeShortcut.kt` | 46 | object HomeShortcut | 0 |
| `com\pokedaisy\app\Hotkeys.kt` | 285 | class Hotkeys; enum class Action; class Event; interface GameKeys | 0 |
| `com\pokedaisy\app\InputBadges.kt` | 18 |  | 0 |
| `com\pokedaisy\app\JvmDeviceDates.kt` | 10 | object JvmDeviceDates | 0 |
| `com\pokedaisy\app\KeyEvents.kt` | 13 |  | 0 |
| `com\pokedaisy\app\LaunchActivity.kt` | 241 | class LaunchActivity | 0 |
| `com\pokedaisy\app\LauncherHost.kt` | 80 | class LauncherSecondScreen | 1 |
| `com\pokedaisy\app\LauncherScreen.kt` | 699 | class LauncherState; class LauncherMenu; class Item; class LoadedMedia; class LauncherFacts; class LegendEntry | 12 |
| `com\pokedaisy\app\LibraryActivity.kt` | 2164 | class LibraryActivity; class BackupPick; class PendingImport; class CardFacts; enum class AddChoice; class HeaderButton; class LauncherCard; class MenuReturn | 22 |
| `com\pokedaisy\app\LibraryOrder.kt` | 31 | object RomAdded | 0 |
| `com\pokedaisy\app\LinkActivity.kt` | 545 | class LinkActivity; enum class Phase; class Game; class LinkGrid; class LinkGameView | 4 |
| `com\pokedaisy\app\LinkCore.kt` | 31 | object LinkCore | 0 |
| `com\pokedaisy\app\M4aLoop.kt` | 134 | class M4aLoopWatch; object M4aLoopSplice | 0 |
| `com\pokedaisy\app\MgbaCore.kt` | 425 | object MgbaCore; object MgbaEmulatorCore | 0 |
| `com\pokedaisy\app\n3ds\Gen6Icons.kt` | 112 | object Gen6Icons | 0 |
| `com\pokedaisy\app\n3ds\Gen6IconTable.kt` | 74 | object Gen6IconTable | 0 |
| `com\pokedaisy\app\n3ds\Gen6Reader.kt` | 509 | object Gen6Reader; class Config; class Pocket; class Camera; enum class Scene; class BattleMove; class BattleMon; class Battle; class Mon; class Item; class Sample | 0 |
| `com\pokedaisy\app\n3ds\Gen6Text.kt` | 557 | class Gen6Text; object Gen6Zones; class RomFs; object Gen6Moves; class Move; object Gen6Personal; object Gen6Types; object Gen6Wild; class Slot; class Table; class Met | 0 |
| `com\pokedaisy\app\n3ds\Gen6TownMap.kt` | 267 | object Gen6TownMap; class Spec; class Spot; class Data; class Clim | 0 |
| `com\pokedaisy\app\n3ds\N3dsAndroidUtils.kt` | 32 | object N3dsAndroidUtils | 0 |
| `com\pokedaisy\app\n3ds\N3dsBattleTaps.kt` | 113 | class N3dsBattleTaps; class Layout | 0 |
| `com\pokedaisy\app\n3ds\N3dsCart.kt` | 58 | object N3dsCart; class Header | 0 |
| `com\pokedaisy\app\n3ds\N3dsCompanionData.kt` | 128 | object N3dsCompanionData | 0 |
| `com\pokedaisy\app\n3ds\N3dsLayout.kt` | 97 | class N3dsLayout; enum class Family | 0 |
| `com\pokedaisy\app\n3ds\N3dsNative.kt` | 92 | object N3dsNative; class Probe; object Button | 0 |
| `com\pokedaisy\app\n3ds\N3dsSaves.kt` | 83 | object N3dsSaves; class Format; class Ready; object Ok; class Refused | 0 |
| `com\pokedaisy\app\n3ds\N3dsSession.kt` | 730 | class N3dsSession | 0 |
| `com\pokedaisy\app\n3ds\N3dsWindowFrame.kt` | 71 | class N3dsWindowFrame | 0 |
| `com\pokedaisy\app\n3ds\OrasIconTable.kt` | 78 | object OrasIconTable | 0 |
| `com\pokedaisy\app\n3ds\SmIconTable.kt` | 89 | object SmIconTable | 0 |
| `com\pokedaisy\app\n3ds\SmTownMap.kt` | 120 | object SmTownMap; class Zones | 0 |
| `com\pokedaisy\app\NdsBattleTaps.kt` | 157 | class NdsBattleTaps; class Layout; class Step; class Tap; class WaitFor; class Wait; class IfStill | 0 |
| `com\pokedaisy\app\NdsBottomScreen.kt` | 328 | object NdsBottomFrame; class NdsBottomHost; class NdsTouchScreenView | 1 |
| `com\pokedaisy\app\overlay\OverlayBitmaps.kt` | 38 | class OverlayImage; object OverlayBitmaps | 0 |
| `com\pokedaisy\app\overlay\OverlayLabels.kt` | 28 |  | 0 |
| `com\pokedaisy\app\overlay\Overlays.kt` | 522 | class Viewport; class Box; class OverlayLayer; object OverlayCfg; object PngInfo; object OverlayWindow; class OverlayPlacement; object OverlayGeometry; class Frame; class Sprite; object BuiltInFrames; enum class Style; class Canvas; class StoredOverlay; class Layer; class OverlayStore; class Picked; class Result; class Imported; class NeedsImage; class Failed; enum class Reason; class Entry; class OverlayChoice; object None; class BuiltIn; class Imported | 0 |
| `com\pokedaisy\app\PixelTypeface.kt` | 135 | class AndroidFonts; class AssetFonts | 0 |
| `com\pokedaisy\app\PlayerLookRunner.kt` | 297 | class PlayerLookRunner | 0 |
| `com\pokedaisy\app\PokeDaisyActivity.kt` | 5979 | class PokeDaisyActivity | 0 |
| `com\pokedaisy\app\PokeDaisyApp.kt` | 60 | class PokeDaisyApp | 0 |
| `com\pokedaisy\app\PortraitPanel.kt` | 65 | class PortraitPanel | 0 |
| `com\pokedaisy\app\Prefs.kt` | 886 | class Prefs; class Defaults | 0 |
| `com\pokedaisy\app\PrefsAndroid.kt` | 40 | class AndroidPreferenceStore | 0 |
| `com\pokedaisy\app\RomArchive.kt` | 230 | object RomArchive; enum class Format; class Entry; class ClosingStream | 0 |
| `com\pokedaisy\app\RomCrcs.kt` | 35 | object RomCrcs | 0 |
| `com\pokedaisy\app\RomFolder.kt` | 289 | object RomFolder; class Entry; class ScanResult | 0 |
| `com\pokedaisy\app\RomIdentity.kt` | 25 | object RomIdentity | 0 |
| `com\pokedaisy\app\RomIntake.kt` | 48 | object RomIntake | 0 |
| `com\pokedaisy\app\RomPatcher.kt` | 186 | object RomPatcher; enum class Platform; class Result; class CrcCache; class Entry | 0 |
| `com\pokedaisy\app\RomPatchFlow.kt` | 334 | class RomPatchFlow; class PatchInfo; class Plan; class Step; class Looking; class NotFound; class Ready; class Patching; class Done; class Failed | 3 |
| `com\pokedaisy\app\RomSupportRequest.kt` | 29 | object RomSupportRequest | 0 |
| `com\pokedaisy\app\RomUris.kt` | 55 | object RomUris | 0 |
| `com\pokedaisy\app\RzipSave.kt` | 139 | object RzipSave; class Result; object NotRzip; class Unpacked; class Unreadable | 0 |
| `com\pokedaisy\app\SaveBackups.kt` | 80 | object SaveBackups; class Settings | 0 |
| `com\pokedaisy\app\SaveEditorActivity.kt` | 818 | class SaveEditorActivity; class Opened; class OpenedGen5; class Page; object Loading; object Picking; class Message; class Ready; class Trade; class PalPark; class Collection; class Transfer | 2 |
| `com\pokedaisy\app\SaveEditorKeys.kt` | 56 |  | 0 |
| `com\pokedaisy\app\SaveFileEdits.kt` | 136 | object SaveFileEdits; class Result; class Written; class Failed; class Edit | 0 |
| `com\pokedaisy\app\SavesLocation.kt` | 87 | object SavesLocation; class Suggestion | 0 |
| `com\pokedaisy\app\SaveStates.kt` | 96 | class SaveStates; class SlotInfo | 0 |
| `com\pokedaisy\app\Screens.kt` | 119 | object Screens | 0 |
| `com\pokedaisy\app\ScreenScraperClient.kt` | 311 | object ScreenScraperClient; class Account; class UserInfo; class Media; class Game; class ApiException; class RomHashes | 0 |
| `com\pokedaisy\app\ScreenScraperUi.kt` | 232 | class ScreenScraperLogin | 3 |
| `com\pokedaisy\app\ScreenShaders.kt` | 318 | object ScreenShaders; class Effect; class SmoothPass; class SmoothSize; class Source; object Whole; object View | 0 |
| `com\pokedaisy\app\ScriptInput.kt` | 5 |  | 0 |
| `com\pokedaisy\app\SecondScreenHolder.kt` | 117 | class SecondScreenHolder | 0 |
| `com\pokedaisy\app\SettingsActivity.kt` | 2196 | class SettingsActivity; enum class Screen; class HotkeyClash; class Selector; enum class Reset | 29 |
| `com\pokedaisy\app\SetupScreen.kt` | 177 | class SetupState; enum class Step | 4 |
| `com\pokedaisy\app\SidePanel.kt` | 91 | class SidePanel | 0 |
| `com\pokedaisy\app\SkinBitmaps.kt` | 46 | object SkinBitmaps | 0 |
| `com\pokedaisy\app\SpritePackFlow.kt` | 146 | class SpritePackFlow; class Step; object Loading; class Done; class Failed | 2 |
| `com\pokedaisy\app\SteadyClipNotice.kt` | 20 | class SteadyClipNotice | 0 |
| `com\pokedaisy\app\SteamGridDbClient.kt` | 115 | object SteamGridDbClient; class Icon; class GameHit | 0 |
| `com\pokedaisy\app\SteamGridDbGames.kt` | 72 | object SteamGridDbGames; class Game | 0 |
| `com\pokedaisy\app\StorageAccess.kt` | 74 | object StorageAccess; class PickFolder | 0 |
| `com\pokedaisy\app\TouchControlsView.kt` | 172 | class TouchControlsView | 0 |
| `com\pokedaisy\app\TouchHaptics.kt` | 20 | object TouchHaptics | 0 |
| `com\pokedaisy\app\TouchInputWindows.kt` | 260 | class TouchInputWindows; class FrozenContext | 0 |
| `com\pokedaisy\app\VsyncCheck.kt` | 103 | class VsyncCheck | 0 |
| `com\pokedaisy\app\WideCamera.kt` | 249 | class WideCamera; class Window | 0 |
| `com\pokedaisy\app\WideScreen.kt` | 84 | object WideScreen | 0 |

C/C++ files: **88**, lines: **28517**.

## C/C++

| File | Lines |
|---|---:|
| `bananads\android_compat.h` | 27 |
| `bananads\bnd_platform.cpp` | 187 |
| `bananads\pk_nds_bnd.cpp` | 905 |
| `nds\dsperate_android.h` | 26 |
| `nds\pk_nds.cpp` | 789 |
| `nds\pk_nds.h` | 139 |
| `nds\pk_nds_bnd_load.cpp` | 109 |
| `nds\pk_nds_bnd_pkg.c` | 2 |
| `nds\pk_nds_call.cpp` | 721 |
| `nds\pk_nds_call.h` | 37 |
| `nds\pk_nds_call_abi.h` | 47 |
| `nds\pk_nds_call_melonds.cpp` | 56 |
| `nds\pk_nds_call_memory.h` | 16 |
| `nds\pk_nds_core.cpp` | 50 |
| `nds\pk_nds_cores.h` | 91 |
| `nds\pk_nds_dsp.cpp` | 566 |
| `nds\pk_nds_field.cpp` | 1322 |
| `nds\pk_nds_field.h` | 185 |
| `nds\pk_nds_field_gpu.cpp` | 16 |
| `nds\pk_nds_gl.cpp` | 731 |
| `nds\pk_nds_gl.h` | 36 |
| `nds\pk_nds_music.cpp` | 137 |
| `nds\pk_nds_music.h` | 31 |
| `nds\pk_nds_platform.cpp` | 232 |
| `nds\pk_nds_platform.h` | 15 |
| `nds\pk_nds_ports_gen.h` | 105 |
| `nds\pk_nds_stub_gen.h` | 76 |
| `nds\pk_nds_wide.cpp` | 1780 |
| `nds\pk_nds_wide.h` | 107 |
| `nds\stub\pk_nds_hook.c` | 37 |
| `nds\stub\pk_nds_skill.c` | 18 |
| `pk_api.h` | 120 |
| `pk_call.c` | 145 |
| `pk_call.h` | 19 |
| `pk_cheats.c` | 618 |
| `pk_cheats.h` | 25 |
| `pk_coop.c` | 86 |
| `pk_coop.h` | 248 |
| `pk_coop_after.c` | 317 |
| `pk_coop_after.h` | 42 |
| `pk_coop_emerald.h` | 823 |
| `pk_coop_field.c` | 118 |
| `pk_coop_field.h` | 16 |
| `pk_coop_link.c` | 1236 |
| `pk_coop_link_drop.c` | 242 |
| `pk_coop_link_end.c` | 180 |
| `pk_coop_link_rewards.c` | 197 |
| `pk_coop_link_start.c` | 229 |
| `pk_coop_link_story.c` | 195 |
| `pk_coop_link_wild.c` | 115 |
| `pk_coop_lock.c` | 376 |
| `pk_coop_lock.h` | 56 |
| `pk_coop_lock_emerald.h` | 506 |
| `pk_coop_lock_jni.c` | 69 |
| `pk_core_access.h` | 13 |
| `pk_flight.c` | 1700 |
| `pk_flight.h` | 133 |
| `pk_flight_vehicles.h` | 635 |
| `pk_gb_audio.c` | 86 |
| `pk_gb_audio.h` | 24 |
| `pk_gb_field.c` | 61 |
| `pk_gb_field.h` | 13 |
| `pk_host.c` | 72 |
| `pk_host.h` | 27 |
| `pk_link.c` | 315 |
| `pk_link.h` | 32 |
| `pk_link_jni.c` | 87 |
| `pk_perf.h` | 22 |
| `pk_rewind.c` | 94 |
| `pk_rewind.h` | 14 |
| `pk_savevf.c` | 123 |
| `pk_savevf.h` | 7 |
| `pk_session.c` | 599 |
| `pk_session.h` | 62 |
| `pk_state.c` | 89 |
| `pk_wide.c` | 4893 |
| `pk_wide.h` | 331 |
| `pk_wide_games.h` | 124 |
| `pk_wide_gb.c` | 1617 |
| `pk_wide_gb_polished_tables.h` | 34 |
| `pk_wide_gb_profile.h` | 44 |
| `pokedaisy_jni.c` | 1541 |
| `pokedaisy_ra.c` | 746 |
| `test\pk_api_test.c` | 139 |
| `test\pk_calls_api_test.c` | 79 |
| `test\pk_cheats_api_test.c` | 51 |
| `test\pk_rewind_api_test.c` | 81 |
| `test\pk_state_test.c` | 55 |
