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
#define VERSION W("1.0.8")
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
API(HMENU,CreatePopupMenu,void);
API(BOOL,AppendMenuW,HMENU,UINT,U64,LPCWSTR);
API(int,TrackPopupMenu,HMENU,UINT,int,int,int,HWND,const RECT*);
API(BOOL,DestroyMenu,HMENU);
API(LRESULT,CallWindowProcW,WNDPROC,HWND,UINT,WPARAM,LPARAM);
API(I64,SetWindowLongPtrW,HWND,int,I64);
typedef struct { DWORD size,flags;HWND hwnd;DWORD hover; } MOUSETRACK;
API(BOOL,TrackMouseEvent,MOUSETRACK*);
API(BOOL,IsIconic,HWND);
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
API(BOOL,MoveToEx,HDC,int,int,POINT*);
API(BOOL,LineTo,HDC,int,int);
API(DWORD,SetDCPenColor,HDC,DWORD);
API(BOOL,SetViewportOrgEx,HDC,int,int,POINT*);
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
 IMPORT(u,SetProcessDPIAware);IMPORT(u,RegisterClassExW);IMPORT(u,CreateWindowExW);IMPORT(u,DefWindowProcW);IMPORT(u,ShowWindow);IMPORT(u,UpdateWindow);IMPORT(u,GetMessageW);IMPORT(u,TranslateMessage);IMPORT(u,DispatchMessageW);IMPORT(u,PostQuitMessage);IMPORT(u,PostMessageW);IMPORT(u,SendMessageW);IMPORT(u,SetWindowTextW);IMPORT(u,EnableWindow);IMPORT(u,DestroyWindow);IMPORT(u,InvalidateRect);IMPORT(u,SetCapture);IMPORT(u,ReleaseCapture);IMPORT(u,SetLayeredWindowAttributes);IMPORT(u,FrameRect);IMPORT(u,GetClientRect);IMPORT(u,GetWindowRect);IMPORT(u,GetWindowTextW);IMPORT(u,DrawFocusRect);IMPORT(u,SetWindowRgn);IMPORT(u,CreatePopupMenu);IMPORT(u,AppendMenuW);IMPORT(u,TrackPopupMenu);IMPORT(u,DestroyMenu);IMPORT(u,CallWindowProcW);IMPORT(u,SetWindowLongPtrW);IMPORT(u,TrackMouseEvent);IMPORT(u,IsIconic);IMPORT(u,BeginPaint);IMPORT(u,EndPaint);IMPORT(u,FillRect);IMPORT(u,DrawTextW);IMPORT(u,MessageBoxW);IMPORT(u,LoadCursorW);IMPORT(u,LoadIconW);IMPORT(u,SetTimer);IMPORT(u,KillTimer);IMPORT(u,GetSystemMetrics);IMPORT(u,GetDC);IMPORT(u,ReleaseDC);IMPORT(u,GetCursorInfo);IMPORT(u,GetIconInfo);IMPORT(u,DrawIconEx);IMPORT(u,RegisterHotKey);IMPORT(u,UnregisterHotKey);
 IMPORT(g,CreateCompatibleDC);IMPORT(g,DeleteDC);IMPORT(g,CreateDIBSection);IMPORT(g,SelectObject);IMPORT(g,DeleteObject);IMPORT(g,GetStockObject);IMPORT(g,RoundRect);IMPORT(g,MoveToEx);IMPORT(g,LineTo);IMPORT(g,SetDCPenColor);IMPORT(g,SetViewportOrgEx);IMPORT(g,CreateRoundRectRgn);IMPORT(g,StretchDIBits);IMPORT(g,GetObjectW);IMPORT(g,BitBlt);IMPORT(g,StretchBlt);IMPORT(g,SetStretchBltMode);IMPORT(g,GdiFlush);IMPORT(g,CreateFontW);IMPORT(g,CreateSolidBrush);IMPORT(g,SetTextColor);IMPORT(g,SetBkColor);IMPORT(g,SetBkMode);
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
static HWND selectAreaBtn,fullScreenBtn,areaLabel,picker,captionMin,captionClose,hoverCaption;
static WNDPROC originalCaptionButton;
static HWND mainwin,status,metrics,recBtn,stopBtn,updateBtn,openBtn,creditFooter,versionFooter;
static HWND fpsSelect,resSelect,audioSelect,qualitySelect,hwCheck,cursorCheck,minCheck;
static HFONT font,titleFont,subFont,metricFont;
static HBRUSH white,headerBrush,greenBrush,baseBrush,outlineBrush,tagBrush;
static HBRUSH buttonBrush,buttonPressed,buttonOff,recordBrush,recordPressed,stopBrush,stopPressed;
static HBRUSH captionBar,captionHot,captionDown,captionCloseHot,captionCloseDown;
static HFONT tagFont,buttonFont;
static DWORD *hero_pixels;
static volatile LONG active,stop_request,checking,downloading;
static volatile LONG frames_written,frames_dropped;
static volatile LONG real_fps_x10;
static int closing,mediaInit;
static HWND countdownWindow;
static const WCHAR countdownClass[]=W("ZeusRecorderCountdown");
static int countdownPhase,countdownDigit,countdownMinimized,pickingDestination;
static U64 countdownUntil;
static HFONT countdownFont;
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
#define WM_NCCALCSIZE 0x83
#define WM_NCHITTEST 0x84
#define WM_MOUSELEAVE 0x2a3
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
#define ID_CAP_MIN 113
#define ID_CAP_CLOSE 114
#define CAP_H 32
#define COUNT_TIMER 2
#define COUNT_MS 3000
#define COUNT_SETTLE_MS 100
#define COUNT_W 258
#define COUNT_H 144
#define CAP_W 46
#define UI_W 520
#define RGB(r,g,b) ((DWORD)(r)|((DWORD)(g)<<8)|((DWORD)(b)<<16))
static HWND control(LPCWSTR cls,LPCWSTR txt,DWORD style,int x,int y,int w,int h,int id,HFONT f){
 HWND a=CreateWindowExW(0,cls,txt,WS_CHILD|WS_VISIBLE|style,x,y+(id==ID_CAP_MIN||id==ID_CAP_CLOSE?0:CAP_H),w,h,mainwin,(HMENU)(U64)id,instance,NULL);
 if(a&&f)SendMessageW(a,WM_SETFONT,(WPARAM)f,1);return a;
}
static HWND label(LPCWSTR s,int x,int y,int w,int h){return control(W("STATIC"),s,0,x,y,w,h,0,font);}
typedef struct{HWND hwnd;const WCHAR**options;int count,current;} Choice;
static Choice fields[4];
static int toggles[3];
static HWND combo(int id,int x,int y,int w,const WCHAR**options,int count,int selected){
 HWND box=control(W("BUTTON"),options[selected],WS_TABSTOP|BS_OWNERDRAW,x,y,w,30,id,font);
 fields[id-ID_FPS]=(Choice){box,options,count,selected};return box;
}
static HWND check(int id,LPCWSTR caption,int x,int y,int w,int on){
 toggles[id-ID_HW]=on;
 return control(W("BUTTON"),caption,WS_TABSTOP|BS_OWNERDRAW,x,y,w,24,id,font);
}
static int choice(HWND hwnd){
 for(UINT i=0;i<ARR(fields);i++)if(fields[i].hwnd==hwnd)return fields[i].current;
 return 0;
}
static int checked(HWND hwnd){
 if(hwnd==hwCheck)return toggles[0];if(hwnd==cursorCheck)return toggles[1];return toggles[2];
}
static int pick_choice(Choice *f,int index){
 if(index<0||index>=f->count)return 0;
 f->current=index;SetWindowTextW(f->hwnd,f->options[index]);InvalidateRect(f->hwnd,NULL,FALSE);
 return 1;
}
static void choose_value(int id){
 if(active||downloading||picker)return;
 Choice *f=&fields[id-ID_FPS];RECT r;
 if(!f->hwnd||!GetWindowRect(f->hwnd,&r))return;
 HMENU menu=CreatePopupMenu();if(!menu)return;
 for(int i=0;i<f->count;i++)AppendMenuW(menu,i==f->current?8:0,1+i,f->options[i]);
 int n=TrackPopupMenu(menu,0x182,r.left,r.bottom+3,0,mainwin,NULL);
 DestroyMenu(menu);
 if(n>0)pick_choice(f,n-1);
}
static void toggle_value(int id){
 if(active||downloading||picker)return;
 toggles[id-ID_HW]^=1;
 HWND which=id==ID_HW?hwCheck:id==ID_CURSOR?cursorCheck:minCheck;
 InvalidateRect(which,NULL,FALSE);
}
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
   RECT r={a.x,a.y,a.x+a.w,a.y+a.h};FillRect(dc,&r,tagBrush);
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
static void cancel_countdown(int restore);
static void rounded(HDC dc,RECT r,int curve,HBRUSH brush);
static int displayed_count(U64 until,U64 now){
 if(now>=until)return 0;
 U64 sec=(until-now+999)/1000;
 return sec>3?3:(int)sec;
}
static LRESULT countdown_proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 if(msg==WM_PAINT){
  PAINTSTRUCT ps;HDC dc=BeginPaint(hwnd,&ps);RECT frame={0,0,COUNT_W,COUNT_H};
  FillRect(dc,&frame,outlineBrush);
  rounded(dc,(RECT){1,1,COUNT_W-1,COUNT_H-1},20,headerBrush);
  SetBkMode(dc,1);SelectObject(dc,tagFont);SetTextColor(dc,RGB(220,191,141));
  RECT head={5,11,COUNT_W-5,30};
  DrawTextW(dc,W("A GRAVAÇÃO COMEÇA EM"),-1,&head,0x25);
  WCHAR number[2]={(WCHAR)('0'+countdownDigit),0};
  SelectObject(dc,countdownFont);SetTextColor(dc,RGB(249,244,233));
  RECT center={0,31,COUNT_W,104};DrawTextW(dc,number,1,&center,0x25);
  SelectObject(dc,subFont);SetTextColor(dc,RGB(180,193,214));
  RECT foot={0,111,COUNT_W,132};DrawTextW(dc,W("Clique para cancelar · Ctrl+Shift+F9"),-1,&foot,0x25);
  EndPaint(hwnd,&ps);return 0;
 }
 if(msg==WM_LBUTTONUP||msg==WM_CLOSE||msg==WM_DISPLAYCHANGE){cancel_countdown(1);return 0;}
 return DefWindowProcW(hwnd,msg,wp,lp);
}
static int cue_origin(int lo,int span,int screen,int overlay){
 int p=lo+(span-overlay)/2;
 if(screen<overlay)return 0;
 return bound_pos(p,screen-overlay);
}
static int begin_countdown(int minimize){
 Area a=config.source;
 int x=cue_origin(a.x,a.w,a.screen_w,COUNT_W),y=cue_origin(a.y,a.h,a.screen_h,COUNT_H);
 countdownWindow=CreateWindowExW(0x08000088U,countdownClass,W("Contagem antes da gravação"),
   0x80000000U,x,y,COUNT_W,COUNT_H,NULL,NULL,instance,NULL);
 if(!countdownWindow)return 0;
 HANDLE clip=CreateRoundRectRgn(0,0,COUNT_W+1,COUNT_H+1,23,23);
 if(clip&&!SetWindowRgn(countdownWindow,clip,FALSE))DeleteObject(clip);
 if(!SetTimer(mainwin,COUNT_TIMER,31,NULL)){DestroyWindow(countdownWindow);countdownWindow=NULL;return 0;}
 countdownPhase=1;countdownDigit=3;countdownMinimized=minimize&&!IsIconic(mainwin);
 controls_busy(1);SetWindowTextW(stopBtn,W("Cancelar contagem"));update_status(W("Aguardando contagem para gravar…"));
 if(countdownMinimized)ShowWindow(mainwin,6);
 ShowWindow(countdownWindow,4);UpdateWindow(countdownWindow);
 /* Measure three seconds from the displayed cue, not from the Save dialog. */
 countdownUntil=GetTickCount64()+COUNT_MS;
 return 1;
}
static void dismiss_cue(void){
 HWND old=countdownWindow;countdownWindow=NULL;
 if(old){ShowWindow(old,0);DestroyWindow(old);}
}
static void cancel_countdown(int restore){
 if(!countdownPhase)return;
 countdownPhase=0;KillTimer(mainwin,COUNT_TIMER);dismiss_cue();
 controls_busy(0);SetWindowTextW(stopBtn,W("Parar"));update_status(W("Contagem cancelada. Nenhuma gravação foi iniciada."));
 if(restore&&countdownMinimized)ShowWindow(mainwin,9);
 countdownMinimized=0;
}
static void begin_capture_worker(void){
 InterlockedExchange(&stop_request,0);InterlockedExchange(&active,1);controls_busy(1);
 update_status(W("Preparando gravação..."));SetWindowTextW(metrics,W("00:00  |  Iniciando"));
 HANDLE thread=CreateThread(NULL,0,record_worker,NULL,0,NULL);
 if(thread)CloseHandle(thread);else{InterlockedExchange(&active,0);controls_busy(0);ShowWindow(mainwin,9);update_status(W("Não foi possível criar a gravação."));}
}
static void tick_countdown(U64 now){
 if(countdownPhase==1){
  int next=displayed_count(countdownUntil,now);
  if(!next){
   dismiss_cue();
   countdownPhase=2;countdownUntil=GetTickCount64()+COUNT_SETTLE_MS;
  }else if(next!=countdownDigit){countdownDigit=next;InvalidateRect(countdownWindow,NULL,FALSE);}
  return;
 }
 if(countdownPhase==2&&now>=countdownUntil){
  /* The cue has already been destroyed. Let DWM present the clean frame before starting video or audio. */
  HMODULE dwm=LOAD(W("dwmapi.dll"));
  typedef HRESULT (*flush_fn)(void);
  flush_fn flush=dwm?(flush_fn)GET(dwm,"DwmFlush"):NULL;if(flush)flush();
  countdownPhase=0;countdownMinimized=0;KillTimer(mainwin,COUNT_TIMER);SetWindowTextW(stopBtn,W("Parar"));
  begin_capture_worker();
 }
}
static int countdown_probe(void){
 int sw=GetSystemMetrics(0),sh=GetSystemMetrics(1);
 if(sw<COUNT_W||sh<COUNT_H)return 0;
 config.source=(Area){0,0,sw,sh,sw,sh};
 if(displayed_count(3000,0)!=3||displayed_count(3000,1000)!=2||displayed_count(3000,2000)!=1||displayed_count(3000,3000)!=0)return 0;
 if(!begin_countdown(0)||countdownPhase!=1||active||!countdownWindow)return 0;
 U64 until=countdownUntil;
 tick_countdown(until-2000);if(countdownDigit!=2||active)return 0;
 tick_countdown(until-1000);if(countdownDigit!=1||active)return 0;
 tick_countdown(until);if(countdownWindow||countdownPhase!=2||active)return 0;
 tick_countdown(countdownUntil-1);if(active||countdownPhase!=2)return 0;
 cancel_countdown(0);return !countdownPhase&&!countdownWindow&&!active;
}
static void start_record(void){
 if(active||countdownPhase||pickingDestination||downloading||picker||!mediaInit)return;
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
 pickingDestination=1;int accepted=select_output();pickingDestination=0;
 if(!accepted){controls_busy(0);return;}
 if(!begin_countdown(selected_area.w||checked(minCheck))){controls_busy(0);update_status(W("Não foi possível exibir a contagem. A gravação não começou."));}
}
static void stop_record(void){if(countdownPhase){cancel_countdown(1);return;}if(!active)return;InterlockedExchange(&stop_request,1);EnableWindow(stopBtn,FALSE);update_status(W("Finalizando o arquivo MP4. Aguarde..."));}
static void show_folder(void){
 if(!lastFile[0])return;WCHAR args[MAXPATH+20]=W("/select,");wcat(args,W("\""),ARR(args));wcat(args,lastFile,ARR(args));wcat(args,W("\""),ARR(args));ShellExecuteW(mainwin,W("open"),W("explorer.exe"),args,NULL,1);
}
static void check_update(int manual){
 if(checking||active||countdownPhase||pickingDestination)return;
 InterlockedExchange(&checking,1);EnableWindow(updateBtn,FALSE);if(manual)update_status(W("Consultando GitHub..."));
 HANDLE t=CreateThread(NULL,0,check_worker,manual?(void*)1:NULL,0,NULL);if(t)CloseHandle(t);else{InterlockedExchange(&checking,0);EnableWindow(updateBtn,TRUE);}
}
static void download_update(void){
 if(active||countdownPhase||pickingDestination||checking||!update_available)return;
 WCHAR msg[160]=W("Baixar e instalar a versão ");wcat(msg,latest,ARR(msg));wcat(msg,W(" diretamente do GitHub? O ZeusRecorder será reiniciado."),ARR(msg));
 if(MessageBoxW(mainwin,msg,W("Atualização do ZeusRecorder"),0x24)!=6)return;
 InterlockedExchange(&checking,1);InterlockedExchange(&downloading,1);EnableWindow(updateBtn,FALSE);EnableWindow(recBtn,FALSE);update_status(W("Baixando atualização e conferindo SHA-256..."));
 HANDLE t=CreateThread(NULL,0,download_worker,NULL,0,NULL);if(t)CloseHandle(t);else{InterlockedExchange(&checking,0);InterlockedExchange(&downloading,0);controls_busy(0);}
}
/* Original cinematic artwork for the ZeusRecorder banner. */
static const char hero_art[] =
"f8a0oaORfpZ+Z352bn9lTm5jWWFeW1pVUGFNPlxBL0xKSEs7MEJDQz48Ozk2NUEvJTctJzEwLzEnIiwuMSoqKyslIiUoKyImKiEl"
"KSAkKCEjJRsiKSUgHiUdGSAfICAcGx0eIR0bGxohJxkhJxkfJRocIBoaHBkZGxkYGBYdJBUbNCIUGiATGR8VGB0SGCARGB8WFxoT"
"Fx0RFx8QFx4ZFRMWFRUVFRcUFRcTFRoSFBYRFh4QFh8QgQYAbR0RFR0RFBcPFh4PFh0PFR4PFR0PFRwPFBoOFh0OFR4OFR0OFRwO"
"FB4OFB0OFBwOExsNFR0NFB0NFBwNFBsNEx0NExwNExsNExoMFBwMEx0MExwMExsMExoMExkLExsLExoSEhMNEhoMEhwMEhsMgQkA"
"ChkLEhwLEhsLEhoLgQwAGRgKEhoKEhkQERMMERsMERoMERkLERsLERoLgQkAKBgKERsKERoKERkKERcQDw8NDxALEBgLDQ8LCw0J"
"Cw0ICgwGCAoRFR5/hAEAKz5/TU1wcXBwZnB0dWZqdXB1dHB0dHBxcXB1amZwcGdlZmZwcHV1cGZmdHBmgSYADml0dHVqanRncXBw"
"cHBtbYIVAAVmZmFvZmyDCgAdZm1hYWVlYmJcYW9cXWJhWV1dZWFiZmFhWWFhZWZhggEADGJhYVlZWWFmZmVZYViCAwAbYWFhXF9h"
"WVlaWWVcZVpZWWVhWWZiYWVmYmVmWoFUAANmZmVmgXAAA2ZmbGKBCQAEcXVwZnSBEACBfwCBswCBoQCBIQCBIwAOcGZmaWdwb2Fs"
"cHBmZWFigWgAEmVlZm1wZWFiZVlZWVxlYWViXVmBkgArZVhYWGFhYWVhYWJiYmZcXFplXFlZZWVcYWVZZVlZZVxZYGVZYWFgWGVl"
"YVmBMQAOXGFlcGFlZmVlYWFcZW9lgdIASXFxcXFmZWFmcHBiYmZmcHFmZWJmWV1mZnBidXUrLj09MzIvM0JiclVMZ3JfVU1BQUFM"
"VU09KzNMTDJFaHJydnZ5YzhFTT49VFligUQAAmpnYoGMAA1mWlRfYWFnZ2ZtZmJmcIFPAQFmZoFeAAhaZmJhWnBmYmKBjgCBswAA"
"YoUBABFnbm5ucXFmY2NiZmdnZk1NfzyF4AGFAQAATYEgASJmcHRncXRweXVmcHR0cXBwdHF1dXFqdHRvZml1cHBmcXVmZYNYAYJN"
"AQJ1cHWBJAADcHBwZ4PbAQNmZnBtgZgBBGJcZmZlgYAAgQkBA2FmXFyCzgENWF9hXVVZWmJiYWVcZmKBCQANWlpaZmJaYmJdYmJh"
"WWKBEwAAWoHrARdYXGVdYVxmWlRiZl1iYmJZZWZdXV1aYWWC6AEBcHGCZwIBbGGB3AEDcXFwaYHbAYHUAQdmZmZ1cXF1dILrAQNv"
"b2Z0gSEAAWZsgeQBgVQCgSMABXBmWWZvb4HSAQNcYWBlgkECCVxhWWBgXFlgWGCC6AEGcGVmZmVYYoLoAQFcXII4AAFZYYHlAQJU"
"U1mDEAIEWVhhZV2BqQJDZWJhXFlZVFRUVExQU0xMRElBPT08QUNDQ0FBQUNDQEFGSE5IRklATjIUDRMTDhMTExYiJBkXMTEUFxgT"
"ExkTDg0NDA2BFgA7LS0lLS0tJRoRERAVHh4gLDM9TFRMRUxOU1RaWlVFMEVjX2NiYVpfX2JVYmJfYmJfX25yY2NjY2JjZ2dVggEA"
"D19VX2NfX1VVY19jY2Nfbm6BDgAJW1VuX0VFODAtMYrlAQE+Q4S+AQRxcHlxcILTAYEfAwh5eXR1dXVmaXSBGwAAdILIAYI5A4JK"
"AQtmdXBpanF1ZmlqZmyDaQGBWAEHYmZib29iZW+CegICYmVmgnMCBWFZZmVvZYK/AxRaYV1dWllmXWFZYl1aYl1UWWdjWlSB8wEN"
"YlpUWlpiWmJfWmJaZV2BzwKBEgKBBQAGXFxcXF1mcIEOBANmZmxvgfACgokAgVsEAGKEvQOBDwCDjQSDVwQDdWZmb4LGAARmdHBh"
"YYGUAAlmZWZlZmJiZmFlgdABAmZhXIHQAw1wYmFYWFlgWGFhWWBYXIGYAwplWWZtYVxdZWZmYoG+AwJiYmaB4gFVWmFYWVRZYGFZ"
"WFNZWVhgVGFTWVlZWVRZWV9fVExQTFBQSUM9PDoyMjNAMzMzMjs8PEBAMzNAQEBAM0AqExotJRQTDhQiKiQXFiQgFhYXFA4TERMN"
"DQ2B/QECIC0wgeYBMSAaGhoWFRUcFRUhVXVFRVVdWFZMTFRUTWM4RV9VVU1UWlVVW1VfX19iY2Nubl9fY19ugdQBAlVFRYEDAAdf"
"RV9FRUVfX4ErAIHxAYENAIETAAUwJy0nMDCJ6gEAVIEiAYEKAwpqcXB1cWdmdXVxcILkAYIJBQNmcXVngkoBAXVwgU4DBGlwcGZp"
"gtoBBHB1dGlwgkEFA2ZmcGeBDAMLcGxtcGVwZmVvb1pdgQcFAFqBEAEGWllcXVlcZoEJAIEDABJiZ11iY2JiYl1aWmJwXVpiWlph"
"gugBBFpaXVlUg4YEAlViYYERAIHmAwJaYVmCLAIFZWZiZllmgfoFgbsEgXwAAGqBeAABcXGB3wGCYASBbgYZcGVhZmZ1dWJmaWZp"
"aWdmZXRxbHBmYXBsbW+CNgaB5wQGWWJlYWVgWYFaAAJiZWaB6AECUFhggbYBB1hZWFZiWFhigdkDgdcDgXEAAllhYYLEAy1YWVlk"
"YWFcWFNZUVhYWF9aWlhUUVhRUExUWVRMVExMQzwzPT5DPC8yMjMzMzszggEAIDIyOjw8M1olFEUaEQ4REREOExEUEwoFBAcNDhcS"
"EBETFILjAyggLTc/eGs/PzggHiEhHhUQDgsLDQoLDhQmOHJ2VEQlFSBETF9fVV9VWoS8AwJfY2OBrQMAboK8A4HNAQA/gQIAgQEA"
"CEVFPz9VRUVjW4EUAIHtAQg4JyctMDAwJzCGvAUBVHWCFAMKZXBmcG1tdXVndHWBmAcEdXFmdXSBmgUBcHGB5AEAdYEYBQJmZ3CB"
"6AENZW9waXRxaXBwdGFmdWaBAQQCcGZ0gWoDDG1hbXBlZWZsYWVaXGGBXwcBWFmBhweCygMEWmVZWWGBowUIZl1hYltiWl1igQcA"
"gdcDgboFBVliZmdfWoPNBQxhYlVaWlpVWVpdWmFagkIHDmFhYV1lYVllWmVmWmJib4FlAgFtYYHYAQF1cYE/CIH3AQdnZmZmaWZv"
"dIKoBwllb3BwYW1lb29vgrQBgSACAG2BRwABWmWBAQACWmJTg9kGCllZUFZZWVFYUFBQgc8BSlNTVFlTWVhYZWFZXWVmX1hZWWFT"
"WVhQWGBTWVNYZVRYXGFZUVBZWVlYWVFWVFRUUFBOUFBUUFBMSEEzPENJRDMvMi4uMjIvLy8yMoLzAUs8QTNQFC0TCgoMFiAtCwQE"
"AgECAQEAAg0UERUcHBYRCxERFjE4a2trPysWEw4ODQgIBAQDBw0OEQ4NDhEQFB4rMT0aDzFUX2NVX1VbgaAFgwEAA0VfX1+BpQUA"
"X4HQAwNFPz84gQIAAzAwODiBDQAHP0U/ODg4P0WB5wEIJicnJycmISYthLUFBFp1Z3BvgYwDCXBncGZnZ3BnamqB8QQAdYHcAwFx"
"cYHFAQFwZ4LSA4ESBwhwZnRxZmVwdXWBWQEBdHWBEgCDrwcAb4E5BQRlZWVwb4ENA4F3AwFib4H5CANcZWVfgfABAVpagZMHgn8F"
"gasDEGJmXWNmZ2NiZ2diWlpVXV1dgX0GDWJiZ2JhYmNaWlVaWlVfgf4DAFWBBgKBJgIKZllZZWZhWWVwZnSClAUDcGZsZ4GJCQBz"
"gYsECGZxcHRpcHBvcIIlCgBlgmQGD3BwbGZ0ZmVpZmxvZl1ZXV2CZweB4AmCwQgfX1lYYGJhWVBQUFNTVlNTUlJPU1lZU1RhYWxY"
"WGBYVFSCeQcCVFlWgukDR1hUX1RRVFRZU1ZYT1RaVlZWWFNTUFFRTFBUUFZNTEhMRDwzPlFWSUEyLC4sLC4uLzIyMS8vLy8uLy9O"
"GBMNAwcHERolYw0EAYEBABQCAgEEFBESFRwcGggcHRIoPyclJBaB2wEcDQ0MBQMGDRMRFB4oKBUODhMTFBolGhU2Y01VRU2B4AEB"
"W02B2gMAX4GiBYLiAQFFW4HnAQA4gQEAATAwgegBADiC5wECMCYngQ8ABDAwJh8hggEAAyYmLUqB6AEOQ3R1amdpZnBwdGZndWln"
"gbwDCXFqamp1dWp0cHGB6gEAZ4HoBgRwYWx1dIHoCoOmBQBqguUKgVIDB21waWl0ZnBhgSEHDmJmbGVmbW9mZmVdZmZZWoGZAQhi"
"WWBlYGFaYWaDewkCYnBtgb8DDWZjY2ZdY1tmXWNjYmJdgcYFgvwBBFpiZ11fgtMDgakHDGFhWVZUYWJiZV1ZYVqBDAQGXWZlYXBv"
"ZYJSCQBpgf4JgZgAAnBldIFyBAB0geMBEWZqaXBwamZsdHRtZW9wZm1lYoEyCILoC4JVBApcWGFlYW1mZmZZX4GXAxFhYVlTUFBS"
"T1BTWFhWU1ZUX1SCJgAGU0xTWFhZYYEFAAxWUFNUVFNYVk1UWVBZgfcDJlNRUE1QUVRYWE1MUUhQVExQUEhEQ0MyPERRWUxDMy4r"
"KyssLi8uLoIEAEwrKSlkDQYBBQUOFCARBQMKBAEBAggJCAQEEg4LEBUcHhAfNTQhIQ4ODQoHBgcKBwUDAwoRDQwWJzA3JyAaDQ4W"
"HiAVFR8nX0RVTU1UTIHZAYFzCQFVRYG/BYS7AwA/g+MBgdUBAicnJoHtAQ0/OCcnIR8cHiEnMCEcH4IBAAchIR8eQjp/f4IEAwJw"
"cGGBzgGBEgwFcWZwbWdqgRIDgZ0JAXFxgYsJgVUBBWZicGpwbYHnAQFhbIJ4CQJqZnWBFwABanWBjgsPbWZmYW1tYWVlYXRiYWJi"
"XYGuCgJdXFmDdAWBJQUUWllUWm5iYmJtZlpiZmZnZ2NnZ1tbgbgFhOIBJVpUZlpfW2NaWlpfXV9iXWJjWmFhVFhaWlltYllhXVpZ"
"YWZZZWJmgR8NggEAgcADgYoCBXBxZ3Rwb4FEDYKdCQBngpcJAnRmZoE/DQ1wZmVwcGZdZmBaWVhTUYG8AYPIDQNwZlNYgekBEVNY"
"WFNPVlNMU1NWVFBWYFNUVIHUAwhRUFBNU1lZVFyD6AEHUlBLWFZQUFaBbwkPUFBQUVNQUVNRVlFRUUxSTIEBAFBEREFBM0BJUVFQ"
"QzMvLC4rKywsKywrKysrKipQKxQDAAMFBhEUBwEBBQwRCAQCAgQSEhASBAkSEhAUEh0fKCgaHB0ODAwKCgcHBwoTFw4NICWBfwsU"
"JycfEBUcHBweHBItTUxERUxMTU1FgtcDgvABgYMHgagFhMsDAicnJoEsABAhJzA/PzgtIR8cHCYwODAeHoHmAQocHx8hDxJTOj5N"
"dYSlCoHvAQJxcHGB4AGB2wGCkg6EYQsDZmZxZ4JID4MOAABpgTsDAWlqgrgMA29mb2GE9AoBZWKBog4DZWVZWYMIAAFlZIEyA4G1"
"CglaWlpRWllUYm1mgbsDAW1tgW0ABGddYnBngscDgb4DAFqBfQkHWmNbYmJaW2OBQwwAVIHDCQpUWVpaYlliYVlaWoHWB4FTDgBm"
"gYgHA3BmZm+B7QEEaWZwdHGClgmBAwAAdYJrDYKhAIHXDYHCD4LWAAdvYWFZWGBQVIKkDwNcYWJwgZUAIlBQVFhTWFZQU1NTUFBT"
"UEtLUFlNU1hUUVRNTExLTFRZWVlggR0CgdsBEE9LTlNQUFBMSUxQUUxQUVBRgeUBD05QTEtLTElDRElISUFBQEmB8gEFMy8vLisq"
"guMBTyoqKSkiCgUEAAEKBQ0VBQECBw0OFjg1DwkEAgQJDx0PCxweHhwSHBwVFRwcFQsMDQwNDhETDgwTOCAgOCUlJSc5OSgdIR4V"
"FQ8PH1A9RElEgd8BgegBgggAg7AFgZcHCDg4MCcwMCYhHoHoAQUeHyYnODiB8wEIIScnISEeHx8cggEABSEPITE8f4GIB4PlAYO3"
"CgBtgXwHgUYLAnRpcYEuA4WJCYULAoMqAIO+BYNlDYESBwFwZoH2DARibXBmZYHPA4FfEAlhYWRZYVlUU1lhgUMLEFpmYmJubW1i"
"bW1tbmNxbm5jgdsBBmNjcGNaYmeCtwUGY1piY2NxbYHbAwNfWlpVgSIHAGKBfwOBhAOBXQ8DWWVlYoFTCYEPCwBmgb4FAGqChAeB"
"egAAb4EDDIEJDIGTAAJ0aXCBEwIGYWJicHBvZYGzBQFlXIEED4G/AwZZWFlZVGFmgVUAHlhUWGBPVlhQUlBYUlhTUlBPT1BMU1ZT"
"VExNTE1LSFGBGQyBoAsHWVRWUE9PS0+CDwKBkQcCUVFMgtkDgswDEklDTENDSUlJSUFBRElJRDMzLyuB6AGB5gFLKiJQBwEBAQAB"
"BwUUCgIODhEWICYwOCAcCwgEBAsQFR0VHCEoHR0dHhEPDw8IBAoOEQ4ODhMneCYwazA5a3h4eGsoKBwhJx4UCw8gVoPmAYkBAIOX"
"B4TQAwQmHh4cHIG5A4KmBQYcHB4fISYVgUECDBwVEhISFSEPDzgnf02BJAGBhgmCtAGCpwyBcwmCmQ4AcYElAwJ5dWqCFwCBDwKB"
"/QaD1AOB/AGBewsDaWZwb4LoAYEoBYHYCgBlgYEJgooQgiUFAGWBFwAAYoJOCRBtbW1tYmdxbW5fbW1tY2JiZ4HvD4HfAQBmgc8D"
"gdUDAGKCcA0CYlpbgb0FCVlZVV9ZVFRZYVqBeQ8CXFxhghoTAWZhgXMAgj4GgU8GAHWBNAgBZm+DpQKBGxGDigIEYlllbG2CABOB"
"RQ2BHA0AZYGtEQFYWIG6AYGXABNUWVBUWFhQUFJQU1BYU1NNTExOT4G5AwNNTUxTgekBB1BUUVFQTExRgR4CgeMBBE9QU1JMgREA"
"geABAEmDwgULTlBJSURIQUFESEhJgR0RBUZBPDMvLoHLA4HNAxQpMT0DAAEBAQMKChEFCA0UNzA3axSCiwkKAggce3d4fV4oNRKB"
"0QMPEA8QCAgPEh4aFSYtJydreIHlAYHoAQsnKCESHyEhGg8PHHaC6QGF7gEARILkAYN/CRcxODAwJx4eHiAhJiYmISEcHBwfHh4g"
"JieBKwSB5wEODw8PEg8IHB8hLU11cHVngaEKAmlmbYNJFIErAQJ0dHGBxAMEZm1wdWaCjAmBjgmDWwsAdYJGDYF2CQJmZ2mCcg+B"
"HgcBZmWBZgsBZWaBOwMFXVplXVxlgg8NgXwFgcoDAGaBmxMKbm5wbXBuYm1xYm2BJg8CZmdjgQIAgpwHAmNiX4HgAwBaghECAFqB"
"rgUEYmFfWlWB6AGC1AMGXF1mYWZZWYNABIE5CABxgkcGgUYPg0cIgg0AgXANgW4GBXBvXGVvcIHxEoKVAAxkWWBgYWRZWWFYWGFa"
"gRoEAVNYgZoHAlNTUoGnA4ELAANQUExPga8DEUhMTVNQTkxEQ0tQS0lJSUxRVoIeAAJOUFiC2wGBKAABUVGBwQcNUFZQTklGSEFB"
"Q0FBQEGBAhMFQUFGQEAzgbgFPyorKiQkIiQYAgAAAgECCg0UCwsLHDk5MCAOAgICBAQJFSh+ex0LBAgPEhwQCxAoEAkPEg8fKB80"
"Eh03N2treHqBAQAceGs5OTA3HyEoITU1DxISRDFERT1ERUREPjg9PT2F5wEAMYFlCwAxgc8DACCCZAsDJiEcHoHwAQYnJh4SFRwV"
"g+cBBw8JCQ8dHB8tgsUDAGeCrQqBlwMDaWdiZoE8D4LyAQZmbWZ1dWdngbcMAHCBsQcAZ4FSC4KWCYKyCQB1gYMUg/YIAGmB7RUB"
"ZmGBnAeC8g4BXViBoAEGWGBgU1RiXYFrAxpnbWJwcW1ibXBiYm1wbm1mYnBtZ2lmZmNmZmOCiAkDYl9ZWoFADwFfWoHSEYKaCQBU"
"gTwFAllZU4HOAwdmZmJaZW9mZoGnBYN9AIKHAoErEYMBAIEXDgNmb3BtgV8GAGWBbAuB6RCCCgCBNBcOZVlYYGFgWVlQWVRZYlRR"
"gcEFgcEBgcQBClNTUlNQU1RNU1BLgagDAFOB3QMcRENBQ0NISEtIQ0tJUFhTWE9QUFNWVlhQU1BMU1SBMg9AUE5OSU5IQkFBM0FA"
"QEFBQDNBQUZGM0EzMzMvLi4rLiopIxsTCwIAAQMFBQwOFQsQECg3engmDQ4QKHx+fHg/CwSC8gEeCAkVEhASHxwSHBUfNDQdNDR3"
"eHp8fH19fXx8fHx4OYEBABI3KB02KB0PGkAxMTNEPUREPTgxgQEAgbQFAj84MYFMDQU4MCYhISaDEhEVIR4eJicnMCcnHBUVFRIS"
"EA8PCwkBAoHbAwEfKIVjBwVmdHBxcGeBaAsCdXFxgbAKgxMYAGaByQUAdIHXCgBqgjwDgYYSglYNCHBwcHRpbXB0dILtCAFsYYRI"
"FgNcWWFggccDBmFYYVlTU1iB0QMAXYGBBwVtX19mcG6BgAcAboHABQFwbYFeAgV1cWJwZ1uBgQkNWmJaWWJaVGJiX1pjX1SDxAUD"
"WWFZVoKvCwFcWYGHFIG1BYLQAYLRD4H1FARwcGZqcIGHF4HUFIHBDwBmgkMPgeEBAWJwgqoWAGKChQkGZmVgWGFgYYHyEoE7Aglf"
"VFNYVFhZVFNYgugBC0tSWFRUVFNNT09MTIEoDQlQS0xOQzxDSEhMgekBB0NTWFBWWVhPgQwCgdADAk1TTIHPAwBLgsgWAkhGRoHc"
"AYIBAAU8QDM8OzOCWg0eKiopIiMTFQcBBQYHDREREQsSEiFreHg/MCc3OTkwE4EREYEwEQ4AAQQLCxIdHR8oHx80Xl6B6gEge354"
"NH56PzgtKjh4enh4OTY2KB0hKBIPEh8vMTE4Pj04gucBgs0DBD44OC0wgY0JBiEmJiUmLS2BwgUDJiEmIYGqB4F8GwASgc0DCgsJ"
"AgILEhUcHyEogboYgXoHgZ0agdwDAGmBlAcEdWJmcWeBNwGBFQAEZmZ1amaC8AEBcXSBZAEAeYUnBQN1dXRwgkkPAGaBPAeBmgcB"
"WVOBLAWChA6BiwMHUVlVWl1dZmKCvwMGbWJicHFubYHpCQJmbWOB9AEEZ3FxYnGBSQ2BLg8BYlSBWgsFYlpfYlpfghgTAllaVYKQ"
"EoHzFABmgYwWAGyCPgsBZnWBzw8BdGqBKg+BQhuBVxsEZmVwb2+CChMDam9sYoGPFwBvgd4WAF2CSRkFZVxlYWBcgbsUAVFUgYEC"
"AFmCLg0DU1BWWIEBAAtQT0hTU19fU1NLUFOCUw0XUFBLS0hBPkNDQ0tDQ0hAPFNQUVlZVFFZgasFElBTTUxQS09ITkhCSEM8QUZB"
"RkaB0RYGLy8zLzMzOoIKE4KgBwkpJCkpFDQFAQYMgfEUJgwFAwcVFxYXGSA4OTAmFgoFAwYKEQwLCAgPXnt7d2ted3h3NDQ0XoIF"
"ABxeNB0QJy0aFhMTExcgMHh4NygdHSEPEA8PHEUxMYHlAQMtLS0thOsBg/ABBycgJicmJy0xgdkDASAehOMBgQQABxIPEBASCQgd"
"g+cBADCBLgGBzAEAdIFAEoTHCILJFgd1anBndHV1Z4FpDYHWBQBxgY4JgWoUgd4BgjIAgaoHgj4YBGZZZmZhgVEaBllZX2FZYVyB"
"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";

