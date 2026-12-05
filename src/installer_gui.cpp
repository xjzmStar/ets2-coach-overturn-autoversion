// ets2_coach_installer.exe -- GUI 单文件一键安装器 (内嵌 dll, 无黑窗口)
// 结构: [gui code][dll bytes][8B "COACHDL1"][8B dll size]
// 编译: g++ -static -O2 -std=c++11 -mwindows -fexec-charset=GBK -o gui_base.exe installer_gui.cpp -lshell32 -lgdi32 -luser32 -lcomdlg32 -lole32
#include <windows.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include <fstream>

static const char MAGIC[8] = {'C','O','A','C','H','D','L','1'};
static HINSTANCE g_h;
static HWND g_edit, g_status;
static std::vector<uint8_t> g_dll;

static bool read_file(const std::string& p, std::vector<uint8_t>& out) {
    std::ifstream f(p.c_str(), std::ios::binary);
    if (!f) return false;
    f.seekg(0, std::ios::end); size_t n = (size_t)f.tellg(); f.seekg(0);
    out.resize(n); f.read((char*)out.data(), n); return true;
}
static bool write_file(const std::string& p, const uint8_t* d, size_t n) {
    std::ofstream f(p.c_str(), std::ios::binary);
    if (!f) return false;
    f.write((const char*)d, n); return (bool)f;
}
static bool exists(const std::string& p) {
    DWORD a = GetFileAttributesA(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
static std::string exe_path(const std::string& r) { return r + "\\bin\\win_x64\\eurotrucks2.exe"; }
static void add_unique(std::vector<std::string>& v, const std::string& root) {
    if (!exists(exe_path(root))) return;
    for (size_t i = 0; i < v.size(); i++) if (!_stricmp(v[i].c_str(), root.c_str())) return;
    v.push_back(root);
}
static void try_lib(const std::string& lib, std::vector<std::string>& f) {
    add_unique(f, lib + "\\steamapps\\common\\Euro Truck Simulator 2");
}
static std::vector<std::string> detect() {
    std::vector<std::string> f;
    char steam[MAX_PATH] = {0}; DWORD sz = sizeof steam;
    if (RegGetValueA(HKEY_LOCAL_MACHINE, "SOFTWARE\\WOW6432Node\\Valve\\Steam", "InstallPath", RRF_RT_REG_SZ, NULL, steam, &sz) == ERROR_SUCCESS) {
        try_lib(steam, f);
        std::vector<uint8_t> buf;
        if (read_file(std::string(steam) + "\\steamapps\\libraryfolders.vdf", buf)) {
            std::string s((char*)buf.data(), buf.size());
            size_t i = 0;
            while ((i = s.find("\"path\"", i)) != std::string::npos) {
                size_t q1 = s.find('"', i + 6); if (q1 == std::string::npos) break;
                size_t q2 = s.find('"', q1 + 1); if (q2 == std::string::npos) break;
                std::string lib = s.substr(q1 + 1, q2 - q1 - 1), un;
                for (size_t k = 0; k < lib.size(); k++) { if (lib[k] == '\\' && k + 1 < lib.size() && lib[k+1] == '\\') { un += '\\'; k++; } else un += lib[k]; }
                try_lib(un, f);
                i = q2 + 1;
            }
        }
    }
    for (char d = 'C'; d <= 'Z'; d++) {
        std::string dr = std::string(1, d) + ":";
        if (GetDriveTypeA((dr + "\\").c_str()) != DRIVE_FIXED) continue;
        try_lib(dr + "\\SteamLibrary", f);
        try_lib(dr + "\\Steam", f);
        try_lib(dr + "\\Program Files (x86)\\Steam", f);
        add_unique(f, dr + "\\Euro Truck Simulator 2");
    }
    return f;
}
static std::string get_edit() {
    char buf[1024] = {0}; GetWindowTextA(g_edit, buf, sizeof buf); return buf;
}
static void set_status(const char* s) { SetWindowTextA(g_status, s); }

static void do_install() {
    std::string root = get_edit();
    if (!exists(exe_path(root))) { MessageBoxA(NULL, "路径无效: 没找到 eurotrucks2.exe", "错误", MB_ICONERROR); return; }
    std::string plugins = root + "\\bin\\win_x64\\plugins";
    CreateDirectoryA(plugins.c_str(), NULL);
    std::string dst = plugins + "\\ets2_coach_plugin.dll";
    if (write_file(dst, g_dll.data(), g_dll.size())) {
        set_status("安装成功! 开游戏自动生效");
        MessageBoxA(NULL, "安装成功!\n下次开游戏自动生效, 无需再操作。", "完成", MB_ICONINFORMATION);
    } else {
        set_status("写入失败, 试管理员运行");
        MessageBoxA(NULL, "写入失败(权限?)。请右键以管理员身份运行。", "错误", MB_ICONERROR);
    }
}
static void do_uninstall() {
    std::string root = get_edit();
    std::string dst = root + "\\bin\\win_x64\\plugins\\ets2_coach_plugin.dll";
    if (DeleteFileA(dst.c_str())) { set_status("已卸载"); MessageBoxA(NULL, "已卸载补丁。", "完成", MB_ICONINFORMATION); }
    else { set_status("卸载失败或没装"); MessageBoxA(NULL, "卸载失败或本来没装。", "提示", MB_ICONWARNING); }
}
static void do_browse(HWND hwnd) {
    BROWSEINFOA bi = {0}; bi.hwndOwner = hwnd; bi.lpszTitle = "选择 ETS2 根文件夹";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    LPITEMIDLIST pid = SHBrowseForFolderA(&bi);
    if (pid) {
        char path[MAX_PATH] = {0};
        if (SHGetPathFromIDListA(pid, path)) SetWindowTextA(g_edit, path);
        CoTaskMemFree(pid);
    }
}

static LRESULT CALLBACK wndproc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_COMMAND:
        switch (LOWORD(w)) {
        case 102: do_browse(h); return 0;
        case 103: do_install(); return 0;
        case 104: do_uninstall(); return 0;
        }
        break;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(h, m, w, l);
}

int WINAPI WinMain(HINSTANCE h, HINSTANCE, LPSTR, int show) {
    g_h = h;
    CoInitialize(NULL);
    // extract embedded dll
    char selfp[MAX_PATH]; GetModuleFileNameA(NULL, selfp, MAX_PATH);
    std::vector<uint8_t> self;
    if (!read_file(selfp, self) || self.size() < 16 || memcmp(&self[self.size() - 16], MAGIC, 8)) {
        MessageBoxA(NULL, "安装包损坏(缺内嵌dll)", "错误", MB_ICONERROR); return 1;
    }
    uint64_t dsz; memcpy(&dsz, &self[self.size() - 8], 8);
    if (dsz == 0 || dsz > self.size() - 16) { MessageBoxA(NULL, "安装包损坏", "错误", MB_ICONERROR); return 1; }
    g_dll.assign(self.begin() + (self.size() - 16 - dsz), self.begin() + (self.size() - 16));

    WNDCLASSA wc = {0}; wc.lpfnWndProc = wndproc; wc.hInstance = h;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); wc.lpszClassName = "CoachInstaller";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);
    HWND hwnd = CreateWindowExA(0, "CoachInstaller", "ETS2 客车翻车补丁 一键安装器",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 560, 260, NULL, NULL, h, NULL);
    CreateWindowExA(0, "STATIC", "游戏根目录 (自动检测, 可浏览修改):", WS_CHILD | WS_VISIBLE, 15, 15, 500, 20, hwnd, NULL, h, NULL);
    g_edit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 15, 40, 430, 24, hwnd, (HMENU)101, h, NULL);
    CreateWindowExA(0, "BUTTON", "浏览...", WS_CHILD | WS_VISIBLE, 455, 39, 80, 26, hwnd, (HMENU)102, h, NULL);
    CreateWindowExA(0, "BUTTON", "安装补丁", WS_CHILD | WS_VISIBLE, 15, 80, 120, 34, hwnd, (HMENU)103, h, NULL);
    CreateWindowExA(0, "BUTTON", "卸载补丁", WS_CHILD | WS_VISIBLE, 150, 80, 120, 34, hwnd, (HMENU)104, h, NULL);
    g_status = CreateWindowExA(0, "STATIC", "就绪", WS_CHILD | WS_VISIBLE, 15, 130, 520, 40, hwnd, (HMENU)105, h, NULL);

    std::vector<std::string> c = detect();
    if (!c.empty()) SetWindowTextA(g_edit, c[0].c_str());
    if (c.size() > 1) set_status("检测到多个安装, 已选第一个, 可浏览更改");
    else if (c.empty()) set_status("未自动检测到, 请点浏览选择游戏根目录");

    ShowWindow(hwnd, show); UpdateWindow(hwnd);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) { TranslateMessage(&msg); DispatchMessage(&msg); }
    CoUninitialize();
    return 0;
}
