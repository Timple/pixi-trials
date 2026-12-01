# Lock file from pixi 0.85.0 is "not up-to-date" for pixi 0.81.0

A lock file written by pixi 0.85.0 is rejected by pixi 0.81.0.
Both use `version: 7`.
Without `--locked`, 0.81.0 quietly re-solves and rewrites the lock file, so teammates on an older pixi get a different environment from the one that was committed.

## Reproduce

`pixi.lock` in this directory was generated with pixi 0.85.0 (`pixi lock`).

```
pixi-0.85.0 install --locked      # ✔ The default environment has been installed.
pixi-0.81.0 install --locked -v   # ✗ lock file not up-to-date with the workspace
```

The 0.81.0 log says:

```
INFO pixi_core::lock_file::outdated: environment 'default' is out of date because the
workspace platform 'linux-64' declares virtual packages [] but the lock-file was solved
with [__unix=0]
```

## Cause

The two versions write the `__unix` virtual package differently:

```diff
 platforms:
 - name: linux-64
   virtual-packages:
-  - __unix=0      # pixi 0.85.0
+  - __unix=0=0    # pixi 0.81.0
```

pixi 0.85.0 accepts both forms.
pixi 0.81.0 only accepts its own, so it treats the 0.85.0 lock file as outdated.

## Impact

In our real workspace, the silent re-solve by 0.81.0 produced a different environment: `libabseil` 20260526 together with robostack's `ros2-ros-gz-bridge` build 31, which links `libabsl_hash.so.2608.0.0` without declaring a `libabseil` dependency.
The simulation then fails at runtime:

```
parameter_bridge: error while loading shared libraries: libabsl_hash.so.2608.0.0:
cannot open shared object file: No such file or directory
```

The missing dependency is a separate robostack packaging bug.
The pixi problem is that a lock file change that older versions cannot read did not bump the lock file version, so 0.81.0 re-solves instead of failing with a clear "lock file too new, please update pixi".

## Expected

Either keep the virtual package serialization readable by older 7-format readers, or bump the lock file version so older pixi versions refuse it explicitly.
