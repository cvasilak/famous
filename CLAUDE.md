# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository

A small C program, `famous.c`, that prints a random quote. It builds with the `Makefile` into the `famous` binary (a build artifact, not tracked). There are no tests and no other source files.

## Building and running

```bash
make
./famous
```

Requires a C compiler and the libcurl development headers (e.g. `libcurl4-openssl-dev`). `make clean` removes the binary.

The program calls `https://zenquotes.io/api/random` via libcurl with a 5-second timeout. The response is a one-element JSON array (`[{"q": "...", "a": "...", "h": "..."}]`); the quote is read from `q` and the author from `a`. Any failure (network error, HTTP error, unparseable response) prints a message to stderr and exits non-zero.

## Notes for changes

- JSON is parsed by a minimal hand-written extractor (`json_string`) that finds the first occurrence of a string-valued key anywhere in the body. It handles standard escapes but not `\uXXXX`. There is deliberately no JSON library dependency.
- The quote endpoint has changed before — prior iterations used `api.quotable.io` (its TLS certificate has since expired) and `dummyjson.com`. If swapping providers, update both the `URL` define and the keys passed to `json_string` to match the new response shape.
- ZenQuotes rate-limits clients; when exceeded it returns a placeholder "too many requests" quote rather than an HTTP error.
- Keep the program self-contained and dependency-light (libcurl only); this repo intentionally has no package manifest or vendored tooling.
