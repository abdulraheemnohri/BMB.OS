import sys,pathlib,unittest
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]))
from memory import MemoryArena
class TestArena(unittest.TestCase):
 def test_accounting(self):
  a=MemoryArena(100); x=a.allocate(40); self.assertEqual(a.used,40); a.release(x); self.assertEqual(a.used,0)
 def test_limit(self):
  a=MemoryArena(5); a.allocate(5)
  with self.assertRaises(MemoryError): a.allocate(1)
 def test_invalid(self):
  with self.assertRaises(ValueError): MemoryArena(0)
if __name__=="__main__": unittest.main()
