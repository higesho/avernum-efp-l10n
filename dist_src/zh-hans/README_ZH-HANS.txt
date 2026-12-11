Avernum: Escape From the Pit 简体中文汉化补丁（试用版）__VERSION__
==================================================================

这是一个非官方补丁，可以让你用简体中文游玩 Spiderweb Software 出品的角色扮演游戏
《Avernum: Escape From the Pit》（Steam 版，中文名暂译《阿弗纳姆：逃离深坑》）。
对话、书籍、任务、物品名称、界面文字、告示牌和地图等，游戏中几乎所有文字都会显示为简体中文。

介绍页面：__PAGE_URL__

这是试用版。译文借助机器辅助完成，尚未在游戏中全面校对。
如果发现生硬的句子、误译或显示问题，欢迎通过 GitHub Issues 反馈。


■ 支持的版本
  已在 Steam 版《Avernum: Escape From the Pit》（App ID 208400）上测试。
  其他版本（GOG、Humble 等）应该也能使用，但未经测试。
  如果游戏版本不受支持，汉化会自动停用，游戏以英文正常启动。


■ 安装方法
  将压缩包中的文件（dsound.dll、avernum_l10n.ini 和 avernum_l10n 文件夹）复制到游戏文件夹
  （Avernum.exe 所在的文件夹）。
  在 Steam 中右键点击游戏 →“管理”→“浏览本地文件”即可打开游戏文件夹。

  之后照常从 Steam 启动游戏即可。
  首次启动时，补丁会根据你的游戏文件生成中文数据，保存在 avernum_l10n\cache 文件夹中。
  游戏的原始文件不会被修改。

  本补丁不包含游戏的原始文件（只包含与中文版的差异数据）。


■ 卸载方法
  从游戏文件夹中删除 dsound.dll、avernum_l10n.ini 和 avernum_l10n 文件夹即可。


■ 设置
  中文文字使用 Windows 自带的“微软雅黑”（Microsoft YaHei）字体显示。
  在 avernum_l10n.ini 中可以更改字体、粗细、大小和位置。


■ 字体
  游戏图片（菜单、地图）中的中文标签使用 Noto Sans CJK SC（SIL Open Font License 1.1，
  详见 avernum_l10n\OFL.txt）。


■ 遇到问题时
  ・部分文字仍为英文：请打开 avernum_l10n\avernum_l10n.log，查看是否有“not translated”。
    如果某个游戏文件与原版不同（游戏更新或其他 Mod），该文件会保持英文。
    可以在 Steam 中使用“验证游戏文件的完整性”。
  ・游戏完全以英文启动：请查看 avernum_l10n\avernum_l10n.log 中是否有“not supported”。
    出现这种情况说明你的 Avernum.exe 版本不受支持。


■ 注意事项
  ・读取英文版的存档时，已经保存在存档中的文字（笔记、日志、角色名等）可能仍为英文。建议开始新游戏。
  ・游戏启动前选择分辨率的窗口（Windows 窗口）保持英文。
  ・对话中需要键盘输入的口令（例如‘Kro Bas Eng Kai’）由游戏按英文比对，
    因此显示和输入都与原版相同，保持英文。


■ 更新记录
  __VERSION__（2026-12-11）
    第一个试用版。


■ 免责声明
  这是与 Spiderweb Software 无关的非官方爱好者汉化。
  使用风险自负。对于因使用本补丁造成的任何损失，概不负责。
  Avernum 是 Spiderweb Software 的商标。
