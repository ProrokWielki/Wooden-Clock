# PROJECT IN PROGRESS #

![alt text](Resources/Picture.png)


## How to build ##


### Pull the repo and all submodules ###

```
git clone --recurse-submodules https://github.com/ProrokWielki/Wooden-Clock.git
```

### Pull the docker image ###
```
docker pull pawelwarzecha/wooden_clock:0.6.0
```

### Run docker ###

```
docker run \
  --privileged \
  --network=host \
  -e DISPLAY=:0 \
  -e XAUTHORITY=/tmp/.Xauthority \
  -v $HOME/.Xauthority:/tmp/.Xauthority \
  -v /dev/bus/usb:/dev/bus/usb \
  -v /dev/:/dev/ \
  -v ./Wooden-Clock:/workspaces \
  -it pawelwarzecha/wooden_clock:0.6.0
```

### Build - inside docker ###

#### Supported build types (presets) ###
```
  pc-gcc-debug
  pc-gcc-release
  pc-gcc-speed
  pc-gcc-size
  pc-gcc-coverage
  pc-clang-debug
  pc-clang-release
  pc-clang-speed
  pc-clang-size
  arm-gcc-debug
  arm-gcc-release
  arm-gcc-speed
  arm-gcc-size
  arm-gcc-hil
  arm-clang-debug
  arm-clang-release
  arm-clang-speed
  arm-clang-size
  arm-clang-hil
```
* **pc-*** builds used for testing the project on the PC. Can be used to run unit tests or use the GUI to emulate the hardware.
* **arm-*** builds for running the project on the dedicated board.
* ***-hil** builds for runing `HIL` tests on the dedicated board. 

#### building ####

```
cd /workspaces/Software/STM
cmake --preset <preset>
cmake --build --preset <preset>
```

## Running ##

### x86 build ###

#### Running unit tests ####

```
ctest --preset <pc preset>
```

#### Running the simulator ####

```
cmake --build --preset <pc preset> --target run 
```

### ARM build ###

For this you need to connect the board to the PC to be able to flash the software.

#### Running HIL tests ####

This will flash the target with the test bin and test if the behavior of the board is correct.

```
ctest --preset <hil preset>
```

#### Flashing the software ####

##### Flashing the internal flash ####

```
cmake --build --preset <arm preset> --target flash
```

##### Flashing the external flash ####

```
cd /workspaces/Software/Flasher
make
./flasher.py --file /workspaces/Software/STM/buil2/src/stm32/WoodenClock.elf --dev /dev/ttyUSB0
```

#### Targets ####

```
tidy
doc
iwyu
flash
coverage
run
```

* *tidy* - runs `clang-tidy`.
* *doc* - builds `doxygen` documentation.
* *iwuy* - runs `iwyu`.
* *flash* - flashes the board.
* *coverage* - builds and measures code coverage.
* *run* - launches WoodenClockSimulator
