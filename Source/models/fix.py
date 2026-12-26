import onnx as o
for w in (512,768):
 path=f'Runtime/rvm{w}.onnx'
 m=o.load(path)
 for n in m.graph.node:
    if n.op_type=='Resize':
        for j in [1,2]:
            if n.input[j]=='386':n.input[j]=''
 m=o.version_converter.convert_version(m,13)
 print(m.opset_import[0])
 o.save(m,path)
