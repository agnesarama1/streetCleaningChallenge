#!/bin/sh
set -eu
cd "$(dirname "$0")"
export PYTHONDONTWRITEBYTECODE=1
python3 scripts/aa_mixed/run.py AA-Gara "${1:-build/run-$(date +%Y%m%d-%H%M%S)}"
