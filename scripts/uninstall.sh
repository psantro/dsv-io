#!/bin/sh
# Removes one installed ABI of dsvio. Usage: uninstall.sh [ABI_MAJOR]
# Use the same PREFIX, LIBDIR and DESTDIR as for the installation.
set -eu

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
. "$SCRIPT_DIR/common.sh"

select_abi() { # [requested-abi]
    found_abis=$(installed_abis | tr '\n' ' ')
    [ -n "$found_abis" ] || fail "no dsvio installation found in $STATE_DIR"
    abi=${1:-${found_abis% }}
    case $abi in
        *' '*) fail "several ABIs are installed, choose one of: $found_abis" ;;
    esac
    require_number ABI_MAJOR "$abi"
    [ -f "$(manifest_of "$abi")" ] || fail "ABI $abi is not installed, found: $found_abis"
}

# Only empty folders belonging to dsvio are removed, never PREFIX itself.
remove_empty_parents() { # path
    directory=$(dirname "$1")
    while [ "$directory" != "$PREFIX" ]; do
        case $directory in
            */dsvio*) ;;
            *) return 0 ;;
        esac
        rmdir "$DESTDIR$directory" 2>/dev/null || return 0
        directory=$(dirname "$directory")
    done
}

remove_installed_files() {
    while IFS= read -r installed_path; do
        remove_unless_shared "$installed_path" "$abi"
        remove_empty_parents "$installed_path"
    done < "$(manifest_of "$abi")"
}

forget_abi() {
    rm -f -- "$(manifest_of "$abi")" "$STATE_DIR/version-$abi"
    # Fails harmlessly while another ABI still keeps files here.
    rmdir "$STATE_DIR" 2>/dev/null || true
}

main() {
    [ "$#" -le 1 ] || fail "usage: uninstall.sh [ABI_MAJOR]"
    select_abi "${1:-}"
    remove_installed_files
    forget_abi
    update_dev_link
    refresh_loader_cache
    echo "Removed dsvio ABI $abi"
}

main "$@"
