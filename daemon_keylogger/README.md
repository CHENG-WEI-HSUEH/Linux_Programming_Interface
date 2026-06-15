# daemon_keylogger

A Linux daemon that captures keyboard events via the kernel input subsystem and logs keycodes to a file. Built as a learning exercise covering `/dev/input`, `struct input_event`, daemon patterns, and systemd service management.

## How It Works

Linux exposes every input device as a character device under `/dev/input/eventX`. By opening the correct event node with `O_RDONLY` and reading fixed-size `struct input_event` records (defined in `<linux/input.h>`), a process can observe all key presses and releases at the kernel level — independent of any display server or terminal.

The daemon:
1. Opens the keyboard's event device (`/dev/input/eventX`)
2. Reads `struct input_event` records in a blocking loop
3. On every key-release event (`ev.type == EV_KEY && ev.value == 0`), logs the keycode (`ev.code`) to a file

## Files

| File | Description |
|------|-------------|
| `daemon_keylogger.c` | Main source — event loop, log writer |
| `daemon_keylogger.service` | systemd unit file |
| `daemon_keylogger.txt` | Log output (created at runtime) |

## Prerequisites

- GCC with C11 support
- Linux kernel headers (`linux/input.h`)
- `systemd` (for running as a service)
- Root privileges (required to read `/dev/input/eventX`)

## Setup

### 1. Find Your Keyboard Device

```bash
cat /proc/bus/input/devices
```

Look for the entry whose `Handlers` line contains `kbd`. Note the `eventX` number — for example:

```
N: Name="2.4G Mouse"
H: Handlers=sysrq kbd event2 leds
```

Here the keyboard is `event2`.

### 2. Set the Device in Source

Edit `daemon_keylogger.c` and update the `KEYBOARD_DEV` define:

```c
#define KEYBOARD_DEV "/dev/input/event2"   // replace with your eventX
```

Also update `LOG_FILE` to a path writable by root (e.g. `/var/log/daemon_keylogger.txt`).

### 3. Build

```bash
gcc -o daemon_keylogger daemon_keylogger.c
```

### 4. Install

```bash
sudo cp daemon_keylogger /usr/local/bin/daemon_keylogger
sudo cp daemon_keylogger.service /etc/systemd/system/daemon_keylogger.service
```

### 5. Enable and Start the Service

```bash
sudo systemctl daemon-reload
sudo systemctl enable daemon_keylogger.service   # start on boot
sudo systemctl start  daemon_keylogger.service
```

### 6. Check Status and Logs

```bash
sudo systemctl status daemon_keylogger.service
tail -f /var/log/daemon_keylogger.txt
```

## Stopping and Removing

```bash
sudo systemctl stop    daemon_keylogger.service
sudo systemctl disable daemon_keylogger.service
```

## Key Concepts

| Concept | Details |
|---------|---------|
| `struct input_event` | Kernel struct with `type`, `code`, `value` fields. Defined in `<linux/input.h>`. |
| `EV_KEY` | Event type for key press/release/repeat. |
| `ev.value` | `1` = press, `0` = release, `2` = repeat (auto-fire). |
| `ev.code` | Kernel keycode (see `<linux/input-event-codes.h>`). `KEY_A` = 30, `KEY_ENTER` = 28, etc. |
| `/dev/input/eventX` | Per-device character file. Requires root to read. |

## Notes

- The daemon runs as `root` (needed to open `/dev/input/eventX`).
- `event7` on this machine is a mouse — double-check your device number with `cat /proc/bus/input/devices` before building.
- This project is for educational purposes only. Only use on systems you own or have explicit permission to monitor.
