# BMB.OS Signed Update System

A host-side updater and GRUB A/B slot installer for the existing x86-64 NASM
Multiboot 1 kernels. The updater is deliberately outside the bare-metal kernel:
the current kernel has no network stack or writable filesystem driver, so it
cannot safely self-update. Existing NASM source, linker scripts, and Multiboot
entry points remain unchanged.

## Security and activation model

1. Fetch the release manifest and detached signature over HTTPS.
2. Verify the Ed25519 signature against the locally pinned public key.
3. Parse the signed manifest; download the kernel over HTTPS.
4. Enforce artifact size and SHA-256 before writing anything to /boot.
5. Atomically stage the image in the inactive slot (A/B).
6. Regenerate GRUB configuration and set a one-shot boot entry with
   `grub-reboot`. The stable default is not changed.
7. After confirming the new OS works, run `mark-good` to make the candidate
   the stable default. If it does not boot, the one-shot entry is consumed and
   the previous stable slot remains the default on the next reboot.

This is hybrid deployment: checks/downloads can run unattended; the operator
controls when to run `install` and reboot. Signature verification is mandatory
for every release. Bootloader changes and signing-key rotation remain explicit
operator actions. Do not enable unattended installation until the target
machine has a tested GRUB environment and a recovery path.

## Requirements

- Linux host with GRUB2, Python 3.10+, OpenSSL 1.1.1+ and root access for install.
- A disk-backed GRUB installation with writable `/boot`. The existing
  diskless ISO/QEMU workflow remains supported and is not modified by this tool.
- Install the pinned public key at `update-system/keys/release-public.pem`.

## Commands

From the repository root:

```sh
python3 update-system/bmbos_update.py check
sudo python3 update-system/bmbos_update.py install
sudo python3 update-system/bmbos_update.py status
# After successful candidate boot:
sudo python3 update-system/bmbos_update.py mark-good
```

For local testing, pass explicit URLs and paths:

```sh
python3 update-system/bmbos_update.py check \
  --manifest-url https://host.example/bmbos-manifest.json \
  --signature-url https://host.example/bmbos-manifest.json.sig \
  --public-key update-system/keys/release-public.pem
```

## First-time key setup

Generate the Ed25519 keypair as described in [keys/README.md](keys/README.md).
Commit only the public key. Add the private PEM as the repository/environment
secret `BMBOS_ED25519_PRIVATE_KEY`. Never put private key material in source,
workflow logs, artifacts, or release assets.

## Bootloader integration and recovery

The generated `/etc/grub.d/41_bmbos_slots` entries use GRUB's Multiboot 1
command, matching the current `02-baremetal-os` kernel format. Both slots are
stored under `/boot/bmbos/slots/{A,B}/kernel.elf`. The active slot is never
overwritten. `grub-reboot` selects a one-time candidate; `grub-set-default`
is called only by `mark-good`.

Keep a tested rescue USB/ISO and a backup of `/boot/grub/grub.cfg`. This
initial integration updates the bare-metal kernel image only; model files,
hypervisor payloads, eBPF programs, and Zero-App OS images need separate
artifact roles and compatibility contracts before they can be safely updated.
The current boot path has no in-kernel boot-success callback, so confirmation
is explicit rather than falsely claiming autonomous health detection.

## Tests

```sh
python3 -m unittest discover -s update-system/tests -v
```

The updater test suite validates manifest schema, HTTPS-only artifact URLs,
hash formatting, size limits, slot selection, and state validation. CI also
runs the repository's existing NASM build checks.
