# Intel 8080 Emulator

Hi team, just setting up a bare-bones git repository to share so we can start our project collaboration.

## Building

**TODO: Switch to CMake for build system**

~~Currently, we'll stick with GNU make.~~ 
A simple [Makefile](./Makefile) is found in the root of the directory.

To build the final executable, simply run `make`.

To build and run our future tests suites that will live in the `./tests/` directory,
run `make test`.

To build for debugging output, run `make debug`.

## Formatting

There is a very simple `.clang-format` document at the root that is 
***loosely*** based on some of formatting rules 
suggested by the [NASA C style guide](https://gandrille.github.io/tech-notes/Languages/C/NASA%20C%20Style%20Guide.pdf).
