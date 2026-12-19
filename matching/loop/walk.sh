#!/bin/bash
# usage: walk.sh <prefix> <seed_decomp_dir> <maxdepth>  -> analysis/<prefix>_L1.. decomp dirs
S="$(cd "$(dirname "$0")" && pwd)/work"; mkdir -p "$S/run"
cd /Users/jeff/project-valkyrie-profile/android-recomp-multiplatform-v5
prev=$2
for i in $(seq ${START:-1} $3); do
  python3 $(dirname "$0")/closure.py $prev analysis/$1_L${i}_targets.tsv | grep -v "^NOTE" 
  # drop entries whose decomp file already exists in earlier dirs
  python3 - $1 $i <<'PY'
import sys,glob,os
pre,i=sys.argv[1],int(sys.argv[2])
have={os.path.basename(p) for d in glob.glob(f'analysis/{pre}_L*_decomp')+glob.glob('analysis/t3_decomp')+glob.glob('analysis/titleapp_*_decomp') for p in glob.glob(d+'/0x*.c')}
f=f'analysis/{pre}_L{i}_targets.tsv'
rows=open(f).read().splitlines()
keep=[rows[0]]+[r for r in rows[1:] if r.split('\t')[1]+'.c' not in have]
open(f,'w').write('\n'.join(keep)+'\n'); print('new targets:',len(keep)-1)
PY
  n=$(($(wc -l < analysis/$1_L${i}_targets.tsv)-1)); [ $n -le 0 ] && break
  $(dirname "$0")/decomp.sh analysis/$1_L${i}_targets.tsv analysis/$1_L${i}_decomp | head -1
  prev=analysis/$1_L${i}_decomp
done
