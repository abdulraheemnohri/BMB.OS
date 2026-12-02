import sys,pathlib,unittest,tempfile,json,os
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[2]))
from transformer.math_ops import softmax,norm
from transformer.tokenizer import Tokenizer
from transformer.runtime import forward,forward_sequence,greedy,generate,KVCache
from transformer.model_io import validate,load
W={"format":"bmb-transformer-toy-1","embedding":[[0.1,0.2],[0.2,0.1],[0.3,0.1]],"attention":{"q":[[1,0],[0,1]],"k":[[1,0],[0,1]],"v":[[1,0],[0,1]]},"ff1":[[1,0],[0,1]],"ff2":[[1,0],[0,1]],"lm_head":[[1,0],[0,1]]}
class T(unittest.TestCase):
 def test_softmax(self): self.assertAlmostEqual(sum(softmax([1,2,3])),1)
 def test_bpe(self):
  t=Tokenizer({"h":0,"i":1,"hi":2,"<unk>":3},[("h","i")]); self.assertEqual(t.encode("hi"),[2]); self.assertEqual(t.decode([2]),"hi")
 def test_unknown(self): self.assertEqual(Tokenizer({"<unk>":0}).encode("xyz"),[0])
 def test_norm(self): self.assertAlmostEqual(sum(norm([1,2,3])),0)
 def test_sequence(self): self.assertEqual(len(forward_sequence([0,1],W)),2)
 def test_forward(self): self.assertEqual(len(forward(0,W)),2)
 def test_generate(self): self.assertEqual(len(generate([0],W,2)),2)
 def test_cache_limit(self):
  c=KVCache(1); c.append([1],[2])
  with self.assertRaises(ValueError): c.append([1],[2])
 def test_model_validation(self): self.assertIs(validate(W),W)
 def test_bad_model(self):
  bad=dict(W); bad["embedding"]=[[float("nan")]]
  with self.assertRaises(ValueError): validate(bad)
 def test_loader(self):
  with tempfile.NamedTemporaryFile("w",delete=False) as f: json.dump(W,f); name=f.name
  try: self.assertEqual(load(name)["format"],W["format"])
  finally: os.unlink(name)
 def test_greedy(self): self.assertEqual(greedy([0,4,1]),1)
if __name__=="__main__": unittest.main()
