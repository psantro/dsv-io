#!/bin/sh
# Installs or upgrades dsvio from a release package or a `make` staging tree.
# Usage: install.sh [--force]     (--force allows a downgrade)
# Settings: PREFIX LIBDIR INCLUDEDIR HEADERDIR MANDIR DESTDIR
set -eu
umask 022

PACKAGE_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
. "$PACKAGE_DIR/common.sh"

LIBRARY_MODE=755
SCRIPT_MODE=755
DATA_MODE=644

parse_arguments() {
    allow_downgrade=no
    [ "$#" -gt 0 ] || return 0
    [ "$#" -eq 1 ] && [ "$1" = --force ] || fail "usage: install.sh [--force]"
    allow_downgrade=yes
}

load_package() {
    [ -f "$PACKAGE_DIR/package.env" ] || fail "package.env is missing from $PACKAGE_DIR"
    . "$PACKAGE_DIR/package.env"
    [ -n "${VERSION:-}" ] || fail "package.env does not set VERSION"
    require_number API_MAJOR "${API_MAJOR:-}"
    require_number ABI_MAJOR "${ABI_MAJOR:-}"

    SONAME=libdsvio.so.$ABI_MAJOR
    REAL_NAME=$SONAME.${VERSION#*.}
    HEADER_SOURCE=$PACKAGE_DIR/include/dsvio-$API_MAJOR
    MAN_SOURCE=$PACKAGE_DIR/docs/man
    [ -f "$PACKAGE_DIR/lib/$REAL_NAME" ] || fail "lib/$REAL_NAME is missing from the package"
    [ -d "$HEADER_SOURCE" ] || fail "$HEADER_SOURCE is missing from the package"
}

set_destinations() {
    INCLUDEDIR=${INCLUDEDIR:-$PREFIX/include}
    HEADERDIR=${HEADERDIR:-$INCLUDEDIR/dsvio-$API_MAJOR}
    MANDIR=${MANDIR:-$PREFIX/share/man}
    require_absolute_path HEADERDIR "$HEADERDIR"
    require_absolute_path MANDIR "$MANDIR"
    PKGCONFIG_FILE=$LIBDIR/pkgconfig/dsvio-$API_MAJOR.pc
    VERSION_FILE=$STATE_DIR/version-$ABI_MAJOR
}

check_installed_version() {
    [ -f "$VERSION_FILE" ] || return 0
    installed_version=$(cat "$VERSION_FILE")
    echo "Found dsvio $installed_version (ABI $ABI_MAJOR), installing $VERSION"
    newest_version=$(printf '%s\n' "$installed_version" "$VERSION" | sort -V | tail -n 1)
    [ "$newest_version" != "$VERSION" ] || return 0
    [ "$allow_downgrade" = yes ] || fail "refusing to downgrade, use --force to do it anyway"
}

# Writes one "mode|source|destination" line per regular file in a directory.
plan_tree() { # source-dir destination-dir name-pattern
    [ -d "$1" ] || return 0
    find "$1" -type f -name "$3" > "$FOUND_FILES" || fail "cannot read $1"
    while IFS= read -r source_file; do
        echo "$DATA_MODE|$source_file|$2/${source_file#"$1"/}"
    done < "$FOUND_FILES"
}

write_install_plan() {
    echo "$LIBRARY_MODE|$PACKAGE_DIR/lib/$REAL_NAME|$LIBDIR/$REAL_NAME"
    echo "$SCRIPT_MODE|$PACKAGE_DIR/uninstall.sh|$PREFIX/share/dsvio/uninstall.sh"
    echo "$DATA_MODE|$PACKAGE_DIR/common.sh|$PREFIX/share/dsvio/common.sh"
    echo "$DATA_MODE|$GENERATED_PKGCONFIG|$PKGCONFIG_FILE"
    plan_tree "$HEADER_SOURCE" "$HEADERDIR" '*'
    plan_tree "$MAN_SOURCE" "$MANDIR" 'dsv*'
}

write_pkgconfig() {
    cat <<PKGCONFIG
libdir=$LIBDIR
includedir=$HEADERDIR

Name: dsvio-$API_MAJOR
Description: Delimiter-separated values library
Version: $VERSION
Libs: -L\${libdir} -ldsvio
Cflags: -I\${includedir}
PKGCONFIG
}

prepare_work_files() {
    WORK_DIR=$(mktemp -d) || fail "cannot create a temporary directory"
    trap 'rm -rf -- "$WORK_DIR"' EXIT
    FOUND_FILES=$WORK_DIR/found
    INSTALL_PLAN=$WORK_DIR/plan
    NEW_MANIFEST=$WORK_DIR/new-manifest
    OLD_MANIFEST=$WORK_DIR/old-manifest
    GENERATED_PKGCONFIG=$WORK_DIR/dsvio.pc

    write_pkgconfig > "$GENERATED_PKGCONFIG"
    write_install_plan > "$INSTALL_PLAN"
    { cut -d '|' -f 3 "$INSTALL_PLAN"; echo "$LIBDIR/$SONAME"; } | sort -u > "$NEW_MANIFEST"
}

# Both old and new files are recorded first, so an interrupted install can
# still be removed completely.
record_pending_files() {
    mkdir -p "$STATE_DIR"
    manifest=$(manifest_of "$ABI_MAJOR")
    : > "$OLD_MANIFEST"
    [ ! -f "$manifest" ] || cp "$manifest" "$OLD_MANIFEST"
    sort -u "$OLD_MANIFEST" "$NEW_MANIFEST" > "$manifest"
}

install_planned_files() {
    while IFS='|' read -r mode source_file destination; do
        mkdir -p "$(dirname "$DESTDIR$destination")"
        install -m "$mode" "$source_file" "$DESTDIR$destination"
        echo "Installed $DESTDIR$destination"
    done < "$INSTALL_PLAN"
    ln -sfn "$REAL_NAME" "$DESTDIR$LIBDIR/$SONAME"
}

remove_obsolete_files() {
    while IFS= read -r old_path; do
        grep -qxF -- "$old_path" "$NEW_MANIFEST" && continue
        remove_unless_shared "$old_path" "$ABI_MAJOR"
    done < "$OLD_MANIFEST"
}

record_installed_version() {
    cp "$NEW_MANIFEST" "$(manifest_of "$ABI_MAJOR")"
    echo "$VERSION" > "$VERSION_FILE"
}

main() {
    parse_arguments "$@"
    load_package
    set_destinations
    check_installed_version
    prepare_work_files
    record_pending_files
    install_planned_files
    remove_obsolete_files
    record_installed_version
    update_dev_link
    refresh_loader_cache
    echo "Installed dsvio $VERSION under $DESTDIR$PREFIX"
}

main "$@"
