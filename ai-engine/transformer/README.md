# BMB.OS Transformer Reference Runtime

Dependency-free educational decoder-only transformer reference. Includes a greedy longest-piece/BPE-merge tokenizer (not GPT-2 byte-level or SentencePiece), causal single-head sequence attention, explicit bounded KV cache, feed-forward block, greedy autoregressive generation and bounded JSON model validation.

This is deliberately a toy format, not a production LLM runtime. It has no multi-head attention, RoPE, trained checkpoint compatibility, binary quantized weights, optimized kernels, GPU/NPU backend or streaming sampler. Generation recomputes the prefix for clarity rather than using incremental cached decoding; the KV cache API demonstrates the data structure but is not yet used to accelerate generation.

Run tests: `python3 -m unittest discover -s ai-engine/transformer/tests -v`
Run demo: `python3 ai-engine/transformer/demo.py`
