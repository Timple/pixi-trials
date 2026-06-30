# LD_PRELOAD issue reproducer

A pure C++ ros2_control hardware plugin fails to load on robostack with:

```
Failed to load library librepro_hardware.so ...
dlopen error: .../libbuiltin_interfaces__rosidl_generator_py.so:
undefined symbol: PyLong_FromLong
```

## Reproduce

```
pixi run repro       # fails: undefined symbol: PyLong_FromLong
pixi run workaround  # same launch + LD_PRELOAD=libpython -> loads fine
pixi run inspect     # shows the over-linking and the missing libpython link
```

The error only happens when the C++ plugin is `dlopen`ed (e.g. real hardware, not
`mock_hardware`): that is when the `_py` libs get loaded.

---

## 🤖 AI/LLM findings & suggestions

Two factors must combine; either one alone hides the bug.

1. **Over-linking (rosidl/robostack).** Message packages put their
   `*__rosidl_generator_py` target in the default `<pkg>_TARGETS` group, so a C++
   target linking `control_msgs::control_msgs` (here transitively via
   `hardware_interface`) gets `lib*__rosidl_generator_py.so` on its link line.
   Those `_py` libs reference libpython symbols (`PyLong_FromLong`, ...) but do
   **not** link libpython — they expect to be loaded by the Python interpreter.
   `ros2_control_node` is pure C++ and never loads libpython, so the `dlopen`
   fails.

2. **`--as-needed` removed.** The conda toolchain links with `-Wl,--as-needed`,
   which normally drops the unused `_py` libs and masks the bug. This repro (like
   lely-cobot) overrides `CMAKE_SHARED_LINKER_FLAGS` in
   [colcon_defaults.yaml](colcon_defaults.yaml) (for `--compress-debug-sections`),
   replacing that default and removing `--as-needed`. The `_py` libs are then kept
   in `NEEDED` and loaded at runtime.

**Suggestion (robostack):** the real defect is that a C++ target links the Python
extension at all. Either drop `*__rosidl_generator_py` from the default
`<pkg>_TARGETS` group, or make the `_py` libs link libpython so they are
`dlopen`-safe from non-Python processes.

**Workarounds (workspace side):** keep `--as-needed`, `LD_PRELOAD` libpython, or
strip `*__rosidl_generator_py` from the plugin's link interface.
