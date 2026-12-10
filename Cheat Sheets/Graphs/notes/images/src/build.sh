#!/usr/bin/env bash
# Renders every figure in this folder to ../<name>.png  (PNG so terminal viewers like glow can show it)
# Needs: tectonic (LaTeX) and pdftocairo (poppler).
# Usage:  ./build.sh            (all figures)
#         ./build.sh fenwick_*  (only some)
set -e
cd "$(dirname "$0")"
tmp=$(mktemp -d)
pats=("$@"); [ ${#pats[@]} -eq 0 ] && pats=("*")
for p in "${pats[@]}"; do
  for f in $p.tex; do
    [ "$f" = "style.tex" ] && continue
    name="${f%.tex}"
    echo "rendering $name"
    tectonic -X compile --outdir "$tmp" "$f" >/dev/null 2>"$tmp/$name.log" || { cat "$tmp/$name.log"; exit 1; }
    pdftocairo -png -r 170 -singlefile "$tmp/$name.pdf" "../$name"
  done
done
rm -rf "$tmp"
