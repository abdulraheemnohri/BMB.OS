import sys,pathlib,unittest
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]))
from transformer.math_ops import softmax,norm
from transformer.tokenizer import Tokenizer
from transformer.runtime import forward,greedy
class T(unittest.TestCase):
 def test_softmax(self): self.assertAlmostEqual(sum(softmax([1,2,3])),1)
 def test_tokenizer(self):
  t=Tokenizer({"hi":0,"<unk>":1}); self.assertEqual(t.encode("hi lost"),[0,1]);self.assertEqual(t.decode([0]),"hi")
 def test_norm(self): self.assertAlmostEqual(sum(norm([1,2,3])),0)
 def test_runtime(self):
  w={"embedding":[[0.1,0.2],[0.2,0.1]],"attention":{"q":[[1,0],[0,1]],"k":[[1,0],[0,1]],"v":[[1,0],[0,1]]},"ff1":[[1,0],[0,1]],"ff2":[[1,0],[0,1]],"lm_head":[[1,0],[0,1]]}
  self.assertEqual(len(forward(0,w)),2)
 def test_greedy(self): self.assertEqual(greedy([0,4,1]),1)
if __name__=="__main__": unittest.main()
