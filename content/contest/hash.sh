# Apple's cpp does not support -fpreprocessed.
if command -v cpp-16 >/dev/null; then CPP=cpp-16; else CPP=cpp; fi
code=$("$CPP" -w -dD -P -fpreprocessed "$@") || exit 1
printf '%s' "$code" | tr -d '[:space:]' | md5sum | cut -c-6
