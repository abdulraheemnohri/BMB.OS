import sys,pathlib,unittest
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]))
from inference import execute
from tensor import Tensor
class TestGraph(unittest.TestCase):
 def test_graph(self):
  d={"format":"bmb-reference-1","nodes":[{"name":"z","op":"matmul","inputs":["a","b"]}],"outputs":["z"]}
  r=execute(d,{"a":Tensor.from_rows([[2]]),"b":Tensor.from_rows([[3]])}); self.assertEqual(r["z"].data,[6])
 def test_unknown_operator(self):
  with self.assertRaises(ValueError): execute({"format":"bmb-reference-1","nodes":[{"name":"x","op":"evil","inputs":[]}],"outputs":["x"]},{})
if __name__=="__main__": unittest.main()
