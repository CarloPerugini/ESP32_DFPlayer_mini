#!/usr/bin/env bash
set -euo pipefail

archive="ESP32_DFPlayer_mini.zip"
rm -f "$archive"
zip -r "$archive" README.md firmware hardware
printf 'Created %s\n' "$archive"
