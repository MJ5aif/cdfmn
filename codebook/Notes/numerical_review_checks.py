#!/usr/bin/env python3
"""Reproduce the Numerical guide's original-code and explicitly adapted checks."""
import argparse
import concurrent.futures
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile

COMMIT = 'a5acad6dc854e37164d1c8e22f918052503454d0'
HEADER = '#include <bits/stdc++.h>\nusing namespace std;\nmt19937 rng(20261203);\n'
HELPERS = '''
constexpr int fow(int a, int b, int mod) {
  int r = 1;
  for (; b; b >>= 1, a = 1LL * a * a % mod)
    if (b & 1) r = 1LL * r * a % mod;
  return r;
}
// Teaching specialization: NOT a general primitive-root finder.
constexpr int primitive_root(int p) { return p == 998244353 ? 3 : -1; }
'''
CASES = []


def case(name, source, body, adaptation=None, compile_error=None, runtime_error=None):
    CASES.append(dict(name=name, source=source, body=body, adaptation=adaptation,
                      compile_error=compile_error, runtime_error=runtime_error))


case('FFT signed convolution / empty / singleton / unbalanced', 'fft.cpp', r'''
int main() {
  FFT f;
  assert(f.mul({}, {1}).empty());
  for (int n = 1; n <= 45; n++) for (int m : {1, 2, 7, 33}) {
    vector<int64_t> a(n), b(m), want(n+m-1);
    for (auto &x : a) x = int(rng()%2001)-1000;
    for (auto &x : b) x = int(rng()%2001)-1000;
    for (int i=0;i<n;i++) for(int j=0;j<m;j++) want[i+j]+=a[i]*b[j];
    assert(f.mul(a,b)==want);
  }
  cout << "180 signed products agree with quadratic multiplication";
}
''')
case('FFT complex forward sign and inverse', 'fft.cpp', r'''
int main() {
  FFT f;
  vector<FFT::base> impulse(4); impulse[1].a=1;
  f.fft(impulse);
  assert(abs(impulse[1].b+1)<1e-10);
  for(int n=1;n<=1024;n*=2) {
    vector<FFT::base> a(n);
    for(auto &x:a) x={double(int(rng()%101)-50),double(int(rng()%101)-50)};
    auto original=a; f.fft(a); f.fft(a,true);
    for(int i=0;i<n;i++) {
      assert(abs(a[i].a-original[i].a)<1e-7);
      assert(abs(a[i].b-original[i].b)<1e-7);
    }
  }
  cout << "forward uses negative exponent; inverse restores complex input";
}
''')
case('FFT precision limit reproduced', 'fft.cpp', r'''
int main() {
  FFT f; auto c=f.mul({9007199254740993LL},{1});
  assert(c[0]==9007199254740992LL);
  cout << "2^53+1 times 1 returns 2^53: not exact int64 multiplication";
}
''')
case('NTT unfinished helpers compile failure', 'ntt.cpp', 'int main() {}',
     compile_error='no return statement')
case('NTT completed helpers: products, squares, round trips', 'ntt.cpp', r'''
int main() {
  assert(nt.multiply({}, {1}).empty());
  for(int n=1;n<=70;n++) {
    vector<int>a(n),b(1+rng()%70),want(n+b.size()-1);
    for(auto &x:a)x=rng()%mod;
    for(auto &x:b)x=rng()%mod;
    for(int i=0;i<n;i++)for(int j=0;j<(int)b.size();j++)
      want[i+j]=(want[i+j]+1LL*a[i]*b[j])%mod;
    assert(nt.multiply(a,b)==want);
    vector<int>sq(2*n-1);
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)sq[i+j]=(sq[i+j]+1LL*a[i]*a[j])%mod;
    assert(nt.multiply(a,a)==sq);
  }
  for(int n=1;n<=4096;n*=2) {
    nt.init(n);vector<int>a(n);for(auto &x:a)x=rng()%mod;
    auto b=a;nt.dif(b);nt.dit(b);assert(a==b);
  }
  cout << "140 products plus transform round trips pass after helper completion";
}
''', adaptation='ntt_helpers')
case('NTT rejects unsupported power-of-two length', 'ntt.cpp',
     'int main(){nt.init(1<<24);}', adaptation='ntt_helpers', runtime_error='Assertion')

