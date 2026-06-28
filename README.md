# Minitalk

> A 42 School inter-process communication project built with UNIX signals only.

## Overview

Minitalk is a small client/server messaging program written in C.
The client sends a message to the server one bit at a time using only:

- `SIGUSR1` for bit `1`
- `SIGUSR2` for bit `0`

The server rebuilds each byte from incoming signals and prints the decoded text.

## Features

| Part | What it does |
| --- | --- |
| Mandatory | Sends and receives regular text using signal-based bit transmission |
| Bonus | Keeps the same communication flow and adds UTF-8 aware output handling |
| Sync | Uses acknowledgments so the client waits before sending the next bit |

## How It Works

1. Start the server.
2. Copy the PID printed by the server.
3. Run the client with that PID and a message.
4. The client converts every character into 8 bits.
5. Each bit is sent as a UNIX signal.
6. The server rebuilds the character and prints the message.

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

## Usage

### Mandatory

Terminal 1:

```bash
./server
```

Terminal 2:

```bash
./client <server_pid> "Hello from minitalk"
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

The bonus server does not print every received byte immediately.
Instead, it checks the first byte of a UTF-8 sequence, determines how many bytes belong to the current character, stores them, and prints the full sequence only when it is complete.

This helps multi-byte characters stay grouped correctly during output.

## Project Structure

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

- The project uses `sigaction` for signal handling.
- The client waits for acknowledgments before continuing transmission.
- The mandatory and bonus parts are built as separate binaries.
- Helper code was split into utility files to keep the source layout cleaner.

## Author

Created as part of the 42 curriculum by `aeldiran`.
