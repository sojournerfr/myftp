# Usage

## Starting the server

```bash
./myftp <port> <path>
```

- `port`: the port the server listens on
- `path`: the directory served to clients, used as their starting point

```bash
./myftp 4242 ~/shared
```

`./myftp --help` prints the usage. Stop the server with `Ctrl+C`.

## Logging in

The server has one account: user `Anonymous`, empty password.

## With an FTP client

```bash
ftp -p 127.0.0.1 4242
```

`-p` selects passive mode, which works through most firewalls and NAT setups.

## By hand, with netcat

FTP is a text protocol, so you can speak it directly. Open the control connection:

```bash
nc 127.0.0.1 4242
```

```
220 Service ready for new user.
USER Anonymous
331 User name okay, need password.
PASS
230 User logged in, proceed.
PWD
257 "/"
PASV
227 Entering Passive Mode (127,0,0,1,228,143).
```

The last two numbers give the data port: `228 * 256 + 143 = 58511`. Open it in a second terminal, then send the command on the first one:

```bash
nc 127.0.0.1 58511
```

```
LIST
150 File status okay; opening data connection.
226 Closing data connection.
```

The directory listing appears in the second terminal. A new `PASV` (or `PORT`) is needed before each transfer.

## Reply codes

| Code | Meaning |
|---|---|
| 150 | Data connection about to open |
| 200 | Command okay |
| 214 | Help message |
| 220 | Server ready |
| 221 | Goodbye |
| 226 | Transfer done, data connection closed |
| 227 | Entering passive mode |
| 230 | Logged in |
| 250 | File action completed |
| 257 | Current path |
| 331 | User name okay, password needed |
| 425 | No data connection: send `PASV` or `PORT` first |
| 500 | Unknown command |
| 501 | Wrong arguments |
| 503 | Bad sequence of commands |
| 530 | Not logged in |
| 550 | Action not taken (file or directory not found) |

## Limits

- Up to 1023 simultaneous clients
- One account only (`Anonymous`)
- No encryption
- Paths containing `..` are not confined to the served directory, so a client can reach files above it

For both reasons, run it on a trusted network only.
