#!/usr/bin/env bash
# Installs the .deb of Spark Build in a clean Linux, starts the program and removes it again:
#   docker run --rm -v "$PWD:/work:ro" ubuntu:24.04 /work/scripts/test_linux_package.sh /work/Spark-Build.deb
# A second package, such as the .deb of Spark Designer, is installed beside it, to see that both fit together.
# The pictures of the self-test go to /out if that folder is there. Run it only in a container: it installs
# packages for the whole system. The script of the same name in external/SPARK3D does this for Spark Designer.
set -euo pipefail

package="$1"
beside="${2:-}"
solver_check="${SOLVER_CHECK:-$(cd "$(dirname "$0")/.." && pwd)/external/SPARK3D/scripts/check_solver.py}"
app=spark-build
home="/opt/$app"
export LC_ALL=C.UTF-8 DEBIAN_FRONTEND=noninteractive

add() { apt-get install -y -qq --no-install-recommends "$@" > /dev/null; }

fail() {
    echo "[ERROR] $1"
    exit 1
}

check_libraries() {
    missing=$(find "$home" -type f \( -name '*.so*' -o -perm -100 \) -exec ldd {} \; 2>&1 | grep "not found" | sort -u || true)
    [ -z "$missing" ] || fail "the package does not ask for: $missing"
}

start_screen() {
    # Xvfb chooses a free number and writes it into the file.
    sh -c 'exec Xvfb -displayfd 3 -screen 0 1600x1000x24 3> /tmp/display.txt' > /dev/null 2>&1 &
    for _ in $(seq 200); do
        if [ -s /tmp/display.txt ]; then
            DISPLAY=":$(cat /tmp/display.txt)"
            export DISPLAY
            return
        fi
        sleep 0.1
    done
    fail "the screen for the test did not start"
}

# self_test <name of the picture> <options and file>
self_test() {
    picture="/tmp/$1.png"
    shift
    rm -f "$picture"
    timeout 300 spark-build --self-test "--picture=$picture" "$@" 2>&1 | tee /tmp/self-test.txt
    # Without some modules the program starts, but its tablet interface stays empty.
    ! grep -q "is not installed" /tmp/self-test.txt || fail "a QML module is missing"
    [ "$(stat -c %s "$picture")" -gt 20000 ] || fail "the picture is empty"
    [ ! -d /out ] || cp "$picture" /out/
}

# has_type <file name> <type>, opens_with <type> <program>
has_type() {
    echo test > "/tmp/$1"
    gio info -a standard::content-type "/tmp/$1" > /tmp/type.txt
    grep -q "content-type: $2\$" /tmp/type.txt || fail "$1 is not $2"
}
opens_with() {
    gio mime "$1" > /tmp/program.txt
    grep -q "^Default application.*$2.desktop\$" /tmp/program.txt || fail "$2 does not open $1"
}

. /etc/os-release
echo "$PRETTY_NAME, $(basename "$package")"
apt-get update -qq
add "$package"
echo "[OK] installed, with the packages that it asks for"
check_libraries
echo "[OK] every library is there"
[ -z "$(find "$home" -ipath '*kicad*' -path '*toolchains*')" ] || fail "KiCad came along"
[ -s "$home/licenses/calculix/THIRD_PARTY_NOTICES.md" ] || fail "the licenses of CalculiX are missing"

# Only for the test: a screen, and the font and the tools for menus and file types that Linux desktops have.
add xvfb fonts-dejavu-core desktop-file-utils shared-mime-info libglib2.0-bin python3
start_screen
desktop-file-validate "/usr/share/applications/$app.desktop"
update-mime-database /usr/share/mime
update-desktop-database -q
has_type house.ifc application/x-ifc
has_type part.SPARK application/x-spark3d
opens_with application/x-ifc spark-build
opens_with application/x-spark3d spark-build
echo "[OK] a double-click on an .ifc or a .SPARK file starts Spark Build"

"$home/bin/spark3d-bim" example /tmp/office.ifc
"$home/bin/spark3d-bim" info /tmp/office.ifc | grep "^Parts: [1-9]" > /dev/null
echo "[OK] the program for buildings starts from the package"

self_test desktop /tmp/office.ifc
self_test tablet --tablet /tmp/office.ifc
echo "[OK] the installed program opens a building in both layouts"

python3 "$solver_check" "$home"
echo "[OK] CalculiX came along and works"

if [ -n "$beside" ]; then
    add "$beside"
    other=$(dpkg-deb --field "$beside" Package)
    update-mime-database /usr/share/mime
    update-desktop-database -q
    # Most containers leave out /usr/share/doc of every package.
    dpkg --verify "$app" "$other" | grep -v " /usr/share/doc/" > /tmp/verify.txt || true
    [ ! -s /tmp/verify.txt ] || fail "one package changed a file of the other: $(cat /tmp/verify.txt)"
    opens_with application/x-ifc spark-build
    self_test beside /tmp/office.ifc
    echo "[OK] $app and $other are installed together"
    apt-get remove -y -qq "$other" > /dev/null
    self_test alone-again /tmp/office.ifc
    echo "[OK] $app still works after $other is removed"
fi

dpkg --listfiles "$app" > /tmp/files.txt
apt-get remove -y -qq "$app" > /dev/null
while read -r file; do
    [ -d "$file" ] || [ ! -e "$file" ] || fail "$file stays behind"
done < /tmp/files.txt
[ ! -e "$home" ] || fail "$home stays behind"
echo "[OK] removed"
