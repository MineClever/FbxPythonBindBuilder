# Repository Guidelines

## Project Structure & Module Organization
This repository contains source inputs for generating Autodesk FBX Python bindings. `PythonBindings.py` is the main build driver; `FbxUtils.py` and `common/FbxCommon.py` provide shared helpers. SIP interface definitions live in `sip/` and should be treated as the authoritative binding surface. `samples/` contains runtime validation scripts such as `Audio/`, `ExportScene01/`, and `ImportScene/`. `compile/` holds Windows makefile templates, while `build/` contains generated artifacts (`fbx.pyd`, copied docs, generated C++ sources) and should not be hand-edited.

## Build, Test, and Development Commands
Set `FBXSDK_ROOT` to an installed FBX SDK and `SIP_ROOT` to a compatible SIP source tree before building.

- `python PythonBindings.py Python3_x64 buildsip` generates the Python 3 x64 wrapper.
- `python PythonBindings.py Python3_x64 buildsip test` builds and runs the sample-based validation pass.
- `python PythonBindings.py Python3_x64 buildsip doc` builds and regenerates `fbx.html` on Windows.
- `py394_build.bat`, `py310_build.bat`, `py27_build.bat` are local Windows wrappers with hard-coded paths; update them for your machine before use.

## Coding Style & Naming Conventions
Follow the existing Python style: 4-space indentation, no tabs, and straightforward script-oriented functions. Keep environment variable names uppercase (`FBXSDK_ROOT`, `SIP_ROOT`) and preserve the repository’s established file naming: PascalCase for top-level Python helpers (`PythonBindings.py`, `FbxUtils.py`) and Autodesk-style lowercase SIP filenames (`fbxnode.sip`, `fbxmesh.sip`). Prefer extending existing utilities rather than duplicating shell logic in batch files.

## Testing Guidelines
There is no dedicated `tests/` package in this checkout. The primary validation path is `PythonBindings.py ... test`, which copies `samples/` into the build directory and executes export/import scenarios. When changing SIP definitions or build logic, run at least one matching build and the `test` option for the target interpreter. Treat failures in generated sample outputs or import steps as regressions.

## Commit & Pull Request Guidelines
This working tree does not include accessible git history, so no repository-specific commit convention can be inferred here. Use short imperative commit subjects, keep unrelated generated files out of the same change, and describe the affected Python version or SIP module in the body. Pull requests should state the target interpreter, required SDK/SIP versions, commands used for verification, and whether regenerated `build/` artifacts or docs are intentionally included.

## Agent-Specific Instructions
When adding or updating milestone and tracking documents, write the plan content in Chinese first. Keep the language direct and task-oriented, and record detailed assessments under `docs/` so the repository preserves the reasoning behind binding or migration decisions.
