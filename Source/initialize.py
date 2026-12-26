def onCreate():
 run("args[0](args[1])",op('reset').module.reconcile,parent(),delayFrames=1)
def onStart():
 onCreate()
