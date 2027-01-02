cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(SETR_Project)

target_sources(app PRIVATE src/main.c)
target_sources(app PRIVATE src/mycontroller.c)
target_sources(app PRIVATE src/leds.c)
target_sources(app PRIVATE src/fsm.c)
target_sources(app PRIVATE src/button.c)
