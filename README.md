# myftp

A multi-client FTP server written in C, following the core of [RFC 959](https://www.rfc-editor.org/rfc/rfc959).

It handles many clients at once on a single thread with `poll()`, supports both passive and active data transfers, and serves the directory given at start-up.

## Quick start

```bash
make CC=gcc
./myftp 4242 /path/to/shared/folder
```

Then connect with any FTP client and log in as `Anonymous` with an empty password:

```bash
ftp -p 127.0.0.1 4242
```

## What it supports

| Command | Role |
|---|---|
| `USER`, `PASS` | Log in |
| `PWD`, `CWD`, `CDUP` | Show and change the working directory |
| `PASV`, `PORT` | Open the data connection (passive or active mode) |
| `LIST` | List a directory |
| `RETR`, `STOR` | Download and upload a file |
| `DELE` | Delete a file |
| `HELP`, `NOOP`, `QUIT` | Help, keep-alive, disconnect |

## How it works, in short

1. The server opens one listening socket and watches it, together with every connected client, in a single `poll()` loop.
2. Each client has its own state: login status, current directory and data-transfer mode.
3. A received line is split into a command and its arguments, then looked up in a command table that also says whether the command needs a login, a data connection, and how many arguments.
4. Commands that move data (`LIST`, `RETR`, `STOR`) open a second connection, send the data, close it and report the result on the control connection.

More detail in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Documentation

- [Installation](docs/INSTALLATION.md): requirements, build and clean-up
- [Usage](docs/USAGE.md): starting the server, a full example session, reply codes
- [Architecture](docs/ARCHITECTURE.md): how the code is organised

## Project layout

```
include/        shared header: structures, constants, prototypes
src/server/     socket creation, poll loop, new connections
src/client/     linked list of connected clients
src/parsing/    arguments and command-line parsing
src/command/    one file per FTP command
src/utils/      paths, data connections, string helpers
```

## Author

David Caron, as part of the Epitech network programming module.
