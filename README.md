*This project has been created as part of the 42 curriculum by aayasrah.*

# minitalk

Two C programs that send text to each other using only two UNIX signals.

## How it works

- Every character is sent as 8 bits: `SIGUSR1` means 0, `SIGUSR2` means 1.
- The server puts the bits back together and prints the text when it is complete.
- Then it sends a signal back, so the client knows that the message arrived.

## How to use it

```bash
make
./server                         # prints its PID, for example 12345
./client 12345 "Hello World"     # in a second terminal
```

## About this version

This is an early version of the project, with the pause between two signals tuned later. The client waits 0.8 ms after every bit. When I measured it, 100 characters took about 0.6 seconds.

## Use of AI

Claude explained how signals work, helped to debug lost signals, and completed large parts of `server.c`.
