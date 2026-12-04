#!/bin/bash
set -eu
export PATH="$PATH:/opt/homebrew/bin:/opt/homebrew/opt/python@3.12/bin:/usr/local/bin:/Library/Frameworks/Python.framework/Versions/3.12/bin"
cd "$(dirname "$0")"
exec python3.12 tools/verify_mac.py
