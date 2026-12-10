#!/bin/bash
# Regression test: a build output folder left inside the vault must not be read as vault content.
# Builds tests/fixtures/stale_output_vault, which already holds an ssg_output/images copy of its images,
# and checks that image embeds point at <base_url>/images/... and never at /ssg_output/.
# Usage: tests/test_stale_output.sh   (run from the project root, after `make ssg`)

ROOT_DIR=$(pwd)
SSG="$ROOT_DIR/builds/ssg"
FIXTURE="$ROOT_DIR/tests/fixtures/stale_output_vault"

if [ ! -x "$SSG" ]; then
    echo "missing $SSG (run make ssg)"
    exit 1
fi

WORK_DIR=$(mktemp -d)
trap 'rm -rf "$WORK_DIR"' EXIT

cp -R "$FIXTURE"/. "$WORK_DIR"
cp -R "$ROOT_DIR/templates" "$WORK_DIR/templates"

if ! (cd "$WORK_DIR" && "$SSG" > build.log 2>&1); then
    echo "ssg build failed:"
    cat "$WORK_DIR/build.log"
    exit 1
fi

status=0
post_html="$WORK_DIR/ssg_output/post.html"

expected_src='<img src="https://example.com/images/notes/pic.png"'
if ! grep -qF "$expected_src" "$post_html" 2>/dev/null; then
    echo "expected $expected_src in post.html, got:"
    grep -o '<img [^>]*>' "$post_html" 2>/dev/null
    status=1
fi

leaks=$(grep -rlF "/ssg_output/" "$WORK_DIR/ssg_output" --include='*.html' --include='*.xml' 2>/dev/null)
if [ -n "$leaks" ]; then
    echo "generated files link into the build output folder:"
    for f in $leaks; do
        echo "  ${f#$WORK_DIR/}: $(grep -o '[^"]*/ssg_output/[^"]*' "$f" | head -3 | tr '\n' ' ')"
    done
    status=1
fi

exit $status
