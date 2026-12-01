#!/usr/bin/env python3
"""Read-only, best-effort BMB.OS hardware inventory for Linux and Android."""
from __future__ import annotations
import argparse, json, os, pathlib, platform, re, subprocess, sys

ROOT = pathlib.Path("/")

def read_text(path: pathlib.Path, default=""):
    try: return path.read_text(errors="replace").strip()
    except (OSError, PermissionError): return default

def link_name(path: pathlib.Path):
    try: return path.resolve().name
    except OSError: return None

def command(args):
    try:
        return subprocess.run(args, text=True, stdout=subprocess.PIPE,
            stderr=subprocess.DEVNULL, timeout=3, check=False).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        return ""

def cpu_info():
    info = {}
    for line in read_text(ROOT/"proc/cpuinfo").splitlines():
        if ":" in line:
            k,v=line.split(":",1); info.setdefault(k.strip().lower(),v.strip())
    arch=platform.machine().lower()
    flags=info.get("flags", info.get("features","")).split()
    android=bool(os.environ.get("ANDROID_ROOT") or pathlib.Path("/system/build.prop").exists())
    props={}
    if android:
        for key in ("ro.soc.manufacturer","ro.soc.model","ro.product.cpu.abi","ro.hardware"):
            val=command(["getprop",key])
            if val: props[key]=val
    return {"architecture":arch,"vendor":info.get("vendor_id",info.get("cpu implementer","unknown")),
        "model":info.get("model name",info.get("hardware",info.get("processor","unknown"))),
        "cores_logical":os.cpu_count(),"features":sorted(set(flags)),
        "android":android,"soc_properties":props}

def pci_devices():
    out=[]
    for p in sorted((ROOT/"sys/bus/pci/devices").glob("*")):
        cls=read_text(p/"class")
        vendor=read_text(p/"vendor"); device=read_text(p/"device")
        if not vendor: continue
        driver=link_name(p/"driver")
        category="network" if cls.startswith("0x02") else "display" if cls.startswith("0x03") else "other"
        out.append({"address":p.name,"class":cls,"vendor_id":vendor,"device_id":device,
                    "category":category,"driver":driver})
    return out

def drm_devices():
    out=[]
    for p in sorted((ROOT/"sys/class/drm").glob("card[0-9]*")):
        if re.search(r"-[A-Za-z0-9]+$",p.name): continue
        dev=p/"device"
        if not dev.exists(): continue
        out.append({"card":p.name,"vendor_id":read_text(dev/"vendor"),
                    "device_id":read_text(dev/"device"),
                    "driver":link_name(dev/"driver")})
    return out

def network_interfaces():
    out=[]
    for p in sorted((ROOT/"sys/class/net").glob("*")):
        if p.name=="lo": continue
        wireless=(p/"wireless").exists() or (p/"phy80211").exists()
        dev=p/"device"
        out.append({"name":p.name,"type":read_text(p/"type"),
            "operstate":read_text(p/"operstate"),"mac":read_text(p/"address"),
            "wireless":wireless,"driver":link_name(dev/"driver") if dev.exists() else None,
            "device_path":str(dev.resolve()) if dev.exists() else None})
    return out

def accelerators():
    out=[]
    for base in (ROOT/"sys/class/accel",ROOT/"sys/bus/auxiliary/devices",ROOT/"sys/class/misc"):
        for p in sorted(base.glob("*")):
            name=p.name.lower()
            if any(k in name for k in ("npu","neural","vpu","dsp","apm","qcom","ivpu","accel")):
                out.append({"class":str(base).replace(str(ROOT),"") ,"name":p.name})
    for p in sorted((ROOT/"dev").glob("*")):
        if re.search(r"(npu|dsp|qnn|hexagon|accel|apex)",p.name,re.I):
            out.append({"device_node":str(p).replace(str(ROOT),"")})
    return out

def system_profile(cpu, pci, nets):
    dmi_vendor=read_text(ROOT/"sys/class/dmi/id/sys_vendor")
    dmi_product=read_text(ROOT/"sys/class/dmi/id/product_name")
    virt=any(x in cpu["features"] for x in ("hypervisor",))
    android=cpu["android"]
    server_hints=("server","poweredge","proliant","thinksystem","rack","virtual machine","amazon ec2")
    text=(dmi_vendor+" "+dmi_product).lower()
    chassis=read_text(ROOT/"sys/class/dmi/id/chassis_type")\n    server=any(x in text for x in server_hints) or chassis in ("17","23","28","29","30")
    return {"form_factor":"mobile-or-embedded" if android else "server-or-virtualized" if server or virt else "desktop-or-workstation",
        "dmi_vendor":dmi_vendor or None,"dmi_product":dmi_product or None,"dmi_chassis_type":chassis or None,
        "virtualized_hint":virt}

def build_report():
    cpu=cpu_info(); pci=pci_devices(); nets=network_interfaces(); drm=drm_devices(); npu=accelerators()
    return {"schema":1,"platform":{"system":platform.system(),"release":platform.release(),
        "machine":platform.machine(),"python":platform.python_version()},
        "cpu":cpu,"system_profile":system_profile(cpu,pci,nets),
        "pci_devices":pci,"gpu_devices":drm,"network_interfaces":nets,
        "accelerator_devices":npu,
        "backend_availability":{"vulkan":bool(command(["vulkaninfo","--summary"])),
            "opencl":bool(command(["clinfo"])),
            "nvidia_smi":bool(command(["nvidia-smi","-L"])),
            "rocm_smi":bool(command(["rocm-smi"]))},
        "limitations":["Read-only best-effort inventory; sandbox permissions may hide hardware.",
            "Detected devices do not imply a working driver or BMB.OS native boot support.",
            "No drivers, firmware, kernel modules, or network settings are modified."]}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--json",action="store_true",help="print JSON report")
    p.add_argument("--output",help="write JSON report to a file")
    a=p.parse_args(); report=build_report()
    rendered=json.dumps(report,indent=2,sort_keys=True)
    if a.output: pathlib.Path(a.output).write_text(rendered+"\n")
    if a.json or a.output: print(rendered)
    else:
        print("BMB.OS Hardware Inventory")
        print(f"CPU: {report['cpu']['model']} ({report['cpu']['architecture']})")
        print(f"Profile: {report['system_profile']['form_factor']}")
        print(f"GPU devices: {len(report['gpu_devices'])}; PCI devices: {len(report['pci_devices'])}")
        print(f"Network interfaces: {len(report['network_interfaces'])}; accelerators: {len(report['accelerator_devices'])}")
        print("Available runtimes:",", ".join(k for k,v in report["backend_availability"].items() if v) or "none detected")
if __name__=="__main__": main()
