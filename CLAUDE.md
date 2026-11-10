# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository

A single Bash script, `famous`, that prints a random quote. There is no build system, no tests, and no other source files.

## Running

```bash
./famous
```

Requires `curl` and `jq` on PATH. The script calls `https://zenquotes.io/api/random` with a 5-second timeout and parses `.[0].q` / `.[0].a` from the JSON array response. It runs under `set -euo pipefail`, so any failure (network, missing `jq`, malformed JSON) aborts with a non-zero exit.

## Notes for changes

- The quote endpoint has changed before — prior iterations used `api.quotable.io` and `dummyjson.com` (visible in `.claude/settings.local.json`). If swapping providers, update both the URL and the `jq` field paths to match the new response shape.
- Keep the script self-contained and dependency-light; this repo intentionally has no package manifest or vendored tooling.
