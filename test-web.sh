#!/usr/bin/env bash
set -euo pipefail

# Run with server.py already listening in a second terminal.
base=http://127.0.0.1:8080
curl -fsS "$base/" | grep -F 'The Cursed Merchant' >/dev/null
for path in style.css script.js back.svg tavern.png; do
    curl -fsS "$base/$path" -o /dev/null
done

check() {
    local reply
    reply=$(curl -fsS "$base/api" -H 'Content-Type: application/json' -d "$1")
    python3 -c 'import json,sys
data=json.loads(sys.argv[1])
expected=json.loads(sys.argv[2])
for key,value in expected.items():
    if data[key]!=value: sys.exit("Unexpected response: "+str(data))' "$reply" "$2"
    echo "PASS $1"
}

check '["calc","7","3","50","20","40","5"]' '{"charm":50.9,"normal":49,"advice":"Charm"}'
check '["play","-","1"]' '{"outcome":"gold","balance":60}'
check '["play","-","2"]' '{"outcome":"gold","balance":45}'
check '["play","c","0"]' '{"gold":45,"charm":-1}'
check '["play","nnn","0"]' '{"charm":236.4,"normal":168}'
check '["play","nnnn","3"]' '{"outcome":"leave","balance":420,"charm":561.15}'

for bad in '["play","c","2"]' '["calc","0","0","50","10","40","5"]' '["play","nnnnn","0"]'; do
    status=$(curl -sS -o /dev/null -w '%{http_code}' "$base/api" -H 'Content-Type: application/json' -d "$bad")
    [[ "$status" == 400 ]]
    echo "Rejected $bad"
done
echo "Website checks passed"
