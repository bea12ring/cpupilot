#!/bin/sh
# Install CPU Pilot system-wide (GUI, root helper, CLI, polkit rule, menu entry). Run: sudo ./install.sh
set -e
D=$(cd "$(dirname "$0")" && pwd)
install -m 755 -o root -g root "$D/cpupilot-helper" /usr/local/sbin/cpupilot-helper
install -m 755 -o root -g root "$D/cpupilot" /usr/local/sbin/cpupilot
install -m 755 -o root -g root "$D/cpupilot-gui" /usr/local/bin/cpupilot-gui
install -d /usr/local/share/cpupilot
install -m 644 "$D/bench.c" /usr/local/share/cpupilot/bench.c
install -m 644 "$D/org.cpupilot.helper.policy" /usr/share/polkit-1/actions/org.cpupilot.helper.policy
install -m 644 "$D/cpupilot.desktop" /usr/share/applications/cpupilot.desktop
ln -sf /usr/local/sbin/cpupilot /usr/local/bin/cpupilot
# remove files left by the old "i7boost" name
rm -f /usr/local/sbin/i7boost-helper /usr/local/sbin/i7boost /usr/share/polkit-1/actions/org.i7boost.helper.policy
rm -rf /usr/local/share/i7boost
echo "CPU Pilot installed: run 'cpupilot-gui' or open 'CPU Pilot' from your app menu"
