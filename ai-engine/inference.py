"""Simple reference graph executor with no dynamic code loading."""
try:
    from .tensor import Tensor
    from .model import validate_descriptor
except ImportError:
    from tensor import Tensor
    from model import validate_descriptor

def execute(descriptor, inputs):
    descriptor=validate_descriptor(descriptor); values=dict(inputs)
    for node in descriptor["nodes"]:
        name=node["name"]; op=node["op"]; refs=node.get("inputs",[])
        if any(r not in values for r in refs): raise ValueError("missing graph input/reference")
        args=[values[r] for r in refs]
        if op=="identity": result=args[0]
        elif op=="add": result=args[0].add(args[1])
        elif op=="matmul": result=args[0].matmul(args[1])
        elif op=="softmax": result=args[0].softmax()
        elif op=="normalize": result=args[0].normalize()
        else: raise ValueError("unsupported operator")
        if not isinstance(result,Tensor): raise TypeError("tensor input expected")
        values[name]=result
    outs=descriptor.get("outputs",[])
    if not outs or any(x not in values for x in outs): raise ValueError("invalid outputs")
    return {x:values[x] for x in outs}
