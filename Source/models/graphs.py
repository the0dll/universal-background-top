from pathlib import Path
import onnx as o,onnxsim,numpy as np
for w,h in [(512,288),(768,448)]:
 for tag in ['dg','fg']:
    m=o.load('rvm.onnx');g=m.graph
    shapes=[[1,3,h,w]]+[[1,c,h//2**i,w//2**i] for i,c in enumerate([16,20,40,64],1)]
    g.input.pop()
    g.initializer.append(o.numpy_helper.from_array(np.array([1],np.float32),'downsample_ratio'))
    g.output.pop(0)
    del g.node[319:]
    if tag=='dg':g.node.append(o.helper.make_node('Concat',['777','779'],['planes'],axis=2))
    g.node.append(o.helper.make_node('Transpose',['planes' if tag=='dg' else '752'],['atlas'],perm=[0,2,3,1]))
    g.output[0].name='atlas'
    for x,s in zip(list(g.input)+list(g.output),shapes+[[1,h*(2 if tag=='dg' else 1),w,4]]+shapes[1:]):x.type.tensor_type.shape.CopyFrom(o.helper.make_tensor_value_info('x',1,s).type.tensor_type.shape)
    m,ok=onnxsim.simplify(m)
    assert ok
    o.save(m,f'Runtime/{tag}_rvm{w}.onnx')
