# diy-redis

My DIY implementation of Redis (from *Build Your Own Redis with C/C++*).

### A few highlights:
- event loop for non-threaded concurrency w/ pipelining
- custom intrusive hashtable implementation

## Build & run server

```bash
cd src
c++ -std=c++17 -Wall -Wextra -O2 -g server.cpp hashtable.cpp -o server
./server
```

In another terminal:

```bash
c++ -std=c++17 -Wall -Wextra -O2 -g client.cpp -o client
./client set foo bar
./client get foo
```

## Tests

### Smoke test (server + client)

```bash
bash test/smoke/smoketest.bash
```

### Unit tests (Google Test)

Needs CMake. Google Test is downloaded automatically on first configure.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Or run binaries directly:

```bash
./build/hashtable_test
./build/avl_test
```
