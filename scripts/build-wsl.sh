#!/usr/bin/env bash
set -euo pipefail

configuration="${1:-Debug}"

if ! command -v dotnet >/dev/null 2>&1; then
  echo "dotnet SDK not found. Install .NET SDK in WSL first."
  exit 1
fi

echo "Project: LB3 (net48 WinForms)"
echo "WSL/Linux can be used to probe compilation only."
echo "Native Linux GUI execution is not supported for this app as-is."

if dotnet build LB3.sln -c "$configuration"; then
  echo "Build finished."
  echo "Note: running bin/$configuration/LB3.exe in Linux/WSL is not supported."
else
  status=$?
  echo
  echo "Build failed."
  echo "If you saw MSB3644, this project still depends on .NET Framework 4.8 reference assemblies."
  echo "For real Linux support, migrate UI away from WinForms and retarget to modern .NET."
  exit "$status"
fi
