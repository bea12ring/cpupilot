# i7boost — tuning for the i7-620M (Dell Vostro 3400, Debian 13)

A desktop app and CLI to watch and control an old Intel Core i7-620M (Arrandale, 2C/4T) on Linux.

## GUI: `i7boost-gui` (GTK3)

- Live per-thread clock/usage, temperatures, fan rpm, thermal-throttle count, RAM/swap
- 2-minute graphs of clock speed, CPU usage and temperature
- Turbo Boost and Hyper-Threading switches, governor, max/min clock, per-CPU online switches
- Profiles: Max performance / Balanced / Cool & quiet
- Built-in benchmark, and Apply/Revert of the persistent tuning below

Setup (Debian/Ubuntu, needs `python3-gi`, `gcc`, a polkit agent):

    git clone <this repo> ~/i7boost && cd ~/i7boost
    sudo ./install.sh          # root helper + polkit rule (password prompt for changes)
    ./i7boost-gui              # or copy i7boost.desktop to ~/Desktop (edit Exec= path)

Control changes last until reboot; "Apply tuning" persists.

## CLI: `i7boost`

    i7boost status            # current state + suggestions (no root)
    i7boost monitor           # live clocks/temps/fan/throttling (Ctrl-C to quit)
    i7boost bench [--quick]   # int/float/memory benchmark, 1 vs 4 threads; compares with your first run

    sudo ~/i7boost/i7boost apply                     # performance profile (plugged in)
    sudo ~/i7boost/i7boost apply --profile balanced  # schedutil governor (battery)
         ... --trim-services     # also disable ModemManager, cups-browsed, fwupd
         ... --mitigations-off   # UNSAFE speed-up: boot without Spectre/Meltdown/MDS mitigations
    sudo i7boost revert          # undo everything (backup in /var/lib/i7boost)

What apply changes: performance governor + turbo, THP=madvise, SSD I/O scheduler none,
sysctl (/etc/sysctl.d/90-i7boost.conf: swappiness 150 for zram, page-cluster 0,
vfs_cache_pressure 50, dirty ratios 5/10, nmi_watchdog 0), zram lz4 at 50% RAM,
and an i7boost.service that reapplies the sysfs settings at boot.

Hardware tip: if `status`/`monitor` show throttle events or cores >90°C under load,
clean the fan and repaste: that matters more than any software setting.
