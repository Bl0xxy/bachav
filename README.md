# Bachav

**Bachav** is a command-line shell written in C

## About

Bachav is mostly a personal project, so don't expect constant or regular updates.
This project is still under very early development, so bugs are to be expected.

## Features

- Custom command system
- (Some) basic file management commands.
- Directory navigation and inspection.
- Simple command syntax.

## Available Commands

| Command | Description |
|---|---|
| `makef` | Creates files |
| `ndir` | Creates directories |
| `showdir` | Displays current directory |
| `peek` | Lists directory contents |
| `sdir` | Creates a new directory and changes into it |
| `close` | Exits Bachav. |
| `goto` | Changes current working directory |
| `del` | Deletes files and directories |
| `shortcut` | Creates a shortcut for a directory |

*Command availability and functionality may change during development.*

## Usage

Bachav uses the following command prompt:

```text
bcv@directory -> 
```

Commands are entered directly after the prompt.

## Compilation 

Clone this repository and compile its source files to get the executable:

```bash
gcc *.c -o bachav
```

## Version 

**Current version**: `2_2026.12_r1-indev.feat`

**Semver**: `v1.1.0`

## Known bugs

- `peek +dir` prevents you from using `peek` again

## Upcoming features

- `peek` showing the current directory without needing to type `peek .`
- `!cols` parameter for `peek`
- `command?` syntax to print command help
- `help` command for general shell assistance


## License

Bachav is proprietary software. All rights to its source code and associated materials are reserved by the author.

Viewing the source code does not grant permission to copy,
modify, redistribute, or reuse it without explicit permission.
