## Original Repository Before Sub Tree Merge
- [Click Me](https://github.com/nhanson2003/cake)
- /src and other files for program are within ai-project/CakeMachine/

# cake
A WIP Order Management Software to be used at a cake shop.
Employees log in using a 3 digit Employee Identification Number. Default is 123. Press ESC to exit the program.

## Build & Run (macOS / Linux)

### Prerequisites
- CMake (3.10+)
- SFML 2.6 (`brew install sfml@2` on macOS)

### Compile and Run
From the `cakeMachine` directory:

cd ai-project/cakeMachine\
cmake -B build -DCMAKE_PREFIX_PATH="$(brew --prefix sfml@2)"\
cmake --build build\
./build/cakeMachine

##

# Known bugs:

**Fixed** When timeout, timeout does not clear orders
This causes a tab to be opened every log in, which means it adds an item... will be fixed when order saving functionality is added


