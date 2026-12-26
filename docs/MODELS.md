# Runtime provenance

The [audit](../LICENSE-AUDIT.md) links to the original OBS snapshot, PaddleSeg Softmax package, RVM MobileNetV3 release and Xenova MODNet graph. Compare the original artifact with [origin.txt](origin.txt) before use. Local preparation depends on the upstream terms for each file.

The private RC1 pipeline pins input shapes, builds separate RVM foreground and guided outputs, and converts precision. The [runtime manifest](runtime.sha256) identifies the 20 resulting graphs and three dependency DLLs. Original upstream downloads alone do not reproduce the required graph interfaces. The conversion pipeline remains local pending rights review. No automatic download is performed.
