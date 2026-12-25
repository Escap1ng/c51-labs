#!/usr/bin/env bash
# 编译 C51 源码并可选烧录，.hex 生成在源码同目录
# 用法: ./build.sh labs/lab08_adc/adc_lab.c
#       ./build.sh labs/lab08_adc/adc_lab.c --burn
set -euo pipefail
shopt -s nocaseglob
cd "$(dirname "$0")"

KEIL="/d/Keil/C51/BIN"
SRC="${1:?用法: ./build.sh <源码.c> [--burn]}"
NAME="$(basename "$SRC" .c)"
SRCDIR="$(dirname "$SRC")"

cd "$SRCDIR"
rm -f "$NAME.hex" "$NAME.build.log" "$NAME" "$NAME".[Oo][Bb][Jj] "$NAME".[Ll][Ss][Tt] "$NAME".[Mm]51 "$NAME".[Aa][Bb][Ss]

"$KEIL/C51.EXE" "$NAME.c" > "$NAME.build.log" 2>&1 || { cat "$NAME.build.log"; exit 1; }
"$KEIL/BL51.EXE" "$NAME.OBJ" >> "$NAME.build.log" 2>&1 || { cat "$NAME.build.log"; exit 1; }
"$KEIL/OH51.EXE" "$NAME"     >> "$NAME.build.log" 2>&1 || { cat "$NAME.build.log"; exit 1; }
grep -E "COMPILATION COMPLETE|Program Size" "$NAME.build.log" || true
# 只留 .hex 成品，清理本轮中间产物
rm -f "$NAME.build.log" "$NAME" "$NAME".[Oo][Bb][Jj] "$NAME".[Ll][Ss][Tt] "$NAME".[Mm]51 "$NAME".[Aa][Bb][Ss]
echo "产物: $SRCDIR/$NAME.hex"

if [[ "${2:-}" == "--burn" ]]; then
    echo "烧录: 等待板子冷启动（拨电源开关）..."
    python -m stcgal -P stc89 -p COM9 "$NAME.hex"
fi
