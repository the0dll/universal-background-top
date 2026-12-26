#include "TOP_CPlusPlusBase.h"
using namespace TD;
extern "C" {
void *malloc(size_t);
void free(void *);
double tick(); float localMB(void*);
void menu(void*,void (*)(void*,int,const char**,const char**));
void dispose(void *);

int ready(void *, unsigned, char *, char *, float *, double *, const void **,
          unsigned *, bool);
int submit(void **, const void *, int, int, int, unsigned, bool, double, unsigned,const char*);
}
struct Universal final : TOP_CPlusPlusBase {
  TOP_Context *ctx;
  void *engine = nullptr;
  char error[1024] = {}, gpu[512] = "Pending input";
  int processing=-1, fx=0;
  int precision = -1;
  int model = -1, width = 0, height = 0;
  char device[64]={};
  unsigned source = 0;

  unsigned epoch = 1;
  double due = 0, stamp = 0, window = 0;
  unsigned frame = 0, submitted = 0, shown = 0;
  int updates = 0, rate = -1;
  long long last = -1;
  bool blank = true;
  void clear() {
    gpu[0]=0; ++epoch; submitted=shown=0;
    last = -1;
    stamp = due = window = 0;
    updates = 0;
    blank = true;
    stats[4] = stats[5] = stats[8] = stats[9] = stats[10] = 0;
  }
  void getGeneralInfo(TOP_GeneralInfo *g, const OP_Inputs *, void *) override {
    g->cookEveryFrameIfAsked = true;
  }
  void pulsePressed(const char *, void *) override { clear(); }
  float stats[13] = {};
  Universal(TOP_Context *c) : ctx(c) {}
  static void *operator new(size_t n) noexcept { return malloc(n); }
  static void operator delete(void *p) { free(p); }
  ~Universal() override { dispose(engine); }
  void setupParameters(OP_ParameterManager *m, void *) override {
    OP_StringParameter p;

    p.name = "Ubrate";
    p.label = "Mask FPS";
    p.page = "Background";
    p.defaultValue = "auto";
    const char *rates[] = {"auto", "f15", "f24", "f30", "f60"};
    const char *labels[] = {"Auto", "15", "24", "30", "60"};
    m->appendMenu(p, 5, rates, labels);
    OP_NumericParameter t;
    t.page = "Background";
    t.name = "Ubasync";
    t.label = "Processing";
    t.defaultValues[0] = 1;
    m->appendInt(t);
    t.name="Ubfx";t.label="RVM Output";t.defaultValues[0]=0;m->appendInt(t);
    t.name = "Ubsource";
    t.label = "Source ID";
    m->appendInt(t);
    t.name = "Ubwidth";
    t.label = "Source Width";
    m->appendInt(t);
    t.name = "Ubheight";
    t.label = "Source Height";
    m->appendInt(t);
    p.name = "Ubmodel";
    p.label = "Model";
    p.defaultValue = "selfie";
    const char *ids[] = {"selfie", "lite",   "rvm512",
                         "rvm768", "mod512", "mod768"};
    const char *titles[] = {"Selfie 256x256", "PP-HumanSeg V2 Lite 256x144",
                            "RVM 512x288",    "RVM 768x448",
                            "MODNet 512x288", "MODNet 768x448"};
    m->appendMenu(p, 6, ids, titles);
    p.name="Ubprecision"; p.label="Precision"; p.defaultValue="auto";
    const char *prec[]={"auto","fp32","fp16"}, *pl[]={"Auto","FP32","FP16"};
    m->appendMenu(p,3,prec,pl);
    menu(m,[](void *ctx,int n,const char **keys,const char **labels){
      OP_StringParameter q;
      q.name="Ubdevices";q.label="Hardware";q.page="Background";q.defaultValue="auto";
      ((OP_ParameterManager*)ctx)->appendMenu(q,n,keys,labels);
    });
    p.name="Ubdevice";p.label="Device";p.defaultValue="auto";m->appendString(p);
    OP_NumericParameter reset;
    reset.name = "Ubreset";
    reset.label = "Reset State";
    reset.page = "Background";
    m->appendPulse(reset);
  }
  void execute(TOP_Output *o, const OP_Inputs *i, void *) override {
    ++frame;
    double a = tick();
    error[0] = 0;
    auto key=i->getParString("Ubdevice");
    if(!key)key="";
    int k=0;
    while(k<63 && device[k] && device[k]==key[k])++k;
    if(device[k]!=key[k]){
      dispose(engine);engine=nullptr;clear();
      for(int j=0;j<13;++j)stats[j]=0;
      for(k=0;k<63 && key[k];++k)device[k]=key[k];
      device[k]=0;
    }
    const auto *src = i->getInputTOP(0);
    if (!src) {
      clear();
      return;
    }
    if (src->textureDesc.texDim != OP_TexDim::e2D) {
      fail("Expected a 2D TOP");
      return;
    }

    int w = src->textureDesc.width, h = src->textureDesc.height,
        next = i->getParInt("Ubmodel");
    unsigned id = i->getParInt("Ubsource");
    int sw = i->getParInt("Ubwidth"), sh = i->getParInt("Ubheight");
    int mode=i->getParInt("Ubprecision");
    int effect=(next==2||next==3)?i->getParInt("Ubfx"):0;
    if(effect<0||effect>2)effect=0;
    int route=i->getParInt("Ubasync");
    if (!id || sw<=0 || sh<=0) {
      if (source || engine) { clear(); dispose(engine); engine=nullptr; source=0; }
      fail("No input. Connect an active 2D TOP.");
      return;
    }
    if (route!=processing || effect!=fx || mode != precision || next != model || id != source || width != sw || height != sh) {
      clear();
      processing=route; fx=effect; precision=mode; model = next;
      source = id;
      width = sw;
      height = sh;
    }
    if (w != (model < 2   ? 256
              : model % 2 ? 768
                          : 512) ||
        h != (model == 0   ? 256
              : model == 1 ? 144
              : model % 2  ? 448
                           : 288)) {
      fail("Check GLSL input size");
      return;
    }
    const int fps[] = {0, 15, 24, 30, 60};
    int r = fps[i->getParInt("Ubrate")];
    if (rate != r) {
      due = 0;
      rate = r;
    }
    bool async = processing!=0;
    stats[8]=0;
    auto poll = [&]() {
      const void *pixels = nullptr;
      int state =
          ready(engine, epoch, error, gpu, stats, &stamp, &pixels, &shown, !async);
      if(state==-2)gpu[0]=0;
      if (state == 1 || blank) {
        int bytes=w*h*(fx?8*fx:1);
        auto buf =
            ctx->createOutputBuffer(bytes, TOP_BufferFlags::None, nullptr);
        if (!buf) {
          fail("Buffer unavailable");
          return false;
        }
        auto d = (unsigned char *)buf->data;
        for (int k = 0; k < bytes; k++)
          d[k] = pixels ? ((const unsigned char *)pixels)[k] : 0;
        TOP_UploadInfo info;
        info.textureDesc = src->textureDesc;
        info.textureDesc.pixelFormat = fx?OP_PixelFormat::RGBA16Float:OP_PixelFormat::Mono8Fixed;
        info.textureDesc.height=h*(fx?fx:1);
        info.firstPixel = TOP_FirstPixel::TopLeft;
        o->uploadBuffer(&buf, info, nullptr);
        blank = false;
        if (pixels) {
          if(shown!=submitted){fail("Frame mismatch");return false;}
          stats[3]++;
          updates++;
        }
      }
      return state >= 0;
    };
    if (poll() && src->totalCooks != last && a + 0.6 >= due) {
      OP_TOPInputDownloadOptions opt;
      opt.pixelFormat = OP_PixelFormat::RGBA8Fixed;
      opt.verticalFlip = true;
      double b = tick();
      auto d = src->downloadTexture(opt, nullptr);
      auto data = d ? d->getData() : nullptr;
      if (!data || d->size != 4ull * w * h) {
        fail("Download failed");
        return;
      }
      stats[0] = tick() - b;
      int sent = submit(&engine, data, w, h, 12*fx + model + (precision==2 ? 6 : 0), epoch, async, a, frame,device);
      if (sent < 0) {
        fail("Worker unavailable");
        return;
      }
      last = src->totalCooks;
      if (sent) {
        submitted = frame; stats[8]=1;
        if (r) {
          double dt = 1000. / r;
          due = (due && a - due < dt ? due : a) + dt;
        }
        if (!async)
          poll();
      } else
        stats[6]++;
    }
    double now = tick();
    if (!window)
      window = a;
    if (now - window >= 1000) {
      stats[4] = updates * 1000. / (now - window);
      updates = 0;
      window = now;
    }
    stats[7] = stamp ? float(frame - shown) : -1;
    stats[5] = stamp ? (a >= stamp ? a - stamp : 0) : -1;
    stats[2] = now - a;
    stats[9]=submitted!=shown;
    stats[10]=shown&0xffffff;
    stats[11]=frame&0xffffff;
    stats[12]=localMB(engine);
  }
  void fail(const char *s) {
    for (int j = 0; (error[j] = s[j]); ++j) {
    }
  }
  void getErrorString(OP_String *s, void *) override {
    if (*error)
      s->setString(error);
  }
  void getInfoPopupString(OP_String *s, void *) override { s->setString(gpu); }
  int32_t getNumInfoCHOPChans(void *) override { return 13; }
  void getInfoCHOPChan(int32_t j, OP_InfoCHOPChan *c, void *) override {
    const char *names[] = {"ub_download_ms", "ub_run_ms",    "ub_frame_ms",
                           "ub_count",       "ub_fps",       "ub_lag_ms",
                           "ub_duplicates",  "ub_lag_frames","ub_capture","ub_pending","ub_result_id","ub_frame_id","ub_vram_mb"};
    c->name->setString(names[j]);
    c->value = stats[j];
  }
  bool getInfoDATSize(OP_InfoDATSize *s, void *) override {
    s->rows = 1;
    s->cols = 2;
    s->byColumn = false;
    return true;
  }
  void getInfoDATEntries(int32_t, int32_t, OP_InfoDATEntries *e,
                         void *) override {
    e->values[0]->setString("GPU");
    e->values[1]->setString(gpu);
  }
};
extern "C" DLLEXPORT void FillTOPPluginInfo(TOP_PluginInfo *i) {
  if (!i->setAPIVersion(TOPCPlusPlusAPIVersion))
    return;
  i->executeMode = TOP_ExecuteMode::CPUMem;
  auto &c = i->customOPInfo;
  c.opType->setString("Universalmask");
  c.opLabel->setString("Universal Background");
  c.opIcon->setString("UBG");
  c.authorName->setString("Universal Background");
  c.minInputs = c.maxInputs = 1;
}
extern "C" DLLEXPORT TOP_CPlusPlusBase *CreateTOPInstance(const OP_NodeInfo *,
                                                          TOP_Context *c) {
  return new Universal(c);
}
extern "C" DLLEXPORT void DestroyTOPInstance(TOP_CPlusPlusBase *p,
                                             TOP_Context *) {
  delete p;
}
extern "C" int _fltused = 0;

