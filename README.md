# IPC File Transfer (C++)

## Description
Console client-server application for file transfer over TCP using Boost.Asio.

## How it works
Client sends:
- filename size
- filename
- file size
- file data (chunked)

Server receives and reconstructs the file.

## Build

Using MSYS2 MinGW64:

mkdir build
cd build
cmake -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=/mingw64 ..
mingw32-make

## Run

Terminal 1:
./server.exe

Terminal 2:
./client.exe test.txt

## Notes
- Uses RAII for resource management
- Error handling via try/catch
- Binary-safe file transfer