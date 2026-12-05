// ets2_coach_plugin.dll -- 自动加载 SCS 插件 (导出 scs_telemetry_init/shutdown)
// 放 bin/win_x64/plugins/ 每次游戏自启, 无需手动重跑。
// 功能 v1: 签名闸门 + NOP site1(0x856261 写翻车标志) => 翻车不取消任务。
// 注意: site2(0x193b069) 经实测 NOP 会崩, 已排除; "保持翻倒/关扶正" 仍待研究。
// 编译: g++ -shared -static-libgcc -static-libstdc++ -O2 -fexec-charset=GBK -o ets2_coach_plugin.dll coach_plugin.cpp
#include <windows.h>
#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>

// 自动识别版本: 不写死 RVA, 扫描 .text 中唯一的 "mov byte[rdi+0x470], al" 特征
static const uint8_t PAT[6] = {0x88,0x87,0x70,0x04,0x00,0x00};
static const uint8_t NOP[6] = {0x90,0x90,0x90,0x90,0x90,0x90};
static FILE* g_log = NULL;
static HMODULE g_self = NULL;

static void logline(const char* fmt, ...) {
    if (!g_log) return;
    va_list ap; va_start(ap, fmt);
    vfprintf(g_log, fmt, ap); fprintf(g_log, "\n"); fflush(g_log);
    va_end(ap);
}
static void openlog() {
    char path[MAX_PATH]; GetModuleFileNameA(g_self, path, MAX_PATH);
    char* sl = strrchr(path, '\\'); if (sl) strcpy(sl + 1, "ets2_coach_plugin.log");
    g_log = fopen(path, "a");
}
// 扫描 .text 找 PAT, 返回命中数与首个命中指针
static int find_pat(uintptr_t base, uint8_t** out) {
    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)base;
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)(base + dos->e_lfanew);
    IMAGE_SECTION_HEADER* s = IMAGE_FIRST_SECTION(nt);
    int count = 0; *out = NULL;
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++, s++) {
        if (memcmp(s->Name, ".text", 5)) continue;
        uint8_t* p = (uint8_t*)(base + s->VirtualAddress);
        for (size_t j = 0; j + sizeof(PAT) <= s->Misc.VirtualSize; j++) {
            if (!memcmp(p + j, PAT, sizeof(PAT))) { count++; if (!*out) *out = p + j; }
        }
    }
    return count;
}
static void ensure_patch() {
    openlog();
    uintptr_t base = (uintptr_t)GetModuleHandleA(NULL);
    char name[MAX_PATH]; GetModuleFileNameA((HMODULE)base, name, MAX_PATH);
    if (!strstr(name, "eurotrucks2.exe")) { logline("skip: not eurotrucks2"); return; }
    uint8_t* p = NULL;
    int n = find_pat(base, &p);
    if (n != 1) { logline("NO_MATCH: pattern hits=%d (need 1), zero write", n); return; }
    if (!memcmp(p, NOP, 6)) { logline("already patched"); return; }
    DWORD oldp;
    if (!VirtualProtect(p, 6, PAGE_EXECUTE_READWRITE, &oldp)) { logline("protect fail"); return; }
    memcpy(p, NOP, 6);
    VirtualProtect(p, 6, oldp, &oldp);
    logline("PATCHED (auto-version scan) at %p, no-fail", (void*)p);
}

extern "C" __declspec(dllexport) unsigned int scs_telemetry_init(unsigned int version, const void* params) {
    (void)version; (void)params;
    ensure_patch();
    return 0; // SCS_RESULT_ok, keep plugin loaded
}
extern "C" __declspec(dllexport) void scs_telemetry_shutdown(void) {
    if (g_log) { logline("shutdown"); fclose(g_log); g_log = NULL; }
}
BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) { g_self = (HMODULE)h; DisableThreadLibraryCalls(h); }
    return TRUE;
}
