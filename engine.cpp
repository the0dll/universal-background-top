#define ORT_API_MANUAL_INIT
#include <algorithm>
#include <cmath>
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <dxgi1_4.h>
#include <onnxruntime_cxx_api.h>
#include <vector>
#include <windows.h>
#include <wrl/client.h>
using namespace Microsoft::WRL;
using namespace std;
extern "C" double tick() {
  return chrono::duration<double, milli>(
             chrono::steady_clock::now().time_since_epoch())
      .count();
}
struct Runtime {
  wstring dir;
  const OrtApiBase *api;
  using Append = OrtStatus *(ORT_API_CALL *)(OrtSessionOptions *, int);
  Append append;
  Runtime() {
    HMODULE mod;
    wchar_t path[32768];
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)&tick, &mod) ||
        !GetModuleFileNameW(mod, path, 32768))
      throw runtime_error("Cannot locate operator");
    dir = path;
    dir.resize(dir.find_last_of(L"\\/") + 1);
    dir += L"Runtime\\";
    if (GetFileAttributesW((dir + L"DirectML.dll").c_str()) == INVALID_FILE_ATTRIBUTES)
      throw runtime_error("Missing or inaccessible Runtime/DirectML.dll. Restore package, then Reset State.");
    // Keep the runtime loaded for the lifetime of the host.
    auto lib = LoadLibraryExW((dir + L"onnxruntime.dll").c_str(), nullptr,
                              LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR |
                                  LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!lib)
      throw runtime_error("Cannot load Runtime/onnxruntime.dll or dependency. Restore package, then Reset State.");
    auto base = (decltype(&OrtGetApiBase))GetProcAddress(lib, "OrtGetApiBase");
    append = (Append)GetProcAddress(
        lib, "OrtSessionOptionsAppendExecutionProvider_DML");
    if (!base || !append)
      throw runtime_error("DirectML provider missing");
    api = base();
    auto a = api->GetApi(ORT_API_VERSION);
    if (!a)
      throw runtime_error("ORT API mismatch");
    Ort::InitApi(a);
  }
};
#include <immintrin.h>

struct Device {
  int id;
  string key, label;
  ComPtr<IDXGIAdapter3> memory;
};
static vector<Device> devices(){
  ComPtr<IDXGIFactory1> factory;
  if(FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory))))
    throw runtime_error("DXGI unavailable. Check Windows graphics driver.");
  vector<Device> list;
  for(unsigned i=0;;++i){
    ComPtr<IDXGIAdapter1> a;
    HRESULT hr=factory->EnumAdapters1(i,&a);
    if(hr==DXGI_ERROR_NOT_FOUND) break;
    if(FAILED(hr)) throw runtime_error("DXGI adapter enumeration failed");
    DXGI_ADAPTER_DESC1 d{};
    if(FAILED(a->GetDesc1(&d)) || (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)) continue;
    char name[512]={}, key[64];
    WideCharToMultiByte(CP_UTF8,0,d.Description,-1,name,sizeof name,nullptr,nullptr);
    unsigned n=0;
    do{
      snprintf(key,sizeof key,"gpu%04x%04x%08x%08x_%u",d.VendorId,d.DeviceId,d.SubSysId,d.Revision,n++);
    }while(any_of(list.begin(),list.end(),[&](const Device& x){return x.key==key;}));
    Device x{int(i),key,"DXGI "+to_string(i)+" | "+name};
    a.As(&x.memory);
    list.push_back(x);
  }
  return list;
}
extern "C" void menu(void *ctx,void (*add)(void*,int,const char**,const char**)){
  try{
    auto list=devices();
    vector<const char*> keys{"auto"}, labels{"Auto"};
    for(auto &d:list){keys.push_back(d.key.c_str());labels.push_back(d.label.c_str());}
    add(ctx,int(keys.size()),keys.data(),labels.data());
  }catch(...){const char *k="auto",*l="Auto";add(ctx,1,&k,&l);}
}
struct Engine {
  ComPtr<IDXGIAdapter3> memory;

  int fx;
  Ort::Env env{ORT_LOGGING_LEVEL_WARNING, "UB"};
  Ort::Session s{nullptr};
  Ort::AllocatorWithDefaultOptions al;

  vector<Ort::AllocatedStringPtr> names;
  const char *ip[5], *op[5];
  vector<Ort::Value> x, y;

