#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUTPUT="${1:-$ROOT/site}"
case "$OUTPUT" in
  /*) ;;
  *) OUTPUT="$ROOT/$OUTPUT" ;;
esac

if ! command -v pandoc >/dev/null 2>&1; then
  printf '%s\n' "pandoc is required to build the HTML documentation." >&2
  exit 1
fi

mkdir -p "$OUTPUT"
while IFS= read -r -d '' source; do
  relative="${source#"$ROOT"/}"
  destination="$OUTPUT/${relative%.md}.html"
  mkdir -p "$(dirname "$destination")"
  pandoc "$source" \
    --from=gfm \
    --to=html5 \
    --standalone \
    --metadata "title=$(basename "${relative%.md}")" \
    --lua-filter="$ROOT/tools/markdown-links.lua" \
    --output="$destination"
done < <(find "$ROOT" -path "$OUTPUT" -prune -o -type f -name '*.md' -print0)

# Preserve non-Markdown targets such as PDFs, CSV files, sketches and CAD assets.
for directory in documents examples hardware libraries tools; do
  mkdir -p "$OUTPUT/$directory"
  cp -R "$ROOT/$directory/." "$OUTPUT/$directory/"
done

cp "$OUTPUT/README.html" "$OUTPUT/index.html"
printf 'HTML documentation written to %s\n' "$OUTPUT"
