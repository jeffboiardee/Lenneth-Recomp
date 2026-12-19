#!/bin/bash
# Drops entries from native_port/lift/excluded_pending.txt whose body now compiles on its own.
R=/Users/jeff/project-valkyrie-profile/android-recomp-multiplatform-v5; P=$R/native_port/lift/excluded_pending.txt
keep=$(mktemp); back=""
while read -r a; do
  case "$a" in 0x*) if [ -z "$($R/matching/loop/errs.sh $a)" ]; then back="$back $a"; else echo "$a" >> $keep; fi;; *) echo "$a" >> $keep;; esac
done < $P
mv $keep $P; echo "re-included:$back"
