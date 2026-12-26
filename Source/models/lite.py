import sys,glob,onnx,onnxsim
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1] / 'deps' / 'paddle2onnx'))
import paddle2onnx_cpp2py_export as p
m=onnx.load_from_string(p.export('static.pdmodel',glob.glob('lite/portrait*/*.pdiparams')[0],13,True,False,True,True,True,{},'onnxruntime','','',False))
for n in m.graph.node:
 if n.op_type=='AveragePool':
    size=2 if n.output[0]=='pool2d_9.tmp_0' else 4
    for a in n.attribute:
        if a.name=='kernel_shape':a.ints[:]=[9//size+1,16//size]
        if a.name=='strides':a.ints[:]=[9//size,16//size]
    print([x for x in onnx.shape_inference.infer_shapes(m).graph.value_info if x.name==n.input[0]])
m,_=onnxsim.simplify(m,overwrite_input_shapes={m.graph.input[0].name:[1,3,144,256]})
print(m.graph.output[0])
onnx.save(m,'Runtime/lite.onnx')


