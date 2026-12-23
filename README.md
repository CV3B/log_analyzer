# log_analyzer

## Om
Programmet analyserar sensorloggar från en textfil och sedan matar ut information om loggarna. Sensorloggarna måste vara i formatet "sensor id sensorns värde" till exempel "1 20" eller "12 100", sensor-id måste vara 1–999 och värdet 0–100. Det går att köra programmet sekventiellt och parallellt på N antal trådar, där N måste vara mellan 1-256.

## Verktyg
- MSYS2
- UCRT64
- g++ 16.2.0
- CMake
- Ninja
- C++23
- GoogleTest 1.15.2

## bygg, test and release

### Bygga
```
cmake -S . -B build -G Ninja
cmake --build build
```

### Testa
Du måste ha byggt projektet först.
```
ctest --test-dir build
```

### Release
```
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

## Användning

### Sekventiellt
```
log_analyzer <fil> sequential
```
Exempel på output:
```
build/log_analyzer.exe tests/data/example.txt sequential
```
```
sensor 1: count=2 min=20 max=80 mean=50.00
sensor 2: count=2 min=40 max=60 mean=50.00
```

### Parallellt
```
log_analyzer <fil> parallel <antal trådar>
```
Exempel på output:
```
build/log_analyzer.exe tests/data/example.txt parallel 2
```
```
sensor 1: count=2 min=20 max=80 mean=50.00
sensor 2: count=2 min=40 max=60 mean=50.00
```

## Prestanda
```
benchmark <fil>
```
Exempel på output:
```
build-release/benchmark.exe testdata/measurements_5000000.txt
```
```
Sequential operations median time: 6.9667 ms
Maximum time: 7.2769 ms
Minimum time: 6.9436 ms
Amount of rows handled: 5000000
Parallel operation with 1 threads, median time: 7.0665 ms
Maximum time: 8.4549 ms
Minimum time: 6.9043 ms
Amount of rows handled: 5000000
Parallel operation with 2 threads, median time: 3.8937 ms
Maximum time: 4.3944 ms
Minimum time: 3.6791 ms
Amount of rows handled: 5000000
Parallel operation with 4 threads, median time: 2.042 ms
Maximum time: 2.1619 ms
Minimum time: 1.9303 ms
Amount of rows handled: 5000000
Parallel operation with 8 threads, median time: 2.0032 ms
Maximum time: 2.3282 ms
Minimum time: 1.5664 ms
Amount of rows handled: 5000000
```
