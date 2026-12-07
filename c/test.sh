#!/bin/sh
# Compila y prueba un tema de C.
#
#   ./test.sh 04-pointers                 todas las pruebas del tema, con tu código
#   ./test.sh 04-pointers ej3 ej4         sólo esos ejercicios
#   ./test.sh 04-pointers --solutions     la solución de referencia
#   ./test.sh exams/1-agenda             un examen
#
# En Windows con Smart App Control usá test.ps1, que corre este mismo script
# dentro de Docker.
#
# Usa el compilador de la variable CC (si no, cc, gcc o clang). Cuando el
# compilador lo permite, agrega AddressSanitizer y UndefinedBehaviorSanitizer
# para que los errores de memoria se detecten en el momento en que ocurren.
set -e
cd "$(dirname "$0")"

if [ $# -lt 1 ]; then
    echo "Uso: ./test.sh <tema> [--solutions] [ejN ...]" >&2
    exit 2
fi

topic=${1%/}
topic=${topic#./}
shift
source_file="$topic/exercises.c"
binary="build/$(printf '%s' "$topic" | tr '/' '-')"
if [ "${1:-}" = "--solutions" ]; then
    source_file="$topic/solutions/exercises.c"
    binary="$binary-solutions"
    shift
fi

if [ ! -f "$topic/tests.c" ]; then
    echo "No encuentro $topic/tests.c. Los temas son:" >&2
    ls -d [0-9][0-9]-*/ exams/*/ 2>/dev/null | sed 's|/$||; s|^|    |' >&2
    exit 2
fi

if [ -z "${CC:-}" ]; then
    for candidate in cc gcc clang; do
        if command -v "$candidate" >/dev/null 2>&1; then CC=$candidate; break; fi
    done
fi
if [ -z "${CC:-}" ]; then
    echo "No encontré un compilador de C (cc, gcc o clang)." >&2
    exit 2
fi

mkdir -p build
flags="-std=c11 -Wall -Wextra -Wno-unused-parameter -g -O0"
sanitize="-fsanitize=address,undefined -fno-omit-frame-pointer"
probe="build/.probe"
if ! printf 'int main(void) { return 0; }\n' | $CC $sanitize -x c - -o "$probe" >/dev/null 2>&1; then
    sanitize=""
    echo "(Este compilador no trae sanitizers: los errores de memoria pueden pasar inadvertidos.)"
fi
rm -f "$probe" "$probe.exe"

# El tema 09 pide resolver sin corchetes: avisa si encuentra a[i] fuera de
# los comentarios.
if [ "$(basename "$topic")" = "09-pointer-arithmetic" ]; then
    brackets=$(grep -n '[A-Za-z0-9_)][[]' "$source_file" |
        grep -v '^[0-9]*:[[:space:]]*\(/\*\|\*\|//\)' || true)
    if [ -n "$brackets" ]; then
        echo "Aviso: este tema pide no usar corchetes (a[i]), y los encontré en:"
        printf '%s\n' "$brackets" | sed 's/^\([0-9]*\):[[:space:]]*/    línea \1: /'
        echo
    fi
fi

$CC $flags $sanitize -Itestkit -include testkit/alloc_hooks.h \
    "$topic/tests.c" "$source_file" -o "$binary" -lm

ASAN_OPTIONS=${ASAN_OPTIONS:-detect_leaks=0:allocator_may_return_null=1:exitcode=42}
UBSAN_OPTIONS=${UBSAN_OPTIONS:-print_stacktrace=1:halt_on_error=1:exitcode=43}
export ASAN_OPTIONS UBSAN_OPTIONS
exec "./$binary" "$@"
