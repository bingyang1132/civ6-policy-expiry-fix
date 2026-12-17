#pragma once

#ifndef CIV6_PLUGIN_GAMECORE
#define CIV6_PLUGIN_GAMECORE
#endif
#include "HookAPI.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>

#ifndef CR_PLUGIN_TAG
#error "define CR_PLUGIN_TAG before including cr_common.h"
#endif

namespace cr {

inline HookAPI*& Api() {
    static HookAPI* api = nullptr;
    return api;
}

inline void Log(const char* fmt, ...) {
    HookAPI* api = Api();
    if (!api || !api->Log) return;
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    api->Log("[%s] %s", CR_PLUGIN_TAG, buf);
}

inline void DebugLog(const char* fmt, ...) {
    HookAPI* api = Api();
    if (!api || !api->Log || !api->IsDebugLogEnabled || !api->IsDebugLogEnabled()) return;
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    api->Log("[%s] %s", CR_PLUGIN_TAG, buf);
}

inline int HexVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

inline int PatternLength(const char* pat) {
    int n = 0;
    for (const char* p = pat; *p;) {
        if (*p == ' ') { ++p; continue; }
        if (!p[1]) return -1;
        if (!(p[0] == '?' && p[1] == '?') && (HexVal(p[0]) < 0 || HexVal(p[1]) < 0)) return -1;
        ++n;
        p += 2;
    }
    return n;
}

inline bool IsReadable(const void* addr, size_t len) {
    const uint8_t* p = static_cast<const uint8_t*>(addr);
    const uint8_t* end = p + len;
    while (p < end) {
        MEMORY_BASIC_INFORMATION mbi;
        if (!VirtualQuery(p, &mbi, sizeof(mbi))) return false;
        if (mbi.State != MEM_COMMIT) return false;
        const DWORD ok = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ |
                         PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
        if (!(mbi.Protect & ok) || (mbi.Protect & PAGE_GUARD)) return false;
        p = static_cast<const uint8_t*>(mbi.BaseAddress) + mbi.RegionSize;
    }
    return true;
}

inline bool MatchPattern(const void* addr, const char* pat) {
    const int len = PatternLength(pat);
    if (len <= 0 || !addr || !IsReadable(addr, (size_t)len)) return false;
    const uint8_t* b = static_cast<const uint8_t*>(addr);
    int i = 0;
    for (const char* p = pat; *p;) {
        if (*p == ' ') { ++p; continue; }
        if (!(p[0] == '?' && p[1] == '?')) {
            const int v = HexVal(p[0]) * 16 + HexVal(p[1]);
            if (b[i] != (uint8_t)v) return false;
        }
        ++i;
        p += 2;
    }
    return true;
}

constexpr HookImageId kImage = kHookImageGameCoreXP2;

inline uint8_t* ResolveEntry(uintptr_t rva) {
    HookAPI* api = Api();
    void* p = api->ResolveByRva(kImage, rva);
    if (!p && api->GetSymbolDbState(kImage) == kHookApiDbIdentical && api->ResolveByRvaEx)
        p = api->ResolveByRvaEx(kImage, rva, kSectionImage);
    return static_cast<uint8_t*>(p);
}

struct CodeCheck {
    const char* what;
    uintptr_t entryRva;
    uint32_t offset;
    const char* pattern;
};

inline uint8_t* Verify(const CodeCheck& c) {
    uint8_t* entry = ResolveEntry(c.entryRva);
    if (!entry) {
        Log("cannot resolve %s (RVA 0x%llX) in this game build", c.what,
            (unsigned long long)c.entryRva);
        return nullptr;
    }
    uint8_t* at = entry + c.offset;
    if (!MatchPattern(at, c.pattern)) {
        Log("code at %s (RVA 0x%llX+0x%X) does not match the expected bytes", c.what,
            (unsigned long long)c.entryRva, c.offset);
        return nullptr;
    }
    return at;
}

inline uint8_t* RipTarget(const uint8_t* insn, int dispOff, int insnLen) {
    int32_t d;
    memcpy(&d, insn + dispOff, 4);
    return const_cast<uint8_t*>(insn) + insnLen + d;
}

inline bool CheckSymbolDb() {
    HookAPI* api = Api();
    const HookApiSymbolDbState st = api->GetSymbolDbState(kImage);
    if (st == kHookApiDbIdentical) return true;
    if (st == kHookApiDbCrossVersion) {
        Log("game build differs from the loader's symbol database (match ratio %.3f); "
            "relying on byte checks", api->GetSymbolDbMatchRatio(kImage));
        return true;
    }
    Log("loader has no usable symbol data for GameCore_XP2_FinalRelease.dll (state %d)", (int)st);
    return false;
}

struct ConfigSlot {
    void** slot = nullptr;
};

inline const CodeCheck kConfigAnchor = {
    "Unit::Operations::Manager::ShouldShowMoves", 0x41960, 0,
    "48 83 EC 28 48 8B 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 32 C0 48 83 C4 28 C3"};

inline bool ResolveConfigSlot(ConfigSlot* out) {
    uint8_t* at = Verify(kConfigAnchor);
    if (!at) return false;
    out->slot = reinterpret_cast<void**>(RipTarget(at + 4, 3, 7));
    return true;
}

enum class CfgRead { Ok, Missing, BadType, Fault };

typedef void* (*VariantMapGetFn)(void* map, uint32_t key);

inline CfgRead ReadConfigInt(const ConfigSlot& s, uint32_t key, int64_t* out) {
    if (!s.slot) return CfgRead::Fault;
    __try {
        uint8_t* cfg = static_cast<uint8_t*>(*s.slot);
        if (!cfg) return CfgRead::Missing;
        void* map = *reinterpret_cast<void**>(cfg + 0x88);
        if (!map) return CfgRead::Missing;
        void** vtbl = *reinterpret_cast<void***>(map);
        VariantMapGetFn get = reinterpret_cast<VariantMapGetFn>(vtbl[0x68 / 8]);
        uint8_t* v = static_cast<uint8_t*>(get(map, key));
        if (!v) return CfgRead::Missing;
        if ((*reinterpret_cast<uint32_t*>(v + 0x14) >> 29) & 1) return CfgRead::Missing;
        const uint16_t t = *reinterpret_cast<uint16_t*>(v);
        switch (t) {
            case 1: case 5: *out = *reinterpret_cast<uint8_t*>(v + 8); return CfgRead::Ok;
            case 2: case 3: *out = *reinterpret_cast<int32_t*>(v + 8); return CfgRead::Ok;
            case 0x14: case 0x15: *out = *reinterpret_cast<int64_t*>(v + 8); return CfgRead::Ok;
            default: return CfgRead::BadType;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return CfgRead::Fault;
    }
}

inline const char* CfgReadName(CfgRead r) {
    switch (r) {
        case CfgRead::Ok: return "ok";
        case CfgRead::Missing: return "not set";
        case CfgRead::BadType: return "unexpected value type";
        default: return "unreadable";
    }
}

inline void LogHookConflict(const char* what) {
    Log("could not hook %s: another plugin has probably hooked it already. "
        "If you also enabled another mod with the same feature, disable one of them. "
        "This mod stays inactive for this game.", what);
}

}
