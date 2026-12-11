Avernum: Escape From the Pit 繁體中文化修正檔（試玩版）__VERSION__
==================================================================

這是一個非官方修正檔，讓你能以繁體中文遊玩 Spiderweb Software 推出的角色扮演遊戲
《Avernum: Escape From the Pit》（Steam 版，中文暫譯《阿弗納姆：逃離深坑》）。
對話、書籍、任務、物品名稱、介面文字、告示牌和地圖等，遊戲中幾乎所有文字都會以繁體中文顯示。

介紹頁面：__PAGE_URL__

這是試玩版。譯文借助 AI 完成（由簡體中文版轉換後，再以台灣用語校對），尚未在遊戲中全面校對。
如果發現不通順的句子、誤譯或顯示問題，歡迎到 GitHub Issues 回報。


■ 支援的版本
  已在 Steam 版《Avernum: Escape From the Pit》（App ID 208400）上測試。
  其他版本（GOG、Humble 等）應該也能使用，但尚未測試。
  如果遊戲版本不受支援，中文化會自動停用，遊戲會以英文正常啟動。


■ 安裝方法
  把壓縮檔中的檔案（dsound.dll、avernum_l10n.ini 和 avernum_l10n 資料夾）複製到遊戲資料夾
  （Avernum.exe 所在的資料夾）。
  在 Steam 中對遊戲按右鍵 →「管理」→「瀏覽本機檔案」即可開啟遊戲資料夾。

  之後照常從 Steam 啟動遊戲即可。
  第一次啟動時，修正檔會根據你的遊戲檔案產生中文資料，存放在 avernum_l10n\cache 資料夾中。
  遊戲的原始檔案不會被修改。

  本修正檔不包含遊戲的原始檔案（只包含與中文版的差異資料）。


■ 解除安裝
  從遊戲資料夾中刪除 dsound.dll、avernum_l10n.ini 和 avernum_l10n 資料夾即可。


■ 設定
  中文文字使用 Windows 內建的「微軟正黑體」（Microsoft JhengHei）顯示。
  在 avernum_l10n.ini 中可以更改字型、粗細、大小、位置和行距。


■ 字型
  遊戲圖片（選單、地圖）中的中文標籤使用 Noto Sans CJK TC（SIL Open Font License 1.1，
  詳見 avernum_l10n\OFL.txt）。


■ 疑難排解
  ・部分文字仍是英文：請開啟 avernum_l10n\avernum_l10n.log，看看是否有「not translated」。
    如果某個遊戲檔案與原版不同（遊戲更新或其他 Mod），該檔案會維持英文。
    可以在 Steam 中使用「驗證遊戲檔案完整性」。
  ・遊戲完全以英文啟動：請查看 avernum_l10n\avernum_l10n.log 中是否有「not supported」。
    這表示你的 Avernum.exe 版本不受支援。


■ 注意事項
  ・載入英文版的存檔時，已經存在存檔裡的文字（筆記、日誌、角色名稱等）可能仍是英文。建議開始新遊戲。
  ・遊戲啟動前選擇解析度的視窗（Windows 視窗）維持英文。
  ・對話中需要用鍵盤輸入的口令（例如『Kro Bas Eng Kai』）由遊戲以英文比對，
    因此顯示和輸入都與原版相同，維持英文。


■ 更新紀錄
  __VERSION__（2026-12-12）
    第一個試玩版。


■ 免責聲明
  這是與 Spiderweb Software 無關的非官方玩家中文化。
  使用風險自負。對於因使用本修正檔造成的任何損失，恕不負責。
  Avernum 是 Spiderweb Software 的商標。
