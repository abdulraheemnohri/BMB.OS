"""Minimal adapter contract; execution adapters are intentionally not bundled yet."""
from abc import ABC, abstractmethod
class RuntimeAdapter(ABC):
    @abstractmethod
    def probe(self):
        """Return a capability descriptor without modifying system state."""
    @abstractmethod
    def execute(self, workload, inputs):
        """Execute only validated workloads; unsupported operations must raise."""
        raise NotImplementedError
