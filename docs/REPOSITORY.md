# Repository boundaries

MonoMI has its own local Git repository on `main`, nested in the private
TLBX-1 workspace. Source, tests, web UI, build scripts, board/display dependencies
and license notices live here. Builds use the local `vendor/` tree, not sibling
firmware projects or the private desktop checkout.

Compilers are separate prerequisites: see [README](../README.md#build).
Official M-VAVE firmware is a user-supplied packaging input; follow
[stock input instructions](../assets/stock/README.md). It stays ignored.
Build products, downloaded tools, WASM output and generated updater manifests
also stay ignored; required vendored source inputs remain eligible for tracking.

## Parent and publication

The parent does not ignore this folder. This repository has no initial commit
or remote yet. Parent submodule registration remains pending those
owner-controlled steps. Do not stage this unborn nested repository in the
parent as though that would include its files. Once the child has a commit and
remote, register its URL in the parent's `.gitmodules` and its commit as a
gitlink, as with Animate.

No remote was created and nothing was published during initialization. A public
remote must point to this repository only, not the private workspace. Preserve
[licensing and attribution](../LICENSING.md). The shared parent simulator host
is optional; the README's local HTTP-server instructions work independently.