BITWISE = r'''
int main() {
  for(int n=1;n<=128;n*=2)for(int z=0;z<12;z++) {
    vector<int>a(n),b(n),want(n);
    for(auto &x:a)x=int(rng()%7)-3;
    for(auto &x:b)x=int(rng()%7)-3;
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)want[INDEX]+=a[i]*b[j];
    assert(conv(a,b)==want);
    auto c=a;FST(c,false);FST(c,true);assert(c==a);
  }
  cout << "96 signed convolutions and inverse round trips agree with pair enumeration";
}
'''
for op, index in [('AND','i&j'),('OR','i|j'),('XOR','i^j')]:
    case('FWHT '+op+' convolution', 'fwht.cpp', BITWISE.replace('INDEX', index),
         adaptation=None if op=='AND' else op.lower())
case('FWHT original int overflow', 'fwht.cpp',
     'int main(){volatile int v=50000;auto c=conv({v},{v});cout<<c[0];}', runtime_error='arithmetic trap')

DIVISORS = r'''
int main() {
  for(int n=1;n<=75;n++) {
    vector<int>a(n+1),b(n+1),want(n+1);
    for(int i=1;i<=n;i++){a[i]=int(rng()%7)-3;b[i]=int(rng()%7)-3;}
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++) {
      int k=INDEX;if(k<=n)want[k]+=a[i]*b[j];
    }
    assert(conv(a,b)==want);
    auto c=a;FMT(c,false);FMT(c,true);assert(c==a);
  }
  cout << "75 dense products and inverse round trips agree on indices 1..V";
}
'''
case('GCD convolution original', 'gcd_lcm_convolution.cpp', DIVISORS.replace('INDEX','gcd(i,j)'))
case('LCM convolution selected alternative', 'gcd_lcm_convolution.cpp',
     DIVISORS.replace('INDEX','lcm(i,j)'), adaptation='lcm')
case('GCD index zero is not a supported value', 'gcd_lcm_convolution.cpp', r'''
int main(){auto c=conv({2,0,0},{3,0,0});assert(c[0]==2);
cout<<"c[0] is copied from a, not 6; index zero is a dummy slot";}
''')
case('GCD convolution original int overflow', 'gcd_lcm_convolution.cpp',
     'int main(){volatile int v=50000;auto c=conv({0,v},{0,v});cout<<c[1];}', runtime_error='arithmetic trap')

case('BM missing modular arithmetic dependency', 'berlekamp_messey.cpp', 'int main(){}',
     compile_error='modint')
case('BM and kth term with repository modint', 'berlekamp_messey.cpp', r'''
int main() {
  vector<mint> fib={0,1,1,2,3,5,8,13};auto f=BerlekampMassey(fib);
  assert(f==vector<mint>({1,1}));vector<mint> first={0,1};
  mint x=0,y=1;
  for(int k=0;k<=1000;k++) {assert(LinearRecurrence(first,f,k)==x);mint z=x+y;x=y;y=z;}
  for(int d=1;d<=8;d++)for(int z=0;z<12;z++) {
    vector<mint>tr(d),s(100);
    for(auto &x:tr)x=int(rng()%17)-8;
    for(int i=0;i<d;i++)s[i]=int(rng()%17)-8;
    for(int i=d;i<100;i++)for(int j=0;j<d;j++)s[i]+=tr[j]*s[i-1-j];
    vector<mint>prefix(s.begin(),s.begin()+2*d);auto inferred=BerlekampMassey(prefix);
    vector<mint>init(s.begin(),s.begin()+inferred.size());
    for(int k=0;k<100;k++)assert(LinearRecurrence(init,inferred,k)==s[k]);
  }
  vector<mint>example={0,1,1,3,5,11};
  assert(BerlekampMassey(example)==vector<mint>({1,2}));
  vector<mint>known={1,2};assert(LinearRecurrence(first,known,6)==mint(21));
  vector<mint>zero(8);assert(BerlekampMassey(zero).empty());
  vector<mint>empty;assert(LinearRecurrence(empty,empty,100)==0);
  cout<<"Fibonacci through 1000, 96 generated recurrences with held-out terms, all-zero sequence";
}
''', adaptation='modint')
case('BM empty input bounds failure', 'berlekamp_messey.cpp',
     'int main(){BerlekampMassey({});}', adaptation='modint', runtime_error='Assertion')
case('Linear recurrence LLONG_MAX increment overflow', 'berlekamp_messey.cpp',
     'int main(){vector<mint>s={1},tr={1};volatile long long k=LLONG_MAX;cout<<LinearRecurrence(s,tr,k).v;}',
     adaptation='modint', runtime_error='arithmetic trap')


