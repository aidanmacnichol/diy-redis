#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
SRC="$ROOT/src"
BIN="$ROOT/test/smoke/bin"
PORT=1234

mkdir -p "$BIN"

echo "==> building"
c++ -std=c++17 -Wall -Wextra -O2 -g -o "$BIN/server" \
  "$SRC/server.cpp" "$SRC/hashtable.cpp"
c++ -std=c++17 -Wall -Wextra -O2 -g -o "$BIN/client" \
  "$SRC/client.cpp"

cleanup() {
  if [[ -n "${SERVER_PID:-}" ]] && kill -0 "$SERVER_PID" 2>/dev/null; then
    kill "$SERVER_PID" 2>/dev/null || true
    wait "$SERVER_PID" 2>/dev/null || true
  fi
}
trap cleanup EXIT

echo "==> starting server"
"$BIN/server" >/dev/null 2>&1 &
SERVER_PID=$!

# wait until the port accepts connections (up to ~2s)
for _ in $(seq 1 20); do
  if (echo >/dev/tcp/127.0.0.1/$PORT) >/dev/null 2>&1; then
    break
  fi
  sleep 0.1
done

expect() {
  local desc="$1"
  local want="$2"
  shift 2
  local got
  got="$("$BIN/client" "$@" 2>&1)" || {
    echo "FAIL: $desc (client exited nonzero)"
    echo "  output: $got"
    exit 1
  }
  if [[ "$got" != *"$want"* ]]; then
    echo "FAIL: $desc"
    echo "  expected to contain: $want"
    echo "  got: $got"
    exit 1
  fi
  echo "PASS: $desc"
}

echo "==> running checks"
expect "set returns nil" "(nil)" set foo bar
expect "get returns value" "(str) bar" get foo
expect "del returns 1" "(int) 1" del foo
expect "get missing returns nil" "(nil)" get foo
expect "keys returns array" "(arr)" keys

echo "==> all smoke tests passed"