  int model, W, H, N;
  Engine(Runtime &r, char *gpu, int index, const string &key) : model(index%6) {
    fx=index/12; bool half=index%12>=6;
    index=model;
    if (index < 0 || index >= 6)
      throw runtime_error("Invalid model");
    const wchar_t *files[] = {L"selfie.onnx", L"lite.onnx",   L"rvm512.onnx",
                              L"rvm768.onnx", L"mod512.onnx", L"mod768.onnx"};
    wstring file=(half ? L"half_" : L"")+wstring(fx==2?L"dg_":fx?L"fg_":L"")+wstring(files[index]);
    if (GetFileAttributesW((r.dir + file).c_str()) == INVALID_FILE_ATTRIBUTES)
      throw runtime_error("Missing or inaccessible Runtime/" + string(file.begin(),file.end()) + ". Restore file, then Reset State.");
    W = index < 2 ? 256 : index % 2 ? 768 : 512;
    H = index == 0 ? 256 : index == 1 ? 144 : index % 2 ? 448 : 288;
    N = W * H;

    string failures;
    for(auto &d:devices()){
      if(key!="auto" && key!=d.key) continue;
      try{
        Ort::SessionOptions so;
    so.DisableMemPattern()
        .SetExecutionMode(ORT_SEQUENTIAL)
        .SetIntraOpNumThreads(1)
        .AddConfigEntry("session.disable_cpu_ep_fallback", "1");
    if (index == 2 || index == 3)
      so.AddConfigEntry("ep.dml.disable_graph_fusion", "1");
        Ort::ThrowOnError(r.append(so,d.id));
        s=Ort::Session(env,(r.dir+file).c_str(),so);
        memory=d.memory;
        snprintf(gpu,512,"%s | DirectML | ORT %s | %ls",d.label.c_str(),r.api->GetVersionString(),file.c_str());
        break;
      }catch(const Ort::Exception &e){
        failures+=d.label+": "+e.what()+" ";
      }
    }
    if(!s){
      if(failures.empty()) throw runtime_error(key=="auto"?"No hardware GPU found by DXGI. Check graphics driver.":"Selected GPU unavailable. Choose Auto or another Device.");
      throw runtime_error("DirectML session failed. Check driver, model and precision. No CPU fallback. "+failures);
    }
    int count = (model == 2 || model == 3) ? 5 : 1;
    if (s.GetInputCount() != count || s.GetOutputCount() != count)
      throw runtime_error("Unexpected tensor count");
    for (int i = 0; i < count; i++) {
      names.push_back(s.GetInputNameAllocated(i, al));
      ip[i] = names.back().get();
      names.push_back(s.GetOutputNameAllocated(i, al));
      op[i] = names.back().get();
      auto a = s.GetInputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape();
      auto b = s.GetOutputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape();
      using Shape = vector<int64_t>;
      if (i ? (a != b || a.size() != 4)
            : (a != (model ? Shape{1, 3, H, W} : Shape{1, H, W, 3}) ||
               b != (fx ? Shape{1,H*fx,W,4} : model ? Shape{1, model == 1 ? 2 : 1, H, W}
                           : Shape{1, H, W, 1})))
        throw runtime_error("Unexpected model dimensions");
      if (i && half) {
        x.push_back(Ort::Value::CreateTensor<Ort::Float16_t>(al,a.data(),a.size()));
        y.push_back(Ort::Value::CreateTensor<Ort::Float16_t>(al,b.data(),b.size()));
        memset(x.back().GetTensorMutableData<Ort::Float16_t>(),0,2*x.back().GetTensorTypeAndShapeInfo().GetElementCount());
        continue;
      }
      x.push_back(Ort::Value::CreateTensor<float>(al, a.data(), a.size()));
      y.push_back(Ort::Value::CreateTensor<float>(al, b.data(), b.size()));
      if (i)
        fill_n(x.back().GetTensorMutableData<float>(),
               x.back().GetTensorTypeAndShapeInfo().GetElementCount(), 0.f);
    }
  }
  bool audit=GetEnvironmentVariableA("UB_AUDIT",nullptr,0)>0;
  void run(const BYTE *src, BYTE *dst, float *stats) {
    float *input = x[0].GetTensorMutableData<float>();
    bool norm = model == 1 || model >= 4;
    for (int j = 0; j < H; j++)
      for (int i = 0; i < W; i++) {
        auto p = src + 4 * (j * W + i);
        for (int k = 0; k < 3; k++)
          input[model ? k * N + j * W + i : 3 * (j * W + i) + k] =
              norm ? p[k] * (2.f / 255) - 1 : p[k] * (1.f / 255);
      }
    double b = tick();
    s.Run(Ort::RunOptions{nullptr}, ip, x.data(), x.size(), op, y.data(),
          y.size());
    stats[1] = tick() - b;
    if (audit) {
      for(size_t i=1;i<y.size();++i){
        auto t=y[i].GetTensorTypeAndShapeInfo();
        size_t n=t.GetElementCount();
        bool nonzero=false;
        if(t.GetElementType()==ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT16){
          auto d=y[i].GetTensorData<Ort::Float16_t>();
          for(size_t j=0;j<n;++j){
            if((d[j].val&0x7c00)==0x7c00) throw runtime_error("Nonfinite state");
            nonzero|=(d[j].val&0x7fff)!=0;
          }
        }else{
          auto d=y[i].GetTensorData<float>();
          for(size_t j=0;j<n;++j){
            if(!isfinite(d[j])) throw runtime_error("Nonfinite state");
            nonzero|=d[j]!=0;
          }
        }
        if(!nonzero) throw runtime_error("Empty state");
      }
    }
    for (size_t i = 1; i < x.size(); i++)
      swap(x[i], y[i]);
    auto output = y[0].GetTensorData<float>() + (model == 1 ? N : 0);
    if(fx){
      for(int i=0;i<4*N*fx;i+=8)
        _mm_storeu_si128((__m128i*)(dst+2*i),_mm256_cvtps_ph(_mm256_loadu_ps(output+i),0));
      return;
    }
    for (int i = 0; i < N; i++) if(!isfinite(output[i])) throw runtime_error("Nonfinite mask"); else
      dst[i] = BYTE(clamp(output[i], 0.f, 1.f) * 255 + .5f);
  }
};
#include <condition_variable>
#include <mutex>
#include <thread>
struct Worker {
  mutex lock;
  condition_variable cv;
  bool busy = false, done = false, stop = false;
  unsigned generation = 0, active = 0;
  string key; ComPtr<IDXGIAdapter3> memory;
  int model, w, h;
  double stamp; unsigned frame;
  vector<BYTE> input, output;
  char gpu[512] = {}, error[1024] = {};
  float stats[2] = {};
  unique_ptr<Engine> net;
  thread th;
  Worker()
      : th([this] {
          unique_lock<mutex> l(lock);
          for (;;) {
            cv.wait(l, [&] { return stop || busy; });
            if (stop)
              return;
            l.unlock();
            run();
            l.lock();
            busy = false;
            done = true;
            cv.notify_all();
          }
        }) {}
  ~Worker() {
    {
      lock_guard<mutex> l(lock);
      stop = true;
    }
    cv.notify_all();
    th.join();
  }
  void run() {
    error[0] = 0;
    try {
      static Runtime rt;
      if (active != generation || !net) {
        net.reset();
        net = make_unique<Engine>(rt, gpu, model,key);
        active = generation;
      }
      net->run(input.data(), output.data(), stats);
    } catch (const exception &e) {
      snprintf(error, sizeof error, "%s", e.what());
      net.reset();
    } catch (...) {
      strcpy(error, "Inference error");
      net.reset();
    }
  }
};
extern "C" void dispose(void *p) { delete (Worker *)p; }
extern "C" int ready(void *p, unsigned gen, char *err, char *gpu, float *stats,
                     double *stamp, const void **data, unsigned *frame, bool wait) {
  if (!p)
    return 0;
  Worker &a = *(Worker *)p;
  unique_lock<mutex> l(a.lock);
  if (wait)
    a.cv.wait(l, [&] { return !a.busy; });
  if (a.busy)
    return -1;
  if (a.generation != gen)
    return 0;
  if (*a.error) {
    strcpy(err, a.error);
    return -2;
  }
  if (!a.done)
    return 0;
  a.done = false;
  a.memory=a.net->memory;
  strcpy(gpu, a.gpu);
  stats[1] = a.stats[1];
  *stamp = a.stamp; *frame=a.frame;
  *data = a.output.data();
  return 1;
}
extern "C" int submit(void **p, const void *input, int w, int h, int m,
                      unsigned gen, bool async, double start, unsigned frame,const char *key) {
  try {
    if (!*p)
      *p = new Worker;
    Worker &a = *(Worker *)*p;
    unique_lock<mutex> l(a.lock);
    if (a.busy) return -1;
    if (a.generation == gen && a.input.size()==4ull*w*h && !memcmp(input, a.input.data(), 4 * w * h))
      return 0;
    a.input.resize(4 * w * h);
    a.output.resize(w * h * (m>=12?8*(m/12):1));
    memcpy(a.input.data(), input, 4 * w * h);
    a.key=key; a.model = m;
    a.w = w;
    a.h = h;
    a.generation = gen;
    a.stamp = start; a.frame=frame;
    a.busy = true;
    a.done = false;
    a.cv.notify_all();
    if (!async)
      a.cv.wait(l, [&] { return !a.busy; });
    return 1;
  } catch (...) {
    return -1;
  }
}

extern "C" float localMB(void *p){
 if(!p)return -1;
 auto &adapter=((Worker*)p)->memory;
 DXGI_QUERY_VIDEO_MEMORY_INFO info{};
 return adapter && SUCCEEDED(adapter->QueryVideoMemoryInfo(0,DXGI_MEMORY_SEGMENT_GROUP_LOCAL,&info)) ? info.CurrentUsage/1048576.f : -1;
}

