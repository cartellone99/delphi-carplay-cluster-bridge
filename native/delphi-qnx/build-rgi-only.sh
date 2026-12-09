#!/bin/sh
# Development build only. Requires a QNX ARMv7 SDK; no installation performed.
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
OUT=${OUT:-"$HERE/build-rgi-only"}
QCC=${QCC:-qcc}
VARIANT=${QNX_VARIANT:--Vgcc_ntoarmv7le}
command -v "$QCC" >/dev/null 2>&1 || { echo "QNX compiler not available" >&2; exit 1; }
test ! -e "$OUT" || { echo "output already exists: $OUT" >&2; exit 1; }
mkdir -p "$OUT"
FLAGS="$VARIANT -std=c99 -O2 -Wall -Wextra -Werror"
# Intentionally no AirPlay, screen/video, NavigationServer or isoTX objects.
"$QCC" $FLAGS -I"$HERE/include" -I"$HERE/../rgi/include" "$HERE/src/rgi_only_main.c" "$HERE/../rgi/src/dcc_rgi_only.c" -o "$OUT/mst2-rgi-only-sender"
"$QCC" $FLAGS -I"$HERE/include" -I"$HERE/../rgi/include" -shared -fPIC -Wl,-init,dcc_delphi_init,-fini,dcc_ipod_fini \
  "$HERE/src/ipod_hook.c" "$HERE/src/relay.c" \
  "$HERE/../rgi/src/dcc_rgi.c" "$HERE/../rgi/src/dcc_identify.c" \
  "$HERE/../rgi/src/dcc_log.c" "$HERE/../rgi/src/dcc_route.c" -o "$OUT/libmst2_eu_ipod.so"
"$QCC" $FLAGS -I"$HERE/include" -I"$HERE/../rgi/include" -shared -fPIC -Wl,-init,dcc_launch_init,-fini,dcc_launch_fini \
  "$HERE/src/launch_hook.c" -o "$OUT/libmst2_eu_launch.so"
echo "RGI-only source candidate built; requires ELF verification and bench testing."
