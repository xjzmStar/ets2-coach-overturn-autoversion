# ETS2 客车翻车不失败补丁（自动识别版本）

让《欧洲卡车模拟2》(Euro Truck Simulator 2) 的**客车/巴士任务翻车后不判定任务失败**，
并通过**签名扫描自动识别游戏版本**——游戏更新后只要特征仍在即自动生效，**无需重新编译**。

附带**单文件一键安装器**（GUI），新手双击 → 点"安装补丁"即可，无需找路径、无需编译器。

## 功能
- 翻车（含侧翻）不取消客车任务
- 签名扫描定位补丁点，不写死地址 → 版本更新免重编译
- 特征不唯一 / 不匹配时**零写入**，安全 abort
- 以 SCS 遥测插件形式自动加载（`bin/win_x64/plugins/`），每次开游戏自启

## 已知限制
- 客车重心低，侧翻后可能因**物理**自行回正（非脚本扶正），属正常现象
- 翻车瞬间可能有轻微画面抖动
- 仅针对客车任务翻车判定；不影响其它玩法

## 一键安装（推荐）
1. 到 [Releases](../../releases) 或 Actions 产物下载 `ets2_coach_installer.exe`
2. 双击 → 自动检测游戏路径（可"浏览"修改）→ 点 **安装补丁**
3. 开游戏即生效；卸载点 **卸载补丁**

## 手动安装
把 `ets2_coach_plugin.dll` 放进
`<ETS2根目录>\bin\win_x64\plugins\`（没有就新建），开游戏自启。

## 源码编译
需要 MinGW-w64 / 红熊猫自带 g++（C++11）：
```bat
build.bat
```
或参见 `.github/workflows/build.yml`（CI 用 mingw 交叉编译 Windows 产物）。

## 致谢 / License
思路与签名参考 [sofa7320/ETS2-Coach-Overturn-No-Fail](https://github.com/sofa7320/ETS2-Coach-Overturn-No-Fail)（GPL-3.0）。
本项目沿用 **GPL-3.0**，见 `LICENSE` 与 `NOTICE.md`。
