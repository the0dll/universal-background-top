fields='Ubmodel Ubprecision Ubasync Ubrate Ubedge Ubfgr Ubfeather Ubsize'.split()
presets={
 'performance':('lite','fp32','matched','auto',0,0,0,0),
 'balanced':('rvm512','auto','matched','auto',1,1,.15,0),
 'quality':('rvm768','fp16','matched','auto',1,1,.15,0)}
def apply(c,key):
 for name,value in zip(fields,presets.get(key,())):
  getattr(c.par,name).val=value
def onValueChange(par,prev):
 c=par.owner
 key=c.par.Ubpreset.eval()
 if par.name=='Ubpreset':
  apply(c,key)
 elif key in presets and par.name in fields:
  target=presets[key][fields.index(par.name)]
  if par.eval()!=target:c.par.Ubpreset='custom'
def onPulse(par):
 c=par.owner
 if par.name=='Ubreset':
  reset=getattr(c.op('mask').par,'Ubreset',None)
  if reset is not None:reset.pulse()
 else:
  c.par.Ubpreset='balanced'
  apply(c,'balanced')
  c.par.Ubmode='rgba'
def reconcile(c):
 if not c.valid:return
 key=c.par.Ubpreset.eval()
 if key not in presets:return
 actual=tuple(getattr(c.par,n).eval() for n in fields)
 if actual==presets[key]:return
 if actual==presets['balanced']:apply(c,key)
 else:c.par.Ubpreset='custom'

