"""Validate JSON model descriptors; never execute embedded code."""
import json
ALLOWED={"add","matmul","softmax","normalize","identity"}
def validate_descriptor(obj):
    if not isinstance(obj,dict) or obj.get("format")!="bmb-reference-1": raise ValueError("unsupported format")
    nodes=obj.get("nodes")
    if not isinstance(nodes,list) or len(nodes)>10000: raise ValueError("invalid node list")
    for node in nodes:
        if not isinstance(node,dict) or node.get("op") not in ALLOWED: raise ValueError("unknown/invalid operator")
        if not isinstance(node.get("inputs",[]),list): raise ValueError("inputs must be a list")
        if not isinstance(node.get("name"),str) or not node["name"]: raise ValueError("node name required")
    return obj
def load_descriptor(path):
    with open(path,encoding="utf-8") as f: obj=json.load(f)
    return validate_descriptor(obj)