#define HERO_W 488
#define HERO_H 98
#define PALETTE_BYTES 384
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
  UINT j=(raw[PALETTE_BYTES+i]&127)*3;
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
 DWORD pref=2;BOOL dark=TRUE;
 if(attr){
  if(FAIL(attr(hwnd,20,&dark,sizeof(dark))))attr(hwnd,19,&dark,sizeof(dark));
  if(!FAIL(attr(hwnd,33,&pref,sizeof(pref))))return;
 }
 RECT r;if(!GetWindowRect(hwnd,&r))return;
 HANDLE clip=CreateRoundRectRgn(0,0,r.right-r.left+1,r.bottom-r.top+1,22,22);
 if(clip&&!SetWindowRgn(hwnd,clip,TRUE))DeleteObject(clip);
}
typedef struct{UINT type,id,item,action,state;HWND hwnd;HDC dc;RECT rect;U64 data;} BUTTON_DRAW;
static LRESULT caption_control_proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 if(msg==WM_MOUSEMOVE&&hoverCaption!=hwnd){
  HWND old=hoverCaption;hoverCaption=hwnd;
  if(old)InvalidateRect(old,NULL,FALSE);
  MOUSETRACK tracker={sizeof(tracker),2,hwnd,0};TrackMouseEvent(&tracker);
  InvalidateRect(hwnd,NULL,FALSE);
 }else if(msg==WM_MOUSELEAVE&&hoverCaption==hwnd){
  hoverCaption=NULL;InvalidateRect(hwnd,NULL,FALSE);
 }
 return CallWindowProcW(originalCaptionButton,hwnd,msg,wp,lp);
}
static void caption_buttons(void){
 captionMin=control(W("BUTTON"),W("Minimizar"),WS_TABSTOP|BS_OWNERDRAW,UI_W-CAP_W*2,0,CAP_W,CAP_H,ID_CAP_MIN,buttonFont);
 captionClose=control(W("BUTTON"),W("Fechar"),WS_TABSTOP|BS_OWNERDRAW,UI_W-CAP_W,0,CAP_W,CAP_H,ID_CAP_CLOSE,buttonFont);
 if(captionMin){
  originalCaptionButton=(WNDPROC)SetWindowLongPtrW(captionMin,-4,(I64)caption_control_proc);
  if(originalCaptionButton&&captionClose)SetWindowLongPtrW(captionClose,-4,(I64)caption_control_proc);
 }
}
static int draw_caption_button(BUTTON_DRAW *i){
 int close=i->id==ID_CAP_CLOSE,hot=hoverCaption==i->hwnd,down=(i->state&1)!=0;
 RECT r=i->rect;
 FillRect(i->dc,&r,close?(down?captionCloseDown:hot?captionCloseHot:captionBar):(down?captionDown:hot?captionHot:captionBar));
 HGDIOBJ pen=SelectObject(i->dc,GetStockObject(19));
 SetDCPenColor(i->dc,RGB(235,240,249));
 int x=(r.right+r.left)/2,y=(r.bottom+r.top)/2;
 if(close){
  MoveToEx(i->dc,x-4,y-4,NULL);LineTo(i->dc,x+6,y+6);
  MoveToEx(i->dc,x-4,y+5,NULL);LineTo(i->dc,x+6,y-5);
 }else{
  MoveToEx(i->dc,x-5,y+3,NULL);LineTo(i->dc,x+5,y+3);
 }
 SelectObject(i->dc,pen);
 if(i->state&0x10){r.left+=3;r.right-=3;r.top+=3;r.bottom-=3;DrawFocusRect(i->dc,&r);}
 return 1;
}
static int draw_button(BUTTON_DRAW *item){
 if(!item||item->type!=4)return 0;
 UINT id=item->id,state=item->state;HDC dc=item->dc;RECT r=item->rect;
 if(id==ID_CAP_MIN||id==ID_CAP_CLOSE)return draw_caption_button(item);
 if(id<ID_RECORD||id>ID_FULL_SCREEN)return 0;
 int field=id>=ID_FPS&&id<=ID_QUALITY;
 int toggle=id>=ID_HW&&id<=ID_MIN;
 int inside=field||toggle||id==ID_PICK_AREA||id==ID_FULL_SCREEN;
 int off=state&4,down=state&1,focus=state&0x10;
 FillRect(dc,&r,inside?white:baseBrush);
 WCHAR line[128];line[0]=0;GetWindowTextW(item->hwnd,line,ARR(line));
 if(inside){
  SetTextColor(dc,off?RGB(120,132,151):RGB(226,233,244));
  if(toggle){
   int enabled=toggles[id-ID_HW];
   int y=(r.bottom-r.top-14)/2+r.top;
   RECT track={r.left,y,r.left+25,y+14};rounded(dc,track,14,enabled&&!off?recordBrush:outlineBrush);
   int x=r.left+(enabled?13:3);
   rounded(dc,(RECT){x,y+3,x+8,y+11},8,enabled&&!off?baseBrush:tagBrush);
   r.left+=34;
  }else{
   rounded(dc,r,12,outlineBrush);
   r.left++;r.top++;r.right--;r.bottom--;
   rounded(dc,r,11,down?buttonPressed:buttonBrush);
   if(field){
    RECT arrow={r.right-28,r.top,r.right-3,r.bottom};
    SetBkMode(dc,1);SelectObject(dc,buttonFont);
    DrawTextW(dc,W("⌄"),-1,&arrow,0x825);
    r.left+=11;r.right-=28;
   }
  }
 }else{
  HBRUSH fill=off?buttonOff:down?buttonPressed:buttonBrush;
  if(!off&&id==ID_RECORD)fill=down?recordPressed:recordBrush;
  if(!off&&id==ID_STOP)fill=down?stopPressed:stopBrush;
  rounded(dc,r,12,fill);
  SetTextColor(dc,off?RGB(118,129,148):id==ID_RECORD?RGB(24,23,24):RGB(237,242,251));
 }
 SetBkMode(dc,1);
 HGDIOBJ old=SelectObject(dc,field||toggle?font:buttonFont);
 DrawTextW(dc,line,-1,&r,(field||toggle)?0x8824:0x8825);
 if(focus){RECT f=item->rect;f.left+=3;f.right-=3;f.top+=3;f.bottom-=3;DrawFocusRect(dc,&f);}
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
 countdownFont=CreateFontW(-65,0,0,0,700,0,0,0,1,0,0,5,0,W("Segoe UI"));
 tagFont=CreateFontW(-12,0,0,0,700,0,0,0,1,0,0,5,0,W("Segoe UI"));
 buttonFont=CreateFontW(-15,0,0,0,600,0,0,0,1,0,0,5,0,W("Segoe UI"));
 white=CreateSolidBrush(RGB(25,32,44));headerBrush=CreateSolidBrush(RGB(22,30,48));greenBrush=CreateSolidBrush(RGB(21,148,100));baseBrush=CreateSolidBrush(RGB(17,21,30));
 outlineBrush=CreateSolidBrush(RGB(55,66,86));tagBrush=CreateSolidBrush(RGB(35,45,61));
 buttonBrush=CreateSolidBrush(RGB(35,44,60));buttonPressed=CreateSolidBrush(RGB(48,60,82));buttonOff=CreateSolidBrush(RGB(26,33,46));
 recordBrush=CreateSolidBrush(RGB(230,194,134));recordPressed=CreateSolidBrush(RGB(206,167,109));
 stopBrush=CreateSolidBrush(RGB(148,49,67));stopPressed=CreateSolidBrush(RGB(114,40,57));
 captionBar=CreateSolidBrush(RGB(24,29,39));
 captionHot=CreateSolidBrush(RGB(46,53,66));captionDown=CreateSolidBrush(RGB(56,64,80));
 captionCloseHot=CreateSolidBrush(RGB(232,17,35));captionCloseDown=CreateSolidBrush(RGB(187,16,30));
 caption_buttons();load_hero();
 static const WCHAR*f[]={W("30 FPS — leve"),W("60 FPS — fluido")};
 static const WCHAR*r[]={W("360p — mínimo"),W("480p — econômico"),W("720p — HD"),W("1080p — Full HD"),W("Original da tela")};
 static const WCHAR*a[]={W("Sem áudio"),W("Áudio do sistema"),W("Microfone"),W("Sistema + microfone")};
 static const WCHAR*q[]={W("Compacta"),W("Equilibrada"),W("Alta")};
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
 RECT caption={0,0,b.right,CAP_H};FillRect(dc,&caption,captionBar);
 HICON mark=LoadIconW(instance,(LPCWSTR)1);
 if(mark)DrawIconEx(dc,11,8,mark,16,16,0,NULL,3);
 SetBkMode(dc,1);SetTextColor(dc,RGB(213,221,234));SelectObject(dc,subFont);
 RECT capText={35,0,UI_W-CAP_W*2-5,CAP_H};DrawTextW(dc,W("ZeusRecorder"),-1,&capText,0x24);
 SetViewportOrgEx(dc,0,CAP_H,NULL);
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
 SetBkMode(dc,1);SelectObject(dc,tagFont);SetTextColor(dc,RGB(222,191,146));
 RECT eyebrow={34,23,310,43};DrawTextW(dc,W("Z E U S  /  S T U D I O"),-1,&eyebrow,0);
 SelectObject(dc,titleFont);SetTextColor(dc,RGB(255,253,248));
 RECT title={32,38,315,79};DrawTextW(dc,W("ZeusRecorder"),-1,&title,0);
 SelectObject(dc,subFont);SetTextColor(dc,RGB(172,185,204));
 RECT sub={35,80,318,102};DrawTextW(dc,W("Gravação de tela para Windows"),-1,&sub,0);
 SelectObject(dc,tagFont);SetTextColor(dc,RGB(175,189,211));
 RECT settings={32,133,320,151};DrawTextW(dc,W("CONFIGURAÇÕES DE CAPTURA"),-1,&settings,0);
 SetViewportOrgEx(dc,0,0,NULL);EndPaint(hwnd,&ps);
}
static LRESULT wndproc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 switch(msg){
 case WM_NCCALCSIZE:return 0;
 case WM_NCHITTEST:{
  RECT r;if(!GetWindowRect(hwnd,&r))break;
  int x=(short)(lp&0xffff)-r.left,y=(short)((lp>>16)&0xffff)-r.top;
  if(y>=0&&y<CAP_H&&x>=0&&x<UI_W-CAP_W*2)return 2; /* HTCAPTION */
  return 1; /* HTCLIENT: includes the two real caption button controls. */
 }
 case WM_CREATE:mainwin=hwnd;init_controls();SetTimer(hwnd,1,500,NULL);RegisterHotKey(hwnd,1,0x4000|2|4,0x78);return 0;
 case WM_PAINT:paint(hwnd);return 0;
 case WM_DRAWITEM:if(draw_button((BUTTON_DRAW*)lp))return TRUE;break;
 case WM_CTLCOLORBTN:case WM_CTLCOLORSTATIC:{
  HWND child=(HWND)lp;
  if(child==areaLabel){SetBkColor((HDC)wp,RGB(35,45,61));SetTextColor((HDC)wp,RGB(197,212,235));return (LRESULT)tagBrush;}
  if(child==creditFooter||child==versionFooter){SetBkColor((HDC)wp,RGB(17,21,30));SetTextColor((HDC)wp,RGB(151,165,186));return (LRESULT)baseBrush;}
  SetBkColor((HDC)wp,RGB(25,32,44));SetTextColor((HDC)wp,RGB(228,234,245));return (LRESULT)white;
 }
 case WM_COMMAND:switch(wp&0xffff){
 case ID_CAP_MIN:ShowWindow(hwnd,6);break;
 case ID_CAP_CLOSE:PostMessageW(hwnd,WM_CLOSE,0,0);break;
 case ID_FPS:case ID_RES:case ID_AUDIO:case ID_QUALITY:choose_value(wp&0xffff);break;
 case ID_HW:case ID_CURSOR:case ID_MIN:toggle_value(wp&0xffff);break;
case ID_RECORD:start_record();break;case ID_STOP:stop_record();break;case ID_OPEN:show_folder();break;case ID_PICK_AREA:open_picker();break;case ID_FULL_SCREEN:full_screen();break;case ID_UPDATE:if(update_available)download_update();else check_update(1);break;}return 0;
 case WM_HOTKEY:if(active||countdownPhase)stop_record();else start_record();return 0;
 case WM_KEYDOWN:if(wp==27&&countdownPhase){cancel_countdown(1);return 0;}break;
 case WM_TIMER:if(wp==COUNT_TIMER){tick_countdown(GetTickCount64());return 0;}if(active&&rec_clock){WCHAR s[128]=W("");U64 sec=(GetTickCount64()-rec_clock)/1000;num(s,sec/60,2,ARR(s));wcat(s,W(":"),ARR(s));num(s,sec%60,2,ARR(s));wcat(s,W("  |  "),ARR(s));num(s,real_fps_x10/10,1,ARR(s));wcat(s,W(" FPS  |  "),ARR(s));num(s,frames_dropped,1,ARR(s));wcat(s,W(" perdidos"),ARR(s));SetWindowTextW(metrics,s);}return 0;
 case MSG_RECORDING:rec_clock=GetTickCount64();if(!stop_request)update_status(W("● Gravação em andamento"));return 0;
 case MSG_DONE:InterlockedExchange(&active,0);rec_clock=0;controls_busy(0);ShowWindow(hwnd,9);
 if(record_hr){WCHAR txt[420];wcopy(txt,errorText,ARR(txt));wcat(txt,W("\nCódigo: 0x"),ARR(txt));hexcode(txt,(DWORD)record_hr,ARR(txt));if(wp)wcat(txt,W("\nO arquivo poderá estar incompleto."),ARR(txt));update_status(W("Gravação encerrada com erro."));MessageBoxW(hwnd,txt,W("ZeusRecorder"),0x30);}
 else if(wp){update_status(W("✓ Gravação salva com sucesso!"));}else update_status(W("Gravação cancelada."));if(closing)DestroyWindow(hwnd);return 0;
 case MSG_UPDATE:InterlockedExchange(&checking,0);EnableWindow(updateBtn,!active&&!countdownPhase&&!pickingDestination);if(update_available){SetWindowTextW(updateBtn,W("Atualizar ZeusRecorder"));if(!active&&!countdownPhase&&!pickingDestination)update_status(updStatus);}else if(wp&&!active&&!countdownPhase&&!pickingDestination)update_status(updStatus);
 if(wp&&!active&&!countdownPhase&&!pickingDestination&&!update_available)MessageBoxW(hwnd,updStatus,W("Atualizações"),0x40);return 0;
 case MSG_UPDATE_DONE:InterlockedExchange(&checking,0);InterlockedExchange(&downloading,0);controls_busy(0);if(wp){update_status(W("Instalando atualização..."));if(apply_update()){DestroyWindow(hwnd);return 0;}update_status(W("Não foi possível iniciar o atualizador."));}else{update_status(updStatus);MessageBoxW(hwnd,updStatus,W("Atualização"),0x30);}return 0;
 case WM_CLOSE:if(countdownPhase)cancel_countdown(0);if(picker)close_picker(picker);if(active){if(MessageBoxW(hwnd,W("Parar e salvar a gravação antes de fechar?"),W("ZeusRecorder"),0x24)==6){closing=1;stop_record();}return 0;}if(checking){MessageBoxW(hwnd,W("Aguarde a verificação ou o download da atualização."),W("ZeusRecorder"),0x40);return 0;}DestroyWindow(hwnd);return 0;
 case WM_DESTROY:KillTimer(hwnd,COUNT_TIMER);dismiss_cue();if(countdownFont)DeleteObject(countdownFont);freep(hero_pixels);hero_pixels=NULL;KillTimer(hwnd,1);UnregisterHotKey(hwnd,1);PostQuitMessage(0);return 0;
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
 WNDCLASSEX count_wc=wc;count_wc.proc=countdown_proc;count_wc.klass=countdownClass;count_wc.icon=NULL;
 if(!RegisterClassExW(&count_wc)){startup_error("RegisterClassExW / Countdown");EXIT(11);}
 HWND hwnd=CreateWindowExW(0,wc.klass,W("ZeusRecorder"),0x00ca0000U,0x80000000,0x80000000,UI_W,615+CAP_H,NULL,NULL,instance,NULL);
 if(!hwnd){startup_error("CreateWindowExW");EXIT(12);}
 round_window(hwnd);ShowWindow(hwnd,1);UpdateWindow(hwnd);
 if(!status||!recBtn||!stopBtn||!fpsSelect||!resSelect||!audioSelect||!updateBtn||!creditFooter||!versionFooter||!selectAreaBtn||!fullScreenBtn||!areaLabel||!captionMin||!captionClose){
   startup_error("Falha ao criar controles da janela");EXIT(13);
 }
 if(probe){
 RECT rc;int frameOk=GetClientRect(hwnd,&rc)&&rc.right==UI_W&&rc.bottom==615+CAP_H;
 SendMessageW(hwnd,WM_COMMAND,ID_CAP_MIN,(LPARAM)captionMin);
 frameOk=frameOk&&IsIconic(hwnd);ShowWindow(hwnd,9);
 int ok=frameOk&&hero_pixels&&choice(fpsSelect)==0&&choice(resSelect)==1&&checked(cursorCheck);
 ok=ok&&pick_choice(&fields[ID_RES-ID_FPS],3)&&choice(resSelect)==3;
 ok=ok&&!pick_choice(&fields[ID_RES-ID_FPS],9)&&choice(resSelect)==3;
 pick_choice(&fields[ID_RES-ID_FPS],1);
 SendMessageW(hwnd,WM_COMMAND,ID_CURSOR,(LPARAM)cursorCheck);ok=ok&&!checked(cursorCheck);
 SendMessageW(hwnd,WM_COMMAND,ID_CURSOR,(LPARAM)cursorCheck);ok=ok&&checked(cursorCheck)&&picker_probe()&&countdown_probe();if(picker)close_picker(picker);DestroyWindow(hwnd);EXIT(ok?0:14);}
 if(!mediaInit){update_status(W("Media Foundation indisponível. Confira o Media Feature Pack."));EnableWindow(recBtn,FALSE);}
 check_update(0);MSG msg;while(GetMessageW(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}EXIT(0);
}

#ifdef _WIN32
int main(void){entry();return 0;}
#endif
