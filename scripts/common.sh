# Shared by install.sh and uninstall.sh. Sourced, not executed.

PREFIX=${PREFIX:-/usr/local}
LIBDIR=${LIBDIR:-$PREFIX/lib}
DESTDIR=${DESTDIR:-}
STATE_DIR=$DESTDIR$PREFIX/share/dsvio
DEV_LINK=$DESTDIR$LIBDIR/libdsvio.so

fail() {
    echo "error: $*" >&2
    exit 1
}

require_absolute_path() { # name value
    case $2 in
        /*) ;;
        *) fail "$1 must be an absolute path, got '$2'" ;;
    esac
}

require_number() { # name value
    case $2 in
        '' | *[!0-9]*) fail "$1 must be a number, got '$2'" ;;
    esac
}

manifest_of() { # abi
    echo "$STATE_DIR/manifest-$1"
}

installed_abis() {
    for manifest in "$STATE_DIR"/manifest-*; do
        [ -f "$manifest" ] || continue
        echo "${manifest##*-}"
    done | sort -n
}

used_by_other_abi() { # path abi
    for other_abi in $(installed_abis); do
        [ "$other_abi" != "$2" ] || continue
        grep -qxF -- "$1" "$(manifest_of "$other_abi")" && return 0
    done
    return 1
}

remove_unless_shared() { # path abi
    used_by_other_abi "$1" "$2" && return 0
    rm -f -- "$DESTDIR$1"
}

# The development link follows the highest installed ABI.
update_dev_link() {
    highest_abi=$(installed_abis | tail -n 1)
    if [ -z "$highest_abi" ]; then
        rm -f -- "$DEV_LINK"
        return 0
    fi
    ln -sfn "libdsvio.so.$highest_abi" "$DEV_LINK"
}

# Staged and unprivileged installs must not touch the system loader cache.
refresh_loader_cache() {
    [ -z "$DESTDIR" ] || return 0
    [ "$(id -u)" -eq 0 ] || return 0
    ldconfig || fail "ldconfig failed"
}

require_absolute_path PREFIX "$PREFIX"
require_absolute_path LIBDIR "$LIBDIR"
