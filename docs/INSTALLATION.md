# Installation

## Requirements

- Linux or macOS
- A C compiler: `gcc` or `clang`
- `make`
- The `ls` command (used by `LIST`)

No external library is needed.

## Build

```bash
git clone https://github.com/sojournerfr/myftp.git
cd myftp
make CC=gcc
```

The Makefile uses `epiclang`, Epitech's compiler wrapper, by default. Outside an Epitech environment, pass your own compiler with `CC=gcc` or `CC=clang` as shown above.

The build produces a single binary named `myftp` at the root of the project.

## Make targets

| Target | Effect |
|---|---|
| `make` | Build the `myftp` binary |
| `make clean` | Remove the object files |
| `make fclean` | Remove the object files and the binary |
| `make re` | Rebuild everything from scratch |

## Troubleshooting

- **`epiclang: command not found`**: build with `make CC=gcc`.
- **The server exits immediately**: the port is already in use or the path is not a valid directory. Ports below 1024 need root privileges; pick a higher one such as `4242`.
