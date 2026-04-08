# RPG 冒險遊戲 - README

一個使用 Allegro 5 開發的 2D RPG 冒險遊戲專案。

## 快速開始

### 環境要求
- C++ 17+
- CMake 3.10+
- Allegro 5.2+

### 編譯步驟

\`\`\`bash
cd 2dgame
mkdir -p build
cd build
cmake ..
cmake --build .
./rpg_game
\`\`\`

## 遊戲特性

✅ **角色系統** - HP、經驗、升級機制  
✅ **敵人 AI** - 自動追蹤和戰鬥  
✅ **波次系統** - 逐漸提升難度  
✅ **實時碰撞檢測** - 戰鬥交互系統  

## 遊戲操作

- **↑/↓/←/→** 或 **W/A/S/D** - 移動
- **P** - 暫停/繼續
- **ESC** - 退出

## 文件結構

```
include/  - 頭文件
src/      - 源代碼
assets/   - 遊戲資源
build/    - 編譯輸出
```

## 詳細教學

🎓 詳見 [HACKMD_TUTORIAL.md](HACKMD_TUTORIAL.md)
