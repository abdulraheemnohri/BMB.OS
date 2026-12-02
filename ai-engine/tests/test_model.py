import sys,pathlib,unittest
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]))
from model import validate_descriptor
class TestModel(unittest.TestCase):
 def test_valid(self): self.assertEqual(validate_descriptor({"format":"bmb-reference-1","nodes":[]}),{"format":"bmb-reference-1","nodes":[]})
 def test_invalid(self):
  with self.assertRaises(ValueError): validate_descriptor({"format":"other","nodes":[]})
if __name__=="__main__": unittest.main()
