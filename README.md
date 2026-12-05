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

## 下载被拦截怎么办（未签名说明）
本程序为**未签名**的开源游戏补丁，且需要修改游戏内存实现功能，容易被 Windows 的 SmartScreen / 杀毒软件**误报**（并非病毒）。按下面操作放行即可：

**1. SmartScreen 提示"Windows 已保护你的电脑"**
- 点「更多信息」→「仍要运行」

**2. 被标记为"来自网络的文件"**
- 右键 exe → 属性 → 底部勾选「解除锁定 / Unblock」→ 确定

**3. 杀毒软件报毒（误报）**
- 在杀软里把该 exe / 游戏 `bin\win_x64\plugins\` 目录加入**信任/白名单**
- 或向微软提交误报：https://www.microsoft.com/en-us/wdsi/filesubmission

> 若仍不放心，可只下载 `ets2_coach_plugin.dll` 手动放进 `plugins\`，效果相同（dll 本身也需要放行）。
> 本项目开源，源码全在仓库里可自行审阅、自行编译。

## 致谢 / License
思路与签名参考 [sofa7320/ETS2-Coach-Overturn-No-Fail](https://github.com/sofa7320/ETS2-Coach-Overturn-No-Fail)（GPL-3.0）。
本项目沿用 **GPL-3.0**，见 `LICENSE` 与 `NOTICE.md`。
