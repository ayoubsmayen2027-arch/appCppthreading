# CrossPlatformDemo (C++17 + CMake)

## Requirements
- CMake 3.20+
- C++ compiler: MSVC (Windows), GCC or Clang (Linux)

## Build on Windows (PowerShell)
```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\app.exe
```
For a single-config generator (e.g. Ninja):
```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
.\build\app.exe
```

## Build on Linux
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/app
```

## Python decorator demo
```bash
python python/decorators_example.py
```

## Notes
- `Logger::instance()` is a thread-safe C++11 local-static Singleton.
- Windows uses `_popen` / `_pclose`; Linux uses `popen` / `pclose`.
- `popen` invokes a shell. Never pass untrusted input in command strings.
- The sample captures stdout only; stderr is not captured.
