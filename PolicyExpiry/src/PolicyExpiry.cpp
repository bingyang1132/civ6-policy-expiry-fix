#define CR_PLUGIN_TAG "PolicyExpiry"
#include "cr_common.h"

#define PE_VERSION "1.2.0"

namespace {

constexpr uintptr_t kTurnActivate = 0x3442F0;

constexpr uintptr_t kDoCulture = 0x27DA90;

constexpr uintptr_t kObsoletePolicies = 0x2829C0;

constexpr uintptr_t kIsPolicyObsolete = 0x282700;

constexpr uintptr_t kAiTurnActivate = 0x4012D0;

constexpr uintptr_t kSetCivic = 0x284870;

constexpr uintptr_t kSetTech = 0x3357D0;

constexpr uintptr_t kSetGovTypeSlotMod = 0x285560;
constexpr uintptr_t kRemoveGovTypeSlotMod = 0x283600;
constexpr uintptr_t kSetModifiedSlot = 0x285760;
constexpr uintptr_t kRemoveModifiedSlot = 0x283730;
constexpr uintptr_t kSetReplacedSlot = 0x285FF0;
constexpr uintptr_t kRemoveReplacedSlot = 0x283870;
constexpr uintptr_t kClearPolicies = 0x27CEC0;
constexpr uintptr_t kClearPolicySlot = 0x27D070;

constexpr uintptr_t kSetCurrentGovernment = 0x2850C0;
constexpr uintptr_t kOnBuildingDestroyed = 0x282DC0;

constexpr uintptr_t kFxAdjustSlotsApply = 0x8BEEF0, kFxAdjustSlotsRemove = 0x8BF390,
                    kFxAdjustTypeApply = 0x84C2A0, kFxAdjustTypeRemove = 0x84CC00,
                    kFxReplaceTypeApply = 0x821CE0, kFxReplaceTypeRemove = 0x822B30;

const cr::CodeCheck kChecks[] = {
    {"Player::TurnManager::DoTurnActivate", kTurnActivate, 0,
     "48 8B C4 48 89 48 08 55 41 55 48 8D 68 A1 48 81 EC 98 00 00 00"},

    {"Player::TurnManager::DoTurnActivate culture load", kTurnActivate, 0xA8,
     "49 8B 4D 00 48 8B 89 F0 06 00 00 E8"},
    {"Player::Culture::DoCulture", kDoCulture, 0,
     "48 89 5C 24 18 48 89 74 24 20 55 57 41 56 48 8D 6C 24 B9"},
    {"Player::Culture::ObsoletePolicies", kObsoletePolicies, 0,
     "40 53 56 41 54 41 55 41 56 41 57 48 83 EC 58 48 8B 81 90 00 00 00 48 8B D9"},

    {"Player::Culture::ObsoletePolicies slot loop", kObsoletePolicies, 0x90,
     "48 8B 83 A0 01 00 00 48 63 7C 28 04 83 FF FF 0F 84 ?? ?? ?? ?? 3B BB 18 03 00 00 "
     "0F 83 ?? ?? ?? ?? 48 8B 83 08 03 00 00 80 3C 07 00 0F 84 ?? ?? ?? ?? 8B D7 48 8B CB "
     "E8 ?? ?? ?? ??"},
    {"Player::Culture::IsPolicyObsolete", kIsPolicyObsolete, 0,
     "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20"},
    {"AI::Control::Manager::DoTurnActivate", kAiTurnActivate, 0,
     "48 89 5C 24 20 55 56 57 41 54 41 57 48 8B EC 48 83 EC 70"},
    {"Player::Culture::SetCivic", kSetCivic, 0,
     "40 55 57 41 57 48 83 EC 50 4C 8B F9 41 0F B6 F8"},
    {"Player::Techs::SetTech", kSetTech, 0,
     "83 FA FF 0F 84 ?? ?? ?? ?? 56 57 41 57 48 83 EC 60 48 8B 05 ?? ?? ?? ??"},

    {"Player::Techs::SetTech player load", kSetTech, 0x1E9,
     "49 8B 87 90 00 00 00 8B D6 48 8B 88 98 07 00 00"},
    {"Player::Culture::SetGovernmentTypeSlotModifier", kSetGovTypeSlotMod, 0,
     "48 89 5C 24 08 48 89 6C 24 18 48 89 74 24 20 57 41 56 41 57 48 83 EC 30 4C 8B F1 45 0F B6 F9"},
    {"Player::Culture::RemoveGovernmentTypeSlotModifier", kRemoveGovTypeSlotMod, 0,
     "48 89 5C 24 08 48 89 6C 24 18 56 57 41 54 41 56 41 57 48 83 EC 30 48 8B F1 45 0F B6 F9"},
    {"Player::Culture::SetModifiedPolicySlot", kSetModifiedSlot, 0,
     "48 89 5C 24 10 57 48 83 EC 30 89 54 24 40 48 8B F9 C7 44 24 44 FF FF FF FF 45 84 C0"},
    {"Player::Culture::RemoveModifiedPolicySlot", kRemoveModifiedSlot, 0,
     "83 FA FF 0F 84 ?? ?? ?? ?? 48 89 5C 24 18 55 48 83 EC 20 48 89 74 24 30 8B DA"},
    {"Player::Culture::SetReplacedPolicySlot", kSetReplacedSlot, 0,
     "48 89 5C 24 08 57 48 83 EC 30 48 8B F9 89 54 24 20 48 81 C1 30 02 00 00 44 89 44 24 24 44 88 4C"},
    {"Player::Culture::RemoveReplacedPolicySlot", kRemoveReplacedSlot, 0,
     "83 FA FF 0F 84 ?? ?? ?? ?? 41 55 41 56 41 57 48 83 EC 30 45 8B F0 44 8B FA 4C 8B E9"},
    {"Player::Culture::SetCurrentGovernment", kSetCurrentGovernment, 0,
     "89 54 24 10 53 56 57 48 83 EC 40 48 63 F2 48 8B F9 E8 ?? ?? ?? ??"},
    {"Player::Culture::OnPlayerBuildingDestroyed", kOnBuildingDestroyed, 0,
     "40 53 55 48 83 EC 48 48 8B 81 90 00 00 00 48 8B E9 41 8B D8"},
};

struct CallCheck {
    const char* what;
    uintptr_t entryRva;
    uint32_t offset;
    uintptr_t calleeRva;
    uint8_t opcode;
};
const CallCheck kCalls[] = {
    {"TurnManager::DoTurnActivate -> DoCulture", kTurnActivate, 0xB3, kDoCulture, 0xE8},
    {"TurnManager::DoTurnActivate -> AI DoTurnActivate", kTurnActivate, 0x585, kAiTurnActivate, 0xE9},
    {"DoCulture -> ObsoletePolicies", kDoCulture, 0x290, kObsoletePolicies, 0xE8},
    {"ObsoletePolicies -> IsPolicyObsolete", kObsoletePolicies, 0xC7, kIsPolicyObsolete, 0xE8},

    {"SetGovernmentTypeSlotModifier -> ClearPolicies", kSetGovTypeSlotMod, 0x110, kClearPolicies, 0xE8},
    {"RemoveGovernmentTypeSlotModifier -> ClearPolicies", kRemoveGovTypeSlotMod, 0xA8, kClearPolicies, 0xE8},
    {"SetModifiedPolicySlot -> ClearPolicies", kSetModifiedSlot, 0x7C, kClearPolicies, 0xE8},
    {"RemoveModifiedPolicySlot -> ClearPolicies", kRemoveModifiedSlot, 0x115, kClearPolicies, 0xE8},
    {"SetReplacedPolicySlot -> ClearPolicies", kSetReplacedSlot, 0x72, kClearPolicies, 0xE8},
    {"RemoveReplacedPolicySlot -> ClearPolicies", kRemoveReplacedSlot, 0x33, kClearPolicies, 0xE8},

    {"AdjustGovernmentSlots::Apply -> SetGovernmentTypeSlotModifier", kFxAdjustSlotsApply, 0x6E, kSetGovTypeSlotMod, 0xE8},
    {"AdjustGovernmentSlots::Remove -> RemoveGovernmentTypeSlotModifier", kFxAdjustSlotsRemove, 0x6E, kRemoveGovTypeSlotMod, 0xE8},
    {"AdjustGovernmentSlotType::Apply -> SetModifiedPolicySlot", kFxAdjustTypeApply, 0x14, kSetModifiedSlot, 0xE8},
    {"AdjustGovernmentSlotType::Remove -> RemoveModifiedPolicySlot", kFxAdjustTypeRemove, 0x14, kRemoveModifiedSlot, 0xE8},
    {"ReplaceGovernmentSlotType::Apply -> SetReplacedPolicySlot", kFxReplaceTypeApply, 0x1A, kSetReplacedSlot, 0xE8},
    {"ReplaceGovernmentSlotType::Remove -> RemoveReplacedPolicySlot", kFxReplaceTypeRemove, 0x15, kRemoveReplacedSlot, 0xE8},

    {"DoCulture -> SetCurrentGovernment", kDoCulture, 0xE6, kSetCurrentGovernment, 0xE8},
    {"OnPlayerBuildingDestroyed -> ClearPolicySlot", kOnBuildingDestroyed, 0x19A, kClearPolicySlot, 0xE8},
};

constexpr size_t kOffSlots = 0x1A0, kOffSlotCount = 0x1B0, kOffActive = 0x308, kOffActiveSize = 0x318;
constexpr size_t kOffOwner = 0x90;
constexpr size_t kOffPlayerCulture = 0x6F0;
constexpr size_t kOffPlayerId = 0xD8;

const char* const kOptionId = "POLICYEXPIRY_IMMEDIATE";

typedef uintptr_t (*Fn1)(void*);
typedef uintptr_t (*Fn2)(void*, uintptr_t);
typedef uintptr_t (*Fn3)(void*, uintptr_t, uintptr_t);
typedef uintptr_t (*Fn4)(void*, uintptr_t, uintptr_t, uintptr_t);
typedef bool (*IsObsoleteFn)(void*, int);

Fn2 o_TurnActivate = nullptr;
Fn1 o_ObsoletePolicies = nullptr;
IsObsoleteFn o_IsPolicyObsolete = nullptr;
Fn2 o_AiTurnActivate = nullptr;
Fn3 o_SetCivic = nullptr;
Fn3 o_SetTech = nullptr;
Fn2 o_SetCurrentGovernment = nullptr;
Fn3 o_OnBuildingDestroyed = nullptr;

enum SlotFn {
    kSlotSetGovType, kSlotRemoveGovType, kSlotSetModified, kSlotRemoveModified,
    kSlotSetReplaced, kSlotRemoveReplaced, kSlotFnCount
};
struct SlotTarget {
    const char* what;
    const char* change;
    uintptr_t rva;
};
const SlotTarget kSlotTargets[kSlotFnCount] = {
    {"Player::Culture::SetGovernmentTypeSlotModifier", "government slot modifier added", kSetGovTypeSlotMod},
    {"Player::Culture::RemoveGovernmentTypeSlotModifier", "government slot modifier removed", kRemoveGovTypeSlotMod},
    {"Player::Culture::SetModifiedPolicySlot", "slot added", kSetModifiedSlot},
    {"Player::Culture::RemoveModifiedPolicySlot", "added slot removed", kRemoveModifiedSlot},
    {"Player::Culture::SetReplacedPolicySlot", "slot type replaced", kSetReplacedSlot},
    {"Player::Culture::RemoveReplacedPolicySlot", "slot type replacement removed", kRemoveReplacedSlot},
};
Fn4 o_Slot[kSlotFnCount] = {};

volatile LONG g_active = 0;
cr::ConfigSlot g_cfg;
uint32_t g_optionKey = 0;
volatile LONG g_lastOption = -1;

constexpr int kMaxSlots = 128;
constexpr int kMaxOps = 64;
struct Op {
    bool slot;
    bool all;
    int fn;
    uintptr_t a, b, c;
};
struct TurnState {
    int turnDepth = 0;
    bool window = false;
    void* player = nullptr;
    void* pending = nullptr;
    int opCount = 0;
    Op ops[kMaxOps];
    int slotOps = 0;
    int deferredCalls = 0;
    int dueCount = 0;
    int due[kMaxSlots];
    void* flushing = nullptr;
    bool filter = false;
};
thread_local TurnState t;

bool IsDue(int p) {
    for (int i = 0; i < t.dueCount; ++i)
        if (t.due[i] == p) return true;
    return false;
}

bool RecordDue(void* culture) {
    uint8_t* c = static_cast<uint8_t*>(culture);
    __try {
        const int count = *reinterpret_cast<int*>(c + kOffSlotCount);
        uint8_t* slots = *reinterpret_cast<uint8_t**>(c + kOffSlots);
        uint8_t* active = *reinterpret_cast<uint8_t**>(c + kOffActive);
        const uint32_t activeSize = *reinterpret_cast<uint32_t*>(c + kOffActiveSize);
        if (count < 0 || count > kMaxSlots) return false;
        if (count > 0 && !slots) return false;
        for (int i = 0; i < count; ++i) {
            const int p = *reinterpret_cast<int*>(slots + i * 8 + 4);
            if (p == -1 || (uint32_t)p >= activeSize || !active[p]) continue;
            if (!IsDue(p) && o_IsPolicyObsolete(culture, p)) {
                if (t.dueCount >= kMaxSlots) return false;
                t.due[t.dueCount++] = p;
            }
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool ImmediateOptionOn() {
    int64_t v = 0;
    const cr::CfgRead r = cr::ReadConfigInt(g_cfg, g_optionKey, &v);
    const LONG on = (r == cr::CfgRead::Ok && v != 0) ? 1 : 0;
    if (InterlockedExchange(&g_lastOption, on) != on)
        cr::Log("option %s = %s (%s)", kOptionId, on ? "on" : "off", cr::CfgReadName(r));
    return on != 0;
}

int PlayerIdOf(void* culture) {
    __try {
        uint8_t* player = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(culture) + kOffOwner);
        return player ? *reinterpret_cast<int*>(player + kOffPlayerId) : -1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return -1;
    }
}

void FlushPending(const char* where) {
    if (!t.pending) return;
    void* c = t.pending;
    Op ops[kMaxOps];
    const int n = t.opCount;
    for (int i = 0; i < n; ++i) ops[i] = t.ops[i];
    const int slotOps = t.slotOps, calls = t.deferredCalls;
    t.pending = nullptr;
    t.opCount = 0;
    t.slotOps = 0;
    t.deferredCalls = 0;
    cr::DebugLog("applying held-back changes %s (%d card-removal call(s), %d obsolete card(s), "
                 "%d slot change(s))", where, calls, t.dueCount, slotOps);
    t.flushing = c;
    for (int i = 0; i < n; ++i) {
        const Op& op = ops[i];
        if (op.slot) {
            o_Slot[op.fn](c, op.a, op.b, op.c);
        } else {
            t.filter = !op.all;
            o_ObsoletePolicies(c);
            t.filter = false;
        }
    }
    t.flushing = nullptr;
    t.dueCount = 0;
    if (slotOps > 0)
        cr::Log("player %d: %d policy-slot change(s) made during turn-start processing applied %s",
                PlayerIdOf(c), slotOps, where);
}

void SetPending(void* culture) {
    if (t.pending && t.pending != culture) FlushPending("(another player's turn start)");
    if (!t.pending) {
        t.pending = culture;
        t.opCount = 0;
        t.slotOps = 0;
        t.deferredCalls = 0;
        t.dueCount = 0;
    }
}

bool AddObsoleteOp(bool all) {
    if (t.opCount > 0 && !t.ops[t.opCount - 1].slot) {
        t.ops[t.opCount - 1].all |= all;
        return true;
    }
    if (t.opCount >= kMaxOps) return false;
    Op& op = t.ops[t.opCount++];
    op = Op();
    op.all = all;
    return true;
}

void* CultureOfTechs(void* techs) {
    __try {
        uint8_t* player = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(techs) + kOffOwner);
        if (!player) return nullptr;
        uint8_t* culture = *reinterpret_cast<uint8_t**>(player + kOffPlayerCulture);
        if (!culture || *reinterpret_cast<uint8_t**>(culture + kOffOwner) != player) return nullptr;
        return culture;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

bool IsActivePlayersCulture(void* culture) {
    if (!culture || !t.player) return false;
    __try {
        uint8_t* player = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(culture) + kOffOwner);
        return player == t.player &&
               *reinterpret_cast<void**>(player + kOffPlayerCulture) == culture;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

void* PlayerOfTurnManager(void* self) {
    __try {
        return self ? *reinterpret_cast<void**>(self) : nullptr;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

void OnGrant(void* culture, const char* kind, int id) {
    if (!culture || t.flushing || !ImmediateOptionOn()) return;
    if (t.window) {
        SetPending(culture);
        if (AddObsoleteOp(true)) return;
        FlushPending("now (too many held-back changes)");
    }
    cr::DebugLog("%s %d completed mid-turn: removing obsolete cards now", kind, id);
    o_ObsoletePolicies(culture);
}

bool HoldBackSlotChange(int fn, void* culture, uintptr_t a, uintptr_t b, uintptr_t c) {
    if (!g_active || !t.window || t.flushing || !IsActivePlayersCulture(culture)) return false;
    SetPending(culture);
    if (t.opCount >= kMaxOps) {
        FlushPending("now (too many held-back changes)");
        return false;
    }
    Op& op = t.ops[t.opCount++];
    op = Op();
    op.slot = true;
    op.fn = fn;
    op.a = a;
    op.b = b;
    op.c = c;
    ++t.slotOps;
    cr::DebugLog("holding back policy-slot change (%s) until turn-start processing ends",
                 kSlotTargets[fn].change);
    return true;
}

void OrderingPoint(void* culture, const char* what) {
    if (g_active && t.window && !t.flushing && culture == t.pending && t.slotOps > 0)
        FlushPending(what);
}

uintptr_t D_TurnActivate(void* self, uintptr_t full) {
    if (!g_active) return o_TurnActivate(self, full);
    void* const savedPlayer = t.player;
    const bool savedWindow = t.window;
    ++t.turnDepth;
    t.player = PlayerOfTurnManager(self);
    t.window = true;
    const uintptr_t r = o_TurnActivate(self, full);
    if (--t.turnDepth == 0) FlushPending("after turn activation");
    t.player = savedPlayer;
    t.window = savedWindow;
    return r;
}

uintptr_t D_ObsoletePolicies(void* culture) {
    if (!g_active || !t.window || t.flushing) return o_ObsoletePolicies(culture);
    SetPending(culture);
    if (!RecordDue(culture)) {

        cr::DebugLog("slot layout unreadable; removing cards now (base-game timing)");
        FlushPending("now");
        return o_ObsoletePolicies(culture);
    }
    if (!AddObsoleteOp(false)) {
        FlushPending("now (too many held-back changes)");
        return o_ObsoletePolicies(culture);
    }
    ++t.deferredCalls;
    cr::DebugLog("holding back card removal until turn-start processing ends (%d obsolete card(s))",
                 t.dueCount);
    return 0;
}

bool D_IsPolicyObsolete(void* culture, int policy) {
    const bool r = o_IsPolicyObsolete(culture, policy);
    if (r && t.filter && culture == t.flushing && !IsDue(policy)) return false;
    return r;
}

uintptr_t D_AiTurnActivate(void* self, uintptr_t arg) {
    if (g_active) {
        FlushPending("before the player acts");
        if (t.turnDepth > 0) t.window = false;
    }
    return o_AiTurnActivate(self, arg);
}

uintptr_t D_SetCivic(void* culture, uintptr_t civic, uintptr_t has) {
    const uintptr_t r = o_SetCivic(culture, civic, has);
    if (g_active && (has & 0xFF)) OnGrant(culture, "civic", (int)civic);
    return r;
}

uintptr_t D_SetTech(void* techs, uintptr_t tech, uintptr_t has) {
    const uintptr_t r = o_SetTech(techs, tech, has);
    if (g_active && (has & 0xFF) && (int)tech != -1) OnGrant(CultureOfTechs(techs), "tech", (int)tech);
    return r;
}

template <int FN>
uintptr_t D_Slot(void* culture, uintptr_t a, uintptr_t b, uintptr_t c) {
    if (HoldBackSlotChange(FN, culture, a, b, c)) return 0;
    return o_Slot[FN](culture, a, b, c);
}

uintptr_t D_SetCurrentGovernment(void* culture, uintptr_t government) {
    OrderingPoint(culture, "before a government change");
    return o_SetCurrentGovernment(culture, government);
}

uintptr_t D_OnBuildingDestroyed(void* culture, uintptr_t player, uintptr_t building) {
    OrderingPoint(culture, "before a building loss locks policies");
    return o_OnBuildingDestroyed(culture, player, building);
}

struct HookSpec {
    const char* what;
    uintptr_t rva;
    void* detour;
    void** original;
};

}

extern "C" __declspec(dllexport) int OnLoad(HookContext* ctx) {
    if (!HookContext_IsCompatible(ctx)) return 0;
    HookAPI* api = HookAPI_Resolve(ctx);
    if (!HookAPI_RequireAll(api, &HookAPI::Log, &HookAPI::InstallHook, &HookAPI::ResolveByRva,
                            &HookAPI::GetSymbolDbState, &HookAPI::GetSymbolDbMatchRatio,
                            &HookAPI::MakeHash, &HookAPI::IsImageLoaded))
        return 0;
    cr::Api() = api;
    cr::Log("version %s loading", PE_VERSION);

    if (!api->IsImageLoaded(cr::kImage)) {
        cr::Log("GameCore_XP2_FinalRelease.dll is not loaded (not a Gathering Storm game); inactive");
        return 0;
    }
    if (!cr::CheckSymbolDb()) {
        cr::Log("unsupported game version: nothing installed, the game runs unmodified");
        return 0;
    }

    bool ok = true;
    for (const auto& c : kChecks) ok = (cr::Verify(c) != nullptr) && ok;
    for (const auto& c : kCalls) {
        uint8_t* site = cr::ResolveEntry(c.entryRva);
        uint8_t* callee = cr::ResolveEntry(c.calleeRva);
        site = site ? site + c.offset : nullptr;
        if (!site || !callee || !cr::IsReadable(site, 5) || site[0] != c.opcode ||
            cr::RipTarget(site, 1, 5) != callee) {
            cr::Log("call-graph check failed: %s", c.what);
            ok = false;
        }
    }
    if (!cr::ResolveConfigSlot(&g_cfg)) ok = false;
    if (!ok) {
        cr::Log("unsupported game version: nothing installed, the game runs unmodified");
        return 0;
    }
    g_optionKey = api->MakeHash(kOptionId);

    const HookSpec hooks[] = {
        {"Player::Culture::IsPolicyObsolete", kIsPolicyObsolete, (void*)&D_IsPolicyObsolete, (void**)&o_IsPolicyObsolete},
        {"Player::Culture::ObsoletePolicies", kObsoletePolicies, (void*)&D_ObsoletePolicies, (void**)&o_ObsoletePolicies},
        {kSlotTargets[0].what, kSlotTargets[0].rva, (void*)&D_Slot<0>, (void**)&o_Slot[0]},
        {kSlotTargets[1].what, kSlotTargets[1].rva, (void*)&D_Slot<1>, (void**)&o_Slot[1]},
        {kSlotTargets[2].what, kSlotTargets[2].rva, (void*)&D_Slot<2>, (void**)&o_Slot[2]},
        {kSlotTargets[3].what, kSlotTargets[3].rva, (void*)&D_Slot<3>, (void**)&o_Slot[3]},
        {kSlotTargets[4].what, kSlotTargets[4].rva, (void*)&D_Slot<4>, (void**)&o_Slot[4]},
        {kSlotTargets[5].what, kSlotTargets[5].rva, (void*)&D_Slot<5>, (void**)&o_Slot[5]},
        {"Player::Culture::SetCurrentGovernment", kSetCurrentGovernment, (void*)&D_SetCurrentGovernment, (void**)&o_SetCurrentGovernment},
        {"Player::Culture::OnPlayerBuildingDestroyed", kOnBuildingDestroyed, (void*)&D_OnBuildingDestroyed, (void**)&o_OnBuildingDestroyed},
        {"AI::Control::Manager::DoTurnActivate", kAiTurnActivate, (void*)&D_AiTurnActivate, (void**)&o_AiTurnActivate},
        {"Player::Culture::SetCivic", kSetCivic, (void*)&D_SetCivic, (void**)&o_SetCivic},
        {"Player::Techs::SetTech", kSetTech, (void*)&D_SetTech, (void**)&o_SetTech},
        {"Player::TurnManager::DoTurnActivate", kTurnActivate, (void*)&D_TurnActivate, (void**)&o_TurnActivate},
    };
    static_assert(kSlotFnCount == 6, "hook table lists six slot functions");
    for (const auto& h : hooks) {
        void* target = cr::ResolveEntry(h.rva);
        if (!api->InstallHook(target, h.detour, h.original) || !*h.original) {
            cr::LogHookConflict(h.what);
            return 1;
        }
    }
    InterlockedExchange(&g_active, 1);
    cr::Log("active: cards removed at turn start, and policy-slot changes made by effects during "
            "turn-start processing, take effect after turn-start processing; removal on a mid-turn "
            "civic/tech follows game option %s (default off)", kOptionId);
    return 1;
}

extern "C" __declspec(dllexport) void OnUnload() {
    InterlockedExchange(&g_active, 0);
}

#ifdef PE_TESTING

extern "C" int PE_Test_IsActive() { return g_active ? 1 : 0; }
extern "C" void PE_Test_Reset() {
    g_active = 0;
    g_lastOption = -1;
    o_TurnActivate = nullptr; o_ObsoletePolicies = nullptr; o_IsPolicyObsolete = nullptr;
    o_AiTurnActivate = nullptr; o_SetCivic = nullptr; o_SetTech = nullptr;
    o_SetCurrentGovernment = nullptr; o_OnBuildingDestroyed = nullptr;
    for (auto& o : o_Slot) o = nullptr;
    t = TurnState();
}
#endif
