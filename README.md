# tcp-server
A multi-threaded TCP Server

Use following to run the project: 
```bash
cmake --build --build
```


Run:
```bash
./build/debug/multi_threaded_tcp.exe
```

`src/server.cpp`
where you can find the server + client implementation

Open two terminals: one to run the server and the other to connect as a client.

Since the server supports multithreading, you can open additional terminals to connect multiple clients simultaneously.

To make testing easier, you can use **Ncat** instead of writing a separate client program. Simply run:

```bash
ncat 127.0.0.1 3490
```
and it will connect to server

main file is currently `server.cpp` to check out the code 

This project had so much to teach me. I learned a lot about socket programming, networking concepts, and how TCP servers actually work under the hood.

I'd recommend everyone build a project like this at least once in their lifetime, entirely on their own, in complete caveman mode, back in the pre AI days, when ancient humans actually had to write code themselves xD 

Resources I used to build this were:

- Microsoft WinSock2 Doc
- Beej's guide for Network Programming
- Occasional Reddit & StackOverflow solutions

