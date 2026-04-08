# RPG 冒險遊戲開發教學

> 使用 Allegro 5 開發的 2D RPG 冒險遊戲

## 📖 目錄
1. [項目概述](#項目概述)
2. [環境要求](#環境要求)
3. [安裝 Allegro](#安裝allegro)
4. [編譯和執行](#編譯和執行)
5. [遊戲操作](#遊戲操作)
6. [代碼結構](#代碼結構)
7. [遊戲機制](#遊戲機制)
8. [擴展功能](#擴展功能)

---

## 項目概述

這是一個簡單的 2D RPG 冒險遊戲，特點包括：

- ✅ 玩家角色系統（HP、攻擊力、防禦力、等級）
- ✅ 敵人 AI 和波次生成系統
- ✅ 經驗和升級系統
- ✅ 實時戰鬥碰撞檢測
- ✅ 跨平台支持（Windows、macOS、Linux）

---

## 環境要求

- **C++ 17 或更高版本**
- **CMake 3.10 或更高版本**
- **Allegro 5.2.x 庫**

### 系統要求
- **macOS**: Xcode 命令行工具
- **Windows**: Visual Studio 或 MinGW
- **Linux**: GCC/Clang 編譯器

---

## 安裝 Allegro

### macOS (使用 Homebrew)

\`\`\`bash
brew install allegro
\`\`\`

### Windows (使用 vcpkg)

\`\`\`bash
vcpkg install allegro5:x64-windows
\`\`\`

### Linux (Ubuntu/Debian)

\`\`\`bash
sudo apt-get install liballegro5-dev liballegro5.2
\`\`\`

---

## 編譯和執行

### 方法 1：使用 CMake（推薦）

\`\`\`bash
# 進入項目目錄
cd /Users/xieliya/Desktop/code/2dgame

# 創建 build 目錄
mkdir -p build
cd build

# 運行 CMake
cmake ..

# 編譯項目
cmake --build .

# 運行遊戲
./rpg_game
\`\`\`

### 方法 2：直接使用編譯器（macOS/Linux）

\`\`\`bash
cd /Users/xieliya/Desktop/code/2dgame
clang++ -std=c++17 -I./include src/*.cpp -o rpg_game \`pkg-config --cflags --libs allegro-5.2 allegro5_image-5.2 allegro5_font-5.2 allegro5_ttf-5.2 allegro5_primitives-5.2\`
./rpg_game
\`\`\`

---

## 遊戲操作

| 按鍵 | 功能 |
|------|------|
| **↑ / W** | 向上移動 |
| **↓ / S** | 向下移動 |
| **← / A** | 向左移動 |
| **→ / D** | 向右移動 |
| **P** | 暫停/繼續遊戲 |
| **ESC** | 退出遊戲 |

---

## 代碼結構

\`\`\`
2dgame/
├── CMakeLists.txt          # CMake 配置文件
├── .gitignore              # Git 忽略文件
├── README.md               # 項目文檔
├── include/                # 頭文件目錄
│   ├── game.h              # 遊戲主邏輯
│   ├── player.h            # 玩家類
│   ├── enemy.h             # 敵人類
│   └── utils.h             # 工具函數
├── src/                    # 源文件目錄
│   ├── main.cpp            # 主程序入口
│   ├── game.cpp            # 遊戲邏輯實現
│   ├── player.cpp          # 玩家實現
│   ├── enemy.cpp           # 敵人實現
│   └── utils.cpp           # 工具函數實現
├── assets/                 # 資源文件
│   ├── images/             # 圖片資源
│   └── sounds/             # 音效資源
└── build/                  # 編譯輸出目錄
\`\`\`

---

## 遊戲機制

### 玩家系統

```cpp
struct Player {
    float x, y;          // 位置
    int hp, max_hp;      // 生命值
    int level;           // 等級
    int exp;             // 經驗值
    int atk;             // 攻擊力
    int def;             // 防禦力
};
```

**升級系統：**
- 首次達到 200 EXP 自動升級
- 升級時：生命值 +20、攻擊力 +5、防禦力 +2
- 敵人掉落經驗值 = 50 × 敵人等級

### 敵人系統

\`\`\`cpp
struct Enemy {
    float x, y;          // 位置
    int hp, max_hp;      // 生命值
    int atk, def;        // 攻擊力、防禦力
    int exp_reward;      // 經驗獎勵
    int ai_state;        // AI 狀態 (0:待機, 1:追蹤, 2:攻擊)
};
\`\`\`

**敵人行為：**
- **300 像素內**：進入追蹤狀態並移向玩家
- **碰撞時**：每 0.5 秒造成一次傷害
- **死亡**：掉落經驗值，從場景移除

### 戰鬥系統

- **傷害計算**：實際傷害 = 敵人攻擊 - (玩家防禦 / 2)
- **最小傷害**：1 點
- **治癒**：使用 \`heal()\` 函數恢復 HP

### 波次系統

- 第 N 波生成 \`3 + N × 2\` 個敵人
- 最多 10 個敵人同時出現
- 所有敵人被擊敗後自動進入下一波
- 敵人等級 = 當前波數

---

## 擴展功能

### 建議的附加功能

#### 1. **物品系統**
\`\`\`cpp
struct Item {
    int type;  // 0:藥劑, 1:武器, 2:防具
    int value; // 效果值
};
\`\`\`

#### 2. **技能系統**
\`\`\`cpp
struct Skill {
    char name[50];
    int damage;
    int cooldown;  // 冷卻時間（幀數）
    int mana_cost; // 魔法消耗
};
\`\`\`

#### 3. **地圖系統**
\`\`\`cpp
struct Tile {
    int type;  // 0:草地, 1:牆壁, 2:水
    int walkable;
};

struct Map {
    Tile tiles[30][20];  // 30×20 的瓷磚地圖
};
\`\`\`

#### 4. **音效系統**
\`\`\`cpp
// 添加到 game.h
ALLEGRO_SAMPLE* attack_sound;
ALLEGRO_SAMPLE* levelup_sound;
ALLEGRO_SAMPLE* background_music;

// 使用示例
al_play_sample(attack_sound, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
\`\`\`

#### 5. **菜單系統**
\`\`\`cpp
enum GameScene {
    SCENE_MENU,
    SCENE_PLAYING,
    SCENE_PAUSE,
    SCENE_GAMEOVER,
    SCENE_SETTINGS
};
\`\`\`

### 實現步驟

1. **添加菜單界面**
   - 創建 \`menu.h\` 和 \`menu.cpp\`
   - 實現開始、暫停、設置菜單

2. **增加視覺效果**
   - 添加粒子效果（傷害數字、血液）
   - 實現角色動畫系統
   - 添加背景和瓷磚地圖

3. **優化遊戲平衡**
   - 調整難度曲線
   - 重新設定傷害公式
   - 添加掉落概率

4. **集成音效**
   - 添加背景音樂
   - 添加戰鬥和升級音效

---

## 常見問題

### Q: 無法編譯？

**A:** 檢查以下內容：
1. Allegro 是否正確安裝：\`pkg-config --modversion allegro-5.2\`
2. CMake 版本：\`cmake --version\`
3. 編譯器版本：\`clang++ --version\` 或 \`g++ --version\`

### Q: 遊戲運行時崩潰？

**A:** 
1. 確保字體文件路徑正確（或使用內置字體）
2. 檢查 Allegro 初始化是否成功
3. 查看控制台輸出的錯誤信息

### Q: 如何添加自定義圖片？

**A:** 使用 Allegro 的圖片加載函數：
\`\`\`cpp
ALLEGRO_BITMAP* bitmap = al_load_bitmap("assets/images/player.png");
al_draw_bitmap(bitmap, x, y, flags);
\`\`\`

---

## 性能優化建議

- 使用對象池存儲敵人，避免頻繁分配/釋放內存
- 實現四叉樹算法進行空間分割，提高碰撞檢測效率
- 使用雙緩衝技術減少屏幕閃爍
- 預加載所有資源而不是動態加載

---

## 許可證

MIT License - 自由使用和修改

---

## 聯繫方式

如有問題或建議，歡迎提出 Issue 或 Pull Request！

**最後編輯時間**: 2026 年 4 月 8 日

---

## 參考資源

- [Allegro 5 官方文檔](https://liballegro.org/a5docs/5.2.6/)
- [CMake 官方文檔](https://cmake.org/documentation/)
- [遊戲開發最佳實踐](https://www.gamedev.net/)
