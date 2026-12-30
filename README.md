# eucalypt-userland

This is the initial ram filesystem for Eucalypt, containing the initialization
program and userland utilities. The standalone Nano-X terminal is packaged as
`/bin/tmterm`. The Nano-X games are packaged as `/bin/nxmine` and
`/bin/nxtetris`; other MicroWindows demo applications are not included.

At the shell, run `help` for built-ins and commonly used commands. The shell
keeps the most recent 32 commands in memory: use Up/Down in `tmterm`, `history`
to list them, or `history -c` to clear them. History does not survive reboot.
The writable `/home` directory is RAM-backed and starts as the shell's home
directory. `mkdir -p` creates nested directories; `cp -r` copies directory
trees; `which <command>` searches `PATH`.

`install <device>` copies the bundled commands to an existing FAT16 volume
mounted at `/bins`. It refuses to format an unrecognized device. Use
`install -f <device>` only when you intend to erase and format that device.