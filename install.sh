#!/bin/sh
# One-time root install of the i7boost helper, CLI and polkit rule. Run: sudo ./install.sh
set -e
D=$(cd "$(dirname "$0")" && pwd)
install -m 755 -o root -g root "$D/i7boost-helper" /usr/local/sbin/i7boost-helper
install -m 755 -o root -g root "$D/i7boost" /usr/local/sbin/i7boost
install -d /usr/local/share/i7boost
install -m 644 "$D/bench.c" /usr/local/share/i7boost/bench.c
install -m 644 "$D/org.i7boost.helper.policy" /usr/share/polkit-1/actions/org.i7boost.helper.policy
echo "i7boost helper installed"
