# COP_ENGINE_PATCH: COP-ENG-345
# python -B tools/pf_hlod.py path/to/pripyat_full path/to/output.pfhlod
# For the single-sector level format only. Never modify the level or its caches.
import numpy as np, pathlib,struct,collections,mmap,sys,ctypes,zlib
if not __debug__: raise RuntimeError("Run with assertions enabled")
level_root=pathlib.Path(sys.argv[1])
def chunks(buf,off,end):
    while off<end:
        idx,l=struct.unpack_from('<II',buf,off)
        assert idx<0x80000000 and off+8+l<=end
        yield idx,(off+8,off+8+l)
        off+=8+l
    assert off==end
def u32(buf,p):return struct.unpack_from('<I',buf,p)[0]
def read_level(path=level_root/'level'):
    # No portals; only collect whole leaves directly below the only main
    # sector root via pure MT_HIERRARHY links. Reject multiple parents,
    # progressive children, MT_LOD, any unsupported links and shader override.
    with path.open('rb') as f, mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as buf:
        tab=dict(chunks(buf,0,len(buf)))
        assert tab[4][0]==tab[4][1]
        sec=list(chunks(buf,*tab[8])); assert len(sec)==1
        root=u32(buf,dict(chunks(buf,*sec[0][1]))[2][0])
        start,end=tab[2]
        names=buf[start+4:end].split(b'\0')[:-1]
        assert len(names)==u32(buf,start)
        shaders=np.array([x.split(b'/')[0] for x in names])
        dt=np.dtype([('id','<u4'),('type','u1'),('shader','<u2'),('box','<f4',(6,)),('sph','<f4',(4,)),('g','<u4',(6,))])
        geom=np.zeros(root+1,dtype=dt)
        links={}; parent=np.full(root+1,-1,dtype=np.int32)
        candidates=[]
        for ix,(p,q) in chunks(buf,*tab[3]):
            content=dict(chunks(buf,p,q))
            base=content[1][0]
            assert buf[base]==4 and ix<=root
            kind=buf[base+1]
            sh=struct.unpack_from('<H',buf,base+2)[0]
            fields=struct.unpack_from('<10f',buf,base+4)
            geom[ix]=(ix,kind,sh,fields[:6],fields[6:],(0,)*6)
            if 10 in content:
                pos,end=content[10];n=u32(buf,pos)
                assert pos+4+n*4==end and kind in (1,6)
                children=struct.unpack_from('<%dI'%n,buf,pos+4)
                links[ix]=children
                for c in children:
                    assert parent[c]==-1 and c<ix
                    parent[c]=ix
            if kind==0 and set(content).issubset({1,21,22}) and 21 in content and shaders[sh]==b'default':
                geom['g'][ix]=struct.unpack_from('<6I',buf,content[21][0])
                candidates.append(ix)
        assert ix==root
        reachable=np.zeros(root+1,dtype=bool);reachable[root]=True
        for ix in sorted(links,reverse=True):
            if reachable[ix] and geom['type'][ix]==1:
                reachable[list(links[ix])]=True
        plain=geom[candidates]
        return plain[reachable[candidates]], names, dict(root=int(root), reachable_default=int(reachable[candidates].sum()),
            excluded_lod=int((~reachable[candidates]).sum()), kinds={int(k):int(v) for k,v in collections.Counter(geom['type']).items()})
def read_buffers(buf):
    tab=dict(chunks(buf,0,len(buf)))
    start,end=tab[9]
    off=start+4
    vb=[]
    for i in range(u32(buf,start)):
        stride=0
        while True:
            stream,of,t,method,usage,uind=struct.unpack_from('<HHBBBB',buf,off);off+=8
            if stream==255:break
            assert stream==0
            if of==0:assert t==2
            stride=max(stride,of+[4,8,12,16,4,4,4,8,4,4,8,4,8,4,4,4,8][t])
        n=u32(buf,off);off+=4
        vb.append(np.ndarray((n,3),'<f4',buffer=buf,offset=off,strides=(stride,4)))
        off+=n*stride
    assert off==end
    start,end=tab[10]
    off=start+4
    ib=[]
    for i in range(u32(buf,start)):
        n=u32(buf,off);off+=4
        ib.append(np.ndarray((n,),'<u2',buffer=buf,offset=off))
        off+=2*n
    assert off==end
    return vb,ib
