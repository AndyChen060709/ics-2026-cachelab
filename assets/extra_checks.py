import subprocess,random,re,json,tempfile
from pathlib import Path
rng=random.Random(20261211)
def run(args):
 p=subprocess.run(args,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=30)
 if p.returncode:raise RuntimeError((args,p.stdout))
 return p.stdout
# An independent list-order oracle, including b=64 and s+b=64.
configs=[(0,1,64),(1,2,63),(0,3,0),(5,4,59),(0,16,0)]
configs += [(rng.randrange(7),rng.randrange(1,9),rng.randrange(58)) for _ in range(95)]
for s,E,b in configs:
 sets={};expected=[0,0,0];lines=[]
 for _ in range(350):
  op=rng.choice('ILSM');addr=rng.getrandbits(64) if rng.randrange(3)==0 else rng.randrange(1<<16)
  lines.append(f' {op} {addr:x},1\n')
  if op=='I':continue
  group=(addr>>b)&((1<<s)-1);tag=addr>>(s+b);q=sets.setdefault(group,[])
  for repeat in range(2 if op=='M' else 1):
   if tag in q:expected[0]+=1;q.remove(tag)
   else:
    expected[1]+=1
    if len(q)==E:expected[2]+=1;q.pop(0)
   q.append(tag)
 with tempfile.NamedTemporaryFile(mode='w',suffix='.trace') as f:
  f.writelines(lines);f.flush();out=run(['./csim','-s',str(s),'-E',str(E),'-b',str(b),'-t',f.name])
 got=list(map(int,re.search(r'hits:(\d+) misses:(\d+) evictions:(\d+)',out).groups()))
 assert got==expected,(s,E,b,got,expected)
print('Part A independent oracle: 100/100 configurations passed',flush=True)
cases=[]
for idx,E in enumerate([1,2,3,4,5,6,8,12,16]):
 for pidx,policy in enumerate(['LRU','FIFO','RANDOM']):
  for wa in [0,1]:
   for edge in [0,1]:
    b=[3,4,5,6,7][(idx+pidx+wa+edge)%5];s=[1,9][edge]
    cases.append((b,s,E,policy,wa))
for i,c in enumerate(cases):
 out=run(['./test-solver','-q','-c',','.join(map(str,c))])
 match=re.search(r'Answer: b=(\d+) s=(\d+) E=(\d+) (LRU|FIFO|RANDOM) wa=(\d+)',out)
 assert match,out
 bb,ss,ee,pp,ww=match.groups()
 assert (int(bb),int(ss),int(ee),int(ww))==(c[0],c[1],c[2],c[4]) and (c[2]==1 or pp==c[3]),(c,out)
print(f'Bonus explicit boundary configurations: {len(cases)}/{len(cases)} passed',flush=True)
for idtext in ['00000000000','12345678901','99999999999']:
 out=run(['./test-solver','-q','-i',idtext]);v=list(map(int,re.search(r'TEST_SOLVER_RESULTS=(\d+):(\d+):(\d+):(\d+):(\d+):(\d+)',out).groups()))
 assert v==[1,8,8,6,6,8],out
print('Bonus additional practice IDs: 24/24 caches passed',flush=True)
for M,N in [(1,1),(3,5),(17,19),(31,32),(32,31),(64,63),(65,67)]:
 run(['./tracegen','-M',str(M),'-N',str(N),'-F','0'])
 run(['./tracegen-mul','-M',str(M),'-N',str(N),'-F','0'])
print('Additional matrix correctness: 7 transpose + 7 multiply sizes passed',flush=True)
print('All additional checks passed.',flush=True)
