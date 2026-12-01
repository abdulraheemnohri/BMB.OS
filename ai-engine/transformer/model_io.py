"""Bounded JSON-only toy model loader."""
import json,os
MAX_BYTES=8*1024*1024
def load(path):
 if os.path.getsize(path)>MAX_BYTES: raise ValueError("descriptor exceeds size limit")
 with open(path,encoding="utf-8") as f: obj=json.load(f)
 if not isinstance(obj,dict) or obj.get("format")!="bmb-transformer-toy-1": raise ValueError("unsupported descriptor")
 for key in ("embedding","attention","ff1","ff2","lm_head"):
  if key not in obj or not isinstance(obj[key],list): raise ValueError("missing weights "+key)
 return obj
