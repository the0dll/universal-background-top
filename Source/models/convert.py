import onnx,numpy as np
from pathlib import Path
from onnx import helper,numpy_helper
for p in Path('Runtime').glob('*.onnx'):
 if p.name.startswith('half_'):continue
 m=onnx.load(p);g=m.graph
 keep={i for n in g.node if n.op_type=='Resize' for i in n.input[1:]}
 def convert(t,name):
  if t.data_type==1 and name not in keep:
   a=numpy_helper.to_array(t).astype(np.float16)
   assert np.isfinite(a).all()
   t.CopyFrom(numpy_helper.from_array(a,t.name))
 for t in g.initializer:convert(t,t.name)
 src=g.input[0].name;dst=g.output[0].name
 for n in g.node:
  for a in n.attribute:
   if a.HasField('t'):convert(a.t,n.output[0])
  for seq in (n.input,n.output):
   for j,key in enumerate(seq):
    if key in (src,dst):seq[j]=key+'_half'
 for v in list(g.input)[1:]+list(g.output)[1:]+list(g.value_info):
  if v.name not in keep and v.type.tensor_type.elem_type==1:v.type.tensor_type.elem_type=10
 g.node.insert(0,helper.make_node('Cast',[src],[src+'_half'],to=10))
 g.node.append(helper.make_node('Cast',[dst+'_half'],[dst],to=1))
 onnx.checker.check_model(m,full_check=True)
 onnx.save(m,p.with_name('half_'+p.name))
 print(p)
