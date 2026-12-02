# CPU Pilot

A Linux desktop app and CLI to watch your CPU live and control turbo, governor,
clock limits, Hyper-Threading/SMT and cores — plus a benchmark and reversible system tuning.

Works on Intel and AMD CPUs with any standard cpufreq driver:
`acpi-cpufreq` (older Intel/AMD), `intel_pstate` (Intel 2012+), `amd-pstate` (Ryzen).
Controls a driver doesn't expose (e.g. turbo on some VMs) are greyed out automatically.
Developed and tested on an Intel Core i7-620M (Dell Vostro 3400, Debian 13).

## GUI: `cpupilot-gui` (GTK3)

- Live per-thread clock/usage, temperatures (coretemp, k10temp, zenpower, ARM thermal),
  fan rpm, thermal-throttle count, load, RAM/swap
- 2-minute graphs of clock speed (with base-clock line), CPU usage and temperature
- Turbo Boost and Hyper-Threading switches, governor, max/min clock, per-CPU online switches
- Profiles: Max performance / Balanced / Cool & quiet (turbo off, ~60% clock cap)
- Built-in benchmark, and Apply/Revert of the persistent tuning below

Setup (Debian/Ubuntu: needs `python3-gi`, `gcc`, and a polkit agent, which every desktop has):

    git clone https://github.com/bea12ring/cpupilot && cd cpupilot
    sudo ./install.sh          # installs GUI, CLI, root helper, polkit rule, menu entry
    cpupilot-gui               # or open "CPU Pilot" from the app menu

Changing a setting asks for your password (remembered for a few minutes).
Control changes last until reboot; "Apply tuning" persists.

## CLI: `cpupilot`

    cpupilot status            # current state + suggestions (no root)
    cpupilot monitor           # live clocks/temps/fan/throttling (Ctrl-C to quit)
    cpupilot bench [--quick]   # int/float/memory benchmark, 1 vs all threads; compares with your first run

    sudo cpupilot apply                     # performance profile (plugged in)
    sudo cpupilot apply --profile balanced  # schedutil/powersave governor (battery)
         ... --trim-services     # also disable ModemManager, cups-browsed, fwupd
         ... --mitigations-off   # UNSAFE speed-up: boot without Spectre/Meltdown/MDS mitigations
    sudo cpupilot revert         # undo everything (backup in /var/lib/cpupilot)

What apply changes: governor + turbo, THP=madvise, SSD I/O scheduler none,
sysctl (/etc/sysctl.d/90-cpupilot.conf: vfs_cache_pressure 50, dirty ratios 5/10,
nmi_watchdog 0; plus swappiness 150 and page-cluster 0 only when swap is on zram),
zram lz4 at 50% RAM (if zram-tools is used), and a cpupilot.service that reapplies
the sysfs settings at boot.

Hardware tip: if `status`/`monitor` show throttle events or cores >90°C under load,
clean the fan and repaste: that matters more than any software setting.
