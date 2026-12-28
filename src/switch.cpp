// Turns the smooth timeline on or off in the running Premiere. Installs nothing; closing Premiere removes everything.
// Built twice: with /DNAV it becomes the second program, which switches the mouse style.
#include "shared.h"
#include <tlhelp32.h>
#include <stdio.h>
#include <wchar.h>
#pragma comment(lib,"user32.lib")
#pragma comment(lib,"version.lib")
#ifdef NAV
#define TITLE L"Mouse Scroll Zoom"
#else
#define TITLE L"Smooth Timeline"
#endif
#define DLL L"mouse_scroll_zoom.dll"
#define INI L"settings.ini"
static int say(const wchar_t*t,UINT i=MB_ICONINFORMATION){MessageBoxW(0,t,TITLE,MB_OK|i|MB_TOPMOST);return 0;}
static Shared*view(DWORD pid){wchar_t n[64];wsprintfW(n,SHNAME,pid);HANDLE h=OpenFileMappingW(FILE_MAP_ALL_ACCESS,0,n);return h?(Shared*)MapViewOfFile(h,FILE_MAP_ALL_ACCESS,0,0,0):0;}
static wchar_t dir[600];static void path(wchar_t*o,const wchar_t*f){wcscpy(o,dir);wcscat(o,f);}
/* settings.ini, next to this program: which gestures are on */
static const struct{const wchar_t*key;LONG bit;}K[]={{L"wheel_zoom",1},{L"click_moves_playhead",2},{L"middle_button_pan",4},{L"split_ruler_in_out",8},{L"monitors",16},{L"effect_controls_frame_step",32}};
static bool alt(){wchar_t m[700];path(m,INI);return GetPrivateProfileIntW(L"navigation",L"mouse_scroll_zoom",1,m)!=0;}
static LONG bits(){if(!alt())return 0;wchar_t m[700];path(m,INI);LONG v=0;for(auto&k:K)if(GetPrivateProfileIntW(L"gestures",k.key,1,m))v|=k.bit;return v;}
static bool save(bool on){wchar_t m[700];path(m,INI);bool r=WritePrivateProfileStringW(L"navigation",L"mouse_scroll_zoom",on?L"1":L"0",m)!=0;
  for(auto&k:K){int v=GetPrivateProfileIntW(L"gestures",k.key,1,m);WritePrivateProfileStringW(L"gestures",k.key,v?L"1":L"0",m);}return r;}
int WINAPI wWinMain(HINSTANCE,HINSTANCE,LPWSTR,int){
  wchar_t self[600];GetModuleFileNameW(0,self,600);wcscpy(dir,self);*(wcsrchr(dir,L'\\')+1)=0;
  DWORD pid=0;HANDLE sn=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);PROCESSENTRY32W e={sizeof e};for(BOOL b=Process32FirstW(sn,&e);b;b=Process32NextW(sn,&e))if(!_wcsicmp(e.szExeFile,L"Adobe Premiere Pro.exe"))pid=e.th32ProcessID;
#ifdef NAV
  bool on=!alt();if(!save(on))return say(L"Could not write settings.ini. Extract the whole folder first, to a place you can write to.",MB_ICONERROR);
  Shared*s=pid?view(pid):0;if(s)s->nav=bits();bool live=s&&s->mode;wchar_t t[500];
  wcscpy(t,on?L"Mouse Scroll Zoom: ON\n\nWheel: zoom at the cursor. Shift: up and down. Ctrl: sideways.\nClick moves the playhead. Middle button drags the timeline.\nUpper half of the ruler: In and Out.":L"Mouse Scroll Zoom: OFF\n\nThe mouse works like in standard Premiere Pro.");
  if(!live)wcscat(t,L"\n\nIt takes effect once Smooth Timeline is on.");return say(t);
#else
  if(!pid)return say(L"Open Premiere Pro and your project first.",MB_ICONWARNING);
  if(Shared*s=view(pid)){if(s->mode==4){s->mode=0;return say(L"Smooth Timeline: OFF");}s->nav=bits();s->mode=4;return say(L"Smooth Timeline: ON");}
  HANDLE p=OpenProcess(PROCESS_CREATE_THREAD|PROCESS_QUERY_INFORMATION|PROCESS_VM_OPERATION|PROCESS_VM_WRITE|PROCESS_VM_READ,0,pid);if(!p)return say(L"No access to Premiere Pro. If it runs as administrator, run this program as administrator too.",MB_ICONERROR);
  wchar_t x[600];DWORD k=600;QueryFullProcessImageNameW(p,0,x,&k);static BYTE vb[8192];VS_FIXEDFILEINFO*f=0;UINT l;GetFileVersionInfoW(x,0,sizeof vb,vb);
  if(!VerQueryValueW(vb,L"\\",(void**)&f,&l)||HIWORD(f->dwFileVersionMS)!=27)return say(L"This only works with Premiere Pro 2027 (version 27). Nothing was changed.",MB_ICONWARNING);
  wchar_t d[700];path(d,DLL);if(GetFileAttributesW(d)==INVALID_FILE_ATTRIBUTES)return say(L"mouse_scroll_zoom.dll is missing. Extract the whole folder and keep the files together.",MB_ICONERROR);
  SIZE_T s=(wcslen(d)+1)*2;void*m=VirtualAllocEx(p,0,s,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);if(!m||!WriteProcessMemory(p,m,d,s,0))return say(L"Could not turn on. Premiere Pro was not changed.",MB_ICONERROR);
  HANDLE t=CreateRemoteThread(p,0,0,(LPTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandleW(L"kernel32"),"LoadLibraryW"),m,0,0);if(t&&WaitForSingleObject(t,15000)==0)VirtualFreeEx(p,m,0,MEM_RELEASE);
  if(Shared*q=view(pid)){save(alt());q->nav=bits();q->mode=4;return say(L"Smooth Timeline: ON\n\nOpen this program again to turn it off.");}
  return say(L"Could not turn on. Premiere Pro was not changed.\n\nIf another version of this mod is already on, restart Premiere Pro first.",MB_ICONERROR);
#endif
}
