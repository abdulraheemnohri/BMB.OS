"""Portable, read-only host device capability discovery."""
import platform
import os
import re
import shutil

def cpu_info():
    info={"architecture":platform.machine(),"processor":platform.processor() or None,
          "logical_cpus":os.cpu_count(),"features":[]}
    if os.path.exists("/proc/cpuinfo"):
        try:
            text=open("/proc/cpuinfo",encoding="utf-8",errors="replace").read()
            m=re.search(r"(?im)^flags\\s*:\\s*(.+)$",text)
            if not m: m=re.search(r"(?im)^Features\\s*:\\s*(.+)$",text)
            if m: info["features"]=sorted(set(m.group(1).split()))
            model=re.search(r"(?im)^(model name|Hardware|Processor)\\s*:\\s*(.+)$",text)
            if model: info["processor"]=model.group(2).strip()
        except OSError: pass
    return info

def optional_runtime_tools():
    tools=("vulkaninfo","clinfo","nvidia-smi","rocm-smi","lscpu")
    return {name:shutil.which(name) is not None for name in tools}

def inventory():
    return {"cpu":cpu_info(),"runtime_tools":optional_runtime_tools()}
