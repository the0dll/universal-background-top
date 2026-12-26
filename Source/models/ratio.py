import onnx as o
for w in (512,768):
 path=f'Runtime/rvm{w}.onnx'
 m=o.load(path)
 for n in m.graph.node:
    if n.name=='Clip_352':n.input[0]='754'
 m=o.utils.Extractor(m).extract_model([x.name for x in m.graph.input],[x.name for x in m.graph.output])
 o.save(m,path)
