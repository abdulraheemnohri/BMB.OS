"""Bounded JSON toy-model loader with structural and finite-number validation."""
import json,os,math
MAX_BYTES=8*1024*1024
def _matrix(value,name):
 if not isinstance(value,list) or not value or any(not isinstance(r,list) or not r for r in value): raise ValueError("invalid matrix "+name)
 width=len(value[0])
 if any(len(r)!=width for r in value): raise ValueError("ragged matrix "+name)
 if any(not isinstance(x,(int,float)) or not math.isfinite(x) for r in value for x in r): raise ValueError("non-finite weight "+name)
 return value
def validate(obj):
 if not isinstance(obj,dict) or obj.get("format")!="bmb-transformer-toy-1": raise ValueError("unsupported descriptor")
 for key in ("embedding","ff1","ff2","lm_head"):
  _matrix(obj.get(key),key)
 att=obj.get("attention")
 if not isinstance(att,dict): raise ValueError("attention weights required")
 for key in ("q","k","v"): _matrix(att.get(key),"attention."+key)
 dim=len(obj["embedding"][0]); hidden=len(obj["ff1"])
 if len(obj["embedding"])<1 or any(len(m)!=dim for m in (obj["ff1"],obj["ff2"],obj["lm_head"])): raise ValueError("model dimensions mismatch")
 if any(len(att[k])!=dim or len(att[k][0])!=dim for k in ("q","k","v")): raise ValueError("attention dimensions mismatch")
 if len(obj["ff1"][0])!=dim or len(obj["ff2"])!=dim or len(obj["ff2"][0])!=hidden or len(obj["lm_head"][0])!=dim: raise ValueError("feed-forward dimensions mismatch")
 return obj
def load(path):
 size=os.path.getsize(path)
 if size>MAX_BYTES: raise ValueError("descriptor exceeds size limit")
 with open(path,encoding="utf-8") as f: obj=json.load(f)
 return validate(obj)
