# TurboInfer

High-performance C++ LLM inference server supporting:

- GGUF quantized models (via llama.cpp)
- Dynamic request batching
- Paged KV Cache (inspired by vLLM)
- HTTP/gRPC APIs

## Quick Start (CPU)

```bash
git clone --recursive https://github.com/deanxyuan/turbo-infer.git
cd turbo-infer
mkdir build && cd build
cmake .. && make -j
./bin/turbo_infer --model ../models/qwen3-1.7b-Q4_K_M.gguf
```

> **Note:** This is a work-in-progress research project. Not production-ready yet.
