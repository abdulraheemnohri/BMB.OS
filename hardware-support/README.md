# BMB.OS Universal Hardware Support

This layer discovers hardware and selects *available* operating-system or vendor
backends. It does not claim that one NASM kernel can boot every ISA, nor does it
download proprietary drivers or firmware. Hardware detection, driver availability,
and native boot support are separate capabilities.

## Architecture policy

### CPU / system targets

| Platform | Discovery | Native BMB.OS boot status | Integration path |
|---|---|---|---|
| x86-64 Intel / AMD | CPU flags, CPUID via host OS, PCI | Existing Phase 2 Multiboot 1 NASM target | Keep current NASM kernel; add ACPI/APIC/SMP and CPU feature gating |
| ARM64 / AArch64 (server, desktop, mobile SoC) | Linux sysfs, Android properties, device tree | Not implemented by current x86-64 image | Separate AArch64 kernel/boot target; UEFI or platform firmware + Device Tree/ACPI |
| RISC-V 64 | Linux sysfs and device tree | Not implemented | Separate RISC-V kernel; SBI/OpenSBI and Device Tree |
| POWER / s390x / LoongArch / 32-bit and embedded ISAs | Host inventory where Linux exposes it | Not implemented | Independent architecture ports and ABI/toolchains |

CPU vendor/family examples include Intel Core/Xeon, AMD Ryzen/EPYC, Ampere Altra/AmpereOne,
AWS Graviton, Qualcomm Snapdragon/Oryon, MediaTek Dimensity, Samsung Exynos, Apple
Silicon, NXP, Rockchip and RISC-V implementations. A listed family is an inventory
target, not a certification that its proprietary firmware or every board boots BMB.OS.

### GPU and accelerator backends

- Graphics discovery: Linux DRM sysfs and PCI vendor/device IDs.
- Portable graphics/compute: Vulkan when a conformant driver exists; OpenCL where
  installed. Direct rendering and compute availability are probed, never assumed.
- NVIDIA: upstream Nouveau for supported display paths; NVIDIA proprietary driver,
  CUDA and NVML only when separately installed and licensed.
- AMD: amdgpu + Mesa/RADV; ROCm only on supported GPU/OS combinations.
- Intel: i915/xe + Mesa; oneAPI / Level Zero only when installed and supported.
- Mobile: Qualcomm Adreno, ARM Mali/Immortalis, Imagination PowerVR, Apple GPU,
  Samsung/Xclipse and other SoC GPUs through their platform-provided drivers.
- Virtual GPU: virtio-gpu and supported hypervisor-specific devices.

### NPU / DSP / AI accelerator backends

- Qualcomm Hexagon / HTP: Qualcomm AI Engine Direct (QNN/QAIRT) and supported
  LiteRT delegate; optional and vendor SDK dependent.
- Intel NPU: OpenVINO NPU plugin on supported Intel platforms.
- AMD Ryzen AI: AMD's supported Ryzen AI / Vitis AI software stack on qualified
  hardware and OS versions.
- ARM Ethos, MediaTek APU, Samsung NPU, Rockchip NPU/RKNPU, Apple Neural Engine,
  Hailo, Coral Edge TPU and other accelerators: vendor runtime adapters, subject
  to published SDK, kernel driver, firmware and licensing availability.
- CPU fallback is mandatory. A missing or incompatible accelerator must never
  prevent boot or basic AI inference.

Android-specific note: NNAPI is deprecated starting Android 15. New Android
integrations should prefer vendor runtimes / delegates such as Qualcomm QNN
where supported, and portable GPU/CPU runtimes. Do not make NNAPI the primary
new backend.

### Networking

The inventory layer detects Linux network interfaces and their kernel drivers.
Target classes include:
- Ethernet: 10/100/1G/2.5G/5G/10G/25G/40G/50G/100G and faster NICs, PCIe and
  integrated MACs; Intel, AMD/Pensando, Broadcom, Marvell, Mellanox/NVIDIA,
  Realtek, Aquantia, Chelsio, Amazon ENA, virtio-net and others.
- Wi-Fi: 802.11 a/b/g/n/ac/ax/be when supported by the chipset, kernel driver
  and regulatory domain; Intel, Qualcomm, MediaTek, Broadcom, Realtek and others.
- Bluetooth: USB/PCIe/UART controllers through the host stack.
- Cellular WWAN: LTE/4G and 5G modems (USB, M.2, PCIe), MBIM/QMI and modem-specific
  drivers; SIM/eSIM and carrier operation require modem firmware and provisioning.
- Other: USB Ethernet, VLAN, bridge, bonding, tunnels, CAN bus, RDMA/RoCE and
  virtual NICs where host drivers and system services exist.
- Network protocols/services: IPv4/IPv6, DHCP, DNS, TCP/UDP, routing, firewall,
  VPN, PXE/iPXE and UEFI HTTP boot are separate OS services, not NIC drivers.

### Server and mobile profiles

Server inventory reports CPU topology, memory, PCIe devices, NICs, virtualization
flags and DMI product/vendor data where the host exposes them. Target server
platforms include rack/tower, blade, workstation, cloud VM and edge servers.
Out-of-band BMC/IPMI/Redfish management is a future adapter, not enabled by
this read-only probe.

Mobile inventory recognizes Android/ARM64 and reports SoC properties, CPU cores,
DRM devices and accelerator nodes when visible to the app/host. Android app
sandboxing may hide device nodes and PCI/sysfs information. Detection is therefore
best-effort; OEM drivers and firmware remain platform-owned.

## Run

```sh
python3 hardware-support/probe.py
python3 hardware-support/probe.py --json
python3 hardware-support/probe.py --json --output hardware-report.json
python3 -m unittest discover -s hardware-support/tests -v
```

The probe is read-only. It does not install packages, load kernel modules, flash
firmware, change BIOS/UEFI settings, alter network configuration, or contact
vendor services.

## Driver and security rules

1. Prefer drivers shipped and maintained by the target OS/kernel distribution.
2. Require signed packages and firmware provenance; never execute a downloaded
   driver blob directly from an inventory manifest.
3. Match vendor/device IDs, kernel ABI, architecture, firmware version and license.
4. Keep CPU-only fallback and safe display/network boot paths.
5. Separate optional proprietary adapters from the open core.
6. Validate each hardware/firmware/driver tuple in CI or on a real device before
   marking it certified.

## Current implementation boundary

The current BMB.OS bare-metal boot image remains x86-64 NASM + Multiboot 1.
This commit adds cross-platform host inventory, a capability schema and integration
roadmap. It does **not** add ARM/RISC-V boot kernels or vendor drivers. Those require
separate architecture-specific code, hardware test devices and upstream/vendor
SDK integration.
