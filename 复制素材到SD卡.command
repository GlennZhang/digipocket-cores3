#!/bin/zsh
cd -- "$(dirname -- "$0")" || exit 1
if [ $# -eq 0 ] && [ -d "local/original/sdcard/digipet" ]; then
  set -- "local/original/sdcard/digipet"
fi
python3 tools/install-sd.py "$@"
printf '\n按回车关闭窗口。'
read
