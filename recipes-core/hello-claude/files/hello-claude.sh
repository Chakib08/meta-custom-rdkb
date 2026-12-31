#!/bin/sh
# Run hello-claude, then report the name of the running image.
#
# Environment overrides, for testing without installing the package:
#   HELLO_CLAUDE_BIN           program to run (default: /usr/bin/hello-claude)
#   HELLO_CLAUDE_VERSION_FILE  version file (default: /version.txt)
#
# Exit status: that of the program if it fails, 1 if the image name cannot be
# reported, 0 otherwise.

BIN="${HELLO_CLAUDE_BIN:-/usr/bin/hello-claude}"
VERSION_FILE="${HELLO_CLAUDE_VERSION_FILE:-/version.txt}"

"$BIN"
status=$?
if [ "$status" -ne 0 ]; then
    echo "hello-claude.sh: $BIN failed with status $status" >&2
    exit "$status"
fi

if [ ! -f "$VERSION_FILE" ] || [ ! -r "$VERSION_FILE" ]; then
    echo "hello-claude.sh: cannot read $VERSION_FILE" >&2
    exit 1
fi

# The line looks like "imagename:<name>". The -n test keeps a last line that
# has no newline.
image=""
while IFS= read -r line || [ -n "$line" ]; do
    case "$line" in
        imagename:*)
            image="${line#imagename:}"
            break
            ;;
    esac
done < "$VERSION_FILE"

if [ -z "$image" ]; then
    echo "hello-claude.sh: no image name in $VERSION_FILE" >&2
    exit 1
fi

printf 'Image: %s\n' "$image" || exit 1
