"""Verify the exact rejection status rather than accepting any failure."""
import subprocess
import sys

result = subprocess.run(sys.argv[1:], capture_output=True, text=True, timeout=10)
assert result.returncode == 2, result
assert ("observation-only" in result.stderr or
        "Session workers require an unprivileged user" in result.stderr), result
