/* ZeusRecorder — native Windows x64 screen recorder.
   Release builds use the standard MinGW-w64 Windows toolchain. */
typedef unsigned char BYTE; typedef unsigned short WORD, WCHAR;
typedef unsigned int DWORD, UINT, U32; typedef int BOOL, HRESULT, LONG;
typedef unsigned long long U64, WPARAM; typedef long long I64, LPARAM, LRESULT;
typedef unsigned long long SIZE_T; typedef void *HANDLE, *HWND, *HDC, *HBITMAP, *HGDIOBJ, *HINSTANCE, *HMENU, *HICON, *HFONT, *HBRUSH, *HMODULE;
typedef const WCHAR *LPCWSTR;
#define NULL ((void*)0)
#define TRUE 1
#define FALSE 0
#define FAIL(x) ((HRESULT)(x)<0)
#define W(x) L##x
#define VERSION W("1.0.5")
#define REPO W("Adonias864/ZeusRecorder")
#define MAXPATH 1024
#define ARR(a) (sizeof(a)/sizeof((a)[0]))
typedef struct { DWORD a; WORD b,c; BYTE d[8]; } GUID;
typedef struct { LONG x,y; } POINT;
typedef struct { LONG left,top,right,bottom; } RECT;
typedef struct { DWORD cbSize; DWORD flags; HICON hCursor; POINT ptScreenPos; } CURSORINFO;
typedef struct { BOOL fIcon; DWORD xHotspot,yHotspot; HBITMAP hbmMask,hbmColor; } ICONINFO;
typedef struct { LONG type,width,height,stride; WORD planes,bits; void *data; } CURSOR_BITMAP;
typedef struct { DWORD size; LONG width,height; WORD planes,bitcount; DWORD compression,sizeimage; LONG xppm,yppm; DWORD clrused,clrimportant; } BMIH;
typedef struct { BMIH h; DWORD colors[3]; } BMI;
typedef struct { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; DWORD private_; } MSG;
typedef LRESULT (*WNDPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct { UINT cbSize,style; WNDPROC proc; int clsExtra,wndExtra; HINSTANCE instance; HICON icon; HANDLE cursor; HBRUSH background; LPCWSTR menu,klass; HICON smallIcon; } WNDCLASSEX;
typedef struct { HDC dc; BOOL erase; RECT rect; BOOL restore,incUpdate; BYTE reserved[32]; } PAINTSTRUCT;
typedef struct { DWORD cb; WCHAR *reserved,*desktop,*title; DWORD x,y,xsize,ysize,xchars,ychars,fill,flags; WORD show,cbReserved2; BYTE *reserved2; HANDLE in,out,err; } STARTUPINFO;
typedef struct { HANDLE process,thread; DWORD pid,tid; } PROCESSINFO;
typedef struct { DWORD size; HWND owner; HINSTANCE instance; const WCHAR *filter; WCHAR *custom; DWORD customMax,filterIndex; WCHAR *file; DWORD maxFile; WCHAR *fileTitle; DWORD maxTitle; LPCWSTR initialDir,title; DWORD flags; WORD fileOffset,fileExtension; LPCWSTR defExt; LPARAM customData; void *hook; LPCWSTR templateName; void *reserved; DWORD reserved2,flagsEx; } OPENFILENAME;
typedef struct { WORD year,month,dayOfWeek,day,hour,minute,second,millis; } SYSTEMTIME;
#pragma pack(push,1)
typedef struct { WORD format,channels; DWORD sampleRate,avgBytes; WORD blockAlign,bits,cbSize; } WAVEFORMAT;
typedef struct { WAVEFORMAT base; WORD validBits; DWORD channelMask; GUID subFormat; } WAVEEXT;
#pragma pack(pop)

#ifdef _WIN32
__declspec(dllimport) HMODULE LoadLibraryW(LPCWSTR);
__declspec(dllimport) void *GetProcAddress(HMODULE,const char*);
__declspec(dllimport) void ExitProcess(DWORD);
#define LOAD LoadLibraryW
#define GET GetProcAddress
#define EXIT ExitProcess
#else
void *bootstrap_iat[4] __attribute__((section(".data")))={0};
typedef HMODULE (*LoadLibraryType)(LPCWSTR);
typedef void *(*GetProcType)(HMODULE,const char*);
typedef void (*ExitType)(DWORD);
#define LOAD ((LoadLibraryType)bootstrap_iat[0])
#define GET ((GetProcType)bootstrap_iat[1])
#define EXIT ((ExitType)bootstrap_iat[2])
#endif
#define API(ret,name,...) static ret (*name)(__VA_ARGS__)
static const char *missing_api="Bibliotecas do Windows";
#define IMPORT(mod,name) do { name=(void*)GET(mod,#name); if(!name){missing_api=#name;return FALSE;} }while(0)
static void startup_error(const char *reason){
 HMODULE u=LOAD(W("user32.dll"));if(!u)return;
 typedef int (*MsgA)(HWND,const char*,const char*,UINT);
 MsgA msg=(MsgA)GET(u,"MessageBoxA");
 if(msg)msg(NULL,reason,"ZeusRecorder - falha na inicializacao",0x10);
}
API(HINSTANCE,GetModuleHandleW,LPCWSTR);
API(BOOL,SetDefaultDllDirectories,DWORD);
API(HANDLE,GetProcessHeap,void);
API(void*,HeapAlloc,HANDLE,DWORD,SIZE_T);
API(BOOL,HeapFree,HANDLE,DWORD,void*);
API(void,Sleep,DWORD);
API(BOOL,QueryPerformanceCounter,I64*);
API(BOOL,QueryPerformanceFrequency,I64*);
API(U64,GetTickCount64,void);
static inline LONG InterlockedExchange(volatile LONG *target,LONG value){return __atomic_exchange_n(target,value,__ATOMIC_SEQ_CST);}
API(HANDLE,CreateThread,void*,SIZE_T,DWORD(*)(void*),void*,DWORD,DWORD*);
API(BOOL,CloseHandle,HANDLE);
API(DWORD,WaitForSingleObject,HANDLE,DWORD);
API(DWORD,GetCurrentProcessId,void);
API(HANDLE,OpenProcess,DWORD,BOOL,DWORD);
API(DWORD,GetModuleFileNameW,HMODULE,WCHAR*,DWORD);
API(DWORD,GetTempPathW,DWORD,WCHAR*);
API(DWORD,GetEnvironmentVariableW,LPCWSTR,WCHAR*,DWORD);
API(BOOL,CreateDirectoryW,LPCWSTR,void*);
API(BOOL,CopyFileW,LPCWSTR,LPCWSTR,BOOL);
API(BOOL,DeleteFileW,LPCWSTR);
API(BOOL,MoveFileExW,LPCWSTR,LPCWSTR,DWORD);
API(BOOL,CreateProcessW,LPCWSTR,WCHAR*,void*,void*,BOOL,DWORD,void*,LPCWSTR,STARTUPINFO*,PROCESSINFO*);
API(HANDLE,CreateFileW,LPCWSTR,DWORD,DWORD,void*,DWORD,DWORD,HANDLE);
API(BOOL,WriteFile,HANDLE,const void*,DWORD,DWORD*,void*);
API(BOOL,ReadFile,HANDLE,void*,DWORD,DWORD*,void*);
API(DWORD,GetFileAttributesW,LPCWSTR);
API(void,GetLocalTime,SYSTEMTIME*);
API(WCHAR*,GetCommandLineW,void);
API(void*,LocalFree,void*);
API(BOOL,SetProcessDPIAware,void);
API(WORD,RegisterClassExW,const WNDCLASSEX*);
API(HWND,CreateWindowExW,DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*);
API(LRESULT,DefWindowProcW,HWND,UINT,WPARAM,LPARAM);
API(BOOL,ShowWindow,HWND,int);
API(BOOL,UpdateWindow,HWND);
API(BOOL,GetMessageW,MSG*,HWND,UINT,UINT);
API(BOOL,TranslateMessage,const MSG*);
API(LRESULT,DispatchMessageW,const MSG*);
API(void,PostQuitMessage,int);
API(BOOL,PostMessageW,HWND,UINT,WPARAM,LPARAM);
API(LRESULT,SendMessageW,HWND,UINT,WPARAM,LPARAM);
API(BOOL,SetWindowTextW,HWND,LPCWSTR);
API(BOOL,EnableWindow,HWND,BOOL);
API(BOOL,DestroyWindow,HWND);
API(BOOL,InvalidateRect,HWND,const RECT*,BOOL);
API(HWND,SetCapture,HWND);
API(BOOL,ReleaseCapture,void);
API(BOOL,SetLayeredWindowAttributes,HWND,DWORD,BYTE,DWORD);
API(int,FrameRect,HDC,const RECT*,HBRUSH);
API(BOOL,GetClientRect,HWND,RECT*);
API(BOOL,GetWindowRect,HWND,RECT*);
API(int,GetWindowTextW,HWND,WCHAR*,int);
API(BOOL,DrawFocusRect,HDC,const RECT*);
API(int,SetWindowRgn,HWND,HANDLE,BOOL);
API(HDC,BeginPaint,HWND,PAINTSTRUCT*);
API(BOOL,EndPaint,HWND,const PAINTSTRUCT*);
API(int,FillRect,HDC,const RECT*,HBRUSH);
API(int,DrawTextW,HDC,LPCWSTR,int,RECT*,UINT);
API(int,MessageBoxW,HWND,LPCWSTR,LPCWSTR,UINT);
API(HANDLE,LoadCursorW,HINSTANCE,LPCWSTR);
API(HICON,LoadIconW,HINSTANCE,LPCWSTR);
API(UINT,SetTimer,HWND,UINT,UINT,void*);
API(BOOL,KillTimer,HWND,UINT);
API(int,GetSystemMetrics,int);
API(HDC,GetDC,HWND);
API(int,ReleaseDC,HWND,HDC);
API(BOOL,GetCursorInfo,CURSORINFO*);
API(BOOL,GetIconInfo,HICON,ICONINFO*);
API(BOOL,DrawIconEx,HDC,int,int,HICON,int,int,UINT,HBRUSH,UINT);
API(BOOL,RegisterHotKey,HWND,int,UINT,UINT);
API(BOOL,UnregisterHotKey,HWND,int);
API(HDC,CreateCompatibleDC,HDC);
API(BOOL,DeleteDC,HDC);
API(HBITMAP,CreateDIBSection,HDC,const BMI*,UINT,void**,HANDLE,DWORD);
API(HGDIOBJ,SelectObject,HDC,HGDIOBJ);
API(BOOL,DeleteObject,HGDIOBJ);
API(HGDIOBJ,GetStockObject,int);
API(BOOL,RoundRect,HDC,int,int,int,int,int,int);
API(HANDLE,CreateRoundRectRgn,int,int,int,int,int,int);
API(int,StretchDIBits,HDC,int,int,int,int,int,int,int,int,const void*,const BMI*,UINT,DWORD);
API(int,GetObjectW,HGDIOBJ,int,void*);
API(BOOL,BitBlt,HDC,int,int,int,int,HDC,int,int,DWORD);
API(BOOL,StretchBlt,HDC,int,int,int,int,HDC,int,int,int,int,DWORD);
API(int,SetStretchBltMode,HDC,int);
API(BOOL,GdiFlush,void);
API(HFONT,CreateFontW,int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCWSTR);
API(HBRUSH,CreateSolidBrush,DWORD);
API(DWORD,SetTextColor,HDC,DWORD);
API(DWORD,SetBkColor,HDC,DWORD);
API(int,SetBkMode,HDC,int);
API(BOOL,GetSaveFileNameW,OPENFILENAME*);
API(HANDLE,ShellExecuteW,HWND,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,int);
API(WCHAR**,CommandLineToArgvW,LPCWSTR,int*);
API(HRESULT,CoInitializeEx,void*,DWORD);
API(void,CoUninitialize,void);
API(HRESULT,CoCreateInstance,const GUID*,void*,DWORD,const GUID*,void**);
API(void,CoTaskMemFree,void*);
API(HRESULT,MFStartup,DWORD,DWORD);
API(HRESULT,MFShutdown,void);
API(HRESULT,MFCreateAttributes,void**,UINT);
API(HRESULT,MFCreateMediaType,void**);
API(HRESULT,MFCreateSample,void**);
API(HRESULT,MFCreateMemoryBuffer,DWORD,void**);
API(HRESULT,MFCreateSinkWriterFromURL,LPCWSTR,void*,void*,void**);
API(UINT,timeBeginPeriod,UINT);
API(UINT,timeEndPeriod,UINT);
static HINSTANCE instance; static HANDLE heap;
static int init_win(void){
 HMODULE k=LOAD(W("kernel32.dll"));
 if(!k){missing_api="kernel32.dll";return 0;}
 IMPORT(k,SetDefaultDllDirectories);if(!SetDefaultDllDirectories(0x800)){missing_api="SetDefaultDllDirectories";return 0;}
 HMODULE u=LOAD(W("user32.dll")), g=LOAD(W("gdi32.dll")), c=LOAD(W("comdlg32.dll")), sh=LOAD(W("shell32.dll"));
 if(!u||!g||!c||!sh){missing_api="user32/gdi32/comdlg32/shell32";return 0;}
 IMPORT(k,GetModuleHandleW);IMPORT(k,GetProcessHeap);IMPORT(k,HeapAlloc);IMPORT(k,HeapFree);IMPORT(k,Sleep);IMPORT(k,QueryPerformanceCounter);IMPORT(k,QueryPerformanceFrequency);IMPORT(k,GetTickCount64);IMPORT(k,CreateThread);IMPORT(k,CloseHandle);IMPORT(k,WaitForSingleObject);IMPORT(k,GetCurrentProcessId);IMPORT(k,OpenProcess);IMPORT(k,GetModuleFileNameW);IMPORT(k,GetTempPathW);IMPORT(k,GetEnvironmentVariableW);IMPORT(k,CreateDirectoryW);IMPORT(k,CopyFileW);IMPORT(k,DeleteFileW);IMPORT(k,MoveFileExW);IMPORT(k,CreateProcessW);IMPORT(k,CreateFileW);IMPORT(k,WriteFile);IMPORT(k,ReadFile);IMPORT(k,GetFileAttributesW);IMPORT(k,GetLocalTime);IMPORT(k,GetCommandLineW);IMPORT(k,LocalFree);
 IMPORT(u,SetProcessDPIAware);IMPORT(u,RegisterClassExW);IMPORT(u,CreateWindowExW);IMPORT(u,DefWindowProcW);IMPORT(u,ShowWindow);IMPORT(u,UpdateWindow);IMPORT(u,GetMessageW);IMPORT(u,TranslateMessage);IMPORT(u,DispatchMessageW);IMPORT(u,PostQuitMessage);IMPORT(u,PostMessageW);IMPORT(u,SendMessageW);IMPORT(u,SetWindowTextW);IMPORT(u,EnableWindow);IMPORT(u,DestroyWindow);IMPORT(u,InvalidateRect);IMPORT(u,SetCapture);IMPORT(u,ReleaseCapture);IMPORT(u,SetLayeredWindowAttributes);IMPORT(u,FrameRect);IMPORT(u,GetClientRect);IMPORT(u,GetWindowRect);IMPORT(u,GetWindowTextW);IMPORT(u,DrawFocusRect);IMPORT(u,SetWindowRgn);IMPORT(u,BeginPaint);IMPORT(u,EndPaint);IMPORT(u,FillRect);IMPORT(u,DrawTextW);IMPORT(u,MessageBoxW);IMPORT(u,LoadCursorW);IMPORT(u,LoadIconW);IMPORT(u,SetTimer);IMPORT(u,KillTimer);IMPORT(u,GetSystemMetrics);IMPORT(u,GetDC);IMPORT(u,ReleaseDC);IMPORT(u,GetCursorInfo);IMPORT(u,GetIconInfo);IMPORT(u,DrawIconEx);IMPORT(u,RegisterHotKey);IMPORT(u,UnregisterHotKey);
 IMPORT(g,CreateCompatibleDC);IMPORT(g,DeleteDC);IMPORT(g,CreateDIBSection);IMPORT(g,SelectObject);IMPORT(g,DeleteObject);IMPORT(g,GetStockObject);IMPORT(g,RoundRect);IMPORT(g,CreateRoundRectRgn);IMPORT(g,StretchDIBits);IMPORT(g,GetObjectW);IMPORT(g,BitBlt);IMPORT(g,StretchBlt);IMPORT(g,SetStretchBltMode);IMPORT(g,GdiFlush);IMPORT(g,CreateFontW);IMPORT(g,CreateSolidBrush);IMPORT(g,SetTextColor);IMPORT(g,SetBkColor);IMPORT(g,SetBkMode);
 IMPORT(c,GetSaveFileNameW); IMPORT(sh,ShellExecuteW);IMPORT(sh,CommandLineToArgvW);
 instance=GetModuleHandleW(NULL); heap=GetProcessHeap(); return 1;
}
static int init_media(void){
 HMODULE o=LOAD(W("ole32.dll")), p=LOAD(W("mfplat.dll")), r=LOAD(W("mfreadwrite.dll")), m=LOAD(W("winmm.dll"));
 if(!o||!p||!r||!m)return 0;
 IMPORT(o,CoInitializeEx);IMPORT(o,CoUninitialize);IMPORT(o,CoCreateInstance);IMPORT(o,CoTaskMemFree);IMPORT(p,MFStartup);IMPORT(p,MFShutdown);IMPORT(p,MFCreateAttributes);IMPORT(p,MFCreateMediaType);IMPORT(p,MFCreateSample);IMPORT(p,MFCreateMemoryBuffer);IMPORT(r,MFCreateSinkWriterFromURL);IMPORT(m,timeBeginPeriod);IMPORT(m,timeEndPeriod);return 1;
}
void *memset(void *p,int c,SIZE_T n){BYTE *q=p;while(n--)*q++=(BYTE)c;return p;}
void *memcpy(void *p,const void *s,SIZE_T n){BYTE *d=p;const BYTE *q=s;while(n--)*d++=*q++;return p;}
static void *alloc(SIZE_T n){return HeapAlloc(heap,8,n);}
static void freep(void*p){if(p)HeapFree(heap,0,p);}
static UINT wlen(LPCWSTR s){UINT n=0;while(s[n])n++;return n;}
static void wcopy(WCHAR*d,LPCWSTR s,UINT cap){UINT i=0;if(!cap)return;for(;s[i]&&i+1<cap;i++)d[i]=s[i];d[i]=0;}
static void wcat(WCHAR*d,LPCWSTR s,UINT cap){UINT n=wlen(d);if(n<cap)wcopy(d+n,s,cap-n);}
static int weq(LPCWSTR a,LPCWSTR b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static void num(WCHAR*d,U64 n,int digits,UINT cap){WCHAR rev[32];int i=0;do{rev[i++]=(WCHAR)('0'+n%10);n/=10;}while(n&&i<30);while(i<digits&&i<30)rev[i++]='0';UINT p=wlen(d);while(i&&p+1<cap)d[p++]=rev[--i];d[p]=0;}
static void hexcode(WCHAR*d,DWORD n,UINT cap){static const WCHAR h[]=W("0123456789ABCDEF");UINT p=wlen(d);for(int i=7;i>=0&&p+1<cap;i--)d[p++]=h[(n>>(i*4))&15];d[p]=0;}
static I64 freq;
static I64 now100(void){I64 v=0;QueryPerformanceCounter(&v);return (v/freq)*10000000+(v%freq)*10000000/freq;}
#define METHOD(o,i,ret,...) ((ret(*)(void*, ##__VA_ARGS__))((*(void***)(o))[i]))
#define CALL(o,i,ret,types,...) METHOD(o,i,ret,types)(o,##__VA_ARGS__)
static void release(void*p){if(p)METHOD(p,2,UINT)(p);}
#define G(name,a,b,c,d,e,f,g,h,i,j,k) static const GUID name={0x##a,0x##b,0x##c,{0x##d,0x##e,0x##f,0x##g,0x##h,0x##i,0x##j,0x##k}}
G(MAJOR,48eba18e,f8c9,4687,bf,11,0a,74,c9,f9,6a,8f);
G(SUBTYPE,f7e34c9a,42e8,4714,b7,4b,cb,29,d7,2c,35,e5);
G(BITRATE,20332624,fb0d,4d9e,bd,0d,cb,f6,78,6c,10,2e);
G(INTERLACE,e2724bb8,e676,4806,b4,b2,a8,d6,ef,b4,4c,cd);
G(FRAMESIZE,1652c33d,d6b2,4012,b8,34,72,03,08,49,a3,7d);
G(FRAMERATE,c459a2e8,3d2c,4e44,b1,32,fe,e5,15,6c,7b,b0);
G(ASPECT,c6376a1e,8d0a,4027,be,45,6d,9a,0a,d3,9b,b6);
G(HARDWARE,a634a91c,822b,41b9,a4,94,4d,e4,64,36,12,b0);
G(AUDCH,37e48bf5,645e,4c5b,89,de,ad,a9,e2,9b,69,6a);
G(AUDRATE,5faeeae7,0290,4c31,9e,8a,c5,34,f6,8d,9d,ba);
G(AUDBITS,f2deb57f,40fa,4764,aa,33,ed,4f,2d,1f,f6,69);
G(AUDBLOCK,322de230,9eeb,43bd,ab,7a,ff,41,22,51,54,1d);
G(AUDBYTES,1aab75c8,cfef,451c,ab,95,ac,03,4b,8e,17,31);
G(AAC_PAYLOAD,bfbabe79,7434,4d1c,94,f0,72,a3,b9,e1,71,88);
G(AAC_PROFILE,7632f0e6,9538,4d61,ac,da,ea,29,c8,c1,44,56);
G(VIDEO,73646976,0000,0010,80,00,00,aa,00,38,9b,71);
G(AUDIO,73647561,0000,0010,80,00,00,aa,00,38,9b,71);
G(H264,34363248,0000,0010,80,00,00,aa,00,38,9b,71);
G(NV12,3231564e,0000,0010,80,00,00,aa,00,38,9b,71);
G(PCM,00000001,0000,0010,80,00,00,aa,00,38,9b,71);
G(AAC,00001610,0000,0010,80,00,00,aa,00,38,9b,71);
G(UNTHROTTLED,08b845d8,2b74,4afe,9d,53,be,16,d2,d5,ae,4f);
G(DEVENUM,bcde0395,e52f,467c,8e,3d,c4,57,92,91,69,2e);
G(IENUM,a95664d2,9614,4f35,a7,46,de,8d,b6,36,17,e6);
G(IAUDIO,1cb9ad4c,dbfa,4c32,b1,78,c2,f5,68,a7,03,b2);
G(ICAP,c8adbd64,e71e,48a0,a4,de,18,5c,39,5c,d3,17);
static HRESULT set32(void*o,const GUID*g,UINT v){return METHOD(o,21,HRESULT,const GUID*,UINT)(o,g,v);}
static HRESULT set64(void*o,const GUID*g,U64 v){return METHOD(o,22,HRESULT,const GUID*,U64)(o,g,v);}
static HRESULT setguid(void*o,const GUID*g,const GUID*v){return METHOD(o,24,HRESULT,const GUID*,const GUID*)(o,g,v);}
#define HR(x) do{hr=(x);if(FAIL(hr))goto end;}while(0)

typedef struct{void*writer;DWORD video,audio;} Encoder;
static HRESULT videoType(void**p,int w,int h,int fps,int bps,int input){
 HRESULT hr=0;void*t=NULL;HR(MFCreateMediaType(&t));HR(setguid(t,&MAJOR,&VIDEO));HR(setguid(t,&SUBTYPE,input?&NV12:&H264));
 HR(set32(t,&INTERLACE,2));HR(set64(t,&FRAMESIZE,((U64)w<<32)|h));HR(set64(t,&FRAMERATE,((U64)fps<<32)|1));HR(set64(t,&ASPECT,((U64)1<<32)|1));if(!input)HR(set32(t,&BITRATE,bps));
 *p=t;return 0;
 end:release(t);return hr;
}
static HRESULT audioType(void**p,int input){
 HRESULT hr=0;void*t=NULL;HR(MFCreateMediaType(&t));HR(setguid(t,&MAJOR,&AUDIO));HR(setguid(t,&SUBTYPE,input?&PCM:&AAC));HR(set32(t,&AUDCH,2));HR(set32(t,&AUDRATE,48000));HR(set32(t,&AUDBITS,16));
 HR(set32(t,&AUDBYTES,input?192000:16000));if(input){HR(set32(t,&AUDBLOCK,4));}else{HR(set32(t,&AAC_PAYLOAD,0));HR(set32(t,&AAC_PROFILE,0x29));}
 *p=t;return 0;
 end:release(t);return hr;
}
static HRESULT enc_open(Encoder *e,LPCWSTR path,int w,int h,int fps,int bps,int audio,int hw){
 HRESULT hr=0;void *attr=NULL,*v=NULL,*a=NULL;memset(e,0,sizeof(*e));HR(MFCreateAttributes(&attr,2));HR(set32(attr,&HARDWARE,(UINT)hw));HR(set32(attr,&UNTHROTTLED,1));HR(MFCreateSinkWriterFromURL(path,NULL,attr,&e->writer));
 HR(videoType(&v,w,h,fps,bps,0));HR(METHOD(e->writer,3,HRESULT,void*,DWORD*)(e->writer,v,&e->video));release(v);v=NULL;
 HR(videoType(&v,w,h,fps,bps,1));HR(METHOD(e->writer,4,HRESULT,DWORD,void*,void*)(e->writer,e->video,v,NULL));
 if(audio){HR(audioType(&a,0));HR(METHOD(e->writer,3,HRESULT,void*,DWORD*)(e->writer,a,&e->audio));release(a);a=NULL;HR(audioType(&a,1));HR(METHOD(e->writer,4,HRESULT,DWORD,void*,void*)(e->writer,e->audio,a,NULL));}
 HR(METHOD(e->writer,5,HRESULT)(e->writer));
 end:release(attr);release(v);release(a);if(FAIL(hr)){release(e->writer);e->writer=NULL;}return hr;
}
static HRESULT sample_begin(void **sample,void **buffer,BYTE **data,DWORD bytes){
 HRESULT hr=0; *sample=NULL;*buffer=NULL;*data=NULL;
 HR(MFCreateSample(sample));HR(MFCreateMemoryBuffer(bytes,buffer));HR(METHOD(*buffer,3,HRESULT,BYTE**,DWORD*,DWORD*)(*buffer,data,NULL,NULL));return 0;
 end:release(*buffer);release(*sample);*sample=NULL;*buffer=NULL;return hr;
}
static HRESULT sample_end(Encoder*e,void *s,void*b,DWORD stream,DWORD bytes,I64 timestamp,I64 duration){
 HRESULT hr=0;HR(METHOD(b,4,HRESULT)(b));HR(METHOD(b,6,HRESULT,DWORD)(b,bytes));HR(METHOD(s,42,HRESULT,void*)(s,b));
 HR(METHOD(s,36,HRESULT,I64)(s,timestamp));HR(METHOD(s,38,HRESULT,I64)(s,duration));HR(METHOD(e->writer,6,HRESULT,DWORD,void*)(e->writer,stream,s));
 end:release(b);release(s);return hr;
}
typedef struct{int x,y,w,h,screen_w,screen_h;} Area;
typedef struct{HDC screen,mem;HBITMAP bitmap;HGDIOBJ prior;BYTE*bits;int w,h;Area source;HICON lastCursor;int hx,hy,cw,ch;} Capture;
static int screen_matches(Area a){return GetSystemMetrics(0)==a.screen_w&&GetSystemMetrics(1)==a.screen_h;}
static int capture_open(Capture*c,int w,int h,Area source){
 memset(c,0,sizeof(*c));c->source=source;c->w=w;c->h=h;
 if(!screen_matches(source))return 0;
 c->screen=GetDC(NULL);if(!c->screen)return 0;c->mem=CreateCompatibleDC(c->screen);if(!c->mem)return 0;
 BMI b;memset(&b,0,sizeof(b));b.h.size=40;b.h.width=w;b.h.height=-h;b.h.planes=1;b.h.bitcount=32;
 c->bitmap=CreateDIBSection(c->mem,&b,0,(void**)&c->bits,NULL,0);if(!c->bitmap||!c->bits)return 0;c->prior=SelectObject(c->mem,c->bitmap);SetStretchBltMode(c->mem,3);return 1;
}
static void capture_close(Capture*c){if(c->mem&&c->prior)SelectObject(c->mem,c->prior);if(c->bitmap)DeleteObject(c->bitmap);if(c->mem)DeleteDC(c->mem);if(c->screen)ReleaseDC(NULL,c->screen);}
static int scale_cursor(int value,int target,int screen){
 I64 n=(I64)value*target;return n>=0?(int)((n+screen/2)/screen):-(int)((-n+screen/2)/screen);
}
static int capture_frame(Capture*c,int cursor){
 Area a=c->source;BOOL ok;if(!screen_matches(a))return 0;
 if(a.w==c->w&&a.h==c->h){
 ok=BitBlt(c->mem,0,0,c->w,c->h,c->screen,a.x,a.y,0x40cc0020);
 if(!ok)ok=BitBlt(c->mem,0,0,c->w,c->h,c->screen,a.x,a.y,0xcc0020);
 }else{
 ok=StretchBlt(c->mem,0,0,c->w,c->h,c->screen,a.x,a.y,a.w,a.h,0x40cc0020);
 if(!ok)ok=StretchBlt(c->mem,0,0,c->w,c->h,c->screen,a.x,a.y,a.w,a.h,0xcc0020);
 }
 if(!ok)return 0;
 if(cursor){CURSORINFO ci;ci.cbSize=sizeof(ci);if(GetCursorInfo(&ci)&&(ci.flags&1)&&ci.hCursor){
 if(ci.hCursor!=c->lastCursor){
 ICONINFO ii;if(GetIconInfo(ci.hCursor,&ii)){
 CURSOR_BITMAP bm;HBITMAP icon=ii.hbmColor?ii.hbmColor:ii.hbmMask;
 c->cw=GetSystemMetrics(13);c->ch=GetSystemMetrics(14);
 if(icon&&GetObjectW(icon,sizeof(bm),&bm)==sizeof(bm)&&bm.width>0&&bm.height>0){
 c->cw=bm.width;c->ch=ii.hbmColor?bm.height:bm.height/2;}
 c->hx=(int)ii.xHotspot;c->hy=(int)ii.yHotspot;c->lastCursor=ci.hCursor;
 if(ii.hbmMask)DeleteObject(ii.hbmMask);if(ii.hbmColor)DeleteObject(ii.hbmColor);
 }}
 int px=ci.ptScreenPos.x-a.x,py=ci.ptScreenPos.y-a.y;
 if(c->lastCursor==ci.hCursor&&px>=0&&py>=0&&px<a.w&&py<a.h){
 int cw=scale_cursor(c->cw,c->w,a.w),ch=scale_cursor(c->ch,c->h,a.h);
 int x=scale_cursor(px,c->w,a.w)-scale_cursor(c->hx,c->w,a.w);
 int y=scale_cursor(py,c->h,a.h)-scale_cursor(c->hy,c->h,a.h);
 DrawIconEx(c->mem,x,y,ci.hCursor,cw>0?cw:1,ch>0?ch:1,0,NULL,3);
 }}}
 GdiFlush();return 1;
}
static inline int ypixel(const BYTE*p){return ((66*p[2]+129*p[1]+25*p[0]+128)>>8)+16;}
static void nv12(BYTE*d,const BYTE*s,int w,int h){
 BYTE*y=d,*uv=d+w*h;int stride=w*4;
 for(int row=0;row<h;row+=2){const BYTE*a=s+row*stride,*b=a+stride;BYTE*y1=y+row*w,*y2=y1+w;BYTE*u=uv+(row/2)*w;
 for(int x=0;x<w;x+=2,a+=8,b+=8){y1[x]=ypixel(a);y1[x+1]=ypixel(a+4);y2[x]=ypixel(b);y2[x+1]=ypixel(b+4);
 int r=a[2]+a[6]+b[2]+b[6],g=a[1]+a[5]+b[1]+b[5],bl=a[0]+a[4]+b[0]+b[4];
 u[x]=(BYTE)(((-38*r-74*g+112*bl+512)>>10)+128);u[x+1]=(BYTE)(((112*r-94*g-18*bl+512)>>10)+128);
 }}
}
#define RATE 48000
#define RING (RATE*3)
#define BLOCK 960
#define AUDIO_LEAD_100NS 3000000
typedef struct{I64 tag; short l,r;} AudioFrame;
typedef struct{void*client,*cap; WAVEFORMAT *mix; WAVEFORMAT format; AudioFrame*ring; int rate,channels,bits,validBits,block,isFloat; I64 next,phase;U64 deviceEnd;int clockReady;} Mic;
static HRESULT audio_open(Mic*m,int loop){
 HRESULT hr=0;void *enumerator=NULL,*device=NULL;memset(m,0,sizeof(*m));m->next=-1;
 HR(CoCreateInstance(&DEVENUM,NULL,23,&IENUM,&enumerator));
 HR(METHOD(enumerator,4,HRESULT,int,int,void**)(enumerator,loop?0:1,1,&device));
 HR(METHOD(device,3,HRESULT,const GUID*,DWORD,void*,void**)(device,&IAUDIO,23,NULL,&m->client));
 m->format.format=1;m->format.channels=2;m->format.sampleRate=RATE;m->format.avgBytes=RATE*4;m->format.blockAlign=4;m->format.bits=16;
 DWORD flags=(loop?0x20000:0);
 hr=METHOD(m->client,3,HRESULT,int,DWORD,I64,I64,const WAVEFORMAT*,const GUID*)(m->client,0,flags|0x88000000,5000000,0,&m->format,NULL);
 WAVEFORMAT*f=&m->format;
 if(FAIL(hr)){release(m->client);m->client=NULL;HR(METHOD(device,3,HRESULT,const GUID*,DWORD,void*,void**)(device,&IAUDIO,23,NULL,&m->client));
 HR(METHOD(m->client,8,HRESULT,WAVEFORMAT**)(m->client,&m->mix));f=m->mix;if(!f){hr=(HRESULT)0x80004005;goto end;}
 HR(METHOD(m->client,3,HRESULT,int,DWORD,I64,I64,const WAVEFORMAT*,const GUID*)(m->client,0,flags,5000000,0,f,NULL));}
 m->rate=f->sampleRate;m->channels=f->channels;m->bits=f->bits;m->validBits=m->bits;m->block=f->blockAlign;m->isFloat=f->format==3;
 if(f->format==0xfffe&&f->cbSize>=22){WAVEEXT*ex=(WAVEEXT*)f;m->isFloat=ex->subFormat.a==3;m->validBits=ex->validBits;}
 if(m->rate<8000||m->rate>384000||m->channels<1||m->channels>32||m->block<1||(m->bits!=8&&m->bits!=16&&m->bits!=24&&m->bits!=32)|| (m->isFloat&&m->bits!=32)){hr=(HRESULT)0x80070057;goto end;}
 HR(METHOD(m->client,14,HRESULT,const GUID*,void**)(m->client,&ICAP,&m->cap));
 m->ring=alloc(RING*sizeof(AudioFrame));if(!m->ring){hr=(HRESULT)0x8007000e;goto end;}
 end:release(enumerator);release(device);return hr;
}
static void audio_close(Mic*m){if(m->client)METHOD(m->client,11,HRESULT)(m->client);release(m->cap);release(m->client);if(m->mix)CoTaskMemFree(m->mix);freep(m->ring);memset(m,0,sizeof(*m));}
static int clamp16(int x){return x>32767?32767:(x<-32768?-32768:x);}
static int readpcm(const Mic*m,const BYTE*p){
 if(m->isFloat){float v;memcpy(&v,p,4);if(!(v==v))return 0;if(v>=1.0f)return 32767;if(v<=-1.0f)return -32768;return (int)(v*32767.0f);}
 if(m->bits==8)return ((int)*p-128)*256;
 if(m->bits==16)return (short)((UINT)p[0]|((UINT)p[1]<<8));
 if(m->bits==24)return (short)((UINT)p[1]|((UINT)p[2]<<8));
 return (short)((UINT)p[2]|((UINT)p[3]<<8));
}
/* Anchor streams once to QPC. Place subsequent samples by device frame count,
   since per-packet QPC jitter otherwise creates repeated gaps and overlaps. */
static I64 packet_position(Mic*m,U64 device,I64 clock,int valid,UINT count,DWORD flags,I64*frames){
 I64 pos=clock;
 if(m->clockReady){
 I64 delta=(I64)device-(I64)m->deviceEnd;
 I64 drift=clock-m->next;
 if(valid&&(drift>RATE/20||drift<-RATE/20)&&((flags&1)||delta!=0)){
 pos=clock>m->next?clock:m->next;m->phase=0;
 }else if(delta>0&&delta<=(I64)m->rate/2){
 I64 step=delta*RATE+m->phase;pos=m->next+step/m->rate;m->phase=step%m->rate;
 }else pos=m->next;
 }
 I64 len=(I64)count*RATE+m->phase;
 *frames=len/m->rate;m->phase=len%m->rate;
 m->next=pos+*frames;m->deviceEnd=device+count;m->clockReady=1;
 return pos;
}
static HRESULT audio_poll(Mic*m,I64 start,I64 committed){
 if(!m->cap)return 0;HRESULT hr=0;UINT next=0;
 for(int packet=0;packet<80;packet++){
 hr=METHOD(m->cap,5,HRESULT,UINT*)(m->cap,&next);if(FAIL(hr)||!next)return hr;
 BYTE*p=NULL;UINT count=0;DWORD flags=0;U64 device=0,stamp=0;
 hr=METHOD(m->cap,3,HRESULT,BYTE**,UINT*,DWORD*,U64*,U64*)(m->cap,&p,&count,&flags,&device,&stamp);if(FAIL(hr))return hr;
 int valid=stamp&&!(flags&4);
 I64 clock=valid?((I64)stamp-start)*RATE/10000000:((now100()-start)*RATE/10000000-(I64)count*RATE/m->rate);
 I64 frames=0,pos=packet_position(m,device,clock,valid,count,flags,&frames);
 if(frames>RING)frames=RING;
 for(I64 j=0;j<frames;j++){
 I64 dest=pos+j;if(dest<committed||dest<0||dest>=committed+RING)continue;
 int l=0,r=0;if(p&&!(flags&2)){I64 si=j*m->rate/RATE;if(si>=count)si=count-1;if(si>=0){const BYTE*q=p+si*m->block;l=readpcm(m,q);r=m->channels>=2?readpcm(m,q+m->bits/8):l;}}
 AudioFrame*f=&m->ring[dest%RING];f->l=(short)l;f->r=(short)r;f->tag=dest+1;
 }
 hr=METHOD(m->cap,4,HRESULT,UINT)(m->cap,count);if(FAIL(hr))return hr;
 }
 return 0;
}
static HRESULT audio_write(Encoder*e,Mic*m,Mic*n,I64 frame,UINT frames){
 BYTE*d;void*s,*b;HRESULT hr=sample_begin(&s,&b,&d,frames*4);if(FAIL(hr))return hr;
 short*dst=(short*)d;
 for(UINT i=0;i<frames;i++){I64 ix=frame+i;int l=0,r=0;int both=m->ring&&n->ring;AudioFrame*f;
 if(m->ring){f=&m->ring[ix%RING];if(f->tag==ix+1){l=f->l;r=f->r;}}
 if(n->ring){f=&n->ring[ix%RING];if(f->tag==ix+1){l+=f->l;r+=f->r;}}
 if(both){l/=2;r/=2;} dst[2*i]=(short)clamp16(l);dst[2*i+1]=(short)clamp16(r);}
 I64 t=frame*10000000/RATE;return sample_end(e,s,b,e->audio,frames*4,t,(frame+frames)*10000000/RATE-t);
}

#define WM_APP 0x8000
#define MSG_RECORDING (WM_APP+1)
#define MSG_DONE (WM_APP+2)
#define MSG_UPDATE (WM_APP+3)
#define MSG_UPDATE_DONE (WM_APP+4)
typedef struct{int w,h,fps,audio,hw,cursor,bps;Area source;WCHAR path[MAXPATH];} Settings;
static Settings config;
static Area selected_area;
static HWND selectAreaBtn,fullScreenBtn,areaLabel,picker;
static HWND mainwin,status,metrics,recBtn,stopBtn,updateBtn,openBtn,creditFooter,versionFooter;
static HWND fpsSelect,resSelect,audioSelect,qualitySelect,hwCheck,cursorCheck,minCheck;
static HFONT font,titleFont,subFont,metricFont;
static HBRUSH white,headerBrush,greenBrush,baseBrush,outlineBrush,tagBrush;
static HBRUSH buttonBrush,buttonPressed,buttonOff,recordBrush,recordPressed,stopBrush,stopPressed;
static HFONT tagFont,buttonFont;
static DWORD *hero_pixels;
static volatile LONG active,stop_request,checking,downloading;
static volatile LONG frames_written,frames_dropped;
static volatile LONG real_fps_x10;
static int closing,mediaInit;
static U64 rec_clock;
static WCHAR errorText[256], lastFile[MAXPATH], updStatus[256];
static HRESULT record_hr;
static void signal_error(LPCWSTR message,HRESULT hr){wcopy(errorText,message,ARR(errorText));record_hr=hr;}
static DWORD record_worker(void*unused){
 Encoder enc;Capture cap;Mic system,mic;HRESULT hr=0;int co=0,mf=0,period=0,opened=0,written=0;
 memset(&enc,0,sizeof(enc));memset(&cap,0,sizeof(cap));memset(&system,0,sizeof(system));memset(&mic,0,sizeof(mic));record_hr=0;errorText[0]=0;
 hr=CoInitializeEx(NULL,0);if(FAIL(hr)){signal_error(W("Falha ao iniciar COM"),hr);goto finish;}co=1;
 hr=MFStartup(0x00020070,0);if(FAIL(hr)){signal_error(W("Media Foundation indisponível (Windows N pode exigir o Media Feature Pack)"),hr);goto finish;}mf=1;
 if(!capture_open(&cap,config.w,config.h,config.source)){signal_error(W("Não foi possível capturar a tela"),(HRESULT)0x80004005);goto finish;}
 if(config.audio&1){hr=audio_open(&system,1);if(FAIL(hr)){signal_error(W("Não foi possível abrir o áudio de sistema. Verifique o dispositivo padrão de saída."),hr);goto finish;}}
 if(config.audio&2){hr=audio_open(&mic,0);if(FAIL(hr)){signal_error(W("Não foi possível abrir o microfone. Verifique permissões e o dispositivo padrão."),hr);goto finish;}}
 hr=enc_open(&enc,config.path,config.w,config.h,config.fps,config.bps,config.audio,config.hw);
 if(FAIL(hr)&&config.hw){DeleteFileW(config.path);hr=enc_open(&enc,config.path,config.w,config.h,config.fps,config.bps,config.audio,0);}
 if(FAIL(hr)){signal_error(W("Não foi possível iniciar a codificação MP4. Tente outra resolução ou 30 FPS."),hr);goto finish;}opened=1;
 if(system.client){hr=METHOD(system.client,10,HRESULT)(system.client);if(FAIL(hr)){signal_error(W("Falha ao iniciar áudio do sistema"),hr);goto finish;}}
 if(mic.client){hr=METHOD(mic.client,10,HRESULT)(mic.client);if(FAIL(hr)){signal_error(W("Falha ao iniciar microfone"),hr);goto finish;}}
 if(timeBeginPeriod(1)==0)period=1;
 I64 start=now100(),vindex=0,aindex=0,lastMeter=0,prevTime=0;
 void *prevSample=NULL,*prevBuffer=NULL;
 int nMeter=0;frames_written=frames_dropped=real_fps_x10=0;PostMessageW(mainwin,MSG_RECORDING,0,0);
 DWORD videoBytes=(DWORD)(config.w*config.h*3/2);
 while(!stop_request){
 I64 elapsed=now100()-start;
 if(config.audio){hr=audio_poll(&system,start,aindex);if(!FAIL(hr))hr=audio_poll(&mic,start,aindex);if(FAIL(hr)){signal_error(W("O dispositivo de áudio foi desconectado ou ficou indisponível"),hr);break;}
 I64 ready=(elapsed-AUDIO_LEAD_100NS)*RATE/10000000;while(aindex+BLOCK<=ready){hr=audio_write(&enc,&system,&mic,aindex,BLOCK);if(FAIL(hr))break;aindex+=BLOCK;}if(FAIL(hr)){signal_error(W("Falha ao gravar a faixa de áudio"),hr);break;}}
 I64 due=elapsed*config.fps/10000000;
 if(due>=vindex){if(due>vindex){frames_dropped+=(LONG)(due-vindex);vindex=due;}
 I64 t=vindex*10000000/config.fps;
 if(prevSample){
 hr=sample_end(&enc,prevSample,prevBuffer,enc.video,videoBytes,prevTime,t-prevTime);
 prevSample=prevBuffer=NULL;
 if(FAIL(hr)){signal_error(W("Falha ao gravar o vídeo. Tente 30 FPS ou resolução menor."),hr);break;}
 written++;frames_written=written;
 }else if(!written)t=0;
 if(!capture_frame(&cap,config.cursor)){signal_error(W("Falha na captura da tela"),(HRESULT)0x80004005);break;}
 void*s,*b;BYTE*p;hr=sample_begin(&s,&b,&p,videoBytes);if(FAIL(hr)){signal_error(W("Falha de memória no vídeo"),hr);break;}
 nv12(p,cap.bits,config.w,config.h);
 prevSample=s;prevBuffer=b;prevTime=t;nMeter++;vindex++;
 }
 if(elapsed-lastMeter>=10000000){real_fps_x10=(LONG)((I64)nMeter*100000000/(elapsed-lastMeter));nMeter=0;lastMeter=elapsed;}
 I64 nextTime=vindex*10000000/config.fps;I64 wait=(nextTime-(now100()-start))/10000;
 if(wait>0){if(config.audio&&wait>5)wait=5;Sleep((DWORD)wait);}else Sleep(1);
 }
 I64 end=now100()-start;
 if(prevSample){
 I64 minEnd=vindex*10000000/config.fps;
 if(end<minEnd)end=minEnd;
 hr=sample_end(&enc,prevSample,prevBuffer,enc.video,videoBytes,prevTime,end-prevTime);
 if(FAIL(hr)&&!record_hr)signal_error(W("Falha ao finalizar vídeo"),hr);
 if(!FAIL(hr)){written++;frames_written=written;}
 }
 if(config.audio&&written&&!record_hr){audio_poll(&system,start,aindex);audio_poll(&mic,start,aindex);I64 ready=end*RATE/10000000;
 if(ready-aindex>RATE*3)ready=aindex+RATE*3;
 while(aindex<ready){UINT count=(UINT)(ready-aindex);if(count>BLOCK)count=BLOCK;hr=audio_write(&enc,&system,&mic,aindex,count);if(FAIL(hr)){signal_error(W("Falha ao finalizar áudio"),hr);break;}aindex+=count;}
 }
 finish:if(opened){hr=METHOD(enc.writer,11,HRESULT)(enc.writer);if(FAIL(hr)&&!record_hr)signal_error(W("Falha ao finalizar MP4; arquivo pode estar incompleto"),hr);}
 release(enc.writer);audio_close(&system);audio_close(&mic);capture_close(&cap);if(period)timeEndPeriod(1);if(mf)MFShutdown();if(co)CoUninitialize();
 if(!written&&opened)DeleteFileW(config.path);if(written)wcopy(lastFile,config.path,ARR(lastFile));
 PostMessageW(mainwin,MSG_DONE,written,0);return 0;
}

/* GitHub updater: HTTPS, repository fixed, SHA-256 checked before replacing. */
API(HANDLE,WinHttpOpen,LPCWSTR,DWORD,LPCWSTR,LPCWSTR,DWORD);
API(HANDLE,WinHttpConnect,HANDLE,LPCWSTR,WORD,DWORD);
API(HANDLE,WinHttpOpenRequest,HANDLE,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,const LPCWSTR*,DWORD);
API(BOOL,WinHttpSendRequest,HANDLE,LPCWSTR,DWORD,void*,DWORD,DWORD,U64);
API(BOOL,WinHttpReceiveResponse,HANDLE,void*);
API(BOOL,WinHttpQueryHeaders,HANDLE,DWORD,LPCWSTR,void*,DWORD*,DWORD*);
API(BOOL,WinHttpReadData,HANDLE,void*,DWORD,DWORD*);
API(BOOL,WinHttpCloseHandle,HANDLE);
API(BOOL,WinHttpSetTimeouts,HANDLE,int,int,int,int);
API(LONG,BCryptOpenAlgorithmProvider,HANDLE*,LPCWSTR,LPCWSTR,DWORD);
API(LONG,BCryptCreateHash,HANDLE,HANDLE*,BYTE*,DWORD,BYTE*,DWORD,DWORD);
API(LONG,BCryptHashData,HANDLE,BYTE*,DWORD,DWORD);
API(LONG,BCryptFinishHash,HANDLE,BYTE*,DWORD,DWORD);
API(LONG,BCryptDestroyHash,HANDLE);
API(LONG,BCryptCloseAlgorithmProvider,HANDLE,DWORD);
static int net_init(void){
 HMODULE w=LOAD(W("winhttp.dll")),b=LOAD(W("bcrypt.dll"));if(!w||!b)return 0;
 IMPORT(w,WinHttpOpen);IMPORT(w,WinHttpConnect);IMPORT(w,WinHttpOpenRequest);IMPORT(w,WinHttpSendRequest);IMPORT(w,WinHttpReceiveResponse);IMPORT(w,WinHttpQueryHeaders);IMPORT(w,WinHttpReadData);IMPORT(w,WinHttpCloseHandle);IMPORT(w,WinHttpSetTimeouts);
 IMPORT(b,BCryptOpenAlgorithmProvider);IMPORT(b,BCryptCreateHash);IMPORT(b,BCryptHashData);IMPORT(b,BCryptFinishHash);IMPORT(b,BCryptDestroyHash);IMPORT(b,BCryptCloseAlgorithmProvider);return 1;
}
typedef struct{HANDLE session,connection,request;DWORD code;} Http;
static void http_close(Http*h){if(h->request)WinHttpCloseHandle(h->request);if(h->connection)WinHttpCloseHandle(h->connection);if(h->session)WinHttpCloseHandle(h->session);memset(h,0,sizeof(*h));}
static int http_open(Http*h,LPCWSTR host,LPCWSTR path){
 memset(h,0,sizeof(*h));h->session=WinHttpOpen(W("ZeusRecorder/" ) VERSION,0,NULL,NULL,0);if(!h->session)return 0;
 WinHttpSetTimeouts(h->session,10000,10000,15000,30000);h->connection=WinHttpConnect(h->session,host,443,0);if(!h->connection)return 0;
 h->request=WinHttpOpenRequest(h->connection,W("GET"),path,NULL,NULL,NULL,0x00800000);if(!h->request)return 0;
 if(!WinHttpSendRequest(h->request,NULL,0,NULL,0,0,0)||!WinHttpReceiveResponse(h->request,NULL))return 0;
 DWORD n=4;if(!WinHttpQueryHeaders(h->request,19|0x20000000,NULL,&h->code,&n,NULL))return 0;return h->code==200;
}
static int http_text(LPCWSTR host,LPCWSTR path,char*buf,DWORD cap,DWORD *code){
 Http h;DWORD got=0,pos=0;int ok=0;if(!http_open(&h,host,path))goto end;
 while(pos+1<cap){if(!WinHttpReadData(h.request,buf+pos,cap-1-pos,&got))goto end;if(!got){ok=1;break;}pos+=got;}
 end:buf[pos]=0;if(code)*code=h.code;http_close(&h);return ok;
}
static int streqprefix(const char*a,const char*b){while(*b){if(*a++!=*b++)return 0;}return 1;}
static int version_parse(LPCWSTR s,UINT out[3]){
 if(*s=='v')s++;
 for(int i=0;i<3;i++){UINT v=0,n=0;while(*s>='0'&&*s<='9'){if(n++>=5)return 0;v=v*10+*s++-'0';}if(!n)return 0;out[i]=v;if(i<2){if(*s!='.')return 0;s++;}}return !*s;
}
static int newer(LPCWSTR a,LPCWSTR b){UINT x[3],y[3];if(!version_parse(a,x)||!version_parse(b,y))return 0;for(int i=0;i<3;i++)if(x[i]!=y[i])return x[i]>y[i];return 0;}
static int tag_from_json(const char*j,WCHAR*out){
 while(*j&&!streqprefix(j,"\"tag_name\""))j++;if(!*j)return 0;j+=10;while(*j&&*j!=':')j++;if(*j!=':')return 0;j++;
 while(*j==' '||*j=='\t'||*j=='\r'||*j=='\n')j++;if(*j!='"')return 0;j++;int n=0;
 while(*j&&*j!='"'&&n<30){if(!((*j>='0'&&*j<='9')||*j=='.'||(*j=='v'&&n==0)))return 0;out[n++]=(WCHAR)*j++;}
 out[n]=0;UINT v[3];return *j=='"'&&out[0]=='v'&&version_parse(out,v);
}
static int hexdigit(int c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-'a'+10;if(c>='A'&&c<='F')return c-'A'+10;return -1;}
static WCHAR latest[32],stageFile[MAXPATH],helperFile[MAXPATH],exeFile[MAXPATH];
static int update_available;
static int http_download(LPCWSTR path,LPCWSTR destination,const BYTE expected[32]){
 Http h;HANDLE f=(HANDLE)-1,alg=NULL,hash=NULL;BYTE *buf=NULL,actual[32];DWORD got=0,n=0;U64 size=0;int ok=0;
 if(!http_open(&h,W("github.com"),path))goto end;
 if(BCryptOpenAlgorithmProvider(&alg,W("SHA256"),NULL,0)<0||BCryptCreateHash(alg,&hash,NULL,0,NULL,0,0)<0)goto end;
 f=CreateFileW(destination,0x40000000,0,NULL,2,0x80,NULL);if(f==(HANDLE)-1)goto end;buf=alloc(65536);if(!buf)goto end;
 for(;;){if(!WinHttpReadData(h.request,buf,65536,&got))goto end;if(!got)break;size+=got;if(size>64ULL*1024*1024)goto end;
 if(!WriteFile(f,buf,got,&n,NULL)||n!=got||BCryptHashData(hash,buf,got,0)<0)goto end;}
 if(size<1024||BCryptFinishHash(hash,actual,32,0)<0)goto end;
 for(int i=0;i<32;i++)if(actual[i]!=expected[i])goto end;
 ok=1;
 end:if(f!=(HANDLE)-1)CloseHandle(f);if(hash)BCryptDestroyHash(hash);if(alg)BCryptCloseAlgorithmProvider(alg,0);freep(buf);http_close(&h);if(!ok)DeleteFileW(destination);return ok;
}
static void temp_name(WCHAR*dst,LPCWSTR suffix){
 dst[0]=0;if(!GetTempPathW(MAXPATH,dst))return;wcat(dst,W("ZeusRecorder-"),MAXPATH);num(dst,GetCurrentProcessId(),1,MAXPATH);wcat(dst,suffix,MAXPATH);
}
static DWORD check_worker(void*manual){
 WCHAR path[256]=W("/repos/") REPO W("/releases/latest");
 char *json=alloc(128*1024);DWORD code=0;update_available=0;latest[0]=0;
 if(!net_init()||!json){wcopy(updStatus,W("Não foi possível verificar atualizações."),ARR(updStatus));goto end;}
 if(!http_text(W("api.github.com"),path,json,128*1024,&code)){wcopy(updStatus,code==404?W("Ainda não há uma versão pública no GitHub."):W("Não foi possível consultar o GitHub. Verifique a conexão."),ARR(updStatus));goto end;}
 if(!tag_from_json(json,latest)){wcopy(updStatus,W("O GitHub não retornou uma versão válida."),ARR(updStatus));goto end;}
 update_available=newer(latest,VERSION);if(update_available){wcopy(updStatus,W("Nova versão disponível: "),ARR(updStatus));wcat(updStatus,latest,ARR(updStatus));}
 else wcopy(updStatus,W("O ZeusRecorder está atualizado."),ARR(updStatus));
 end:freep(json);PostMessageW(mainwin,MSG_UPDATE,(WPARAM)(manual!=NULL),0);return 0;
}
static DWORD download_worker(void*unused){
 WCHAR path[256]=W("/") REPO W("/releases/download/");wcat(path,latest,ARR(path));wcat(path,W("/ZeusRecorder.exe"),ARR(path));
 WCHAR checksum[280];wcopy(checksum,path,ARR(checksum));wcat(checksum,W(".sha256"),ARR(checksum));char data[512];BYTE expected[32];int ok=0;
 if(!http_text(W("github.com"),checksum,data,sizeof(data),NULL))goto end;
 for(int i=0;i<32;i++){int a=hexdigit(data[2*i]),b=hexdigit(data[2*i+1]);if(a<0||b<0)goto end;expected[i]=(BYTE)(a*16+b);}
 temp_name(stageFile,W("-download.exe"));if(!stageFile[0])goto end;
 if(!http_download(path,stageFile,expected))goto end;
 ok=1;
 end:if(!ok)wcopy(updStatus,W("Download não concluído ou SHA-256 inválido. A versão atual foi mantida."),ARR(updStatus));
 PostMessageW(mainwin,MSG_UPDATE_DONE,ok,0);return 0;
}
static int launch(LPCWSTR app,WCHAR*args){
 STARTUPINFO si;PROCESSINFO pi;memset(&si,0,sizeof(si));memset(&pi,0,sizeof(pi));si.cb=sizeof(si);
 BOOL ok=CreateProcessW(app,args,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi);if(ok){CloseHandle(pi.thread);CloseHandle(pi.process);}return ok;
}
static void quote_arg(WCHAR*dst,LPCWSTR s,UINT cap){wcat(dst,W(" \""),cap);wcat(dst,s,cap);wcat(dst,W("\""),cap);}
static int apply_update(void){
 temp_name(helperFile,W("-updater.exe"));if(!GetModuleFileNameW(NULL,exeFile,MAXPATH)||!CopyFileW(exeFile,helperFile,FALSE))return 0;
 WCHAR*cmd=alloc(4096*sizeof(WCHAR));if(!cmd)return 0;
 wcopy(cmd,W("\""),4096);wcat(cmd,helperFile,4096);wcat(cmd,W("\" --apply-update"),4096);quote_arg(cmd,exeFile,4096);quote_arg(cmd,stageFile,4096);wcat(cmd,W(" "),4096);num(cmd,GetCurrentProcessId(),1,4096);
 int ok=launch(helperFile,cmd);freep(cmd);return ok;
}
static int updater_mode(void){
 int argc=0;WCHAR**argv=CommandLineToArgvW(GetCommandLineW(),&argc);if(!argv)return 0;
 if(argc!=5||!weq(argv[1],W("--apply-update"))){LocalFree(argv);return 0;}
 DWORD pid=0;for(WCHAR*s=argv[4];*s>='0'&&*s<='9';s++)pid=pid*10+*s-'0';
 HANDLE p=OpenProcess(0x00100000,FALSE,pid);if(p){WaitForSingleObject(p,60000);CloseHandle(p);}
 int ok=0;for(int i=0;i<30;i++){if(MoveFileExW(argv[3],argv[2],1|2|8)){ok=1;break;}Sleep(200);}
 if(ok){launch(argv[2],NULL);MessageBoxW(NULL,W("ZeusRecorder atualizado com sucesso!"),W("ZeusRecorder"),0x40);}
 else{MessageBoxW(NULL,W("Não foi possível substituir o executável. Feche o programa e confira as permissões da pasta."),W("ZeusRecorder"),0x30);launch(argv[2],NULL);}
 LocalFree(argv);return 1;
}
#define WS_CHILD 0x40000000U
#define WS_VISIBLE 0x10000000U
#define WS_TABSTOP 0x10000U
#define WM_CREATE 1
#define WM_DESTROY 2
#define WM_ACTIVATE 6
#define WM_DISPLAYCHANGE 0x7e
#define WM_KEYDOWN 0x100
#define WM_MOUSEMOVE 0x200
#define WM_LBUTTONDOWN 0x201
#define WM_LBUTTONUP 0x202
#define WM_RBUTTONDOWN 0x204
#define WM_CAPTURECHANGED 0x215
#define WM_PAINT 0xf
#define WM_CLOSE 0x10
#define WM_COMMAND 0x111
#define WM_TIMER 0x113
#define WM_HOTKEY 0x312
#define WM_CTLCOLORSTATIC 0x138
#define WM_SETFONT 0x30
#define WM_DRAWITEM 0x2b
#define WM_CTLCOLORBTN 0x135
#define BS_OWNERDRAW 0x0bU
#define CB_ADDSTRING 0x143
#define CB_SETCURSEL 0x14e
#define CB_GETCURSEL 0x147
#define BM_GETCHECK 0xf0
#define BM_SETCHECK 0xf1
#define ID_RECORD 100
#define ID_STOP 101
#define ID_OPEN 102
#define ID_UPDATE 103
#define ID_FPS 104
#define ID_RES 105
#define ID_AUDIO 106
#define ID_QUALITY 107
#define ID_HW 108
#define ID_CURSOR 109
#define ID_MIN 110
#define ID_PICK_AREA 111
#define ID_FULL_SCREEN 112
#define RGB(r,g,b) ((DWORD)(r)|((DWORD)(g)<<8)|((DWORD)(b)<<16))
static HWND control(LPCWSTR cls,LPCWSTR txt,DWORD style,int x,int y,int w,int h,int id,HFONT f){
 HWND a=CreateWindowExW(0,cls,txt,WS_CHILD|WS_VISIBLE|style,x,y,w,h,mainwin,(HMENU)(U64)id,instance,NULL);
 if(a&&f)SendMessageW(a,WM_SETFONT,(WPARAM)f,1);return a;
}
static HWND label(LPCWSTR s,int x,int y,int w,int h){return control(W("STATIC"),s,0,x,y,w,h,0,font);}
static HWND combo(int id,int x,int y,int w,const WCHAR**options,int count,int selected){
 HWND a=control(W("COMBOBOX"),W(""),WS_TABSTOP|3|0x00200000U,x,y,w,240,id,font);
 for(int i=0;i<count;i++)SendMessageW(a,CB_ADDSTRING,0,(LPARAM)options[i]);SendMessageW(a,CB_SETCURSEL,selected,0);return a;
}
static HWND check(int id,LPCWSTR s,int x,int y,int w,int set){
 HWND a=control(W("BUTTON"),s,WS_TABSTOP|3,x,y,w,25,id,font);SendMessageW(a,BM_SETCHECK,set,0);return a;
}
static int choice(HWND c){LRESULT x=SendMessageW(c,CB_GETCURSEL,0,0);return x<0?0:(int)x;}
static int checked(HWND c){return SendMessageW(c,BM_GETCHECK,0,0)==1;}
static void controls_busy(int b){
 EnableWindow(fpsSelect,!b);EnableWindow(resSelect,!b&&!selected_area.w);EnableWindow(audioSelect,!b);EnableWindow(qualitySelect,!b);
 EnableWindow(hwCheck,!b);EnableWindow(cursorCheck,!b);EnableWindow(minCheck,!b);EnableWindow(recBtn,!b&&mediaInit&&!downloading);EnableWindow(stopBtn,b);
 EnableWindow(selectAreaBtn,!b&&!downloading&&!picker);EnableWindow(fullScreenBtn,!b&&!downloading&&!picker&&selected_area.w);
 EnableWindow(updateBtn,!b&&!checking);EnableWindow(openBtn,!b&&lastFile[0]);
}
static void update_status(LPCWSTR t){SetWindowTextW(status,t);}
static const WCHAR pickerClass[]=W("ZeusRecorderAreaPicker");
static int pick_w,pick_h,pick_drag,pick_small;
static POINT pick_anchor,pick_end;
static int bound_pos(int value,int max){return value<0?0:value>max?max:value;}
static Area area_from_drag(POINT a,POINT b,int sw,int sh){
 int x=bound_pos(a.x<b.x?a.x:b.x,sw),y=bound_pos(a.y<b.y?a.y:b.y,sh);
 int right=bound_pos(a.x>b.x?a.x:b.x,sw),bottom=bound_pos(a.y>b.y?a.y:b.y,sh);
 int w=(right-x)&~1,h=(bottom-y)&~1;
 return (Area){x,y,w,h,sw,sh};
}
static void area_dimensions(WCHAR*label,UINT cap,Area a){
 num(label,a.w,1,cap);wcat(label,W(" × "),cap);num(label,a.h,1,cap);wcat(label,W(" px"),cap);
}
static void refresh_area(void){
 WCHAR label[128]=W("Captura: tela principal inteira");
 if(selected_area.w){wcopy(label,W("Área selecionada: "),ARR(label));area_dimensions(label,ARR(label),selected_area);}
 SetWindowTextW(areaLabel,label);controls_busy(active);
}
static void close_picker(HWND hwnd){
 if(hwnd!=picker)return;
 picker=NULL;
 if(pick_drag){pick_drag=0;ReleaseCapture();}
 DestroyWindow(hwnd);ShowWindow(mainwin,5);
 refresh_area();
}
static LRESULT area_proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 POINT pt={(short)(lp&0xffff),(short)((lp>>16)&0xffff)};
 switch(msg){
 case WM_PAINT:{
  PAINTSTRUCT ps;HDC dc=BeginPaint(hwnd,&ps);RECT all={0,0,pick_w,pick_h};
  FillRect(dc,&all,headerBrush);
  Area a=area_from_drag(pick_anchor,pick_end,pick_w,pick_h);
  if(pick_drag&&a.w>1&&a.h>1){
   RECT r={a.x,a.y,a.x+a.w,a.y+a.h};FillRect(dc,&r,baseBrush);
   for(int i=0;i<3&&r.right-r.left>2&&r.bottom-r.top>2;i++){FrameRect(dc,&r,greenBrush);r.left++;r.top++;r.right--;r.bottom--;}
  }
  WCHAR note[160]=W("Arraste para selecionar • Esc para cancelar");
  if(pick_small)wcopy(note,W("Selecione uma área de pelo menos 32 × 32 px. Esc cancela."),ARR(note));
  if(pick_drag){wcopy(note,W("Área: "),ARR(note));area_dimensions(note,ARR(note),a);wcat(note,W("  •  Solte para confirmar"),ARR(note));}
  RECT banner={10,10,pick_w<610?pick_w-10:600,46};
  FillRect(dc,&banner,headerBrush);SetBkMode(dc,1);SetTextColor(dc,RGB(255,255,255));SelectObject(dc,font);
  banner.left+=10;DrawTextW(dc,note,-1,&banner,0x24);EndPaint(hwnd,&ps);return 0;
 }
 case WM_LBUTTONDOWN:
  pick_anchor=pick_end=pt;pick_small=0;pick_drag=1;SetCapture(hwnd);InvalidateRect(hwnd,NULL,FALSE);return 0;
 case WM_MOUSEMOVE:
  if(pick_drag){pick_end=pt;InvalidateRect(hwnd,NULL,FALSE);}return 0;
 case WM_LBUTTONUP:
  if(pick_drag){
   Area a=area_from_drag(pick_anchor,pt,pick_w,pick_h);
   pick_drag=0;ReleaseCapture();
   if(a.w>=32&&a.h>=32){selected_area=a;close_picker(hwnd);}
   else{pick_small=1;InvalidateRect(hwnd,NULL,FALSE);}
  }return 0;
 case WM_CAPTURECHANGED:
  if(pick_drag){pick_drag=0;InvalidateRect(hwnd,NULL,FALSE);}return 0;
 case WM_KEYDOWN:if(wp==27){close_picker(hwnd);return 0;}break;
 case WM_ACTIVATE:
  if((wp&0xffff)==0&&hwnd==picker)PostMessageW(hwnd,WM_CLOSE,0,0);
  break;
 case WM_DISPLAYCHANGE:case WM_RBUTTONDOWN:case WM_CLOSE:close_picker(hwnd);return 0;
 }
 return DefWindowProcW(hwnd,msg,wp,lp);
}
static int open_picker(void){
 if(active||downloading||picker)return 0;
 pick_w=GetSystemMetrics(0);pick_h=GetSystemMetrics(1);
 if(pick_w<32||pick_h<32){update_status(W("A tela principal não está disponível."));return 0;}
 pick_drag=pick_small=0;
 /* A tinted, mouse-interactive layer: no temporary screenshots or video. */
 picker=CreateWindowExW(0x00080088U,pickerClass,W("Selecionar área"),0x80000000U,0,0,pick_w,pick_h,NULL,NULL,instance,NULL);
 if(!picker||!SetLayeredWindowAttributes(picker,0,155,2)){
  if(picker)DestroyWindow(picker);picker=NULL;update_status(W("Não foi possível abrir a seleção da área."));return 0;
 }
 ShowWindow(mainwin,0);ShowWindow(picker,5);UpdateWindow(picker);
 return 1;
}
static void full_screen(void){
 if(active||downloading||picker)return;
 memset(&selected_area,0,sizeof(selected_area));refresh_area();
}
static int picker_probe(void){
 if(!open_picker())return 0;
 HWND hwnd=picker;
 // Use the window's real mouse handlers, with a reverse (bottom-right to top-left) drag.
 SendMessageW(hwnd,WM_LBUTTONDOWN,1,(120U<<16)|175U);
 SendMessageW(hwnd,WM_MOUSEMOVE,1,(20U<<16)|25U);
 SendMessageW(hwnd,WM_LBUTTONUP,0,(20U<<16)|25U);
 if(picker||selected_area.x!=25||selected_area.y!=20||selected_area.w!=150||selected_area.h!=100)return 0;
 if(!open_picker())return 0;
 SendMessageW(picker,WM_KEYDOWN,27,0);
 if(picker||selected_area.w!=150)return 0;
 full_screen();return !selected_area.w;
}
static void default_filename(WCHAR*d){
 SYSTEMTIME s;GetLocalTime(&s);wcopy(d,W("ZeusRecorder-"),MAXPATH);num(d,s.year,4,MAXPATH);num(d,s.month,2,MAXPATH);num(d,s.day,2,MAXPATH);wcat(d,W("-"),MAXPATH);num(d,s.hour,2,MAXPATH);num(d,s.minute,2,MAXPATH);num(d,s.second,2,MAXPATH);wcat(d,W(".mp4"),MAXPATH);
}
static int select_output(void){
 config.path[0]=0;default_filename(config.path);WCHAR folder[MAXPATH];folder[0]=0;DWORD n=GetEnvironmentVariableW(W("USERPROFILE"),folder,MAXPATH);if(n&&n<MAXPATH-8)wcat(folder,W("\\Videos"),MAXPATH);else folder[0]=0;
 OPENFILENAME o;memset(&o,0,sizeof(o));o.size=sizeof(o);o.owner=mainwin;o.filter=W("Vídeo MP4 (*.mp4)\0*.mp4\0\0");o.filterIndex=1;o.file=config.path;o.maxFile=MAXPATH;o.initialDir=folder[0]?folder:NULL;o.title=W("Salvar gravação");o.flags=0x80000|0x800|2|4;o.defExt=W("mp4");
 return GetSaveFileNameW(&o);
}
static void start_record(void){
 if(active||downloading||picker||!mediaInit)return;
 int sw=GetSystemMetrics(0),sh=GetSystemMetrics(1);if(sw<2||sh<2){MessageBoxW(mainwin,W("Resolução de tela inválida."),W("ZeusRecorder"),0x30);return;}
 if(selected_area.w&&!screen_matches(selected_area)){update_status(W("A resolução da tela mudou. Selecione a área novamente."));return;}
 config.source=selected_area.w?selected_area:(Area){0,0,sw,sh,sw,sh};
 int targets[]={360,480,720,1080,0};int index=choice(resSelect);int target=targets[index>=0&&index<5?index:1];
 if(selected_area.w){config.w=selected_area.w;config.h=selected_area.h;}
 else{config.h=target&&target<sh?target:sh;config.h&=~1;config.w=((int)((I64)sw*config.h/sh))&~1;}
 if(config.w>3840){config.w=3840;config.h=((int)((I64)config.source.h*config.w/config.source.w))&~1;}
 if(selected_area.w&&config.h>2160){config.h=2160;config.w=((int)((I64)config.source.w*config.h/config.source.h))&~1;}
 if(config.w<2||config.h<2){update_status(W("Selecione uma área maior para gravar."));return;}
 config.fps=choice(fpsSelect)==1?60:30;config.audio=choice(audioSelect);config.hw=checked(hwCheck);config.cursor=checked(cursorCheck);
 int q=choice(qualitySelect);I64 bps=(I64)config.w*config.h*config.fps*(q==0?6:q==1?11:18)/100;
 if(bps<400000)bps=400000;if(bps>24000000)bps=24000000;config.bps=(int)bps;
 if(!select_output())return;
 if(selected_area.w||checked(minCheck))ShowWindow(mainwin,6);
 InterlockedExchange(&stop_request,0);InterlockedExchange(&active,1);controls_busy(1);update_status(W("Preparando gravação..."));SetWindowTextW(metrics,W("00:00  |  Iniciando"));
 HANDLE thread=CreateThread(NULL,0,record_worker,NULL,0,NULL);
 if(thread)CloseHandle(thread);else{InterlockedExchange(&active,0);controls_busy(0);update_status(W("Não foi possível criar a gravação."));}
}
static void stop_record(void){if(!active)return;InterlockedExchange(&stop_request,1);EnableWindow(stopBtn,FALSE);update_status(W("Finalizando o arquivo MP4. Aguarde..."));}
static void show_folder(void){
 if(!lastFile[0])return;WCHAR args[MAXPATH+20]=W("/select,");wcat(args,W("\""),ARR(args));wcat(args,lastFile,ARR(args));wcat(args,W("\""),ARR(args));ShellExecuteW(mainwin,W("open"),W("explorer.exe"),args,NULL,1);
}
static void check_update(int manual){
 if(checking||active)return;
 InterlockedExchange(&checking,1);EnableWindow(updateBtn,FALSE);if(manual)update_status(W("Consultando GitHub..."));
 HANDLE t=CreateThread(NULL,0,check_worker,manual?(void*)1:NULL,0,NULL);if(t)CloseHandle(t);else{InterlockedExchange(&checking,0);EnableWindow(updateBtn,TRUE);}
}
static void download_update(void){
 if(active||checking||!update_available)return;
 WCHAR msg[160]=W("Baixar e instalar a versão ");wcat(msg,latest,ARR(msg));wcat(msg,W(" diretamente do GitHub? O ZeusRecorder será reiniciado."),ARR(msg));
 if(MessageBoxW(mainwin,msg,W("Atualização do ZeusRecorder"),0x24)!=6)return;
 InterlockedExchange(&checking,1);InterlockedExchange(&downloading,1);EnableWindow(updateBtn,FALSE);EnableWindow(recBtn,FALSE);update_status(W("Baixando atualização e conferindo SHA-256..."));
 HANDLE t=CreateThread(NULL,0,download_worker,NULL,0,NULL);if(t)CloseHandle(t);else{InterlockedExchange(&checking,0);InterlockedExchange(&downloading,0);controls_busy(0);}
}
/* Original Zeus banner, indexed pixels in bounded LZ runs. */
static const char hero_art[] =
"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"
"hgEAgdEDhK2EAhkJGIaLiAIaEQmL6Lg=";

#define HERO_W 488
#define HERO_H 98
#define PALETTE_BYTES 192
static int base64_value(char c){
 if(c>='A'&&c<='Z')return c-'A';if(c>='a'&&c<='z')return c-'a'+26;
 if(c>='0'&&c<='9')return c-'0'+52;return c=='+'?62:c=='/'?63:-1;
}
static int unpack_hero(const BYTE *in,UINT size,BYTE *out,UINT cap){
 UINT i=0,n=0;
 while(i<size){
  UINT op=in[i++];
  if(op<128){
   UINT len=op+1;if(len>size-i||len>cap-n)return 0;
   memcpy(out+n,in+i,len);i+=len;n+=len;
  }else{
   if(size-i<2)return 0;
   UINT len=op-125,d=in[i]|((UINT)in[i+1]<<8);i+=2;
   if(!d||d>n||len>cap-n)return 0;
   for(UINT k=0;k<len;k++,n++)out[n]=out[n-d];
  }
 }
 return n==cap;
}
static void load_hero(void){
 BYTE *encoded=alloc(sizeof(hero_art)*3/4);
 BYTE *raw=alloc(PALETTE_BYTES+HERO_W*HERO_H);
 if(!encoded||!raw)goto done;
 UINT acc=0,bits=0,n=0;
 for(UINT i=0;hero_art[i];i++){
  int val=base64_value(hero_art[i]);if(val<0)break;
  acc=(acc<<6)|(UINT)val;bits+=6;
  if(bits>=8){bits-=8;encoded[n++]=(BYTE)(acc>>bits);}
 }
 if(!unpack_hero(encoded,n,raw,PALETTE_BYTES+HERO_W*HERO_H))goto done;
 hero_pixels=alloc(HERO_W*HERO_H*4);
 if(hero_pixels)for(UINT i=0;i<HERO_W*HERO_H;i++){
  UINT j=(raw[PALETTE_BYTES+i]&63)*3;
  hero_pixels[i]=((DWORD)raw[j]<<16)|((DWORD)raw[j+1]<<8)|raw[j+2];
 }
 done:freep(encoded);freep(raw);
}
static void rounded(HDC dc,RECT r,int curve,HBRUSH brush){
 HGDIOBJ prevBrush=SelectObject(dc,brush),prevPen=SelectObject(dc,GetStockObject(8));
 RoundRect(dc,r.left,r.top,r.right,r.bottom,curve,curve);
 SelectObject(dc,prevPen);SelectObject(dc,prevBrush);
}
static void round_window(HWND hwnd){
 HMODULE dwm=LOAD(W("dwmapi.dll"));
 typedef HRESULT (*corner_fn)(HWND,DWORD,const void*,DWORD);
 corner_fn attr=dwm?(corner_fn)GET(dwm,"DwmSetWindowAttribute"):NULL;
 DWORD pref=2;if(attr&&!FAIL(attr(hwnd,33,&pref,sizeof(pref))))return;
 RECT r;if(!GetWindowRect(hwnd,&r))return;
 HANDLE clip=CreateRoundRectRgn(0,0,r.right-r.left+1,r.bottom-r.top+1,22,22);
 if(clip&&!SetWindowRgn(hwnd,clip,TRUE))DeleteObject(clip);
}
typedef struct{UINT type,id,item,action,state;HWND hwnd;HDC dc;RECT rect;U64 data;} BUTTON_DRAW;
static int draw_button(BUTTON_DRAW *item){
 if(!item||item->type!=4)return 0;
 UINT id=item->id,state=item->state;
 if(id!=ID_RECORD&&id!=ID_STOP&&id!=ID_OPEN&&id!=ID_UPDATE&&id!=ID_PICK_AREA&&id!=ID_FULL_SCREEN)return 0;
 HDC dc=item->dc;RECT b=item->rect;
 FillRect(dc,&b,(id==ID_PICK_AREA||id==ID_FULL_SCREEN)?white:baseBrush);
 int off=state&4,pressed=state&1;HBRUSH fill=off?buttonOff:pressed?buttonPressed:buttonBrush;
 int accent=(id==ID_RECORD||id==ID_STOP)&&!off;
 if(accent)fill=id==ID_RECORD?(pressed?recordPressed:recordBrush):(pressed?stopPressed:stopBrush);
 if(!accent&&!off&&!pressed){rounded(dc,b,14,outlineBrush);b.left++;b.top++;b.right--;b.bottom--;}
 rounded(dc,b,13,fill);
 WCHAR line[128];line[0]=0;GetWindowTextW(item->hwnd,line,ARR(line));
 SetBkMode(dc,1);SetTextColor(dc,off?RGB(88,99,122):accent?RGB(255,255,255):RGB(32,40,69));
 HGDIOBJ old=SelectObject(dc,buttonFont);
 if(pressed){b.top++;b.bottom++;}
 DrawTextW(dc,line,-1,&b,0x8825);
 if(state&0x10){b.left+=5;b.right-=5;b.top+=4;b.bottom-=4;DrawFocusRect(dc,&b);}
 SelectObject(dc,old);return 1;
}
static HWND surface_button(LPCWSTR caption,int x,int y,int w,int h,int id){
 return control(W("BUTTON"),caption,WS_TABSTOP|BS_OWNERDRAW,x,y,w,h,id,buttonFont);
}
static void init_controls(void){
 font=CreateFontW(-16,0,0,0,400,0,0,0,1,0,0,5,0,W("Segoe UI"));
 titleFont=CreateFontW(-33,0,0,0,700,0,0,0,1,0,0,5,0,W("Segoe UI"));
 subFont=CreateFontW(-14,0,0,0,400,0,0,0,1,0,0,5,0,W("Segoe UI"));
 metricFont=CreateFontW(-20,0,0,0,600,0,0,0,1,0,0,5,0,W("Segoe UI"));
 tagFont=CreateFontW(-12,0,0,0,700,0,0,0,1,0,0,5,0,W("Segoe UI"));
 buttonFont=CreateFontW(-15,0,0,0,600,0,0,0,1,0,0,5,0,W("Segoe UI"));
 white=CreateSolidBrush(RGB(255,255,255));headerBrush=CreateSolidBrush(RGB(22,30,48));greenBrush=CreateSolidBrush(RGB(21,148,100));baseBrush=CreateSolidBrush(RGB(241,243,250));
 outlineBrush=CreateSolidBrush(RGB(214,221,238));tagBrush=CreateSolidBrush(RGB(235,239,253));
 buttonBrush=CreateSolidBrush(RGB(255,255,255));buttonPressed=CreateSolidBrush(RGB(224,231,251));buttonOff=CreateSolidBrush(RGB(230,234,245));
 recordBrush=CreateSolidBrush(RGB(55,64,145));recordPressed=CreateSolidBrush(RGB(37,44,110));
 stopBrush=CreateSolidBrush(RGB(163,55,78));stopPressed=CreateSolidBrush(RGB(129,38,57));
 load_hero();
 const WCHAR*f[]={W("30 FPS — leve"),W("60 FPS — fluido")};
 const WCHAR*r[]={W("360p — mínimo"),W("480p — econômico"),W("720p — HD"),W("1080p — Full HD"),W("Original da tela")};
 const WCHAR*a[]={W("Sem áudio"),W("Áudio do sistema"),W("Microfone"),W("Sistema + microfone")};
 const WCHAR*q[]={W("Compacta"),W("Equilibrada"),W("Alta")};
 label(W("Taxa de quadros"),32,153,215,22);label(W("Resolução"),268,153,220,22);
 fpsSelect=combo(ID_FPS,32,175,220,f,ARR(f),0);resSelect=combo(ID_RES,268,175,220,r,ARR(r),1);
 label(W("Fonte de áudio"),32,210,220,22);label(W("Qualidade MP4"),268,210,220,22);
 audioSelect=combo(ID_AUDIO,32,232,220,a,ARR(a),1);qualitySelect=combo(ID_QUALITY,268,232,220,q,ARR(q),0);
 hwCheck=check(ID_HW,W("Preferir aceleração por hardware"),32,263,448,1);
 cursorCheck=check(ID_CURSOR,W("Incluir cursor do mouse"),32,286,223,1);
 minCheck=check(ID_MIN,W("Minimizar ao gravar"),268,286,220,1);
 selectAreaBtn=surface_button(W("Selecionar área da tela"),32,316,220,32,ID_PICK_AREA);
 fullScreenBtn=surface_button(W("Tela inteira"),268,316,220,32,ID_FULL_SCREEN);
 areaLabel=control(W("STATIC"),W("Captura: tela principal inteira"),1,30,368,460,19,0,subFont);
 status=control(W("STATIC"),W("Pronto para gravar"),0,32,400,456,37,0,font);
 metrics=control(W("STATIC"),W("00:00  |  Aguardando"),0,32,438,456,22,0,metricFont);
 recBtn=surface_button(W("Gravar  (Ctrl+Shift+F9)"),16,472,238,42,ID_RECORD);
 stopBtn=surface_button(W("Parar"),266,472,238,42,ID_STOP);
 openBtn=surface_button(W("Abrir pasta do vídeo"),16,522,238,34,ID_OPEN);
 updateBtn=surface_button(W("Verificar atualizações"),266,522,238,34,ID_UPDATE);
 creditFooter=control(W("STATIC"),W("Criado por: Adonias Nascimento"),1,16,574,488,18,0,subFont);
 versionFooter=control(W("STATIC"),W("Versão ") VERSION,1,16,592,488,17,0,subFont);
 controls_busy(0);
}
static void paint(HWND hwnd){
 PAINTSTRUCT ps;HDC dc=BeginPaint(hwnd,&ps);RECT b;if(!GetClientRect(hwnd,&b))b=(RECT){0,0,520,615};
 FillRect(dc,&b,baseBrush);
 RECT hero={16,12,504,110};
 if(hero_pixels){
  BMI bm;memset(&bm,0,sizeof(bm));bm.h.size=40;bm.h.width=HERO_W;bm.h.height=-HERO_H;bm.h.planes=1;bm.h.bitcount=32;
  StretchDIBits(dc,hero.left,hero.top,HERO_W,HERO_H,0,0,HERO_W,HERO_H,hero_pixels,&bm,0,0xcc0020);
 }else rounded(dc,hero,32,headerBrush);
 rounded(dc,(RECT){16,121,504,359},22,outlineBrush);
 rounded(dc,(RECT){17,122,503,358},21,white);
 rounded(dc,(RECT){26,362,494,391},19,tagBrush);
 rounded(dc,(RECT){16,394,504,463},22,outlineBrush);
 rounded(dc,(RECT){17,395,503,462},21,white);
 RECT divider={52,565,468,566};FillRect(dc,&divider,outlineBrush);
 SetBkMode(dc,1);SelectObject(dc,tagFont);SetTextColor(dc,RGB(253,213,157));
 RECT eyebrow={34,23,310,43};DrawTextW(dc,W("Z E U S   S T U D I O"),-1,&eyebrow,0);
 SelectObject(dc,titleFont);SetTextColor(dc,RGB(255,253,248));
 RECT title={32,38,315,79};DrawTextW(dc,W("ZeusRecorder"),-1,&title,0);
 SelectObject(dc,subFont);SetTextColor(dc,RGB(214,224,246));
 RECT sub={35,80,318,102};DrawTextW(dc,W("Gravador de tela leve"),-1,&sub,0);
 SelectObject(dc,tagFont);SetTextColor(dc,RGB(60,69,136));
 RECT settings={32,133,320,151};DrawTextW(dc,W("CONFIGURAÇÕES DE CAPTURA"),-1,&settings,0);
 EndPaint(hwnd,&ps);
}
static LRESULT wndproc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 switch(msg){
 case WM_CREATE:mainwin=hwnd;init_controls();SetTimer(hwnd,1,500,NULL);RegisterHotKey(hwnd,1,0x4000|2|4,0x78);return 0;
 case WM_PAINT:paint(hwnd);return 0;
 case WM_DRAWITEM:if(draw_button((BUTTON_DRAW*)lp))return TRUE;break;
 case WM_CTLCOLORBTN:case WM_CTLCOLORSTATIC:{
  HWND child=(HWND)lp;
  if(child==areaLabel){SetBkColor((HDC)wp,RGB(235,239,253));SetTextColor((HDC)wp,RGB(49,59,116));return (LRESULT)tagBrush;}
  if(child==creditFooter||child==versionFooter){SetBkColor((HDC)wp,RGB(241,243,250));SetTextColor((HDC)wp,RGB(71,81,104));return (LRESULT)baseBrush;}
  SetBkColor((HDC)wp,RGB(255,255,255));SetTextColor((HDC)wp,RGB(32,40,69));return (LRESULT)white;
 }
 case WM_COMMAND:switch(wp&0xffff){case ID_RECORD:start_record();break;case ID_STOP:stop_record();break;case ID_OPEN:show_folder();break;case ID_PICK_AREA:open_picker();break;case ID_FULL_SCREEN:full_screen();break;case ID_UPDATE:if(update_available)download_update();else check_update(1);break;}return 0;
 case WM_HOTKEY:if(active)stop_record();else start_record();return 0;
 case WM_TIMER:if(active&&rec_clock){WCHAR s[128]=W("");U64 sec=(GetTickCount64()-rec_clock)/1000;num(s,sec/60,2,ARR(s));wcat(s,W(":"),ARR(s));num(s,sec%60,2,ARR(s));wcat(s,W("  |  "),ARR(s));num(s,real_fps_x10/10,1,ARR(s));wcat(s,W(" FPS  |  "),ARR(s));num(s,frames_dropped,1,ARR(s));wcat(s,W(" perdidos"),ARR(s));SetWindowTextW(metrics,s);}return 0;
 case MSG_RECORDING:rec_clock=GetTickCount64();if(!stop_request)update_status(W("● Gravação em andamento"));return 0;
 case MSG_DONE:InterlockedExchange(&active,0);rec_clock=0;controls_busy(0);ShowWindow(hwnd,9);
 if(record_hr){WCHAR txt[420];wcopy(txt,errorText,ARR(txt));wcat(txt,W("\nCódigo: 0x"),ARR(txt));hexcode(txt,(DWORD)record_hr,ARR(txt));if(wp)wcat(txt,W("\nO arquivo poderá estar incompleto."),ARR(txt));update_status(W("Gravação encerrada com erro."));MessageBoxW(hwnd,txt,W("ZeusRecorder"),0x30);}
 else if(wp){update_status(W("✓ Gravação salva com sucesso!"));}else update_status(W("Gravação cancelada."));if(closing)DestroyWindow(hwnd);return 0;
 case MSG_UPDATE:InterlockedExchange(&checking,0);EnableWindow(updateBtn,!active);if(update_available){SetWindowTextW(updateBtn,W("Atualizar ZeusRecorder"));if(!active)update_status(updStatus);}else if(wp&&!active)update_status(updStatus);
 if(wp&&!active&&!update_available)MessageBoxW(hwnd,updStatus,W("Atualizações"),0x40);return 0;
 case MSG_UPDATE_DONE:InterlockedExchange(&checking,0);InterlockedExchange(&downloading,0);controls_busy(0);if(wp){update_status(W("Instalando atualização..."));if(apply_update()){DestroyWindow(hwnd);return 0;}update_status(W("Não foi possível iniciar o atualizador."));}else{update_status(updStatus);MessageBoxW(hwnd,updStatus,W("Atualização"),0x30);}return 0;
 case WM_CLOSE:if(picker)close_picker(picker);if(active){if(MessageBoxW(hwnd,W("Parar e salvar a gravação antes de fechar?"),W("ZeusRecorder"),0x24)==6){closing=1;stop_record();}return 0;}if(checking){MessageBoxW(hwnd,W("Aguarde a verificação ou o download da atualização."),W("ZeusRecorder"),0x40);return 0;}DestroyWindow(hwnd);return 0;
 case WM_DESTROY:freep(hero_pixels);hero_pixels=NULL;KillTimer(hwnd,1);UnregisterHotKey(hwnd,1);PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(hwnd,msg,wp,lp);
}
void entry(void){
 if(!init_win()){startup_error(missing_api);EXIT(10);}
 if(updater_mode())EXIT(0);
 int argc=0,probe=0;WCHAR **args=CommandLineToArgvW(GetCommandLineW(),&argc);
 if(args){if(argc==2&&weq(args[1],W("--startup-check")))probe=1;LocalFree(args);}
 SetProcessDPIAware();QueryPerformanceFrequency(&freq);
 if(!freq){MessageBoxW(NULL,W("Relógio de alta precisão indisponível."),W("ZeusRecorder"),0x10);EXIT(1);}
 mediaInit=init_media();
 WNDCLASSEX wc;memset(&wc,0,sizeof(wc));wc.cbSize=sizeof(wc);wc.proc=wndproc;wc.instance=instance;wc.cursor=LoadCursorW(NULL,(LPCWSTR)32512);wc.icon=LoadIconW(instance,(LPCWSTR)1);wc.klass=W("ZeusRecorderWindow");
 if(!RegisterClassExW(&wc)){startup_error("RegisterClassExW");EXIT(11);}
 WNDCLASSEX area_wc=wc;area_wc.proc=area_proc;area_wc.cursor=LoadCursorW(NULL,(LPCWSTR)32515);
 area_wc.klass=pickerClass;area_wc.icon=NULL;
 if(!RegisterClassExW(&area_wc)){startup_error("RegisterClassExW / Area");EXIT(11);}
 HWND hwnd=CreateWindowExW(0,wc.klass,W("ZeusRecorder"),0x00ca0000U,0x80000000,0x80000000,536,654,NULL,NULL,instance,NULL);
 if(!hwnd){startup_error("CreateWindowExW");EXIT(12);}
 round_window(hwnd);ShowWindow(hwnd,1);UpdateWindow(hwnd);
 if(!status||!recBtn||!stopBtn||!fpsSelect||!resSelect||!audioSelect||!updateBtn||!creditFooter||!versionFooter||!selectAreaBtn||!fullScreenBtn||!areaLabel){
   startup_error("Falha ao criar controles da janela");EXIT(13);
 }
 if(probe){int ok=hero_pixels&&picker_probe();if(picker)close_picker(picker);DestroyWindow(hwnd);EXIT(ok?0:14);}
 if(!mediaInit){update_status(W("Media Foundation indisponível. Confira o Media Feature Pack."));EnableWindow(recBtn,FALSE);}
 check_update(0);MSG msg;while(GetMessageW(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}EXIT(0);
}

#ifdef _WIN32
int main(void){entry();return 0;}
#endif
