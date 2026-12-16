#!/usr/bin/env python3
"""Build a dependency-free Windows x64 PE from freestanding GCC code."""
import subprocess, struct, pathlib, sys, os, zlib, math
P=pathlib.Path(__file__).resolve().parent
os.chdir(P)
BASE=0x140000000
def pack(fmt,*args): return struct.pack('<'+fmt,*args)
def align(n,a=4096): return (n+a-1)&~(a-1)
def run(*args): subprocess.run(args,check=True)
def png_icon(n):
    # Native icon in the Zeus visual family: dark blue, electric bolt, red REC light.
    def inside(x,y,poly):
        c=False
        for i,(a,b) in enumerate(poly):
            u,v=poly[i-1]
            if (b>y)!=(v>y) and x<(u-a)*(y-b)/(v-b)+a: c=not c
        return c
    poly=[(.55,.10),(.25,.54),(.46,.54),(.39,.90),(.76,.40),(.53,.40)]
    def pixel(x,y):
        # Round square with soft blue radial gradient.
        dx=max(abs(x-.5)-.34,0);dy=max(abs(y-.5)-.34,0)
        if dx*dx+dy*dy>.14*.14:return (0,0,0,0)
        t=max(0,1-((x-.3)**2+(y-.23)**2)**.5)
        col=(int(15+12*t),int(25+25*t),int(45+47*t),255)
        if inside(x,y,poly): col=(255,int(189+52*(1-y)),64,255)
        if (x-.8)**2+(y-.8)**2<.093**2: col=(236,60,77,255)
        if (x-.8)**2+(y-.8)**2<.046**2: col=(255,241,245,255)
        return col
    rows=bytearray()
    for j in range(n):
        rows.append(0)
        for i in range(n):
            samples=[pixel((i+(a+.5)/3)/n,(j+(b+.5)/3)/n) for a in range(3) for b in range(3)]
            rows.extend(sum(s[k] for s in samples)//9 for k in range(4))
    def chunk(typ,buf):return struct.pack('>I',len(buf))+typ+buf+struct.pack('>I',zlib.crc32(typ+buf)&0xffffffff)
    return b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',n,n,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(rows,9))+chunk(b'IEND',b'')
def resources(rva):
    icons={i+1:png_icon(n) for i,n in enumerate((32,48,64,128))}
    group=pack('HHH',0,1,len(icons))
    for (i,data),n in zip(icons.items(),(32,48,64,128)):
        group+=pack('BBBBHHIH',n,n,0,0,1,32,len(data),i)
    manifest=b'<?xml version="1.0" encoding="UTF-8" standalone="yes"?><assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0"><assemblyIdentity version="1.0.0.0" processorArchitecture="amd64" name="ZeusRecorder" type="win32"/><description>ZeusRecorder</description><dependency><dependentAssembly><assemblyIdentity type="win32" name="Microsoft.Windows.Common-Controls" version="6.0.0.0" processorArchitecture="*" publicKeyToken="6595b64144ccf1df" language="*"/></dependentAssembly></dependency><trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="asInvoker" uiAccess="false"/></requestedPrivileges></security></trustInfo><compatibility xmlns="urn:schemas-microsoft-com:compatibility.v1"><application><supportedOS Id="{8e0f7a12-bfb3-4fe8-b9a5-48fd50a15a9a}"/></application></compatibility></assembly>'
    tree={3:{i:{1033:d} for i,d in icons.items()},14:{1:{1033:group}},24:{1:{1033:manifest}}}
    buf=bytearray()
    def directory(t):
        pos=len(buf);buf.extend(pack('IIHHHH',0,0,0,0,0,len(t)));entries=len(buf);buf.extend(bytes(8*len(t)))
        for k,(key,value) in enumerate(sorted(t.items())):
            if isinstance(value,dict): offset=directory(value)|0x80000000
            else:
                offset=len(buf);buf.extend(bytes(16));p=align(len(buf),4);buf.extend(bytes(p-len(buf)));buf.extend(value)
                struct.pack_into('<IIII',buf,offset,rva+p,len(value),0,0)
                buf.extend(bytes(align(len(buf),4)-len(buf)))
            struct.pack_into('<II',buf,entries+k*8,key,offset)
        return pos
    directory(tree);return buf
def main():
    out=pathlib.Path(sys.argv[1] if len(sys.argv)>1 else 'ZeusRecorder.exe')
    build=P/'build'; build.mkdir(exist_ok=True)
    run('gcc','-c','-O3','-Wall','-Wextra','-Wno-unused-parameter','-Wno-misleading-indentation','-Wno-cast-function-type','-mabi=ms','-mno-red-zone','-fshort-wchar','-ffreestanding','-fno-builtin','-fno-stack-protector','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-fPIE','-fno-ident','-fno-jump-tables','-o',str(build/'rec.o'),'recorder.c')
    run('ld','-T','pe.lds','--emit-relocs','-o',str(build/'rec.elf'),str(build/'rec.o'))
    elf=(build/'rec.elf').read_bytes()
    shoff=struct.unpack_from('<Q',elf,40)[0]; shents,num,shstr=struct.unpack_from('<HHH',elf,58)
    sec=[struct.unpack_from('<IIQQQQIIQQ',elf,shoff+i*shents) for i in range(num)]
    st=sec[shstr]; strings=elf[st[4]:st[4]+st[5]]
    def sname(i): return strings[i:strings.index(0,i)].decode()
    names={sname(s[0]):s for s in sec}
    sym=names['.symtab']; st=sec[sym[6]]; ss=elf[st[4]:st[4]+st[5]]
    syms={}
    for i in range(sym[4],sym[4]+sym[5],sym[9]):
        n,info,other,shndx,val,size=struct.unpack_from('<IBBHQQ',elf,i)
        if n: syms[ss[n:ss.index(0,n)].decode()]=val
    sections=[]
    def get(name,flags):
        s=names[name]; data=bytearray(elf[s[4]:s[4]+s[5]])
        sections.append([name.encode(),s[3]-BASE,s[5],data,flags])
    get('.text',0x60000020); get('.rdata',0x40000040); get('.data',0xc0000040)
    iat=syms['bootstrap_iat']-BASE
    da=sections[-1]; io=iat-da[1]; assert 0<=io<=len(da[3])-32
    idr=align(da[1]+da[2]); imp=bytearray(40)
    # IMAGE_IMPORT_DESCRIPTOR, import name table, dll name, import-by-name
    ilt=len(imp); imp.extend(bytes(32))
    dll=len(imp); imp.extend(b'KERNEL32.dll\0')
    for n,name in enumerate([b'LoadLibraryW',b'GetProcAddress',b'ExitProcess']):
        if len(imp)%2: imp.append(0)
        rva=idr+len(imp); imp.extend(b'\0\0'+name+b'\0')
        struct.pack_into('<Q',imp,ilt+n*8,rva)
        struct.pack_into('<Q',da[3],io+n*8,rva)
    struct.pack_into('<IIIII',imp,0,idr+ilt,0,0,idr+dll,iat)
    sections.append([b'.idata',idr,len(imp),imp,0x40000040])
    reloc={}
    for name,s in names.items():
        if s[1]!=4: continue
        for i in range(s[4],s[4]+s[5],s[9]):
            off,info,addend=struct.unpack_from('<QQq',elf,i); typ=info&0xffffffff
            if typ==1:
                r=off-BASE
                assert any(a<=r<a+n for _,a,n,_,_ in sections),(name,off)
                reloc.setdefault(r&~4095,[]).append(0xa000|(r&4095))
            elif typ not in (2,4,9,41,42): raise ValueError((name,typ))
    if not reloc: reloc[0x1000]=[0]
    rel=bytearray()
    for page,entries in sorted(reloc.items()):
        if len(entries)%2: entries.append(0)
        rel.extend(pack('II',page,8+2*len(entries))+pack('H'*len(entries),*entries))
    rs=align(idr+len(imp)); rsrc=resources(rs); sections.append([b'.rsrc',rs,len(rsrc),rsrc,0x40000040])
    rr=align(rs+len(rsrc)); sections.append([b'.reloc',rr,len(rel),rel,0x42000040])
    entry=syms['entry']-BASE
    # DOS header and PE32+ headers
    dos=bytearray(128); dos[:2]=b'MZ'; struct.pack_into('<I',dos,60,128)
    hdr=bytes(dos)+b'PE\0\0'+pack('HHIIIHH',0x8664,len(sections),0,0,0,240,0x0022)
    size_headers=align(len(hdr)+240+40*len(sections),512)
    size_image=align(rr+len(rel))
    size_code=align(sections[0][2],512); size_data=sum(align(x[2],512) for x in sections[1:])
    opt=pack('HBBIIIIIQIIHHHHHHIIIIHHQQQQII',0x20b,1,0,size_code,size_data,0,entry,sections[0][1],BASE,4096,512,6,0,1,0,6,0,0,size_image,size_headers,0,2,0x8160,2*1024*1024,65536,1024*1024,4096,0,16)
    assert len(opt)==112,len(opt)
    dirs=[(0,0)]*16; dirs[1]=(idr,40); dirs[2]=(rs,len(rsrc)); dirs[5]=(rr,len(rel)); dirs[12]=(iat,32)
    hdr+=opt+b''.join(pack('II',*d) for d in dirs)
    off=size_headers; payload=bytearray()
    for name,addr,n,data,flags in sections:
        raw=align(len(data),512)
        hdr+=pack('8sIIIIIIHHI',name,n,addr,raw,off,0,0,0,0,flags)
        payload.extend(data); payload.extend(bytes(raw-len(data))); off+=raw
    out.write_bytes(hdr+bytes(size_headers-len(hdr))+payload)
    print(out, out.stat().st_size,'bytes')
if __name__=='__main__': main()
