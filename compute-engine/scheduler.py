#!/usr/bin/env python3
"""Safe reference workload scheduler with capability-based fallback."""
from dataclasses import dataclass, field
from typing import List, Optional

@dataclass
class Workload:
    family: str = "general"
    precision: str = "fp32"
    min_memory_mb: int = 0
    preferred_devices: List[str] = field(default_factory=list)
    allow_cpu_fallback: bool = True

@dataclass
class Backend:
    name: str
    device_type: str
    families: List[str]
    precisions: List[str]
    memory_mb: int = 0
    available: bool = True
    score: int = 0

    def supports(self, workload: Workload) -> bool:
        return (self.available and workload.family in self.families
                and workload.precision in self.precisions
                and self.memory_mb >= workload.min_memory_mb)

class Scheduler:
    def __init__(self, backends: Optional[List[Backend]] = None):
        self.backends = list(backends or [])

    def register(self, backend: Backend):
        if any(b.name == backend.name for b in self.backends):
            raise ValueError("duplicate backend name")
        self.backends.append(backend)

    def select(self, workload: Workload) -> Backend:
        candidates = [b for b in self.backends if b.supports(workload)]
        preferred = {name: i for i, name in enumerate(workload.preferred_devices)}
        candidates.sort(key=lambda b: (preferred.get(b.device_type, len(preferred)),
                                       -b.score, b.name))
        if candidates:
            return candidates[0]
        if workload.allow_cpu_fallback:
            cpu = [b for b in self.backends if b.device_type == "cpu" and b.available
                   and workload.family in b.families and workload.precision in b.precisions
                   and b.memory_mb >= workload.min_memory_mb]
            if cpu:
                return sorted(cpu, key=lambda b: (-b.score, b.name))[0]
        raise RuntimeError("No backend satisfies workload requirements")

def demo():
    s=Scheduler()
    s.register(Backend("portable-cpu", "cpu", ["general","tensor","vision","audio","simulation"],
                       ["fp32","fp16","int8"], 8192, score=1))
    s.register(Backend("vulkan-adapter-placeholder", "gpu", ["tensor","vision"],
                       ["fp16","int8"], 4096, available=False, score=20))
    print("Selected:", s.select(Workload(family="tensor", precision="fp16",
        preferred_devices=["gpu","npu"])).name)

if __name__ == "__main__":
    import argparse
    p=argparse.ArgumentParser()
    p.add_argument("--demo", action="store_true")
    args=p.parse_args()
    if args.demo: demo()
