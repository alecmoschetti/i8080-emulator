# Intel 8080 Emulator

Hi team, just setting up a bare-bones git repository to share so we can start our project collaboration.

## Building

Before building, initialize git sub modules by running the following command after cloning the repo:

```
git submodule update --init
```

We are using `cmake` as our build system generator.
Make sure you have `cmake` installed and a build system that it can invoke installed.
E.g., `Make`, `Ninja`.

You'll also need a compiler that your native build system will use installed.
E.g., `Clang`, `GCC`.

In this repo root, there is a [`CMakePresets.json`](./CMakePresets.json) file
that populates some cached variables that `cmake` will automatically invoke for you.
So instead of typing:

```
$ cmake -S . -B build/mac-debug \
              -G "Unix Makefiles" \
              -DCMAKE_C_COMPILER=clang \
              -DCMAKE_BUILD_TYPE=Debug \
              -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

You would just type at the command line:
`cmake --preset mac-debug`

***NOTE:*** In this example I picked the preset for my target platform,
I tried to write one for everyone but if you find it doesn't work properly,
we have to edit those presets ( ꈍ◡ꈍ)

You only need to run that previous command when the presets have been edited
or the `CMakeLists.txt` file has been edited.

This should make a `build` directory in the root repo,
which in turn contains a directory where the target executables will be output.
So for that above example, you get the directory:

`./build/mac-debug/`

Then when you want your build system to create the executable(s)
you would pass the `--build` flag to `cmake`.
In my case, I would use the following command:

`cmake --build build/mac-debug`

I would then run that created executable like running any executable
by typing in the path. (Note that you will have to supply the file path to the ROM as an argument.)

```
$ ./build/mac-debug/emulator roms/invaders/invaders.rom
```

To run the disassembler:

```
$ ./build/mac-debug/emulator roms/invaders/invaders.rom -d <start_line> <stop_line>
```
...where "start_line" and "stop_line" are optional and will tell the disassembler what line to
start and stop on (inclusive).  If "start_line" and "stop_line" are not included, the disassembler
will print the first 100 lines by default.


### Testing

After building the project, run the following command to automatically run all tests:

```
ctest --test-dir build/mac-debug
```

### Cleaning

You can just delete the target preset build directory if you want a clean build again.
E.g.,

```
$ rm -rf build/mac-debug
```

### Overriding Presets

If you want to override one of the shared presets
to work better for your local machine,
like if you have a weird path for a tool
or you just want to change the name of a preset locally,
you can do that by making and configuring a local
`.CMakeUserPresets.json`.

It's in the `.gitignore` already so feel free to
make one and configure to your heart's content ❤︎

## Formatting

There is a very simple `.clang-format` document at the root that is
***loosely*** based on some of formatting rules
suggested by the [NASA C style guide](https://gandrille.github.io/tech-notes/Languages/C/NASA%20C%20Style%20Guide.pdf).

You can run it directly via the `clang-format` command on the command line.
OR you can integrate it with your editor.
I think Visual Studio and VS Code have nice extensions that can read it
in their settings.

Either way: ***clang-format is integrated via cmake.***
Before pushing changes to the repo, run the following command to apply the formatting rules:

```
cmake --build build/mac-debug --target format
```

## Linting

We're using [`clang-tidy`](https://clang.llvm.org/extra/clang-tidy/) as our static linter.
Install it (⸝⸝> ᴗ•⸝⸝)

A shared config file for it will come in a future commit •ᴗ•

It will slow down our builds, probably.
[Insert relevent XKCD comic here]


