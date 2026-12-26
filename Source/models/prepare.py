from pathlib import Path
import onnx as o,onnxsim,numpy as np
for name in ['rvm','mod']:
 if not Path(name+".onnx").exists():continue
 for w,h in [(512,288),(768,448)]:
    m=o.load(name+'.onnx')
    g=m.graph
    shapes=[[1,3,h,w]]
    if name=='rvm':
        shapes+=[[1,c,h//2**i,w//2**i] for i,c in enumerate([16,20,40,64],1)]
        g.input.pop()
        g.initializer.append(o.numpy_helper.from_array(np.array([1],np.float32),'downsample_ratio'))
        g.output.pop(0)
    for x,s in zip(g.input,shapes):x.type.tensor_type.shape.CopyFrom(o.helper.make_tensor_value_info('x',1,s).type.tensor_type.shape)
    for x,s in zip(g.output,[[1,1,h,w]]+shapes[1:]):x.type.tensor_type.shape.CopyFrom(o.helper.make_tensor_value_info('x',1,s).type.tensor_type.shape)
    m=o.shape_inference.infer_shapes(m)
    m,ok=onnxsim.simplify(m)
    print(name,w,ok,[(x.name,[d.dim_value for d in x.type.tensor_type.shape.dim]) for x in m.graph.output],set(x.op_type for x in m.graph.node))
    o.save(m,'Runtime/'+name+str(w)+'.onnx')
