<p align="center">
  <img src="./assets/banner.svg" alt="MiniTalk banner" width="100%" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/language-C-0f766e?style=for-the-badge" alt="C badge" />
  <img src="https://img.shields.io/badge/build-Makefile-f59e0b?style=for-the-badge" alt="Makefile badge" />
  <img src="https://img.shields.io/badge/ipc-UNIX%20Signals-ef4444?style=for-the-badge" alt="UNIX signals badge" />
  <img src="https://img.shields.io/badge/bonus-UTF--8-2563eb?style=for-the-badge" alt="UTF-8 badge" />
  <img src="https://img.shields.io/badge/school-42-111827?style=for-the-badge" alt="42 badge" />
</p>

<p align="center">
  A compact 42 School IPC project where a client talks to a server using only <code>SIGUSR1</code> and <code>SIGUSR2</code>.
</p>

## Overview

MiniTalk is a small client/server messaging project written in C.
Instead of sockets, pipes, or shared memory, it sends data one bit at a time using UNIX signals.

The idea is simple:

- `SIGUSR1` represents bit `1`
- `SIGUSR2` represents bit `0`
- the server rebuilds bytes from incoming signals
- the client waits for acknowledgments to keep the transmission stable

That makes the project feel tiny on the surface, but it is really about synchronization, bit logic, and low-level communication discipline.

## Why It Is Fun

- It turns process signals into a custom transmission protocol
- It feels like building a tiny wire format from scratch
- The bonus part pushes the idea further with UTF-8 aware output
- The whole project stays minimal while still feeling clever

## Signal Flow

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server
    participant T as Terminal

    C->>S: SIGUSR1 or SIGUSR2
    S->>C: acknowledgment
    S->>S: rebuild current byte
    S-->>T: print decoded character
```

## Features

| Part | Behavior |
| --- | --- |
| Mandatory | Sends and receives text by rebuilding characters bit by bit |
| Synchronization | Waits for acknowledgments before sending the next bit |
| Bonus | Handles UTF-8 byte grouping before output |
| Structure | Split into small utility files for a cleaner codebase |

## Build

### Mandatory

```bash
make
```

Builds:

- `server`
- `client`

### Bonus

```bash
make bonus
```

Builds:

- `server_bonus`
- `client_bonus`

## Quick Start

### Mandatory

Terminal 1:

```bash
./server
```

Terminal 2:

```bash
./client <server_pid> "Hello from MiniTalk"
```

### Bonus

Terminal 1:

```bash
./server_bonus
```

Terminal 2:

```bash
./client_bonus <server_pid> "Hello UTF-8"
```

## Bonus UTF-8 Behavior

The mandatory server can print bytes as soon as they are completed.
The bonus server is a little smarter:

1. it reads the first byte of a UTF-8 sequence
2. it detects how many bytes belong to that character
3. it stores them until the sequence is complete
4. it prints the full character only when all bytes are ready

That keeps multi-byte characters grouped correctly during output.

## Protocol Snapshot

```text
bit 1 -> SIGUSR1
bit 0 -> SIGUSR2
char  -> 8 transmitted bits
end   -> '\0'
sync  -> one acknowledgment per transmitted bit
```

## Project Layout

```text
.
|-- client.c
|-- client_bonus.c
|-- server.c
|-- server_bonus.c
|-- minitalk.h
|-- utils.c
|-- signal_setup.c
|-- utf8_utils.c
|-- Makefile
|-- assets/
|   `-- banner.svg
`-- README.md
```

## Makefile Rules

```bash
make
make bonus
make clean
make fclean
make re
```

## Technical Notes

- `sigaction` is used for signal handling
- the client blocks until it receives acknowledgment
- mandatory and bonus are built as separate binaries
- helper functions are extracted into utility files to keep the main files focused

## Author

Built as part of the 42 curriculum by `aeldiran`.
