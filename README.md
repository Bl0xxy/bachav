# Bachav

**Bachav** is a command-line shell written in C

## About

Bachav is mostly a personal project, so don't expect constant or regular updates.
This project is still under very early development, so bugs are to be expected.

## Features

- Custom command system
- (SOME) File management commands.
- Directory navigation and inspection.
- Simple command syntax.

## Available Commands

| Command | Description |
|---|---|
| `makef` | Creates files |
| `ndir` | Creates directories |
| `wipe` | Clears the terminal |
| `showdir` | Displays directory contents |
| `del` | Deletes files. (Apparently broken?? My bad) |
| `sdir` | Creates a new directory and changes into it |
| `close` | Exits Bachav. |

*Command availability and functionality may change during development.*

## Usage

Bachav uses the following command prompt:

```text
bcv: 
```

Commands are entered directly after the prompt.

## Known bugs

- `del` just doesn't work
- `sdir` prints `Something went wrong while trying to access the new directory.` even when no actual error happens

## Upcoming features

- `peek` showing the current directory without needing to type `peek .`
- `+dir` flag for `del`
- `+semver`flag for `version`
- `!cols` parameter for `peek`
- `command?` syntax to print command help
- `help` command for general shell assistance

## Development

Bachav is currently a work in progress. Features, commands, and syntax may change between versions.

## License

All rights reserved
