import sys,unittest
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from backend import RuntimeAdapter
class Dummy(RuntimeAdapter):
 def probe(self): return {"name":"dummy","available":True}
 def execute(self,workload,inputs): return inputs
class AdapterTests(unittest.TestCase):
 def test_contract_prototype(self):
  d=Dummy(); self.assertTrue(d.probe()["available"]); self.assertEqual(d.execute(None,{"x":1}),{"x":1})
if __name__=="__main__": unittest.main()
