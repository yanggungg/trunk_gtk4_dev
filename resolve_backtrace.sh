#!/usr/bin/env bash
# Post-process a nf_host backtrace log: resolve every `module(...)[addr]` frame
# to function + source:line via cross-addr2line.
#
# Why not inside the signal handler:
#   addr2line is invoked via system()/fork(), and fork() in a multi-threaded
#   process is on the async-signal-unsafe list (signal-safety(7)). Doing it in
#   _nf_signal_handler caused the old handler to hang in D state. Keep symbol
#   resolution outside the dying process — that's what this script is for.
#
# Usage:
#   ./resolve_backtrace.sh                            # reads /tmp/last_bt or stdin
#   ./resolve_backtrace.sh /path/to/log               # reads file
#   cat log | ./resolve_backtrace.sh -                # reads stdin
#
# Inputs accepted (line format produced by backtrace_symbols_fd):
#   ./nf_host(symbol+0xNN)[0xADDR]
#   ./nf_host[0xADDR]
#   /usr/local/lib/libfoo.so(symbol+0xNN)[0xADDR]
#   /usr/local/lib/libfoo.so(+0xNN)[0xADDR]
#
# Strategy:
#   For frames in ./nf_host  → addr2line against the unstripped local nf_host
#                              using the absolute address [0xADDR] (PIE
#                              addresses still resolve because the host build
#                              keeps the same offset layout).
#   For solib frames         → addr2line against the host sysroot copy of the
#                              library, using the (+0xNN) module-relative
#                              offset.

set -u

ADDR2LINE=${ADDR2LINE:-/opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/bin/aarch64-ca53-linux-gnu-addr2line}
NF_HOST=${NF_HOST:-$PWD/nf_host}
SYSROOT=${SYSROOT:-$PWD/..}

if [[ ! -x "$ADDR2LINE" ]]; then
    echo "ERROR: addr2line not found: $ADDR2LINE" >&2
    exit 1
fi
if [[ ! -f "$NF_HOST" ]]; then
    echo "ERROR: nf_host binary not found: $NF_HOST" >&2
    exit 1
fi

input="${1:-../mnt/fwup_hdd/nf_host_backtrace.log}"
if [[ "$input" == "-" ]]; then
    src=/dev/stdin
elif [[ -f "$input" ]]; then
    src="$input"
else
    echo "ERROR: input not found: $input (pass a file path or '-' for stdin)" >&2
    exit 1
fi

resolve_nf_host() {
    local addr="$1"
    "$ADDR2LINE" -e "$NF_HOST" -f -C -p -i "$addr" 2>/dev/null
}

resolve_solib() {
    local sopath="$1" offset="$2"
    local local_path="${SYSROOT}${sopath}"
    if [[ ! -f "$local_path" ]]; then
        echo "  (solib not in sysroot: $local_path)"
        return
    fi
    "$ADDR2LINE" -e "$local_path" -f -C -p -i "$offset" 2>/dev/null
}

while IFS= read -r line; do
    # Pass through non-frame lines verbatim
    if [[ ! "$line" =~ \[0x[0-9a-fA-F]+\] ]]; then
        echo "$line"
        continue
    fi

    # Extract address inside [...]
    addr=$(echo "$line" | sed -nE 's/.*\[(0x[0-9a-fA-F]+)\].*/\1/p')
    # Extract module path (before first '(' or '[')
    mod=$(echo "$line" | sed -nE 's/^([^(\[]+).*/\1/p' | sed 's/[[:space:]]*$//')
    # Extract (+0xNN) offset if present
    off=$(echo "$line" | sed -nE 's/.*\(\+(0x[0-9a-fA-F]+)\).*/\1/p')

    echo "$line"
    if [[ "$mod" == "./nf_host" || "$mod" == */nf_host ]]; then
        resolved=$(resolve_nf_host "$addr")
    elif [[ -n "$off" ]]; then
        resolved=$(resolve_solib "$mod" "$off")
    else
        resolved=""
    fi
    [[ -n "$resolved" ]] && echo "    → $resolved"
done < "$src"
