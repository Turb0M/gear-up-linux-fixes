# Here you will find the actual code for the fixes.

The nature of these "fixes" will probably take on different forms, depending on the fix. Some things might require patching the game binary directly, others can simply be implemented as `LD_PRELOAD` injections.

### Fix 1: Keyboard input under XWayland
`xkb-fallback` is a workaround for a longstanding bug in XWayland that disrupts Gear Up's keybaord event handling. Compiles to a `.so` shared library and gets injected into the game at runtime using the `LD_PRELOAD` environment variable. More info (will be) available in docs/. 
