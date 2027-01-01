#!/usr/bin/env bash
# Fails if game data or a campaign was committed by mistake (docs/design.md, section 5b).
# Run from the top folder of the repo.
set -euo pipefail

found=0
report() {
    echo "Doesn't belong in this repo ($2): $1"
    found=1
}

while IFS= read -r -d '' file; do
    case "${file,,}" in
        *.rulespack | *.campaign | *.sqlite | *.sqlite3 | *.db | *.pdf)
            report "$file" "file type"
            continue
            ;;
    esac
    # A database under another name still starts with these letters.
    if [[ -f "$file" && "$(head -c 13 -- "$file" | tr -d '\0')" == "SQLite format" ]]; then
        report "$file" "SQLite database"
    fi
done < <(git ls-files -z)

if ((found)); then
    exit 1
fi
echo "No game data found."