def adapt(source, name, modint):
    if name is None:
        return source
    if name == 'modint':
        return 'constexpr unsigned mod=998244353;\n'+modint+'\n'+source
    if name == 'ntt_helpers':
        return HELPERS+source[source.index('template<int MOD>'):]
    if name in ('or','xor'):
        old='inv ? pair<int,int>(v - u, u) : pair<int,int>(v, u + v);'
        new={'or':'inv ? pair<int,int>(v, u - v) : pair<int,int>(u + v, u);',
             'xor':'pair<int,int>(u + v, u - v);'}[name]
        assert old in source
        source=source.replace(old,new)
        if name=='xor':
            source=source.replace('// if (inv) for (int& x : a) x /= a.size();',
                                  'if (inv) for (int& x : a) x /= int(a.size());')
        return source
    if name == 'lcm':
        start=source.index('    if (!inv) for')
        end=source.index('\n  }',start)
        return source[:start]+'''    if (!inv) for (int i=1;i<=n/p;i++) a[i*p]+=a[i];
    else for (int i=n/p;i>=1;i--) a[i*p]-=a[i];'''+source[end:]
    raise AssertionError(name)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path(__file__).resolve().parents[2])
    parser.add_argument('--compiler',default=shutil.which('g++-15'))
    parser.add_argument('--output',type=Path,default=Path(__file__).with_name('numerical_review_results.json'))
    args=parser.parse_args()
    assert args.compiler, 'GNU C++17 compiler required; pass --compiler'
    paths=['code_library/numerical/'+c['source'] for c in CASES]+['code_library/templates/mod.cpp']
    sources={p:subprocess.check_output(['git','-C',str(args.repo),'show',COMMIT+':'+p],text=True) for p in sorted(set(paths))}

    def run(c):
        original=sources['code_library/numerical/'+c['source']]
        code=HEADER+adapt(original,c['adaptation'],sources['code_library/templates/mod.cpp'])+'\n'+c['body']
        with tempfile.TemporaryDirectory(prefix='cdfmn-numerical-') as directory:
            p=Path(directory);(p/'check.cpp').write_text(code)
            flags=['-std=c++17','-O1','-D_GLIBCXX_ASSERTIONS','-ftrapv']
            build=subprocess.run([args.compiler,*flags,str(p/'check.cpp'),'-o',str(p/'check')],capture_output=True,text=True,timeout=90)
            if c['compile_error']:
                ok=build.returncode!=0 and c['compile_error'] in build.stderr
                outcome='expected compile failure reproduced'
                detail='\n'.join(x for x in build.stderr.splitlines() if 'error:' in x)[:1500]
            elif build.returncode:
                ok=False;outcome='unexpected compile failure';detail=build.stderr[-3000:]
            else:
                result=subprocess.run([str(p/'check')],capture_output=True,text=True,timeout=30)
                detail=(result.stdout+result.stderr)[-2000:]
                if result.returncode < 0 and c['runtime_error']=='arithmetic trap':
                    detail+='arithmetic trap: process terminated with signal '+str(-result.returncode)
                ok=(result.returncode!=0 and c['runtime_error'] in detail) if c['runtime_error'] else result.returncode==0
                outcome='expected runtime failure reproduced' if c['runtime_error'] else 'check passed'
            return {k:c[k] for k in ('name','source','adaptation')}|dict(ok=ok,outcome=outcome,detail=detail.replace(directory,'<temporary>'))

    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        results=list(pool.map(run,CASES))
    report=dict(source_commit=COMMIT,compiler=subprocess.check_output([args.compiler,'--version'],text=True).splitlines()[0],
                source_sha256={p:hashlib.sha256(v.encode()).hexdigest() for p,v in sources.items()},tests=results)
    args.output.write_text(json.dumps(report,indent=2)+'\n')
    for r in results:
        print(('OK ' if r['ok'] else 'FAIL ')+r['name']+': '+r['outcome'],flush=True)
        if not r['ok']: print(r['detail'],flush=True)
    assert len({c['source'] for c in CASES})==5
    assert all(r['ok'] for r in results), 'Inspect '+str(args.output)
    print(f'{len(results)} expected outcomes across all 5 topics; reproduced failures are findings, not correctness passes.')


if __name__=='__main__':
    main()
