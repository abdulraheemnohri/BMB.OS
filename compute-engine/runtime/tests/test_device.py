import sys,unittest
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from device import cpu_info, optional_runtime_tools, inventory
class DeviceTests(unittest.TestCase):
 def test_cpu_info_shape(self):
  x=cpu_info(); self.assertIn("architecture",x); self.assertIn("logical_cpus",x); self.assertIsInstance(x["features"],list)
 def test_tool_probe(self):
  x=optional_runtime_tools(); self.assertIn("vulkaninfo",x); self.assertTrue(all(isinstance(v,bool) for v in x.values()))
 def test_inventory(self):
  self.assertIn("cpu",inventory()); self.assertIn("runtime_tools",inventory())
if __name__=="__main__": unittest.main()
