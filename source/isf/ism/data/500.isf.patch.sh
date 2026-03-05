#!/bin/bash

# Find Web IME application
for filepath in `find /opt/usr -name "config.xml" | xargs grep -rn "category/ime" | awk '{ print $1 }' | awk -F ":" '{ print $1 }'`
do
    dir=`echo $filepath | awk -F "/res" {'print $1'}`
    bindir="$dir/bin"
    smacklabel=`ls -alZ $filepath | awk -F " " '{ print $5 }'`

    # copy the latest scim-helper-launcher
    cp /usr/lib/scim-1.0/scim-helper-launcher $bindir

    # change smack label
    chsmack -a $smacklabel "$bindir/scim-helper-launcher"
    chsmack -e $smacklabel "$bindir/scim-helper-launcher"
done
