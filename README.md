# cxx-lua-embed-example

An example project demonstrating how to embed Lua into an C++ application - with custom CMake build integration for liblua.a

## Build & run

Make sure `cmake` and `ninja` are available.

Build the project with CMake the usual way:

```bash
$ cmake -B out -S . -GNinja
$ cmake --build out
```

Now you can run the C++ executable:

```bash
$ ./out/embed_example
>>> Using release Lua 5.5.1
[api_echo] (1) Hello from Lua!
[api_echo] (2) Hello from Lua!
[api_echo] (3) Hello from Lua!
[api_echo] (69) Last Hello from Lua!
```

This executable initializes the embedded Lua runtime, and loads & runs the `init.lua` from the project root. See `main.cpp` for more details

## License

Copyright 2026 Markus Holmström (MawKKe), unless otherwise specified.

The works under this repository are licenced under Apache License 2.0. See file LICENSE for more information.

### Vendoring notice

Files `vendor/lua/lua-*.tar.gz` were originally authored and published by the Lua.org project: https://www.lua.org/ - see their license details at https://www.lua.org/license.html

For convenience, these Lua source release archive(s) were downloaded from the project website and embedded/vendored into this repository without any modifications.