def maskable():
    buf=(level_root/'level.pfmask').read_bytes()
    n=u32(buf,8); offset=12; result=collections.defaultdict(set)
    for _ in range(n):
        size=u32(buf,offset+16);offset+=20
        end=offset+size;ngroup=u32(buf,offset);offset+=4
        for g in range(ngroup):
            name,enabled,nface,npart=struct.unpack_from('<32s3I',buf,offset);offset+=44+nface*4
            for part in range(npart):
                fields=struct.unpack_from('<15I',buf,offset);offset+=60+fields[-1]*4
                key=tuple(fields[:7])
                cut=fields[-1]
                for i in struct.unpack_from('<%dI'%cut,buf,offset-cut*4):result[key].add(i+fields[-3]//3)
        assert end==offset
    assert offset==len(buf)
    return result
def generate():
    lib=ctypes.CDLL(str(pathlib.Path(__file__).resolve().parents[1]/'sdk/binaries/x64/meshoptimizer.dll'))
    simplify=lib.meshopt_simplifyWithAttributes
    ptr=ctypes.c_void_p
    size=ctypes.c_size_t
    simplify.restype=size
    simplify.argtypes=[ptr,ptr,size,ptr,size,size,ptr,size,ptr,size,ptr,size,ctypes.c_float,ctypes.c_uint,ptr]
    # Position, packed normal, and shortrange UV/lightmap channels. Attribute
    # weighting and locked borders prevent closing doors, seams and windows.
    weights=np.array([.15]*3+[.05]*2+[.3]*2,dtype=np.float32)
    g,names,_=read_level()
    skip={int(k[0]) for k in maskable()}
    out=bytearray()
    allowed={b'wall',b'briks',b'crete',b'floor',b'roof',b'tile',b'mtl',b'wood',b'stp'}
    total=before=after=0
    with (level_root/'level.geom').open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as b:
        vertices,indices=read_buffers(b)
        for obj in g:
            vi,base,n,ii,start,count=map(int,obj['g'])
            idx=int(obj['id'])
            if idx in skip or count<96 or n<16 or n>65535: continue
            if names[obj['shader']].split(b'/')[-1].split(b'\\')[0] not in allowed: continue
            v=vertices[vi][base:base+n]
            assert len(v)==n and v.strides==(32,4)
            vb=np.ctypeslib.as_array((ctypes.c_ubyte*(32*n)).from_address(v.ctypes.data)).reshape(n,32)
            ib=indices[ii][start:start+count]
            assert len(ib)==count and count%3==0 and ib.max()<n and np.isfinite(v).all()
            src=ib.astype(np.uint32)
            dst=np.empty_like(src)
            attr=np.empty((n,7),dtype=np.float32)
            attr[:,:3]=vb[:,12:15]/255.
            attr[:,3:]=vb[:,24:].view('<i2')/[1024.,1024.,32768.,32768.]
            err=ctypes.c_float()
            # LockBorder | ErrorAbsolute. 0.045 m maximum estimated error.
            kept=simplify(dst.ctypes.data,src.ctypes.data,count,v.ctypes.data,n,32,
                attr.ctypes.data,28,weights.ctypes.data,7,None,3*(count//6),.045,5,ctypes.byref(err))
            if kept<3 or kept>count*.85 or not 0<=err.value<=.04501: continue
            assert kept%3==0 and int(dst[:kept].max())<n
            packed=dst[:kept].astype('<u2').tobytes()
            out.extend(struct.pack('<10I',idx,vi,base,n,ii,start,count,zlib.crc32(vb),zlib.crc32(ib),kept))
            out.extend(packed)
            total+=1
            before+=count//3
            after+=kept//3
    assert total>0 and len(out)<64*1024*1024
    with pathlib.Path(sys.argv[2]).open('xb') as f:
        f.write(struct.pack('<4sII',b'HLD1',total,zlib.crc32(out)))
        f.write(out)
    print(total,before,after,len(out),hex(zlib.crc32(out)))
if __name__=='__main__':generate()
