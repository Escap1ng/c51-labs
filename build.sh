#!/usr/bin/env bash
# 编译 C51 源码并可选烧录
# 用法: ./build.sh src/seg_scroll.c          仅编译，产物在 build/
#       ./build.sh src/seg_scroll.c --burn   编译后进入烧录等待（板子拨开关冷启动）
set -euo pipefail
shopt -s nocaseglob
cd "$(dirname "$0")"

KEIL="/d/Keil/C51/BIN"
SRC="${1:?用法: ./build.sh <源码.c> [--burn]}"
NAME="$(basename "$SRC" .c)"
SRCDIR="$(dirname "$SRC")"

mkdir -p build
cd build
rm -f "$NAME".[Oo][Bb][Jj] "$NAME".[Ll][Ss][Tt] "$NAME".M51 "$NAME".HEX "$NAME".hex

"$KEIL/C51.EXE" "../$SRC" > "$NAME".build.log 2>&1 || { cat "$NAME".build.log; exit 1; }
# C51 把 OBJ/LST 写在源码旁边，挪进 build/
mv -f "../$SRCDIR/$NAME".[Oo][Bb][Jj] "../$SRCDIR/$NAME".[Ll][Ss][Tt] . 2>/dev/null || true

"$KEIL/BL51.EXE" "$NAME".OBJ >> "$NAME".build.log 2>&1 || { cat "$NAME".build.log; exit 1; }
"$KEIL/OH51.EXE" "$NAME"     >> "$NAME".build.log 2>&1 || { cat "$NAME".build.log; exit 1; }
grep -E "COMPILATION COMPLETE|Program Size" "$NAME".build.log || true
# build/ 只归档 hex：清掉本轮中间产物（ABS/OBJ/LST/M51/日志）
rm -f "$NAME" "$NAME".[Oo][Bb][Jj] "$NAME".[Ll][Ss][Tt] "$NAME".[Mm]51 "$NAME".build.log
echo "产物: build/$NAME.hex"

if [[ "${2:-}" == "--burn" ]]; then
    echo "烧录: 等待板子冷启动（拨电源开关）..."
    python -m stcgal -P stc89 -p COM9 "$NAME.HEX"
fi
