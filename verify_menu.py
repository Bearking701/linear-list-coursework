import subprocess,re,math
from pathlib import Path
def check(seed=None):
    opts=('8\n'+str(seed)+'\n' if seed is not None else '')+'0\n1\n2\n3\n4\n5\n6\n7\n10\n'
    t=subprocess.run([str(Path(__file__).resolve().parent / ('linear_list.exe' if __import__('os').name == 'nt' else 'linear_list'))],input=opts,text=True,check=True,capture_output=True).stdout
    def vals(label):
        m=re.search(re.escape(label)+r'(?: \[\d+\])?:([^\n]*)',t)
        assert m,(label,t)
        return m.group(1).strip().split()
    ints=lambda label:list(map(int,vals(label)))
    a,b=ints('A'),ints('B')
    assert all(x>=10 for x in a+b)
    prime=lambda x:all(x%k for k in range(2,math.isqrt(x)+1))
    common=list(dict.fromkeys(x for x in a if x in b))
    kept=[x for x in a if x not in b]; unique=list(dict.fromkeys(a+b))
    assert ints('Primes A')==[x for x in a if prime(x)] and ints('Primes B')==[x for x in b if prime(x)]
    assert vals('Common hex')==[f'{x:X}' for x in common] and ints('Lc')==sorted(a+b)
    assert ints('A after removal')==kept and ints('Distinct common')==[len(common)]
    assert ints('L3 forward')==unique and ints('L3 backward')==unique[::-1]
    assert ints('L1 after removal forward')==kept and ints('L1 after removal backward')==kept[::-1]
    return (a,b,t)
a,b,t=check()
assert len(a)==6 and len(b)==7
Path('reference_fixed_output.txt').write_text(t, encoding='utf-8')
first=check(42)[:2]
assert check(42)[:2]==first
results=[check(seed)[:2] for seed in range(100)]
# Disjoint lists are covered deterministically in verify_edges.c.
# Unequal lengths are covered by the fixed case above.
print('Fixed case + 100 seeds: all 7 task outputs pass independent Python checks.')
