# Intel 8080 Emulator

## Table of Contents

- [Building](#building)
  - [Building by Script](#building-by-script)
  - [Building by Hand](#building-by-hand)
- [Running the Program](#running-the-program)
  - [Run Normally](#running-the-program-normally)
  - [Keyboard Controls](#-gameplay-controls)
  - [Disassembler](#run-the-disassembler)
  - [Stepthrough Debugger](#run-the-stepthrough-debugger)
- [Testing](#testing)
  - [Cleaning](#cleaning)
  - [Overriding Presets](#overriding-presets)
- [Formatting](#formatting)
- [Linting](#linting)
- [Git Workflows](#git-workflows)
  - [New Work](#new-work)
  - [Merging New Work](#merging-new-work)
  - [Reviewing and Adding Edits](#reviewing-and-adding-edits)
  - [Merging Dev into Main](#merging-dev-into-main)
- [Space Invaders](#space-invaders)

## Building

### Building by Script

Build and run Space Invaders with one command at the command line
by using the shell script located at the root of the directory.
Make sure that the file is executable on *nix-like systems
or if using Git Bash or WSL on Windows via
`chmod +x build.sh`.

Afterwards, building and running the program is as simple as:

```bash
./build.sh --run --rom roms/invaders/invaders.rom
```

That command will install all the necessary dependencies
and run the program passing in the file path to the
space invaders ROM.

If you are using another shell, like `zsh`, you may need to prepend
the command with your installed shell. E.g.

```bash
zsh ./build.sh --run --rom roms/invaders/invaders.rom
```

#### Options

The flag options you can pass to the build script are:

- `--debug`: Build with the debug preset
- `--run`: Run the emulator after successful build
- `--test`: Run the CTest suite after a successful build
- `--rom <PATH>`: Run the emulator with the path to the specified ROM file
- `--help`: Show these options

After using this script to install the dependencies and build 
the program executable, you may run it by hand from now on 
like shown in the section [Running the Program Normally](#running-the-program-normally).

### Building by Hand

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
cmake -S . -B build/mac-debug \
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

## Running the program

Run the executable from the step above like running any executable
by typing in the path. (Note that you will have to supply the file path to the ROM as an argument.)

There are some optional flags that can be run for debugging or code visualization.

### Run the program normally

To run the program normally, enter the following command (with `mac` replaced by `win` if appropriate.)
Note: Right now this doesn't really do anything exciting, but eventually this will hopefully run the game!

```
./build/mac-debug/emulator roms/invaders/invaders.rom
```

### 🎮 Gameplay Controls

Insert at least 2 coins to start a 2-player game by pressing `c` more than once.
The current coin count will be shown as credits in the bottom right corner of the screen.
In a 2-player game, the players take turns, starting with player 1. The players'
scores are updated at the top of the screen.

| Key            | Action                               |
|----------------|--------------------------------------|
| `c`            | Insert coin                          |
| `1`            | Start 1-player game                  |
| `2`            | Start 2-player game                  |
| `←` / `→`      | Player 1 move left / right           |
| `Space`        | Player 1 fire                        |
| `a` / `d`      | Player 2 move left / right           |
| `p`            | Player 2 fire                        |

### Run the disassembler

The disassembler will translate the opcodes into their mnemonics and do very basic parsing of their arguments. This is useful for seeing what a particular section of code is supposed to be doing, or to compare the translation output with published maps of a particular ROM.

```
./build/mac-debug/emulator roms/invaders/invaders.rom -d <start_opbyte> <stop_opbyte>
```
`start_opbyte` and `stop_opbyte`: optional values which can be entered in decimal (normally as integers) or in hexadecimal (by prefacing them with `0x`), indicating starting opbyte and stopping opbyte, inclusive. `0` is the first opbyte.

If you want to start at `0` and run until at or near a certain opbyte, enter only one argument to the flag.

```
./build/mac-debug/emulator roms/invaders/invaders.rom -d <stop_opbyte>
```

NOTE:
* If your `start_opbyte` value is in the middle of an instruction, the disassembler will not account for this (it will start translating at the start opbyte, which could result in a frameshift). Use the map [here](https://web.archive.org/web/20240119084038/https://www.computerarcheology.com/Arcade/SpaceInvaders/Code.html) to find exact starting points, if needed.
* If your `stop_opbyte` is in the middle of an instruction, it will finish that instruction and then stop.
* Using the `-d` flag while leaving off the `start_opbyte` and `stop_opbyte` values will print the first 100 opbytes of the ROM, by default.
* If the `stop_opbyte` is past the end of the ROM ($1FFF for Space Invaders), the disassembler will run to the end of the ROM and then stop.

### Run the Stepthrough Debugger

Running the program with `-s` as a flag will enter Stepthrough mode.

```
./build/mac-debug/emulator roms/invaders/invaders.rom -s <start_opbyte>
```

The emulator will run until it reaches the `start_opbyte`. Then it will enter Stepthrough mode, in which the user can press `Enter` to step through the instruction execution. The CPU state will be printed after each instruction is executed. Press `q` to quit. `start_opbyte` defaults to `0` if none is provided.

NOTE: Currently the implementation will not be able to tell that the instruction you asked for was in the middle of a different instruction, so if that is the case, it will never "reach" that instruction. This will be updated at a later time. 


## Testing

After building the project, run the following command to automatically run all tests:

```
ctest --test-dir build/mac-debug -V
```

The `-V` flag (verbose) will output all tests ran by `RUN_TEST()`
not just how many files were ran.

#### The `cpudiag.asm` Test

We added a new preset for a build directory for the `cpudiag.asm` test.
In order to run that test via `ctest`, you need to build that specified preset.

```
cmake --preset cpudiag-mac
cmake --build build/cpudiag-mac
ctest --test-dir build/cpudiag-mac -V
```

Just know that if you try to run the executable,
it's not going to work properly since `emulate()`'s
normal flow has been disrupted.
This preset exist just to run the `cpudiag` test.

### Cleaning

You can just delete the target preset build directory if you want a clean build again.
E.g.,

```
rm -rf build/mac-debug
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
Make sure it's installed (⸝⸝> ᴗ•⸝⸝)

A shared [.clang-tidy](./clang-tidy) config file lives at the root of this repo
that defines what should be analyzed.

The `cmake` build process will find your `clang-tidy`
and automatically run it since the we set the `CMAKE_C_CLANG_TIDY` variable
in the [`CMakeLists.txt`](./CMakeLists.txt) document.

It will slow down our builds, probably.
[Insert relevent XKCD comic here](https://xkcd.com/303/)

## Git Workflows

Here are some common git commands that will come in handy to reference.

### New Work

#### Create New Feature Branch

```bash
git switch dev
git pull origin dev  # This fetches and merges new work from origin
git switch -c <feature/your-feature>  # The <> are not included.
```

The `feature/your-feature` is just a convention that I saw.
Feel free to name your branch whatever you want.
E.g., `hotfix` or `issue12` or whatever ¯\_(•_•)_/¯.

#### Commit Your Work

```bash
git add <modified-file(s)>  # or [--all|-A] flag for adding all modified files
git commit -m "your descriptive commit message here"
git push  # If first time pushing branch, then add `-u origin <branch>`
```

##### If Changes Were Made to Dev Before Your Push

You should get the latest changes to dev before your branch is merged back in.

```bash
git switch <your-feature-branch>  # Just to ensure you're on the right branch
git pull origin dev  # Resolve any conflicts here if conflicts
git push
```

### Merging New Work

This is on the command line and not through GitHub UI itself.
Thus this is optional if you opt to do it instead on the repo web dashboard.

```bash
git switch dev
git pull origin dev  # Make sure you have latest changes as well
git merge <the-feature-branch-name>  # Resolve conflicts if needed
git push origin dev
```

#### Deleting the branch

```bash
git branch -d <the-feature-branch-name>  # Locally
git push origin --delete <the-feature-branch-name>  # On the remote
```

### Reviewing and Adding Edits

```bash
git fetch origin  # Retrieve all remote branch updates
git checkout -b <feature/branch-name> origin/<feature/branch-name>
# This checks out the branch you're reviewing from the origin remote.
```

Review it, run it, build it, test it.
Talk to to teammate(s) and make edits directly if OK.

After your review and you decide to make edits to add to PR.

```bash
git add <edited-file(s)>
git commit
git push origin <feature/branch-name>
# Pushes back to branch and automatically is added to the PR
```

Or you can just make edits locally and not push
to discuss with teammate and test your ideas on improvement.

### Merging Dev into Main

Again, optional to do this on the command line
but if we want to (sometimes merging is easiest in your IDE).

```bash
git switch main
git pull origin main
git merge dev
git push origin main
git tag -a <Major.Minor.Patch> -m "Your version description here"
```

Our minor versions to main can match our milestones.
I.e.,

```
v0.1.0 <- tooling
v0.2.0 <- disassembly
v0.3.0 <- cpu-core
v0.4.0 <- hardware
v0.5.0 <- platform
```

Then we're ready for our final deliverable, we can use major version 1.

```
v1.0.0 <- final-deliverable
```

## Space Invaders

This emulator will (first?) target the original Space Invaders arcade hardware.

👉 See [full documentation here](./docs/SPACE_INVADERS.md).
