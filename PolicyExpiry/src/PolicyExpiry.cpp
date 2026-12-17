#define CR_PLUGIN_TAG "PolicyExpiry"
#include "cr_common.h"

#define PE_VERSION "1.1.0"

namespace {

constexpr uintptr_t kTurnActivate = 0x3442F0;

constexpr uintptr_t kDoCulture = 0x27DA90;

constexpr uintptr_t kObsoletePolicies = 0x2829C0;

constexpr uintptr_t kIsPolicyObsolete = 0x282700;

constexpr uintptr_t kAiTurnActivate = 0x4012D0;

constexpr uintptr_t kSetCivic = 0x284870;

constexpr uintptr_t kSetTech = 0x3357D0;

const cr::CodeCheck kChecks[] = {
    {"Player::TurnManager::DoTurnActivate", kTurnActivate, 0,
     "48 8B C4 48 89 48 08 55 41 55 48 8D 68 A1 48 81 EC 98 00 00 00"},

    {"Player::TurnManager::DoTurnActivate culture load", kTurnActivate, 0xAC,
     "48 8B 89 F0 06 00 00 E8"},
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
};

constexpr size_t kOffSlots = 0x1A0, kOffSlotCount = 0x1B0, kOffActive = 0x308, kOffActiveSize = 0x318;
constexpr size_t kOffOwner = 0x90;
constexpr size_t kOffPlayerCulture = 0x6F0;

const char* const kOptionId = "POLICYEXPIRY_IMMEDIATE";

typedef uintptr_t (*Fn1)(void*);
typedef uintptr_t (*Fn2)(void*, uintptr_t);
typedef uintptr_t (*Fn3)(void*, uintptr_t, uintptr_t);
typedef bool (*IsObsoleteFn)(void*, int);

Fn2 o_TurnActivate = nullptr;
Fn1 o_ObsoletePolicies = nullptr;
IsObsoleteFn o_IsPolicyObsolete = nullptr;
Fn2 o_AiTurnActivate = nullptr;
Fn3 o_SetCivic = nullptr;
Fn3 o_SetTech = nullptr;

volatile LONG g_active = 0;
cr::ConfigSlot g_cfg;
uint32_t g_optionKey = 0;
volatile LONG g_lastOption = -1;

constexpr int kMaxSlots = 128;
struct TurnState {
    int turnDepth = 0;
    void* pending = nullptr;
    int deferredCalls = 0;
    int dueCount = 0;
    int due[kMaxSlots];
    bool removeAll = false;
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

void FlushPending(const char* where) {
    if (!t.pending) return;
    void* c = t.pending;
    t.flushing = c;
    t.filter = !t.removeAll;
    cr::DebugLog("removing held-back cards %s (%d call(s), %d obsolete card(s)%s)", where,
                 t.deferredCalls, t.dueCount, t.removeAll ? ", plus newly completed civic/tech" : "");
    t.pending = nullptr;
    t.deferredCalls = 0;
    t.removeAll = false;
    o_ObsoletePolicies(c);
    t.flushing = nullptr;
    t.filter = false;
    t.dueCount = 0;
}

void SetPending(void* culture) {
    if (t.pending && t.pending != culture) FlushPending("(another player's turn start)");
    if (!t.pending) {
        t.pending = culture;
        t.deferredCalls = 0;
        t.dueCount = 0;
        t.removeAll = false;
    }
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

void OnGrant(void* culture, const char* kind, int id) {
    if (!culture || t.flushing || !ImmediateOptionOn()) return;
    if (t.turnDepth > 0) {
        SetPending(culture);
        t.removeAll = true;
        return;
    }
    cr::DebugLog("%s %d completed mid-turn: removing obsolete cards now", kind, id);
    o_ObsoletePolicies(culture);
}

uintptr_t D_TurnActivate(void* self, uintptr_t full) {
    if (!g_active) return o_TurnActivate(self, full);
    ++t.turnDepth;
    const uintptr_t r = o_TurnActivate(self, full);
    if (--t.turnDepth == 0) FlushPending("after turn activation");
    return r;
}

uintptr_t D_ObsoletePolicies(void* culture) {
    if (!g_active || t.turnDepth == 0 || t.flushing) return o_ObsoletePolicies(culture);
    SetPending(culture);
    if (!RecordDue(culture)) {

        cr::DebugLog("slot layout unreadable; removing cards now (base-game timing)");
        FlushPending("now");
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
    if (g_active) FlushPending("before the player acts");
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
        {"AI::Control::Manager::DoTurnActivate", kAiTurnActivate, (void*)&D_AiTurnActivate, (void**)&o_AiTurnActivate},
        {"Player::Culture::SetCivic", kSetCivic, (void*)&D_SetCivic, (void**)&o_SetCivic},
        {"Player::Techs::SetTech", kSetTech, (void*)&D_SetTech, (void**)&o_SetTech},
        {"Player::TurnManager::DoTurnActivate", kTurnActivate, (void*)&D_TurnActivate, (void**)&o_TurnActivate},
    };
    for (const auto& h : hooks) {
        void* target = cr::ResolveEntry(h.rva);
        if (!api->InstallHook(target, h.detour, h.original) || !*h.original) {
            cr::LogHookConflict(h.what);
            return 1;
        }
    }
    InterlockedExchange(&g_active, 1);
    cr::Log("active: cards removed at turn start are taken out after turn-start processing; "
            "removal on a mid-turn civic/tech follows game option %s (default off)", kOptionId);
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
    t = TurnState();
}
#endif
