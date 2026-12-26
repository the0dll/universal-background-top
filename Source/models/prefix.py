import p2o_paddle_pb2 as pb,glob
g=pb.ProgramDesc.FromString(open(glob.glob('lite/portrait*/*.pdmodel')[0],'rb').read())
for v in g.blocks[0].vars:
 if v.name=='x':v.type.lod_tensor.tensor.dims[:]=[1,3,144,256]
for op in g.blocks[0].ops:
 if op.type=='pool2d' and op.outputs[0].arguments[0] in ['pool2d_9.tmp_0','pool2d_10.tmp_0']:
    for a in op.attrs:
        if a.name=='adaptive':a.b=False
open('static.pdmodel','wb').write(g.SerializeToString())
