import sys, unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from scheduler import Backend, Scheduler, Workload

class SchedulerTests(unittest.TestCase):
    def setUp(self):
        self.s=Scheduler()
        self.s.register(Backend("cpu","cpu",["tensor","general"],["fp32","fp16"],8192,score=1))
        self.s.register(Backend("gpu","gpu",["tensor"],["fp16"],4096,score=10))

    def test_preferred_gpu(self):
        self.assertEqual(self.s.select(Workload("tensor","fp16",preferred_devices=["gpu"])).name,"gpu")

    def test_cpu_fallback_for_precision(self):
        self.assertEqual(self.s.select(Workload("tensor","fp32",preferred_devices=["gpu"])).name,"cpu")

    def test_memory_constraint(self):
        with self.assertRaises(RuntimeError):
            self.s.select(Workload("tensor","fp16",min_memory_mb=99999,allow_cpu_fallback=False))

    def test_unavailable_backend(self):
        self.s.backends[1].available=False
        self.assertEqual(self.s.select(Workload("tensor","fp16")).name,"cpu")

    def test_duplicate_registration(self):
        with self.assertRaises(ValueError):
            self.s.register(self.s.backends[0])

if __name__ == "__main__": unittest.main()
