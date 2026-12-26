def read(c,k):
 s=c.op('stats')
 m=c.op('mask')
 if k=='Project':return '%g Hz (target)'%project.cookRate
 if k=='Backend':return 'ONNX Runtime / DirectML'
 if not c.inputs:return 'No input' if k=='Status' else '-'
 err=m.errors()
 if 'Failed to load the plugin' in err:return 'Cannot load UBMask.dll. Check project folder and dependencies, then reopen project.' if k=='Status' else '-'
 if err:return err[:160] if k=='Status' else '-'
 def val(name):return s['ub_'+name][0]
 if not s['ub_result_id'] or not val('result_id'):return 'Waiting for mask' if k=='Status' else '-'
 if k=='Device':return str(c.op('adapter')[0,1]).split(' | ')[1] if ' | ' in str(c.op('adapter')[0,1]) else '-'
 if k=='Precision':return 'FP16' if c.par.Ubprecision.menuIndex==2 else 'FP32'
 if k=='Status':return 'Processing' if val('pending') else 'Ready'
 if k=='Rate':return '%.1f /s'%val('fps')
 if k=='Inference':return '%.2f ms'%val('run_ms')
 if k=='Latency':return ('~%.1f ms'%val('lag_ms')) if c.par.Ubasync.menuIndex==2 else 'Current input'
 if k=='Memory':return '%.0f MiB (process)'%val('vram_mb') if val('vram_mb')>=0 else '-'


