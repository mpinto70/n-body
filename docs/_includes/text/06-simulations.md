## Simulations

With CMake's build directory at `build/`, run these 300-year simulations of the inner solar system from the repository
root to compare timesteps of 2 and 20 seconds:

```shell
./build/src/main/exe files/inner-solar-system 300 2 >/tmp/solar-system.2.out
./build/src/main/exe files/inner-solar-system 300 20 >/tmp/solar-system.20.out
```

Generate the corresponding plots with:

```shell
gnuplot -c files/inner-solar-system.gnuplot /tmp/solar-system.2.out 2
gnuplot -c files/inner-solar-system.gnuplot /tmp/solar-system.20.out 20
```

The archived plots are labeled 2 and 20 seconds. An earlier version of this page listed 10 seconds in the second
simulation command, so the label alone does not verify which timestep produced that plot.

<img src="assets/images/solar-system.2.out.png">

<img src="assets/images/solar-system.20.out.png">

Mercury's orbit expands more in the plot labeled 20 seconds than in the plot labeled 2 seconds.
