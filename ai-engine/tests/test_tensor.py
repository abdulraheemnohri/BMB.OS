import sys, pathlib, unittest
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]))
from tensor import Tensor
class TestTensor(unittest.TestCase):
 def test_matmul(self): self.assertEqual(Tensor.from_rows([[1,2],[3,4]]).matmul(Tensor.from_rows([[5,6],[7,8]])).data,[19,22,43,50])
 def test_add(self): self.assertEqual(Tensor((2,),[1,2]).add(Tensor((2,),[3,4])).data,[4,6])
 def test_shape_error(self):
  with self.assertRaises(ValueError): Tensor((2,),[1,2]).add(Tensor((3,),[1,2,3]))
 def test_softmax(self): self.assertAlmostEqual(sum(Tensor((3,),[1,2,3]).softmax().data),1)
 def test_normalize(self): self.assertAlmostEqual(sum(Tensor((3,),[1,2,3]).normalize().data),0,places=7)
 def test_quant(self): self.assertEqual(len(Tensor((2,),[-1,1]).quantize_int8()["values"]),2)
if __name__=="__main__": unittest.main()
