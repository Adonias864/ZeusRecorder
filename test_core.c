#include "recorder.c"
int main(void){
 UINT v[3]; WCHAR tag[32];
 if(!version_parse(W("v1.10.2"),v)||v[0]!=1||v[1]!=10||v[2]!=2)return 1;
 if(version_parse(W("v1"),v)||version_parse(W("v1.2.3a"),v)||version_parse(W("v1.2.3.4"),v))return 2;
 if(!newer(W("v1.10.1"),W("1.9.9"))||newer(W("v1.0.0"),W("1.0.0")))return 3;
 if(!tag_from_json("{\"tag_name\": \"v2.1.0\"}",tag)||!weq(tag,W("v2.1.0")))return 4;
 if(tag_from_json("{\"tag_name\":\"../../payload\"}",tag))return 5;
 BYTE pixels[16]={0,0,0,255, 255,255,255,255, 0,0,0,255, 255,255,255,255};
 BYTE out[6]={0};nv12(out,pixels,2,2);if(out[0]!=16||out[1]!=235||out[2]!=16||out[3]!=235||out[4]!=128||out[5]!=128)return 6;
 BYTE red[16]={0,0,255,255,0,0,255,255,0,0,255,255,0,0,255,255};
 nv12(out,red,2,2);if(out[0]!=82||out[4]!=90||out[5]!=240)return 7;
 Mic m;memset(&m,0,sizeof(m));m.bits=16;BYTE sample[2]={0,128};if(readpcm(&m,sample)!=-32768)return 8;
 if(clamp16(50000)!=32767||clamp16(-50000)!=-32768)return 9;
 return 0;
}
