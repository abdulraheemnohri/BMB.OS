# Release signing key

Never commit a private signing key.

Generate an Ed25519 keypair on a trusted offline machine:

```sh
openssl genpkey -algorithm ED25519 -out bmbos-release-private.pem
openssl pkey -in bmbos-release-private.pem -pubout -out release-public.pem
```

Commit only `release-public.pem` at this directory as `release-public.pem`.
Store the complete private PEM in the GitHub Actions secret
`BMBOS_ED25519_PRIVATE_KEY`. Restrict release workflow permissions and protect
the signing secret with GitHub Environment approval.

The updater verifies the exact downloaded manifest bytes with OpenSSL Ed25519
before parsing the manifest or downloading the kernel. A missing key, invalid
signature, non-HTTPS URL, size mismatch, or SHA-256 mismatch is a hard failure.
