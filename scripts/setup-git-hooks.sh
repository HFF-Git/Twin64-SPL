#!/bin/sh

#----------------------------------------------------------------------------------------
# Install the Git hooks for this repository.
#----------------------------------------------------------------------------------------
REPO_ROOT="$(git rev-parse --show-toplevel)" || exit 1

HOOKS_DIR="$REPO_ROOT/gitHooks"

if [ ! -f "$HOOKS_DIR/pre-commit" ]; then
    echo "Error: pre-commit hook not found in $HOOKS_DIR"
    exit 1
fi

# Make sure the hook is executable.
chmod +x "$HOOKS_DIR/pre-commit"

# Configure Git to use the repository's hooks directory.
git config --local core.hooksPath "$HOOKS_DIR"

echo "Git hooks successfully installed."
echo "Hooks directory: $HOOKS_DIR"