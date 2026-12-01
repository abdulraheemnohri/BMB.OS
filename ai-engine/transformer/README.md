# BMB.OS Transformer Reference Runtime

Small, dependency-free educational transformer inference pipeline (single layer, decoder-style) with embedding, positional encoding, attention, residuals, normalization, feed-forward, tokenizer and JSON weights. Model weights must be trusted JSON files; no code is executed. It is not a production model format or optimized runtime.

Run: `python3 -m unittest discover -s ai-engine/transformer/tests -v` and `python3 ai-engine/transformer/demo.py`.
