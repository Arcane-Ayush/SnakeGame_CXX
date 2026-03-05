## SNAKE GAME in your TERMINAL

### Requirements 
* CMake
* Compiler g++/clang/MSVC

### To build and run on Linux(Unix)
```
chmod +x build.sh
./snake_build.sh
```

### Similarly on Windows just run `./build.bat` file.

### To play it.
As is conventional the build files has the generated binary `snake_cli.exe` or `snake_cli`.

### You can install it by running the install command after build
```
cmake --install build #in the main directory.
```
for manual location specification (your-location refers to anywhere you want to install like /usr/local/bin)
```
cmake --install build --prefix <your-location>
```

> I would like to know if multiple ticks(per_frame) should be allowed in this game or not.
> __Allowing it makes us have 180 degree rotation conflicts in some cases as the direction does change and doesn't conflict but due to sleep the next moment it crashes to itself.__


