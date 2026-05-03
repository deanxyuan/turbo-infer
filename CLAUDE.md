# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

TurboInfer is a high-performance C++ LLM inference server built on top of llama.cpp. It targets GGUF quantized models and aims to provide dynamic request batching, paged KV cache (vLLM-style), and HTTP/gRPC APIs. Currently in early development — the existing code is a basic interactive CLI for single-prompt inference.

## Build Commands

```bash
# Configure and build (from project root)
mkdir -p build && cd build
cmake ..
make -j$(nproc)

# With CUDA support
cmake .. -DTURBO_INFER_WITH_CUDA=ON
make -j$(nproc)

# Run
./build/bin/turbo_infer --model <path-to-gguf>
```

The build outputs to `build/bin/turbo_infer`. The `build/` directory is gitignored.

## Architecture

- **`src/main.cpp`** — Current entry point: a minimal interactive CLI that loads a GGUF model via llama.cpp, tokenizes user input, runs greedy decoding, and prints tokens. This is a placeholder; the real server architecture goes in the modules below.
- **`src/common/`** — (empty) Intended for shared utilities, config parsing, logging.
- **`src/engine/`** — (empty) Core inference engine: batching, scheduling, KV cache management.
- **`src/server/`** — (empty) HTTP/gRPC server layer.
- **`third_party/llama.cpp`** — Git submodule. Linked as `common` and `ggml-static` CMake targets. Headers at `third_party/llama.cpp/include/llama.h` and `third_party/llama.cpp/ggml/include/`.

## Key Dependencies

- **llama.cpp** (submodule) — Provides model loading (`llama_load_model_from_file`), tokenization (`llama_tokenize`), decoding (`llama_decode`), and sampling primitives. The TurboInfer executable links against `common` and `ggml-static`.
- CMake 3.18+, C++17 compiler (GCC or Clang).

## CMake Notes

- `CMAKE_EXPORT_COMPILE_COMMANDS` is ON — `build/compile_commands.json` is generated for IDE/LSP support.
- Compiler flags: `-O3 -march=native -DNDEBUG` on GCC/Clang.
- CUDA support is opt-in via `-DTURBO_INFER_WITH_CUDA=ON` (currently not wired to any source files).

## Planned Directory Structure

The `src/` subdirectories (`common`, `engine`, `server`) are scaffolded but empty. New code should go into these modules rather than expanding `main.cpp`.
