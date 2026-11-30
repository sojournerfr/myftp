# Architecture

## One loop, many clients

The server is single-threaded. `run_server` keeps an array of `pollfd`: slot 0 is the listening socket, the other slots are the connected clients.

```
poll()
 ├─ activity on slot 0  → accept the client, greet it with 220
 └─ activity on slot N  → read its command and run it
```

A client that hangs up or errors out is removed and its slot is freed.

## Client state

Each connection is a `client_t` node in a linked list. It stores:

- whether the client is logged in
- its current directory, relative to the server root
- its data-transfer mode (none, passive or active) and the matching sockets

## Command dispatch

`parse_client_command` splits what it received into lines, then each line into words. The first word is looked up in a table:

```c
{"RETR", &retr, true, true, 1, 1},
/* name, handler, needs login, needs data connection, min args, max args */
```

The checks happen in one place, before the handler runs:

1. command unknown → `500`
2. login required but missing → `530`
3. data connection required but missing → `425`
4. wrong number of arguments → `501`

Adding a command means writing its handler in `src/command/` and adding one line to the table.

## Data connections

FTP uses a second connection to carry file contents and listings.

- **Passive (`PASV`)**: the server opens a socket on a free port and tells the client where to connect.
- **Active (`PORT`)**: the client gives an address and the server connects to it.

`LIST`, `RETR` and `STOR` open the data connection, do their work, close it and reset the mode, so each transfer needs a new `PASV` or `PORT`. `LIST` runs `ls -la` in a child process with its output redirected to the data socket.

## Paths

Every path sent by a client is joined to its current directory, then to the server root, before any file is touched. The result is not normalised: `..` segments are kept as they are, which is a known limitation (see [Usage](USAGE.md#limits)).

## Shutdown

`Ctrl+C` flips a flag checked by the main loop; the server then closes its sockets and frees its clients before exiting.
